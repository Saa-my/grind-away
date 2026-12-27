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
  puts("logic: all good");
}
