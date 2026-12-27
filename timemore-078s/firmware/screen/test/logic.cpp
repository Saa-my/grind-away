// Computer test with a fake grinder, the real doser program and a fake scale. Command: test/run.sh
#include <cassert>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <new>
#include <vector>
#include <initializer_list>
#include "../../doser/include/command.h"
#include "views.h"

constexpr float IPT = 14 * 298, IMP = 24;   // IMP: Hall pulses per turn of the fake grinder
struct Banc {
  Appli a; Bouton bt; Commande dos{IPT};
  uint32_t t = 1000, n = 0, us = 0; double phase = 0; float tr = 0, masse = 0, grains = 0, gVrai = 1.45f;
  float cap = 7.33f, transit = 0, ret = 0, vib = 0, ond = 0, dedans = 0, colle = 0, vu = 0; bool hx = false; uint32_t gr = 1;   // cap: g/s at 1100 rpm; transit: s inside the burrs; ret: g stuck until the knocker; vib: noise with the motor running, g; ond: uneven flow
  bool marche = false, contact = false, hallMort = false, sourd = false, inverse = false, i2c = true, radio = true, bas = false; int contacts = 0;
  // Speed input of the fake motherboard. The original knob only covers part of the voltage (kBas to kHaut); outside, the motor would go far below 800 and above 1400 rpm.
  float bouton = .5f, kBas = .2f, kHaut = .75f, filtre = 0, glisse = 1, trHaut = 0, trBas = 9999; bool k = false;
  float curseur() const { float u = kBas + (kHaut - kBas) * bouton; return inverse ? 1 - u : u; }
  float vitesse(float v) const { float u = inverse ? 1 - v : v; return (800 + 600 * (u - kBas) / (kHaut - kBas)) * glisse; }
  void neuve() { a.r.impTour = a.r.dLent = a.r.dVite = a.r.hzVite = 0; a.charge(); }
  void redemarre() { Reglages r = a.r; a.~Appli(); new (&a) Appli; a.r = r; a.charge(); k = false; }
  // Bluetooth scale: ten rounded readings per second, late, sometimes in packets
  bool sansFil = false, lien = true, muet = false; uint32_t rafale = 100; float lisse = 0, tareBt = 0; std::vector<float> attente;
  void bluetooth() { sansFil = a.x.actif = true; lisse = masse; a.charge(); }
  void coupeLien() { lien = false; attente.clear(); a.b.perd(); }
  Banc() { a.r.impTour = IMP; a.r.dLent = .2f; a.r.dVite = .75f; a.r.hzVite = 1400 * IMP / 60; a.charge(); a.b.pas = a.r.pas[0] = .001f; dos.d.regle(12); }
  void original() { marche = !marche; contacts++; }
  float alea() { float s = 0; for (int k = 0; k < 12; k++) { gr = gr * 1664525 + 1013904223; s += (gr >> 16) / 65536.f; } return s - 6; }
  uint32_t choc = 0;                          // end of the shock on the scale
  void knocker() { masse += colle; colle = 0; choc = t + 250; }
  void va(uint32_t ms) {
    for (uint32_t f = t + ms; t != f; t += 2) {
      Geste g = bt.pas(bas, t);
      if (g == Geste::APPUI && (a.m.tourne() || a.m.etat == EtatMoulin::DEMARRE)) { a.m.arrete(t); bt.mange(); }
      a.geste(g, t);
      a.m.pas(t, n, us);
      bool c = a.m.contact(t); if (c && !contact && !sourd) original(); contact = c;
      k = a.m.prend; filtre += (a.m.rapport() - filtre) * .02f;               // filter of the link board: 0.1 s
      tr += ((marche ? vitesse(k ? filtre : curseur()) : 0) - tr) * .004f;
      if (marche) { trHaut = std::fmax(trHaut, tr); if (a.m.etat == EtatMoulin::MARCHE && a.m.duree > 3000) trBas = std::fmin(trBas, tr); }
      phase += tr / 60 * IMP * .002; if (phase >= 1) { int k = (int)phase; phase -= k; if (!hallMort) { n += k; us = t * 1000 - (uint32_t)(phase / (tr / 60 * IMP) * 1e6); } }
      if (t % 10 == 0) lisse += (masse + (t < choc ? 8 : 0) - lisse) * .04f;
      if (sansFil) {
        if (lien && !muet && t % 100 == 0) attente.push_back(roundf((lisse - tareBt + alea() * .03f) * 10) / 10);
        if (t % rafale == 0) { for (float g : attente) a.b.mesure((int32_t)lroundf(g / Externe::PAS), t, !a.m.tourne()); attente.clear(); }
      }
      else if (hx) { a.b.cadence = 10; vu += (masse + (t < choc ? 8 : 0) - vu) * .013f; if (t % 100 == 0 && i2c) a.b.mesure((int32_t)((vu + alea() * (.05f + (tr > 50 ? vib : 0))) * 1000) + 5000, t, !a.m.tourne()); }
      else if (t % 12 == 0 && i2c && vib > 0) a.b.mesure((int32_t)((masse + (t < choc ? 8 : 0) + alea() * (.02f + (tr > 50 ? vib : 0))) * 1000) + 5000, t, !a.m.tourne());
      else if (t % 12 == 0 && i2c) a.b.mesure((int32_t)((masse + (t / 12 % 2 ? .01f : -.01f)) * 1000) + 5000, t, !a.m.tourne());
      if (t % 20 == 0) {
        a.pas(t);
        if (a.aEnvoyer) { a.aEnvoyer = false; if (radio && a.sortie.type != Type::APPAIRAGE) dos.ordre(a.sortie, t); }
        float av = dos.d.tours; dos.d.pas(t, 20, dos.d.tourne() ? (int)(dos.d.consigne / 60.f * .02f * IPT) : 0, 3900); dos.surveille(t);
        if (dos.d.tours > av) { assert(tr > 300); grains += (dos.d.tours - av) * gVrai; }      // never any beans with the grinder stopped
        float p = std::fmin(grains, tr / 1100 * cap * (1 + ond * std::sin(t / 900.f)) * .02f); grains -= p; dedans += p; p = transit > 0 ? dedans * std::fmin(1.f, tr / 1100 * .02f / transit) : dedans; dedans -= p; float k = std::fmin(p, ret - colle); colle += k; masse += p - k;
        if (radio && t % 200 == 0) { Compte c; c.etat = (uint8_t)dos.d.etat; c.dixiemes = (uint16_t)(dos.d.tours * 10); c.mesure = (uint8_t)dos.d.mesure; a.recoit(c, a.r.mac, t); }
      }
    }
  }
  void appui(uint32_t ms = 100) { bas = true; va(ms); bas = false; va(60); }
};
#define E(x) (a.m.etat == EtatMoulin::x)
// Six 18 g doses, knocker tapped each time. Returns the error of the first one and the worst of the last three.
static float somme; static int nombre;
static void doses(Banc &b, float &une, float &pire) {
  Appli &a = b.a; float cap0 = b.cap; pire = 0; b.va(2000);
  for (int i = 0; i < 6; i++) {
    b.masse = 0; b.cap = cap0 * (1 + .1f * (i % 3 - 1)); if (!a.r.avecDoseur) b.grains = 60;
    b.va(2500); b.appui(); for (int k = 0; k < 4000 && a.cycle != Cycle::KNOCKER; k++) b.va(100);
    assert(a.cycle == Cycle::KNOCKER && !b.marche); b.va(1000); b.knocker(); b.va(4000);
    float e = b.masse - 18; if (!i) une = e; if (i >= 3) { somme += std::fabs(e); nombre++; } if (i >= 3) pire = std::fmax(pire, std::fabs(e)); b.masse = 0; b.va(3000); assert(a.cycle == Cycle::REPOS);
  }
}
// The three runs of the speed calibration, from the menu.
static void etalonne(Banc &b) {
  Appli &a = b.a; b.appui(); assert(a.vue == Vue::VITESSE);
  b.bouton = 0; b.appui(); assert(!b.k); b.va(14000); assert(!b.marche); b.bouton = 1; b.appui(); b.va(14000); assert(!b.k && !b.marche); b.bouton = .5f; b.appui(); b.va(150000);
}
int main() {
  { Banc b; Appli &a = b.a; b.va(1000); b.appui(); b.va(3000); assert(b.marche && E(MARCHE)); b.bas = true; b.va(30); assert(E(FREINE)); b.va(300); b.bas = false; b.va(5000); assert(!b.marche && E(ARRET) && b.contacts == 2); }
  { Banc b; Appli &a = b.a; b.va(1000); b.appui(); b.appui(); b.va(6000); assert(!b.marche && E(ARRET) && b.contacts == 2); }                 // double press before rotation
  { Banc b; Appli &a = b.a; b.va(1000); b.original(); b.va(3000); assert(E(MARCHE)); b.appui(); b.va(5000); assert(!b.marche && E(ARRET)); }   // started with the original button, stopped with the knob
  { Banc b; Appli &a = b.a; b.marche = true; b.tr = 1100; b.va(300); b.appui(); b.va(5000); assert(!b.marche && E(ARRET)); }                  // screen restarted while grinding
  { Banc b; Appli &a = b.a; b.sourd = true; b.va(1000); b.appui(); b.va(3000); assert(E(PANNE_DEPART)); b.va(9000); assert(!b.contacts); b.sourd = false; b.appui(); assert(E(ARRET)); b.va(5000); assert(!b.contacts); }
  { Banc b; Appli &a = b.a; b.hallMort = true; b.va(1000); b.appui(); b.va(9000); assert(E(PANNE_DEPART) && b.contacts == 1); }                // Hall wire off: one single pulse, never a second start
  { Banc b; Appli &a = b.a; b.va(1000); b.appui(); b.va(3000); b.sourd = true; b.appui(); b.va(1000); b.sourd = false; b.va(8000); assert(!b.marche && E(ARRET) && b.contacts == 2); }   // stop press missed: a second one goes out
  { Banc b; Appli &a = b.a; b.va(1000); b.appui(); b.va(3000); b.sourd = true; b.appui(); b.va(9500); assert(E(PANNE_ARRET) && b.contacts == 1); b.sourd = false; b.appui(); b.va(6000); assert(!b.marche && E(ARRET)); }
  for (bool inv : {false, true}) for (float haut : {.75f, 1.f, .55f}) { Banc b; Appli &a = b.a; b.kBas = haut == 1 ? 0 : .2f; b.kHaut = haut; b.neuve(); b.inverse = inv; b.va(1000); b.appui(2300); assert(a.vue == Vue::MENU); a.molette(L_VITESSE, b.t); etalonne(b); float vl = b.vitesse(a.r.dLent), vv = b.vitesse(a.r.dVite);
    printf("speed calibration%s, knob on %.0f to %.0f %% of the voltage: %.2f pulses/turn (true %.0f), limits %.0f and %.0f rpm, never outside %.0f to %.0f, %s\n", inv ? " reversed" : "", b.kBas * 100, haut * 100, a.r.impTour, IMP, vl, vv, b.trBas, b.trHaut, a.message);
    assert(!strcmp(a.message, "Speed calibrated") && std::fabs(a.r.impTour - IMP) < .5f && !b.marche && vl >= 800 && vl < 830 && vv > 1365 && vv <= 1400 && b.trBas > 770 && b.trHaut < 1430); b.glisse = .97f;
    b.appui(800); assert(a.vue == Vue::PESEE); b.appui(); a.molette(-4, b.t); b.va(15000); printf("  setpoint %d: read %d, true %.0f rpm\n", a.m.consigne, a.m.trmin(), b.tr); assert(std::abs(a.m.trmin() - 1000) < 12); }
  { Banc b; Appli &a = b.a; b.kBas = .6f; b.kHaut = .95f; b.neuve(); b.va(1000); b.appui(2300); a.molette(L_VITESSE, b.t); etalonne(b);           // half the voltage is slower than the knob ever goes: refused at once
    printf("half voltage outside the knob range: lowest %.0f rpm, %s\n", b.trBas, a.message); assert(!a.m.calibre() && !b.k && !b.marche && b.trBas > 700); }
  { Banc b; Appli &a = b.a; b.neuve(); b.va(1000); b.appui(2300); a.molette(L_VITESSE, b.t); b.appui(); for (int i = 0; i < 2; i++) { b.appui(); b.va(14000); } assert(!a.m.calibre() && !b.k && a.vue == Vue::MENU && !b.marche); }   // knob not turned
  { Banc b; Appli &a = b.a; b.neuve(); b.va(2000); a.molette(4, b.t); assert(a.r.vitesse == 1100 && !strcmp(a.message, "Calibrate speed first")); b.bouton = 1; b.appui(); b.va(6000); assert(!b.k && std::fabs(b.tr - 1400) < 5); }        // not calibrated: the original knob drives
  for (int v : {800, 1400}) for (float g : {.9f, 1.04f}) { Banc b; Appli &a = b.a; b.glisse = g; a.r.vitesse = v; a.charge(); b.va(2000); b.appui(); b.va(60000);                                                 // the trim never pushes past the learned voltages
    assert(b.k && b.filtre > .199f && b.filtre < .751f && b.marche); }
  { Banc b; Appli &a = b.a; b.va(2000); b.appui(); b.va(5000); b.glisse = 1.5f; for (int i = 0; i < 300 && b.marche; i++) b.va(20); float haut = b.trHaut; b.va(9000);
    printf("runaway: stopped after reaching %.0f rpm, %s\n", haut, a.message); assert(!b.marche && !b.k && !a.m.calibre()); }
  { Banc b; Appli &a = b.a; b.bouton = 0; b.va(2000); assert(b.k); b.appui(); b.va(5000); assert(std::fabs(b.tr - 1100) < 10); b.redemarre(); b.va(500); assert(!b.k); b.va(3000); assert(b.k && b.trBas > 780 && b.trHaut < 1420); assert(a.cycle == Cycle::REPOS && b.marche); }   // reset while grinding: the knob takes over, no cycle starts
  { Banc b; Appli &a = b.a; b.va(3000); for (uint32_t i = 0; i < 100; i++) { b.phase += 1; b.va(20); } b.va(4000); assert(a.cycle == Cycle::REPOS && !a.m.inattendu && !b.contacts); puts("burrs turned by hand: nothing starts"); }
  { // HX711: 10 readings/s, 429 counts per gram, 0.08 g rms noise
    Balance b; b.cadence = 10; b.pas = 1 / 429.f; uint32_t t = 0, g = 1; auto lit = [&](float m, int n) { while (n--) { float r = 0; for (int k = 0; k < 12; k++) { g = g * 1664525 + 1013904223; r += (g >> 16) / 65536.f; } b.mesure((m + (r - 6) * .08f) * 429, t += 100, true); } };
    lit(400, 20); b.tare(); int stables = 0; float pire = 0; for (int k = 0; k < 200; k++) { lit(418, k ? 1 : 15); stables += b.stable; if (b.stable) pire = std::max(pire, std::fabs(b.poids() - 18)); }
    printf("HX711: stable %d %%, worst error %.2f g\n", stables / 2, pire); assert(stables > 120 && pire < .15f); }
  { Banc b; Appli &a = b.a; b.masse = 150; b.va(2000); assert(a.b.stable); b.appui(800); assert(std::fabs(a.b.poids()) < .02f && !b.contacts); b.masse += 18.2f; b.va(1500); assert(std::fabs(a.b.poids() - 18.2f) < .03f); b.i2c = false; b.va(600); assert(!a.b.presente(b.t)); b.i2c = true; b.va(1500); assert(a.b.presente(b.t) && std::fabs(a.b.poids() - 18.2f) < .03f); }
  { Banc b; Appli &a = b.a; b.va(1000); b.appui(2300); a.molette(L_BALANCE, b.t); b.appui(); b.appui(); assert(a.etape == 1); b.appui(); assert(a.vue == Vue::BALANCE); a.molette(5, b.t); b.masse += 300; b.va(1500); b.appui(); assert(a.vue == Vue::MENU && std::fabs(a.r.pas[0] - .0005f) < 1e-6f); }
  { Banc b; Appli &a = b.a; a.r.avecDoseur = a.r.appaire = true; b.va(2000); float g = 0;                                                       // full cycle, three times: the yield is learned
    for (int i = 0; i < 4; i++) { b.masse = 200; b.grains = 0; b.va(2500); b.appui(); b.va(110000); g = a.b.poids(); printf("dose %d: %.1f g for 18.0; %.2f g/turn learned\n", i + 1, g, a.r.gTour); assert(!b.marche && a.cycle == Cycle::REPOS); } assert(std::fabs(g - 18) < .5f); }
  { Banc b; Appli &a = b.a; a.r.avecDoseur = a.r.appaire = true; b.va(2000); b.appui(); b.va(15000); assert(b.dos.d.tourne()); b.appui(); assert(!b.dos.d.tourne()); b.va(9000); assert(!b.marche && !b.dos.d.tourne() && a.cycle == Cycle::REPOS); }
  { Banc b; Appli &a = b.a; a.r.avecDoseur = a.r.appaire = true; b.va(2000); b.appui(); b.va(15000); b.original(); b.va(3000); assert(!b.dos.d.tourne()); }   // stopped with the original button
  { Banc b; Appli &a = b.a; a.r.avecDoseur = a.r.appaire = true; b.va(2000); b.appui(); b.va(15000); b.radio = false; b.va(16000); assert(!b.dos.d.tourne() && !b.marche); b.appui(); b.va(1000); assert(!b.marche); }
  { Banc b; Appli &a = b.a; a.r.avecDoseur = a.r.appaire = true; b.va(2000); b.dos.appui(b.t); b.dos.d.arrete(); b.va(100); b.appui(); b.va(9000); assert(b.dos.d.tourne()); }
  { Banc b; Appli &a = b.a; b.va(301000); assert(a.veille(b.t) == 2); b.appui(); assert(!b.contacts && a.veille(b.t) == 0); b.appui(); assert(b.contacts == 1); }  // dark screen: the first press only wakes it
  { Banc b; Appli &a = b.a; b.t = 0xFFFFE000u; a.molette(0, b.t); b.va(1000); b.appui(); b.va(9000); assert(E(MARCHE)); b.appui(); b.va(5000); assert(E(ARRET)); }   // clock rollover
  { Banc b; Appli &a = b.a; b.masse = 150; b.va(2000); assert(std::fabs(a.b.poids()) < .05f); b.masse = 168; b.va(1500); assert(std::fabs(a.b.poids() - 18) < .1f); }   // zero at power-up, once only
  for (float g : {-999.f, -150.f, -99.96f, -18.f, 0.f, 99.94f, 99.96f, 161.7f, 1161.7f}) { Banc b; Appli &a = b.a; b.va(2000); a.b.moyenne = a.b.zero + g / a.b.pas; Liste l; compose(a, b.t, l);
    for (int i = 0; i < l.n; i++) if (l.e[i].r.x0 < 0 || l.e[i].r.x1 > LARGEUR) { printf("%s overflows\n", l.e[i].t); assert(false); } }                                   // a wide weight loses neither sign nor digit
  auto pret = [](Banc &b, bool dos) { Appli &a = b.a; a.charge(); a.b.pas = .001f; a.r.avecDoseur = a.r.appaire = dos; b.hx = true; b.vib = .2f; b.cap = dos ? 2 : 1.2f; b.ret = .2f; b.transit = 1; b.grains = dos ? 0 : 60; b.va(2500); };
  auto fini = [](Banc &b, int s) { for (int k = 0; k < s * 10 && (b.marche || b.a.m.tourne() || b.a.cycle == Cycle::PESE); k++) b.va(100); };
  { Banc b; Appli &a = b.a; pret(b, false); b.grains = 15; b.appui(); fini(b, 60); assert(!b.marche && b.masse > 14.5f && a.r.doses[0] == 0 && !strcmp(a.message, "No more beans")); puts("beans ran out before the dose: stopped by itself"); }
  { Banc b; Appli &a = b.a; pret(b, false); float u, p; doses(b, u, p); float d = a.r.delai[0]; b.grains = 17.3f; b.dedans = 0; b.va(2500); b.appui(); fini(b, 60); b.va(25000);
    float e = std::fabs(a.r.delai[0] - d); printf("beans ran out just before the stop: %.1f g, delay changed by %.2f s\n", b.masse, e); assert(!b.marche && e < .01f); }
  { Banc b; Appli &a = b.a; pret(b, false); float d = a.r.delai[0]; b.appui(); b.va(8000); b.appui(); fini(b, 20); assert(!b.marche && b.masse < 12 && a.r.delai[0] == d);
    b.va(3000); assert(a.r.retention == .2f); b.masse = 0; b.va(2000); b.appui(); b.va(3000); assert(b.marche); puts("stopped by hand: nothing learned, can start again"); }
  { Banc b; Appli &a = b.a; pret(b, false); b.appui(); b.va(8000); b.masse -= 200; b.va(3000); assert(b.marche && a.p.perdue); b.appui(); fini(b, 20); assert(!b.marche && a.r.doses[0] == 0); puts("cup removed: prediction dropped, stop by hand"); }
  { Banc b; Appli &a = b.a; pret(b, false); b.appui(); b.va(8000); b.i2c = false; b.va(3000); assert(b.marche && a.p.perdue && !strcmp(a.message, "Weight disturbed: stop by hand")); b.appui(); fini(b, 20); assert(!b.marche); puts("scale unplugged while grinding: warning shown, stop by hand"); }
  { Banc b; Appli &a = b.a; pret(b, true); b.appui(); b.va(9000); b.i2c = false; fini(b, 90); assert(!b.marche && std::fabs(b.dos.d.tours * b.gVrai - 18 * b.gVrai / 1.3f) < 1); assert(a.r.doses[1] == 0); printf("scale unplugged with doser: dose by turns, %.1f g\n", b.dos.d.tours * b.gVrai); }
  { Banc b; Appli &a = b.a; pret(b, true); b.appui(); for (int k = 0; k < 900 && (b.marche || a.m.tourne()); k++) { b.va(100); b.masse = 0; }
    printf("cup beside the scale with doser: %.1f turns for %.1f\n", b.dos.d.tours, a.doseDixiemes() / 10.f); assert(!b.marche && std::fabs(b.dos.d.tours - a.doseDixiemes() / 10.f) < .5f && a.r.gTour == 1.3f); }
  { Banc b; Appli &a = b.a; pret(b, false); b.appui(); for (int k = 0; k < 600 && b.marche; k++) b.va(100); assert(!b.marche); b.va(300); b.appui(); b.va(500); assert(!b.marche);
    fini(b, 20); b.va(25000); assert(a.cycle == Cycle::REPOS && a.r.retention == .2f && !b.marche); puts("late press: does not restart; no knocker tap: nothing learned"); }
  // Red button. It only turns the motor on: the screen sees the rotation and joins with the same cycle.
  for (bool dos : {false, true}) { float e[2]; for (int rouge : {0, 1}) { Banc b; Appli &a = b.a; pret(b, dos); b.masse = 150; b.va(3000); if (rouge) b.original(); else b.appui(); int n = b.contacts;
      b.va(2000); assert(a.cycle != Cycle::REPOS); fini(b, 120); b.va(3000); b.knocker(); b.va(4000); e[rouge] = b.masse - 168; assert(!b.marche && b.contacts == n + 1); }
    printf("red button, %s: %+.2f g, screen knob: %+.2f g\n", dos ? "doser" : "by weight", e[1], e[0]); assert(std::fabs(e[1] - e[0]) < .3f); }
  { Banc b; Appli &a = b.a; pret(b, false); b.original(); b.va(5000); assert(a.cycle == Cycle::POIDS); b.original(); fini(b, 20); assert(!b.marche && !a.r.doses[0]); puts("red button pressed twice: stopped, nothing learned"); }
  for (int d : {-300, -100, -20, 20, 100, 300, 600}) { Banc b; Appli &a = b.a; pret(b, false); b.appui(); uint32_t stop = 0; { Banc c; pret(c, false); c.appui(); while (c.a.cycle != Cycle::PESE) c.va(20); stop = c.t; }
    b.va(stop + d - b.t); assert(b.marche || d > 0); b.original(); b.va(12000); assert(!b.marche && E(ARRET)); }
  puts("red button pressed just before or just after the automatic stop: motor stopped in the end");
  { Banc b; Appli &a = b.a; pret(b, false); b.a.r.auPoids = false; b.original(); b.va(5000); assert(a.cycle == Cycle::REPOS && b.marche); b.original(); b.va(5000); assert(!b.marche); }                       // manual mode: nothing joins
  { Banc b; Appli &a = b.a; pret(b, false); b.appui(2300); assert(a.vue == Vue::MENU); b.original(); b.va(5000); assert(a.cycle == Cycle::REPOS && b.marche); }                                                 // in the menu: nothing joins
  { Banc b; Appli &a = b.a; pret(b, false); b.neuve(); b.a.b.pas = .001f; b.original(); b.va(3000); assert(a.cycle == Cycle::REPOS && !strcmp(a.message, "Red button: stop by hand")); }
  { Banc b; Appli &a = b.a; pret(b, false); b.i2c = false; b.va(2000); b.appui(); b.va(5000); assert(b.marche && a.cycle == Cycle::REPOS && !strcmp(a.message, "No scale: stop by hand")); b.appui(); b.va(3000); assert(!b.marche); puts("no scale: manual run works"); }
  for (bool dos : {false, true}) for (bool hx : {false, true}) for (float vib : {.1f, .5f}) {                                        // stop by weight, true values unknown to the program
    float u = 0, p = 0; int n = 0; somme = nombre = 0;
    for (int v : {800, 1100, 1400}) for (float cap : {.6f, 1.2f, 2.f}) for (float ret : {.1f, .3f}) {
      if (dos && cap != 2.f) continue;
      Banc b; Appli &a = b.a; a.r.vitesse = v; a.charge(); a.b.pas = .001f; a.r.avecDoseur = a.r.appaire = dos; b.hx = hx; b.vib = vib; b.cap = cap; b.ond = .2f; b.ret = ret; b.transit = ret > .2f ? 1.5f : .5f;
      float une, pire; doses(b, une, pire); assert(std::fabs(a.r.retention - ret) < .07f); u = std::fmax(u, std::fabs(une)); p = std::fmax(p, pire); n++;
    }
    printf("by weight, %s, %s, vibration %.1f g: %d cases, 1st dose %.2f g worst, then %.2f g average, %.2f g worst\n", dos ? "doser" : "grinder", hx ? "HX711" : "NAU7802", vib, n, u, somme / nombre, p);
  }
  auto regle = [](Banc &b, int v) { if (b.a.r.avecDoseur) b.a.r.trDoseur = v; else { b.a.r.vitesse = v; b.a.charge(); } };
  auto une = [&](Banc &b, int change) {        // one more dose; change: new speed while grinding, otherwise 0
    Appli &a = b.a; b.masse = 0; if (!a.r.avecDoseur) b.grains = 60; b.va(2500); b.appui();
    for (int k = 0; k < 4000 && a.cycle != Cycle::KNOCKER; k++) { if (change && b.masse > 9) { regle(b, change); change = 0; } b.va(100); }
    b.va(1000); b.knocker(); b.va(4000); float e = b.masse - 18; b.masse = 0; b.va(3000); assert(a.cycle == Cycle::REPOS); return e; };
  for (bool dos : {false, true}) for (auto v : dos ? std::initializer_list<int>{5, 12, 25} : std::initializer_list<int>{800, 1100, 1400}) {
    auto neuf = [&](Banc &b, int vit) { pret(b, dos); regle(b, vit); float u, p; doses(b, u, p); return p; };
    int m = dos ? 12 : 1100; float stab, apres = 0, route = 0;
    { Banc b; stab = neuf(b, v); }
    if (v != m) { { Banc b; neuf(b, m); regle(b, v); apres = une(b, 0); } { Banc b; neuf(b, m); route = une(b, v); } }
    printf("%s at %d rpm: %.2f g worst after 3 doses; learned at %d then changed before the dose %+.2f g, changed while grinding %+.2f g\n", dos ? "doser" : "grinder", v, stab, m, apres, route); fflush(stdout);
  }
  { Banc b; Appli &a = b.a; pret(b, true); b.appui(); for (int k = 0; k < 4000 && a.cycle != Cycle::PURGE; k++) b.va(100); float d = a.r.delai[1], g = a.r.gTour; b.va(1000); b.appui(); fini(b, 30); assert(!b.marche && a.r.delai[1] == d && a.r.gTour == g); puts("stopped by hand while emptying: nothing learned"); }
  // --- Bluetooth scale
  auto pretBt = [&](Banc &b) { pret(b, false); b.a.x.actif = true; b.bluetooth(); b.va(3000); };
  for (int v : {800, 1100, 1400}) for (uint32_t f : {100, 300, 600}) { Banc b; Appli &a = b.a; a.r.vitesse = v; pretBt(b); b.rafale = f; float u, p; doses(b, u, p);
    printf("Bluetooth scale, %d rpm, packets every %u ms: 1st dose %+.2f g, then %.2f g worst\n", v, (unsigned)f, u, p); assert(p < .6f && a.x.doses > 2 && a.r.doses[0] == 0 && a.r.delai[0] == 1); }      // what the wired scale has learned does not change
  auto perte = [&](auto casse, uint32_t max) { Banc b; Appli &a = b.a; pretBt(b); b.a.r.dose = 300; b.appui(); b.va(9000); assert(b.marche && a.p.parti); int n = b.contacts;
    casse(b); b.va(max); assert(E(FREINE) || E(ARRET)); assert(!strcmp(a.message, "Weight lost: stopped")); b.va(6000); assert(!b.marche && E(ARRET) && b.contacts == n + 1);
    b.muet = false; b.lien = true; b.tareBt = 0; b.va(30000); assert(!b.marche && b.contacts == n + 1); };                                                                  // the scale is back: nothing restarts
  perte([](Banc &b) { b.muet = true; }, 1800); perte([](Banc &b) { b.coupeLien(); }, 200); perte([](Banc &b) { b.tareBt = b.masse; }, 1800); perte([](Banc &b) { b.masse -= 200; }, 1800);
  puts("Bluetooth weight silent, cut, tared on the scale or cup removed: motor stopped, never started again");
  { Banc b; pretBt(b); b.appui(); b.va(300); b.muet = true; b.va(9000); assert(!b.marche && b.a.m.etat == EtatMoulin::ARRET); }                                              // silent before the first coffee
  { Banc b; Appli &a = b.a; pretBt(b); b.coupeLien(); b.va(2000); b.appui(); b.va(5000); assert(b.marche && !strcmp(a.message, "No scale: stop by hand")); b.appui(); b.va(5000); assert(!b.marche); }
  { Banc b; Appli &a = b.a; pretBt(b); b.masse = 150; b.va(3000); b.original(); b.va(2000); assert(a.cycle == Cycle::POIDS); fini(b, 120); assert(!b.marche && std::fabs(b.masse - 168) < 2); }   // red button: same cycle
  const uint8_t M1[6] = {1, 2, 3, 4, 5, 6}, M2[6] = {9, 2, 3, 4, 5, 6};
  auto cherche = [](Banc &b) { b.va(2000); b.appui(2300); b.a.molette(L_SOURCE, b.t); b.appui(); assert(b.a.vue == Vue::RECHERCHE); };
  { Banc b; Appli &a = b.a; cherche(b); a.trouve("BOOKOO_SC 12", 0, M1); a.trouve("LUNAR-1", 1, M2); a.trouve("JBL Flip", 1, M2); assert(a.liste.n == 2); a.molette(2, b.t); b.appui();
    assert(a.redemarre && a.choix.actif && a.choix.p == Proto::ACAIA && a.choix.type == 1 && !memcmp(a.choix.mac, M2, 6) && !a.x.actif); int n = b.contacts; b.appui(); b.va(2000); assert(b.contacts == n); }   // waiting for the restart: no start of the motor
  { Banc b; cherche(b); b.appui(800); assert(b.a.redemarre && !b.a.choix.actif); }                                                                                           // the restart switches Bluetooth off
  { Banc b; b.bluetooth(); cherche(b); b.a.molette(9, b.t); b.appui(); assert(!b.a.redemarre && b.a.vue == Vue::MENU); }                                                     // the same Bluetooth scale is kept
  { Banc b; b.bluetooth(); cherche(b); b.appui(); assert(b.a.redemarre && !b.a.choix.actif); }                                                                              // "Wired scale"
  { Banc b; Appli &a = b.a; b.bluetooth(); b.va(2000); b.appui(2300); a.molette(L_BALANCE, b.t); b.appui(); assert(a.vue == Vue::MENU && !strcmp(a.message, "Not needed") && a.r.pas[0] == .001f); }
  // Doser and Bluetooth scale: one or the other, they would share the same antenna
  { Banc b; Appli &a = b.a; a.r.avecDoseur = a.r.appaire = true; assert(a.radio()); cherche(b); assert(!a.radio()); }
  { Banc b; Appli &a = b.a; a.r.avecDoseur = a.r.appaire = true; b.bluetooth(); assert(!a.r.avecDoseur && !a.radio()); b.va(2000); b.appui(2300);
    for (int i = 0; i < 4; i++) { b.appui(); assert(!a.r.avecDoseur); } a.molette(L_APPAIRAGE, b.t); b.appui(); assert(a.vue == Vue::MENU && !a.radio() && !strcmp(a.message, "Doser: wired scale only")); }
  puts("all good");
}
