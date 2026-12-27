// Computer test: the real program with a fake plug, grinder and scale. Command: test/run.sh
#include <cassert>
#include <cstdio>
#include "bench.h"
#define E(x) (b.a.m.etat == EtatMoulin::x)
#define DIT(x) (!strcmp(b.a.message, x))

int main() {
  { bool on; float w; assert(litEtat("{\"output\": true, \"apower\":151.2}", on, w) && on && w > 151); assert(litEtat("{\"apower\":0.0,\"output\":false}", on, w) && !on);
    assert(litEtat("{\"id\":0,\"output\":true}{\"id\":0,\"act_power\":-148.0}", on, w, true) && on && w > 147); assert(!litEtat("{\"output\":true,\"apower\":150}", on, w, true));
    for (const char *s : {"", "{\"output\":true}", "{\"apower\":12}", "{\"output\":null,\"apower\":1}", "{\"output\":true,\"apower\":null}"}) assert(!litEtat(s, on, w)); }
  { Banc b; b.a.r.auPoids = false; b.va(2000); b.appui(); b.va(2000); assert(E(MARCHE) && b.tourne()); b.bas = true; b.va(150); assert(!b.sortie); b.bas = false; b.va(4000); assert(E(ARRET) && b.nOn == 1); }     // by hand
  for (uint32_t l : {20, 60, 250}) { Banc b; b.latence = l; b.va(2000); float e = 0;                                                                                                                                // dose by weight, slow or fast network
    for (int k = 0; k < 6; k++) { b.cafe = 0; b.grains = 40; b.va(3000); b.appui(); for (int i = 0; i < 400 && b.a.cycle != Cycle::REPOS; i++) b.va(100); b.va(4000); assert(E(ARRET) && !b.sortie); e = b.cafe - 18; b.grains = b.dedans = 0; }
    printf("answer time %3u ms: 6th dose %+.2f g\n", (unsigned)l, e); assert(fabsf(e) < .5f); }
  { Banc b; b.va(2000); b.grains = 40; b.crans = 4; b.va(100); assert(b.a.r.dose == 200); b.boutonPrise(); b.va(1500); assert(E(MARCHE) && b.a.cycle == Cycle::POIDS); b.va(30000); assert(E(ARRET) && fabsf(b.cafe - 20) < 2.5f); }   // started with the button of the plug: same dose
  { Banc b; b.bascule = false; b.va(2000); b.appui(); b.va(9000); assert(E(PANNE_DEPART) && !b.sortie); b.bascule = true; b.va(5000); assert(!b.tourne()); b.appui(); b.va(200); assert(E(ARRET) && !b.sortie); }                       // button out: the plug is cut again, moving the button later starts nothing
  { Banc b; b.grains = 40; b.va(2000); b.appui(); b.va(5000); b.bascule = false; b.va(5000); assert(E(ARRET) && !b.sortie); b.bascule = true; b.va(3000); assert(!b.tourne() && b.nOn == 1); }                                          // stopped with the original button
  { Banc b; b.grains = 90; b.a.r.dose = 400; b.va(2000); b.appui(); b.va(4000); uint32_t t0 = b.t; b.wifi = false; b.va(7000); assert(E(PANNE_ARRET) && b.tourne()); while (b.sortie) b.va(100); printf("Wi-Fi lost while grinding: the plug cuts by itself after %.0f s at most\n", (b.t - t0) / 1000. + 4); assert(b.t - t0 < 60000); b.wifi = true; b.va(3000); assert(E(ARRET) && b.nOn == 1); }
  { Banc b; b.grains = 90; b.a.r.dose = 400; b.va(2000); b.appui(); b.va(4000); b.wifi = false; b.va(3000); b.wifi = true; b.va(3000); assert(E(ARRET) && !b.sortie); }                                                                 // Wi-Fi back: OFF is sent at once
  { Banc b; b.va(2000); b.perdON = true; b.appui(); b.va(6000); assert(E(ARRET) && !b.sortie); }                                                                                                                                       // answer to ON lost: stopped, not repeated
  { Banc b; b.a.r.auPoids = false; b.va(2000); b.appui(); b.va(3000); b.colle = true; b.appui(); b.va(5000); assert(E(PANNE_ARRET)); b.bascule = false; b.va(3000); assert(E(ARRET)); }                                                // relay of the plug welded
  { Banc b; b.grains = 40; b.va(2000); b.appui(); b.va(4000); b.coupure(); b.va(3000); assert(E(ARRET) && !b.tourne() && b.nOn == 1); }                                                                                                // power cut: nothing restarts
  { Banc b; b.wifi = false; b.va(2000); b.appui(); b.va(3000); assert(E(ARRET) && DIT("No plug")); b.wifi = true; b.va(3000); assert(b.nOn == 0); }                                                                                     // a press without the plug is not kept for later
  { Banc b; b.a.r.auPoids = false; b.va(2000); b.appui(); b.va(58000); assert(E(ARRET) && !b.sortie); }                                                                                                                                 // 55 s limit
  { Banc b; b.va(2000); b.appui(); b.va(12000); assert(E(ARRET) && !b.sortie); }                                                                                                                                                       // no beans
  { Banc b; b.grains = 8; b.va(2000); b.appui(); b.va(25000); assert(E(ARRET) && !b.sortie && b.cafe > 7); }                                                                                                                           // fewer beans than the dose
  { Banc b; b.balance = false; b.va(2000); b.grains = 40; b.appui(); b.va(3000); assert(E(MARCHE) && DIT("No scale: press to stop")); b.appui(); b.va(3000); assert(E(ARRET)); }
  { Banc b(true); b.gobelet = false; b.va(2000); b.appui(2300); assert(b.a.vue == Vue::MENU); b.crans = 2; b.va(50); b.appui(); assert(b.a.vue == Vue::BALANCE); b.va(1000); b.appui(); assert(b.a.etape == 1); b.etalon = 100; b.va(2000); b.appui(); assert(b.a.vue == Vue::MENU && fabsf(b.a.b.poids() - 100) < .3f && b.a.aEnregistrer); }
  { Banc b; b.va(400000); assert(b.a.veille(b.t) == 2); b.appui(); b.va(2000); assert(E(ARRET) && b.a.veille(b.t) == 0); }                                                                                                             // the first press only wakes the screen
  // --- Bluetooth scale
  for (uint32_t l : {60, 250, 450}) for (uint32_t f : {100, 300, 600}) { Banc b; b.bluetooth(); b.latence = l; b.rafale = f; b.va(2000); float e = 0;                       // slow plug and weight in packets: no false stop, good dose
    for (int k = 0; k < 6; k++) { b.cafe = 0; b.grains = 40; b.va(3000); b.nOn = 0; b.appui(); for (int i = 0; i < 400 && b.a.cycle != Cycle::REPOS; i++) b.va(100); b.va(4000); assert(E(ARRET) && !b.sortie && b.nOn == 1 && !strcmp(b.a.message, "")); e = b.cafe - 18; b.grains = b.dedans = 0; }
    printf("Bluetooth, plug %3u ms, packets every %3u ms: 6th dose %+.2f g\n", (unsigned)l, (unsigned)f, e); assert(fabsf(e) < .8f);
    assert(b.a.r.delai == 1 && b.a.r.doses == 0 && b.a.x.doses > 2 && b.a.r.pas[0] == Banc::PAS); }                                                                          // what the wired scale has learned does not change
  auto perte = [](auto casse, uint32_t max) { Banc b; b.bluetooth(); b.grains = 60; b.a.r.dose = 300; b.va(2000); b.appui(); b.va(7000); assert(E(MARCHE) && b.cafe > 3);
    casse(b); b.va(max); assert(!b.a.m.tourne() || E(FREINE)); assert(DIT("Weight lost: stopped")); b.va(1500); assert(E(ARRET) && !b.sortie);
    b.muet = false; b.lien = true; b.tareBt = 0; b.va(20000); assert(E(ARRET) && b.nOn == 1); };                                                                              // the scale is back: nothing restarts
  perte([](Banc &b) { b.muet = true; }, 1700); perte([](Banc &b) { b.coupeLien(); }, 100); perte([](Banc &b) { b.tareBt = b.masse(); }, 1700);                              // silent, link cut, tare pressed on the scale
  perte([](Banc &b) { b.gobelet = false; }, 1700);                                                                                                                           // cup removed
  { Banc b; b.bluetooth(); b.grains = 40; b.va(2000); b.appui(); b.va(300); b.muet = true; b.va(9000); assert(E(ARRET) && !b.sortie && b.nOn == 1); }                         // silent before the first coffee
  { Banc b; b.bluetooth(); b.grains = 40; b.va(3000); assert(fabsf(b.a.b.poids() - 150) < .3f); b.appui(800); b.va(500); assert(fabsf(b.a.b.poids()) < .3f);                  // the screen shows the weight of the scale, then its own tare
    b.muet = true; b.va(3000); assert(b.a.b.presente(b.t)); b.va(4000); assert(!b.a.b.presente(b.t)); }   // a short silence at rest is accepted
  { Banc b; b.bluetooth(); b.grains = 40; b.va(3000); b.appui(800); b.va(500); b.tareBt = b.masse(); b.va(3000); b.appui(); for (int i = 0; i < 400 && b.a.cycle != Cycle::REPOS; i++) b.va(100); assert(E(ARRET) && fabsf(b.cafe - 18) < 2.5f); }   // tare pressed on the scale before the dose: the start sets the zero again
  { Banc b; b.bluetooth(); b.coupeLien(); b.va(2000); b.appui(); b.va(2000); assert(E(MARCHE) && DIT("No scale: press to stop")); b.appui(); b.va(3000); assert(E(ARRET)); }
  const uint8_t M1[6] = {1, 2, 3, 4, 5, 6}, M2[6] = {9, 2, 3, 4, 5, 6};
  { Recherche q; assert(!q.ajoute("JBL Flip", 0, M1) && q.ajoute("BOOKOO_SC 12", 0, M1) && !q.ajoute("BOOKOO_SC 12", 0, M1) && q.ajoute("LUNAR\x01\xC3", 1, M2) && q.n == 2 && !strcmp(q.t[1].nom, "LUNAR??") && q.t[1].p == Proto::ACAIA);
    for (int i = 0; i < 20; i++) { uint8_t m[6] = {(uint8_t)(20 + i)}; q.ajoute("A name far too long LUNAR", 0, m); q.ajoute("LUNAR with a very long name", 0, m); } assert(q.n == Recherche::N); }
  auto ouvre = [](Banc &b) { b.va(2000); b.appui(2300); b.crans = 3; b.va(50); b.appui(); assert(b.a.vue == Vue::RECHERCHE); };
  { Banc b; ouvre(b); b.a.liste.ajoute("BOOKOO_SC 12", 0, M1); b.a.liste.ajoute("LUNAR-1", 1, M2); b.crans = 2; b.va(50); b.appui();                                        // choose the second one
    assert(b.a.redemarre && b.a.choix.actif && b.a.choix.p == Proto::ACAIA && b.a.choix.type == 1 && !memcmp(b.a.choix.mac, M2, 6) && !b.a.x.actif && b.a.b.pas == Banc::PAS);
    b.appui(); b.va(2000); assert(b.nOn == 0); }                                                                                                                              // waiting for the restart: no start of the motor
  { Banc b; ouvre(b); b.crans = 9; b.va(50); b.appui(); assert(b.a.redemarre && !b.a.choix.actif); }                                                                          // back to the wired scale: the restart switches Bluetooth off
  { Banc b; ouvre(b); b.appui(800); assert(b.a.redemarre && !b.a.choix.actif); }
  { Banc b; b.bluetooth(); ouvre(b); b.crans = 9; b.va(50); b.appui(); assert(!b.a.redemarre && b.a.vue == Vue::MENU); }                                                      // the same Bluetooth scale is kept
  { Banc b; b.bluetooth(); ouvre(b); b.appui(); assert(b.a.redemarre && !b.a.choix.actif); }                                                                                 // "Wired scale"
  { Banc b; b.bluetooth(); b.va(2000); b.appui(2300); b.crans = 2; b.va(50); b.appui(); assert(b.a.vue == Vue::MENU && DIT("Not needed") && b.a.r.pas[0] == Banc::PAS); }   // no calibration with a Bluetooth scale
  { Banc b; ouvre(b); b.grains = 40; b.boutonPrise(); b.va(2000); assert(E(MARCHE)); b.appui(); b.va(3000); assert(E(ARRET) && !b.a.redemarre); }                            // started at the plug during the search
  puts("logic: all good");
}
