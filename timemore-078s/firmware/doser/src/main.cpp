// Bean doser for the Timemore 078S: XIAO ESP32C6, DRV8833, N20 gear motor with encoder, rotary knob.
// Knob: turn = speed, press = start / stop, 3 s press = pair with the screen.
#include <Arduino.h>
#include <Preferences.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_sleep.h>
#include <esp_wifi.h>
#include "command.h"

constexpr int BAT = 0, POUSSOIR = 1, BOUTON_A = 21, BOUTON_B = 22, CODEUR = 23, HALL_ALIM = 18, PONT_ACTIF = 16, IN1 = 19, IN2 = 20;
constexpr float IMPULSIONS_TOUR = 14 * 298;   // TO CALIBRATE: 10 auger turns counted by hand, see docs/guide-doser.md
constexpr uint32_t VEILLE_MS = 180000, APPAIRAGE_MS = 30000;

Commande commande(IMPULSIONS_TOUR);
Doseur &doseur = commande.d;
Preferences memoire;
volatile uint32_t nImp = 0;
volatile int nBouton = 0;
uint8_t ecran[6]; bool appaire = false;
uint32_t finAppairage = 0, dernierGeste = 0;
struct Recu { uint8_t mac[6]; Ordre o; };
QueueHandle_t file;

void IRAM_ATTR surCodeur() { nImp = nImp + 1; }
void IRAM_ATTR surBouton() {
  static const int8_t T[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
  static uint8_t e = 3;
  e = (e << 2 | digitalRead(BOUTON_A) << 1 | digitalRead(BOUTON_B)) & 15;
  nBouton = nBouton + T[e];
}
void surRadio(const esp_now_recv_info_t *i, const uint8_t *d, int n) {
  Recu r; if (!lire(d, n, r.o)) return;
  memcpy(r.mac, i->src_addr, 6); xQueueSend(file, &r, 0);
}
void moteur(float u) {
  int p = constrain((int)(fabsf(u) * 255), 0, 255);
  digitalWrite(PONT_ACTIF, p > 0);
  analogWrite(IN1, u > 0 ? p : 0); analogWrite(IN2, u < 0 ? p : 0);
}
void radio(bool on) {                          // without a paired screen the radio would only drain the battery
  static bool avant = false; if (on == avant) return; avant = on;
  if (!on) { esp_now_deinit(); WiFi.mode(WIFI_OFF); return; }
  WiFi.mode(WIFI_STA); esp_wifi_set_channel(LIAISON_CANAL, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() == ESP_OK) esp_now_register_recv_cb(surRadio);
}
void ajoutePair(const uint8_t *mac) {
  if (esp_now_is_peer_exist(mac)) return;
  esp_now_peer_info_t p = {}; memcpy(p.peer_addr, mac, 6); p.channel = LIAISON_CANAL; esp_now_add_peer(&p);
}
void voyant() {                                // board LED, active low
  uint32_t t = millis(); bool on = false;
  if (finAppairage) on = t / 100 % 2;
  else if (doseur.etat == Etat::BLOQUE) on = t / 250 % 2;
  else if (doseur.etat == Etat::BATTERIE) on = t % 2000 < 100;
  else on = doseur.tourne();
  digitalWrite(LED_BUILTIN, !on);
}
void dors() {
  moteur(0); digitalWrite(HALL_ALIM, LOW); memoire.putInt("vitesse", doseur.consigne);
  while (!digitalRead(POUSSOIR)) delay(10);
  radio(false);
  gpio_hold_en((gpio_num_t)PONT_ACTIF);        // keeps the bridge off during sleep
  esp_deep_sleep_enable_gpio_wakeup(1ULL << POUSSOIR, ESP_GPIO_WAKEUP_GPIO_LOW);
  esp_deep_sleep_start();
}
void traite(const Recu &r, uint32_t t) {
  if (r.o.type == Type::APPAIRAGE) {
    if (!finAppairage) return;
    if (appaire && memcmp(ecran, r.mac, 6)) esp_now_del_peer(ecran);
    memcpy(ecran, r.mac, 6); appaire = true; finAppairage = 0; memoire.putBytes("ecran", ecran, 6); ajoutePair(ecran); return;
  }
  if (!appaire || memcmp(r.mac, ecran, 6)) return;
  dernierGeste = t; commande.ordre(r.o, t);
}
void setup() {
  gpio_hold_dis((gpio_num_t)PONT_ACTIF);
  for (int p : {PONT_ACTIF, IN1, IN2, HALL_ALIM, (int)LED_BUILTIN}) { pinMode(p, OUTPUT); digitalWrite(p, p == HALL_ALIM); }
  for (int p : {POUSSOIR, BOUTON_A, BOUTON_B, CODEUR}) pinMode(p, INPUT_PULLUP);
  analogReadMilliVolts(BAT);
  memoire.begin("doseur"); doseur.regle(memoire.getInt("vitesse", 12)); appaire = memoire.getBytes("ecran", ecran, 6) == 6;
  attachInterrupt(CODEUR, surCodeur, CHANGE); attachInterrupt(BOUTON_A, surBouton, CHANGE); attachInterrupt(BOUTON_B, surBouton, CHANGE);
  file = xQueueCreate(8, sizeof(Recu));
  radio(appaire); if (appaire) ajoutePair(ecran);
  while (!digitalRead(POUSSOIR)) delay(10);    // the press that wakes it does not start the motor
  delay(30); dernierGeste = millis();
}
void loop() {
  static uint32_t tPas = millis(), tEnvoi = 0, tAppui = 0; static int crans = 0; static bool avant = true, longFait = false; static float bat = 4000;
  uint32_t t = millis();
  Recu r;
  while (xQueueReceive(file, &r, 0)) traite(r, t);
  if (int c = nBouton / 4 - crans) { crans += c; doseur.regle(doseur.consigne + c); dernierGeste = t; }
  bool haut = digitalRead(POUSSOIR);
  if (avant && !haut) { tAppui = t; longFait = false; }
  if (!haut && !longFait && t - tAppui > 3000) { longFait = true; commande.coupe(); finAppairage = t + APPAIRAGE_MS; }
  if (!avant && haut && !longFait && t - tAppui > 30) commande.appui(t);
  if (avant != haut) dernierGeste = t;
  avant = haut;
  if (finAppairage && (int32_t)(t - finAppairage) > 0) finAppairage = 0;
  radio(appaire || finAppairage);
  commande.surveille(t);
  if (t - tPas >= 20) {
    noInterrupts(); uint32_t n = nImp; nImp = 0; interrupts();
    bat += (analogReadMilliVolts(BAT) * 2 - bat) * .05f;      // 2 x 200 kohm divider
    moteur(doseur.pas(t, t - tPas, n, (int)bat)); tPas = t;
  }
  if (t - tEnvoi >= 200) {
    tEnvoi = t; Compte c; c.etat = (uint8_t)doseur.etat; c.consigne = doseur.consigne; c.mesure = (uint8_t)constrain(doseur.mesure, 0.f, 255.f);
    c.dixiemes = (uint16_t)max(0.f, doseur.tours * 10); c.batterie_mv = (uint16_t)bat;
    if (appaire) esp_now_send(ecran, (uint8_t *)&c, sizeof c);
  }
  voyant();
  if (doseur.tourne() || finAppairage) dernierGeste = t;
  if (t - dernierGeste > VEILLE_MS) dors();
  delay(1);
}
