// Screen for the Timemore 078S: Waveshare ESP32-S3-AMOLED-1.91, Grayhill 62AG22 encoder, HX711, NAU7802 or Bluetooth scale, link board.
#include <Arduino.h>
#include <Preferences.h>
#include <WiFi.h>
#include <Wire.h>
#include <driver/spi_master.h>
#include <esp_lcd_panel_io.h>
#include <esp_now.h>
#include <esp_task_wdt.h>
#include <esp_wifi.h>
#include "bluetooth.h"
#include "views.h"

constexpr int CODEUR_A = 10, CODEUR_B = 11, POUSSOIR = 12, CONTACT = 13, VITESSE = 14, HALL = 15, SDA_ = 16, SCL_ = 21, PRISE = 4;
constexpr int CRAN = 1;                     // 62AG22: one code change per detent; use -1 if the knob goes the wrong way
constexpr uint8_t SENS = 0xF0;              // use 0x30 if the image is upside down
constexpr uint8_t LUMIERE = 0xB0, PENOMBRE = 0x20;
constexpr int PWM_HZ = 200, PWM_BITS = 12, BANDE = 20;

Appli a;
Bouton bouton;
Preferences memoire;
SemaphoreHandle_t verrou;                   // protects a: both the grinder task and loop() use it
QueueHandle_t gestes, comptes;
struct Recu { uint8_t mac[6]; Compte c; };
volatile uint32_t nHall = 0, usHall = 0;
volatile int nCrans = 0;
volatile uint8_t code = 0;

void IRAM_ATTR surHall() { uint32_t u = micros(); if (u - usHall < 100) return; usHall = u; nHall = nHall + 1; }
void IRAM_ATTR surCodeur() {
  static const int8_t T[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
  code = (code << 2 | digitalRead(CODEUR_A) << 1 | digitalRead(CODEUR_B)) & 15;
  nCrans = nCrans + T[code] * CRAN;
}

// The motor does not depend on the display, the scale or the radio: separate task, every 2 ms.
void tacheMoulin(void *) {
  esp_task_wdt_add(nullptr);
  TickType_t reveil = xTaskGetTickCount();
  for (;;) {
    vTaskDelayUntil(&reveil, pdMS_TO_TICKS(2)); esp_task_wdt_reset();
    uint32_t n, us; do { n = nHall; us = usHall; } while (n != nHall || us != usHall);      // the interrupts run on the other core
    xSemaphoreTake(verrou, portMAX_DELAY);
    uint32_t t = millis();
    Geste g = bouton.pas(!digitalRead(POUSSOIR), t);
    if (g == Geste::APPUI && (a.m.tourne() || a.m.etat == EtatMoulin::DEMARRE)) { a.m.arrete(t); bouton.mange(); }
    a.m.pas(t, n, us);
    bool c = a.m.contact(t), k = a.m.prend; float r = a.m.rapport();
    xSemaphoreGive(verrou);
    if (g != Geste::RIEN) xQueueSend(gestes, &g, 0);
    digitalWrite(CONTACT, c);
    static int avant = -1; int p = lroundf(r * (1 << PWM_BITS)); if (p != avant) ledcWrite(VITESSE, avant = p);
    digitalWrite(PRISE, k);                 // K: low, the original speed knob drives; high, the screen does
  }
}

// --- scale: HX711 (DT on SDA_, SCK on SCL_) or NAU7802 (I2C, 0x2A), detected automatically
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
  static bool sansFil = false;
  if (!sansFil && (a.x.actif || a.vue == Vue::RECHERCHE)) { sansFil = true; ble::lance(a.x); }      // radio() has already switched off the link to the doser
  if (sansFil) { xSemaphoreTake(verrou, portMAX_DELAY); ble::suit(a, t); xSemaphoreGive(verrou); }
  if (a.x.actif) return;
  static bool ouverte = false, hx = false; static uint32_t essai = 0, vu = 0;
  if (!ouverte) {
    if ((t - essai < 1500 && essai) || a.m.tourne()) return;
    essai = t; hx = !hx;                       // one circuit, then the other, until one answers
    if (hx) { Wire.end(); pinMode(SCL_, OUTPUT); digitalWrite(SCL_, LOW); pinMode(SDA_, INPUT_PULLUP); ouverte = true; }
    else { Wire.begin(SDA_, SCL_, 100000); Wire.setTimeOut(20); ouverte = ouvreBalance(); }
    vu = millis(); return;
  }
  if (hx) {
    if (!digitalRead(SDA_)) {
      static portMUX_TYPE m = portMUX_INITIALIZER_UNLOCKED; uint32_t u = 0; bool fini;
      portENTER_CRITICAL(&m);                  // clock high for more than 60 us: the HX711 goes to sleep
      for (int k = 0; k < 25; k++) { digitalWrite(SCL_, HIGH); delayMicroseconds(1); if (k < 24) u = u << 1 | digitalRead(SDA_); digitalWrite(SCL_, LOW); delayMicroseconds(1); }
      portEXIT_CRITICAL(&m);
      fini = digitalRead(SDA_);                // DT goes high after the 25th pulse: if not, the wire is cut or shorted
      if (fini) { vu = t; xSemaphoreTake(verrou, portMAX_DELAY); a.b.cadence = 10; a.b.mesure((int32_t)(u << 8) >> 8, t, !a.m.tourne()); xSemaphoreGive(verrou); }
    }
    if (t - vu > 1000) ouverte = false;
    return;
  }
  int s = lit(0x00);
  if (s >= 0 && s & 0x20) {
    Wire.beginTransmission(0x2A); Wire.write(0x12);
    if (!Wire.endTransmission(false) && Wire.requestFrom(0x2A, 3) == 3) {
      int32_t v = Wire.read() << 16; v |= Wire.read() << 8; v |= Wire.read(); v = (int32_t)(v << 8) >> 8; vu = t;
      xSemaphoreTake(verrou, portMAX_DELAY); a.b.cadence = 80; a.b.mesure(v, t, !a.m.tourne()); xSemaphoreGive(verrou);
    }
  }
  if (t - vu > 500) ouverte = false;
}

// --- display, 4-wire SPI port, no graphics library
esp_lcd_panel_io_handle_t lcd;
uint16_t *bande[2];
void commande(uint8_t c, std::initializer_list<uint8_t> v = {}) { esp_lcd_panel_io_tx_param(lcd, 0x02000000 | c << 8, v.size() ? v.begin() : nullptr, v.size()); }
void ouvreEcran() {
  pinMode(17, OUTPUT); digitalWrite(17, LOW); delay(20); digitalWrite(17, HIGH); delay(120);
  spi_bus_config_t b = {}; b.data0_io_num = 18; b.data1_io_num = 7; b.data2_io_num = 48; b.data3_io_num = 5; b.sclk_io_num = 47;
  b.data4_io_num = b.data5_io_num = b.data6_io_num = b.data7_io_num = -1; b.max_transfer_sz = LARGEUR * BANDE * 2;
  ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &b, SPI_DMA_CH_AUTO));
  esp_lcd_panel_io_spi_config_t c = {}; c.cs_gpio_num = (gpio_num_t)6; c.dc_gpio_num = (gpio_num_t)-1; c.pclk_hz = 40000000; c.trans_queue_depth = 4; c.lcd_cmd_bits = 32; c.lcd_param_bits = 8; c.flags.quad_mode = true;
  ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)SPI2_HOST, &c, &lcd));
  for (auto &p : bande) p = (uint16_t *)heap_caps_malloc(LARGEUR * BANDE * 2, MALLOC_CAP_DMA);
  commande(0x11); delay(120); commande(0x36, {SENS}); commande(0x3A, {0x55}); commande(0x51, {0});
}
void envoie(const Liste &l, const Rect &z) {
  static int k = 0;                         // one band is drawn while the other is sent; the next command waits for the end of the transfer
  for (int y = z.y0; y < z.y1; y += BANDE) {
    Rect r = z; r.y0 = y; if (r.y1 > y + BANDE) r.y1 = y + BANDE;
    peins(l, r, bande[k]); int x = r.x1 - 1, w = r.y1 - 1;
    commande(0x2A, {(uint8_t)(r.x0 >> 8), (uint8_t)r.x0, (uint8_t)(x >> 8), (uint8_t)x}); commande(0x2B, {(uint8_t)(r.y0 >> 8), (uint8_t)r.y0, (uint8_t)(w >> 8), (uint8_t)w});
    esp_lcd_panel_io_tx_color(lcd, 0x32002C00, bande[k], (r.x1 - r.x0) * (r.y1 - r.y0) * 2); k ^= 1;
  }
}
void affiche(uint32_t t) {
  static Liste listes[2]; static int k = 0, veille = -1; static bool premier = true;
  xSemaphoreTake(verrou, portMAX_DELAY); int v = a.veille(t); compose(a, t, listes[k]); xSemaphoreGive(verrou);
  if (v == 2 && veille == 2) return;
  if (veille == 2) { commande(0x11); delay(120); premier = true; }                       // wake-up: redraw everything
  Rect z[24]; int n = 1;
  if (premier) z[0] = {0, 0, LARGEUR, HAUTEUR}; else n = difference(listes[k ^ 1], listes[k], z);
  for (int i = 0; i < n; i++) envoie(listes[k], z[i]);
  k ^= 1; if (premier) { premier = false; commande(0x29); }
  if (v != veille) { veille = v; commande(0x51, {v == 0 ? LUMIERE : v == 1 ? PENOMBRE : (uint8_t)0}); if (v == 2) { commande(0x28); commande(0x10); } }
}

// --- radio to the doser, on only when it is used
void surRadio(const esp_now_recv_info_t *i, const uint8_t *d, int n) { Recu r; if (lire(d, n, r.c)) { memcpy(r.mac, i->src_addr, 6); xQueueSend(comptes, &r, 0); } }
void radio(bool on) {
  static bool avant = false; if (on == avant) return; avant = on;
  if (!on) { esp_now_deinit(); WiFi.mode(WIFI_OFF); return; }
  WiFi.mode(WIFI_STA); WiFi.setTxPower(WIFI_POWER_8_5dBm); esp_wifi_set_channel(LIAISON_CANAL, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() == ESP_OK) esp_now_register_recv_cb(surRadio);
}
void emet(const Ordre &o, const uint8_t *mac) {
  static const uint8_t TOUS[6] = {255, 255, 255, 255, 255, 255}; const uint8_t *m = o.type == Type::APPAIRAGE ? TOUS : mac;
  if (!esp_now_is_peer_exist(m)) { esp_now_peer_info_t p = {}; memcpy(p.peer_addr, m, 6); p.channel = LIAISON_CANAL; esp_now_add_peer(&p); }
  esp_now_send(m, (const uint8_t *)&o, sizeof o);
}

void setup() {
  pinMode(CONTACT, OUTPUT); digitalWrite(CONTACT, LOW); pinMode(PRISE, OUTPUT); digitalWrite(PRISE, LOW);           // the outputs stay off during start-up
  ledcAttach(VITESSE, PWM_HZ, PWM_BITS);
  pinMode(POUSSOIR, INPUT_PULLUP); pinMode(CODEUR_A, INPUT); pinMode(CODEUR_B, INPUT); pinMode(HALL, INPUT);
  memoire.begin("moulin"); Reglages r; if (memoire.getBytes("r", &r, sizeof r) == sizeof r && r.version == Reglages::VERSION) a.r = r;
  Externe x; if (memoire.getBytes("s", &x, sizeof x) == sizeof x && x.version == Externe::VERSION && x.p < Proto::NB && x.actif == (x.p != Proto::AUCUN)) a.x = x;
  a.charge();
  verrou = xSemaphoreCreateMutex(); gestes = xQueueCreate(8, sizeof(Geste)); comptes = xQueueCreate(8, sizeof(Recu));
  code = digitalRead(CODEUR_A) << 1 | digitalRead(CODEUR_B);
  attachInterrupt(HALL, surHall, FALLING); attachInterrupt(CODEUR_A, surCodeur, CHANGE); attachInterrupt(CODEUR_B, surCodeur, CHANGE);
  esp_task_wdt_config_t w = {.timeout_ms = 4000, .idle_core_mask = 0, .trigger_panic = true}; esp_task_wdt_reconfigure(&w); esp_task_wdt_add(nullptr);
  xTaskCreatePinnedToCore(tacheMoulin, "moulin", 4096, nullptr, 10, nullptr, 0);
  ouvreEcran();
}
void loop() {
  static uint32_t tPas = 0, tImage = 0, tMemoire = 0; static int crans = 0;
  uint32_t t = millis(); esp_task_wdt_reset();
  static uint32_t tBalance = 0; if (t - tBalance >= 6) { tBalance = t; balance(t); }
  if (t - tPas >= 20) {
    tPas = t; Geste g; Recu c; int n = nCrans - crans; crans += n;
    xSemaphoreTake(verrou, portMAX_DELAY);
    while (xQueueReceive(gestes, &g, 0)) a.geste(g, t);
    if (n) a.molette(n, t);
    while (xQueueReceive(comptes, &c, 0)) a.recoit(c.c, c.mac, t);
    a.pas(t);
    bool part = a.aEnvoyer, on = a.radio(), garde = a.aEnregistrer && !a.m.tourne() && t - tMemoire > 3000, fin = a.redemarre && !a.m.tourne() && t - a.tMessage > 800; Ordre o = a.sortie; Reglages r = a.r; Externe x = fin ? a.choix : a.x;
    a.aEnvoyer = false; if (garde) a.aEnregistrer = false;
    xSemaphoreGive(verrou);
    radio(on); if (part && on) emet(o, r.mac);
    if (garde) { tMemoire = t; memoire.putBytes("r", &r, sizeof r); }
    if (fin || (garde && x.actif)) memoire.putBytes("s", &x, sizeof x);
    if (fin) ESP.restart();
  }
  if (t - tImage >= 50) { tImage = t; affiche(t); }
  delay(1);
}
