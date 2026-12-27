// Screen for the DF64 Gen 2: M5Stack Dial (ESP32-S3, round 240 x 240 display, knob), NAU7802 scale on its red port or a Bluetooth scale, smart plug over Wi-Fi.
#include <M5Unified.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_task_wdt.h>
#include "bluetooth.h"
#include "plug_settings.h"
#include "views.h"

constexpr int CODEUR_A = 40, CODEUR_B = 41, POUSSOIR = 42, SDA_ = 13, SCL_ = 15;       // red port: 13 yellow wire, 15 white wire
constexpr int PAR_CRAN = 4, SENS = 1;       // code changes per detent; SENS -1 if the knob goes the wrong way
constexpr uint8_t LUMIERE = 160, PENOMBRE = 30;
constexpr int BANDE = 24;

Appli a;
Preferences memoire;
SemaphoreHandle_t verrou;                   // protects a: both the plug task and loop() use it
volatile int nCode = 0;
volatile uint8_t code = 0;

void IRAM_ATTR surCodeur() {
  static const DRAM_ATTR int8_t T[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
  code = (code << 2 | digitalRead(CODEUR_A) << 1 | digitalRead(CODEUR_B)) & 15;
  nCode = nCode + T[code] * SENS;
}

// --- plug: one task sends the orders and reads the state, so a slow answer never blocks the knob or the display
bool demande(const char *url, const char *corps, String *rep = nullptr) {
  static WiFiClient client; static HTTPClient http;
  http.setReuse(true); http.setConnectTimeout(400); http.setTimeout(600);
  if (!http.begin(client, "192.168.33.1", 80, url)) return false;
  int c = corps ? (http.addHeader("Content-Type", "application/json"), http.POST(corps)) : http.GET();
  String s = c > 0 ? http.getString() : String(); http.end();
  if (rep) *rep = s;
  return c == 200;
}
void tachePrise(void *) {
  char marche[64]; snprintf(marche, sizeof marche, "{\"id\":0,\"on\":true,\"toggle_after\":%d}", Moulin::COUPE_S);
  char reglages[128]; snprintf(reglages, sizeof reglages, "{\"id\":0,\"config\":{\"initial_state\":\"off\",\"auto_off\":true,\"auto_off_delay\":%d}}", Moulin::COUPE_S);
  esp_task_wdt_add(nullptr);
  for (;;) {
    esp_task_wdt_reset(); vTaskDelay(pdMS_TO_TICKS(60));
    bool ici = WiFi.status() == WL_CONNECTED;
    xSemaphoreTake(verrou, portMAX_DELAY); if (!ici) a.m.reglee = false; bool reglee = a.m.reglee; Ordre o = a.m.ordre(); xSemaphoreGive(verrou);
    if (!ici) continue;
    if (o != Ordre::RIEN) {
      bool ok = demande("/rpc/Switch.Set", o == Ordre::MARCHE ? marche : "{\"id\":0,\"on\":false}");
      xSemaphoreTake(verrou, portMAX_DELAY); a.m.envoye(o, ok, millis()); xSemaphoreGive(verrou);
    } else if (!reglee && demande("/rpc/Switch.SetConfig", reglages)) {
      xSemaphoreTake(verrou, portMAX_DELAY); a.m.reglee = true; xSemaphoreGive(verrou);
    }
    String s, em; bool on; float w;
    if (demande("/rpc/Switch.GetStatus?id=0", nullptr, &s) && (!CONTACTOR_BOX || demande("/rpc/EM1.GetStatus?id=0", nullptr, &em)) && litEtat((s + em).c_str(), on, w, CONTACTOR_BOX)) {
      xSemaphoreTake(verrou, portMAX_DELAY); a.m.recoit(on, w, millis()); xSemaphoreGive(verrou);
    }
  }
}

// --- scale: NAU7802 (I2C, 0x2A) on the scale board under the cup
bool ecrit(uint8_t reg, uint8_t v) { Wire.beginTransmission(0x2A); Wire.write(reg); Wire.write(v); return !Wire.endTransmission(); }
int lit(uint8_t reg) { Wire.beginTransmission(0x2A); Wire.write(reg); return !Wire.endTransmission(false) && Wire.requestFrom(0x2A, 1) == 1 ? Wire.read() : -1; }
bool attend(uint8_t reg, uint8_t masque, uint8_t but, int ms) { for (int v; ms > 0; ms -= 2) { if ((v = lit(reg)) >= 0 && (v & masque) == but) return true; delay(2); } return false; }
bool ouvreBalance() {
  if (!ecrit(0x00, 0x01) || !ecrit(0x00, 0x02) || !attend(0x00, 0x08, 0x08, 50)) return false;   // reset, then power up
  return ecrit(0x00, 0x86)                  // internal regulator for the load cell
      && ecrit(0x01, 0x2F)                  // 3.0 V (supplied at 3.3 V), gain 128
      && ecrit(0x02, 0x30)                  // 80 readings per second
      && ecrit(0x15, 0x30) && ecrit(0x1C, 0x80) && (delay(250), true)
      && ecrit(0x02, 0x34) && attend(0x02, 0x04, 0, 1000) && !(lit(0x02) & 0x08)                  // internal calibration
      && ecrit(0x00, 0x96);                 // continuous readings
}
void balance(uint32_t t) {
  static bool radio = false;                // Bluetooth starts only if it is used: nothing changes with the wired scale
  if (!radio && (a.x.actif || a.vue == Vue::RECHERCHE)) { radio = true; WiFi.setSleep(true); ble::lance(a.x); }      // Wi-Fi must sleep between beacons to share the antenna
  if (radio) { xSemaphoreTake(verrou, portMAX_DELAY); ble::suit(a, t); xSemaphoreGive(verrou); }
  if (a.x.actif) return;
  static bool ouverte = false; static uint32_t essai = 0, vu = 0;
  if (!ouverte) {
    if ((t - essai < 1500 && essai) || a.m.tourne()) return;
    essai = t; Wire.begin(SDA_, SCL_, 100000); Wire.setTimeOut(20); ouverte = ouvreBalance(); vu = millis(); return;
  }
  int s = lit(0x00);
  if (s >= 0 && s & 0x20) {
    Wire.beginTransmission(0x2A); Wire.write(0x12);
    if (!Wire.endTransmission(false) && Wire.requestFrom(0x2A, 3) == 3) {
      int32_t v = Wire.read() << 16; v |= Wire.read() << 8; v |= Wire.read(); v = (int32_t)((uint32_t)v << 8) >> 8; vu = t;
      xSemaphoreTake(verrou, portMAX_DELAY); a.b.mesure(v, t, !a.m.tourne()); xSemaphoreGive(verrou);
    }
  }
  if (t - vu > 500) ouverte = false;
}

void affiche(uint32_t t) {
  static Liste listes[2]; static int k = 0, veille = -1; static bool premier = true; static uint16_t bande[LARGEUR * BANDE];
  xSemaphoreTake(verrou, portMAX_DELAY); int v = a.veille(t); compose(a, t, listes[k]); xSemaphoreGive(verrou);
  if (v != veille) { veille = v; M5.Display.setBrightness(v == 0 ? LUMIERE : v == 1 ? PENOMBRE : 0); }
  if (v == 2) return;
  Rect z[24]; int n = 1;
  if (premier) z[0] = {0, 0, LARGEUR, HAUTEUR}; else n = difference(listes[k ^ 1], listes[k], z);
  for (int i = 0; i < n; i++) for (int y = z[i].y0; y < z[i].y1; y += BANDE) {
    Rect r = z[i]; r.y0 = y; if (r.y1 > y + BANDE) r.y1 = y + BANDE;
    peins(listes[k], r, bande); M5.Display.pushImage(r.x0, r.y0, r.x1 - r.x0, r.y1 - r.y0, (const lgfx::swap565_t *)bande);
  }
  k ^= 1; premier = false;
}

void setup() {
  auto c = M5.config(); M5.begin(c); M5.Display.setBrightness(0);
  pinMode(POUSSOIR, INPUT_PULLUP); pinMode(CODEUR_A, INPUT_PULLUP); pinMode(CODEUR_B, INPUT_PULLUP);
  memoire.begin("df64"); Reglages r; if (memoire.getBytes("r", &r, sizeof r) == sizeof r && r.version == Reglages::VERSION) a.r = r;
  Externe x; if (memoire.getBytes("s", &x, sizeof x) == sizeof x && x.version == Externe::VERSION && x.p < Proto::NB && x.actif == (x.p != Proto::AUCUN)) a.x = x;
  a.charge();
  verrou = xSemaphoreCreateMutex();
  code = digitalRead(CODEUR_A) << 1 | digitalRead(CODEUR_B);
  attachInterrupt(CODEUR_A, surCodeur, CHANGE); attachInterrupt(CODEUR_B, surCodeur, CHANGE);
  WiFi.persistent(false); WiFi.mode(WIFI_STA); WiFi.setSleep(a.x.actif); WiFi.setAutoReconnect(true); WiFi.begin(PLUG_WIFI, PLUG_PASSWORD);
  esp_task_wdt_config_t w = {.timeout_ms = 5000, .idle_core_mask = 0, .trigger_panic = true}; esp_task_wdt_reconfigure(&w); esp_task_wdt_add(nullptr);
  xTaskCreatePinnedToCore(tachePrise, "plug", 8192, nullptr, 5, nullptr, 0);
}
void loop() {
  static uint32_t tPas = 0, tImage = 0, tMemoire = 0, tBalance = 0; static int crans = 0;
  uint32_t t = millis(); esp_task_wdt_reset();
  if (t - tBalance >= 6) { tBalance = t; balance(t); }
  if (t - tPas >= 5) {
    tPas = t; int n = nCode / PAR_CRAN - crans; crans += n; bool bas = !digitalRead(POUSSOIR);
    xSemaphoreTake(verrou, portMAX_DELAY); t = millis();          // read again: the plug task may have written a later time
    a.pousse(bas, t); if (n) a.molette(n, t);
    a.m.pas(t); a.pas(t);
    bool fin = a.redemarre && !a.m.tourne() && t - a.tMessage > 800, garde = a.aEnregistrer && !a.m.tourne() && (fin || t - tMemoire > 3000);
    Reglages r = a.r; Externe x = fin ? a.choix : a.x; if (garde) a.aEnregistrer = false;
    xSemaphoreGive(verrou);
    if (garde) { tMemoire = t; memoire.putBytes("r", &r, sizeof r); }
    if (fin || (garde && x.actif)) memoire.putBytes("s", &x, sizeof x);
    if (fin) ESP.restart();
  }
  if (t - tImage >= 50) { tImage = t; affiche(millis()); }
  delay(1);
}
