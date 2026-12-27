// Logic test with a fake motor. c++ -std=c++17 -I../include logic.cpp -o /tmp/doser_logic && /tmp/doser_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include "command.h"
constexpr float IPT = 14 * 298;
struct Banc {                               // no-load motor speed 30 rpm, 80 ms time constant, adjustable friction
  Doseur d{IPT}; uint32_t t = 1000; float v = 0, reste = 0, u = 0, charge = .1f; int bat = 3900; bool coince = false; int reculs = 0;
  void va(uint32_t ms) { for (uint32_t f = t + ms; t < f; t += 20) {
    float but = coince && u > 0 ? 0 : std::copysign(std::fmax(0.f, std::fabs(u) - charge), u) * 33; v += (but - v) * .22f;
    float n = std::fabs(v) / 60 * .02f * IPT + reste; int k = (int)n; reste = n - k;
    Etat a = d.etat; u = d.pas(t, 20, k, bat); if (a == Etat::MARCHE && d.etat == Etat::RECUL) reculs++; } }
};
int main() {
  for (int c : {5, 12, 25}) for (float ch : {.05f, .15f}) { Banc b; b.charge = ch; b.d.regle(c); b.d.demarre(b.t); b.va(8000); printf("setpoint %d, friction %.2f: %.1f rpm\n", c, ch, b.d.mesure); assert(std::fabs(b.d.mesure - c) < c * .1f + .3f); assert(!b.reculs); }
  { Banc b; b.d.regle(99); assert(b.d.consigne == 25); b.d.regle(-3); assert(b.d.consigne == 5); }
  { Banc b; b.d.regle(20); b.d.demarre(b.t, 3); b.va(20000); assert(b.d.etat == Etat::ARRET && b.d.tours >= 3 && b.d.tours < 3.1f); }           // dose in turns
  { Banc b; b.d.demarre(b.t); b.va(3000); b.coince = true; b.va(1800); assert(b.reculs == 1); b.coince = false; b.va(5000); assert(b.d.etat == Etat::MARCHE && b.d.mesure > 10); }  // bean jammed, then freed
  { Banc b; b.coince = true; b.d.demarre(b.t); b.va(20000); assert(b.d.etat == Etat::BLOQUE && b.reculs == 3 && b.u == 0); b.coince = false; b.d.demarre(b.t); b.va(3000); assert(b.d.etat == Etat::MARCHE); }
  { Banc b; b.d.demarre(b.t); b.va(2000); b.bat = 3200; b.va(500); assert(b.d.tourne()); b.va(1500); assert(b.d.etat == Etat::BATTERIE && b.u == 0); }
  { Banc b; b.d.demarre(b.t); b.va(301000); assert(b.d.etat == Etat::ARRET); }                                                             // maximum duration
  { Banc b; b.t = 0xFFFFF000u; b.d.demarre(b.t); for (int i = 0; i < 400; i++) { b.d.pas(b.t, 20, 17, 3900); b.t += 20; } assert(b.d.etat == Etat::MARCHE); }  // clock rollover
  { Ordre o, r; o.type = Type::MARCHE; o.tr_min = 9; o.dose_dixiemes = 135; assert(lire((uint8_t *)&o, sizeof o, r) && r.tr_min == 9 && r.dose_dixiemes == 135); assert(!lire((uint8_t *)&o, sizeof o - 1, r)); o.version = 9; assert(!lire((uint8_t *)&o, sizeof o, r)); o = Ordre{}; o.type = Type::ETAT; assert(!lire((uint8_t *)&o, sizeof o, r)); }
  { // commands: knob and screen
    Ordre go, stop; go.type = Type::MARCHE; go.tr_min = 10; go.dose_dixiemes = 20; stop.type = Type::ARRET;
    Commande c(IPT); uint32_t t = 0;
    auto ecran = [&](int ms) { for (int f = t + ms; (int)t < f; t += 500) { c.ordre(go, t); c.surveille(t); } };
    ecran(2000); assert(!c.d.tourne());                                                    // never a start without a prior ARRET
    c.ordre(stop, t); ecran(500); assert(c.d.tourne() && c.d.consigne == 10);
    c.d.regle(18); ecran(2000); assert(c.d.consigne == 18);                                // the knob keeps control of the speed
    go.tr_min = 8; ecran(500); assert(c.d.consigne == 8);
    t += 3000; c.surveille(t); assert(!c.d.tourne()); ecran(5000); assert(!c.d.tourne());  // link lost, then back
    c.ordre(stop, t); ecran(500); assert(c.d.tourne());
    c.appui(t); assert(!c.d.tourne()); ecran(5000); assert(!c.d.tourne());                 // stop with the button
    c.appui(t); assert(c.d.tourne()); t += 60000; c.surveille(t); assert(c.d.tourne());    // local start: a silent screen stops nothing
    c.appui(t); ecran(5000); assert(!c.d.tourne());                                        // radio, stop, start, stop with the button
    for (Etat e : {Etat::BLOQUE, Etat::BATTERIE}) { c.ordre(stop, t); ecran(500); c.d.etat = e; ecran(1000); t += 9000; c.surveille(t); ecran(5000); assert(c.d.etat == e); }
  }
  puts("all good");
}
