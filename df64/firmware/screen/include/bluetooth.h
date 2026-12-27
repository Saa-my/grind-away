// Bluetooth link to a shop scale: search, connection, commands. The formats are in ble_scales.h, the decisions in app.h.
// Its own task does all the radio work, so a slow scale never blocks the knob, the display or the stop of the motor.
// The task and loop() only share two queues and three flags.
#pragma once
#include <NimBLEDevice.h>
#include <atomic>
#include "app.h"

namespace ble {
struct Lu { float g; uint32_t t; };         // one weight and its time of arrival; g = NAN: link cut
struct Vu { char nom[32]; uint8_t type, mac[6]; };
inline QueueHandle_t lus, vus;
inline std::atomic<bool> cherche{false}, permis{false}, proche{false}, recu{false};      // permis: motor stopped, the radio may search and connect
inline std::atomic<float> dernierG{0};
inline std::atomic<uint32_t> dernierT{0};
inline Externe x;                           // fixed at power-up
inline Decodeur dec;
inline NimBLERemoteCharacteristic *lecture, *ecriture;

inline void surPoids(NimBLERemoteCharacteristic *, uint8_t *d, size_t n, bool) {
  Lu l{0, (uint32_t)millis()}; if (!dec.lit(d, n, l.g)) return;
  dernierG = l.g; dernierT = l.t; recu = true; xQueueSend(lus, &l, 0);
}
struct Ecoute : NimBLEScanCallbacks {
  void onResult(const NimBLEAdvertisedDevice *d) override {
    const ble_addr_t *m = d->getAddress().getBase();
    if (x.actif && m->type == x.type && !memcmp(m->val, x.mac, 6)) proche = true;
    std::string nom = d->getName(); if (!cherche || protocole(nom.c_str()) == Proto::AUCUN) return;
    Vu v; snprintf(v.nom, sizeof v.nom, "%s", nom.c_str()); v.type = m->type; memcpy(v.mac, m->val, 6); xQueueSend(vus, &v, 0);
  }
};
struct Lien : NimBLEClientCallbacks {
  void onDisconnect(NimBLEClient *, int) override { Lu l{NAN, (uint32_t)millis()}; xQueueSend(lus, &l, 0); }
};

inline void envoie(bool repete) {
  for (const Envoi &k : COMMANDES) if (k.p == x.p && k.repete == repete) {
    NimBLERemoteCharacteristic *c = k.surLecture ? lecture : ecriture;
    if (c) c->writeValue(k.d, k.n, !c->canWriteNoResponse());
    vTaskDelay(pdMS_TO_TICKS(repete ? 20 : 200));
  }
}
inline bool ouvre(NimBLEClient *c) {
  ble_addr_t m; m.type = x.type; memcpy(m.val, x.mac, 6); recu = false;
  if (!c->connect(NimBLEAddress(m))) return false;
  for (const Gatt &g : GATTS) if (g.p == x.p) if (NimBLERemoteService *s = c->getService(g.service)) {
    lecture = s->getCharacteristic(g.lit); ecriture = g.ecrit ? s->getCharacteristic(g.ecrit) : nullptr;
    if (!lecture) continue;
    dec.debut(x.p, g.umbra);
    if (!lecture->subscribe(lecture->canNotify(), surPoids)) return false;               // some scales only have indications
    if (x.p == Proto::TIMEMORE_DOT && !c->secureConnection()) { NimBLEDevice::deleteBond(NimBLEAddress(m)); return false; }     // silent until the link is encrypted
    vTaskDelay(pdMS_TO_TICKS(300)); envoie(false); return true;
  }
  return false;
}
inline void tache(void *) {
  static Ecoute ecoute; static Lien lien;
  NimBLEDevice::init(""); if (x.p == Proto::TIMEMORE_DOT) NimBLEDevice::setSecurityAuth(true, false, true);
  NimBLEScan *s = NimBLEDevice::getScan(); s->setScanCallbacks(&ecoute); s->setActiveScan(true); s->setMaxResults(0);
  s->setInterval(100); s->setWindow(40);                                                 // the plug keeps more than half of the radio time
  NimBLEClient *c = NimBLEDevice::createClient(); c->setClientCallbacks(&lien, false); c->setConnectTimeout(3000);
  bool pret = false, cherchait = false; uint32_t tLien = 0, tRepete = 0;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(50));
    bool la = c->isConnected(), q = cherche, veut = permis && (q || (x.actif && !la)); uint32_t t = millis();
    if (la && !pret) c->disconnect();
    if (!la) pret = false;
    if (pret) {
      if (t - tRepete >= REPETE_MS) { tRepete = t; envoie(true); }
      if (permis && !recu && t - tLien > 10000) c->disconnect();                         // connected but no weight: start again
      uint32_t vu = dernierT, ici = millis();                                            // in this order: a weight may arrive at any time
      if (permis && recu && ici - vu > 1000) { Lu l{dernierG, ici}; dernierT = ici; xQueueSend(lus, &l, 0); }      // a scale that says nothing while the weight does not change
    }
    if (s->isScanning() && (!veut || q != cherchait)) s->stop();
    cherchait = q;
    if (veut && proche && x.actif && !la) {
      s->stop(); proche = false; pret = ouvre(c); tLien = millis(); tRepete = tLien - REPETE_MS;
      if (!pret) vTaskDelay(pdMS_TO_TICKS(1000));
    } else if (veut && !s->isScanning()) { proche = false; s->start(0); }
  }
}

// --- called from loop()
inline void lance(const Externe &e) {       // once; Wi-Fi modem sleep must already be on
  x = e; lus = xQueueCreate(32, sizeof(Lu)); vus = xQueueCreate(8, sizeof(Vu));
  xTaskCreatePinnedToCore(tache, "scale", 8192, nullptr, 3, nullptr, 0);
}
inline void suit(Appli &a, uint32_t t) {    // with the lock on a
  cherche = a.vue == Vue::RECHERCHE && !a.redemarre; permis = !a.m.tourne() && a.m.etat != EtatMoulin::DEMARRE && a.cycle == Cycle::REPOS;
  Lu l; while (xQueueReceive(lus, &l, 0)) {
    if (isnan(l.g)) { a.b.perd(); continue; }
    if ((int32_t)(l.t - t) > 0) l.t = t;    // it arrived after loop() read the clock
    a.b.mesure(lroundf(l.g / Externe::PAS), l.t, !a.m.tourne());
  }
  Vu v; while (xQueueReceive(vus, &v, 0)) a.trouve(v.nom, v.type, v.mac);
}
}  // namespace ble
