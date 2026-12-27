// Fake smart plug, grinder and scale around the real program. Used by the tests. The grinder values are assumed.
#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "views.h"

struct Banc {
  static constexpr float PAS = 1 / 429.f, GOBELET = 150;
  Appli a; uint32_t t = 1000, gr = 1; bool bas = false; int crans = 0;
  // plug
  bool sortie = false, wifi = true, colle = false, sourd = false, perdON = false; uint32_t tCoupe = 0, latence = 60, dOrdre = 0, tFin = 0, dernierOn = 0, dernierOff = 0; float retardW = .3f, wVu = 0; int nOn = 0;
  Ordre enCours = Ordre::RIEN; bool lecture = false;
  // grinder and scale
  bool bascule = true, balance = true, gobelet = true; float force = 0, grains = 0, dedans = 0, cafe = 0, etalon = 0, debit = 1.45f, transit = 1, vibre = .15f, choc = 0;
  // Bluetooth scale: ten rounded readings per second, late, and delivered in packets when the radio is shared with Wi-Fi
  bool bt = false, lien = true, muet = false; uint32_t rafale = 100; float lisse = 0, tareBt = 0; std::vector<std::pair<float, uint32_t>> attente;
  void bluetooth() { bt = a.x.actif = true; lisse = masse(); a.charge(); }
  void coupeLien() { lien = false; attente.clear(); a.b.perd(); }
  explicit Banc(bool neuf = false) { if (!neuf) a.r.pas[0] = a.r.pas[1] = PAS; a.charge(); a.m.reglee = true; }
  bool tourne() const { return (sortie || colle) && bascule; }
  float alea() { float s = 0; for (int k = 0; k < 12; k++) { gr = gr * 1664525 + 1013904223; s += (gr >> 16) / 65536.f; } return s - 6; }
  float masse() const { return etalon + (gobelet ? GOBELET + cafe : 0); }
  void allume(bool on, uint32_t s) { if (sourd) return; if (on && !sortie) nOn++; sortie = on; tCoupe = on ? t + s * 1000 : 0; }
  void boutonPrise() { allume(!sortie, Moulin::COUPE_S); }
  void coupure() { sortie = false; a.m.reglee = false; }                                     // mains cut for a moment: the plug restarts OFF
  void prise() {                                                                             // same loop as tachePrise() in main.cpp, one request at a time
    if (t < tFin) return;
    if (lecture) { lecture = false; if (wifi) { char s[90]; snprintf(s, sizeof s, "{\"id\":0,\"source\":\"init\",\"output\":%s,\"apower\":%.1f}", sortie ? "true" : "false", wVu); bool on; float w; if (litEtat(s, on, w)) a.m.recoit(on, w, t); } else a.m.reglee = false; return; }
    if (enCours != Ordre::RIEN) { a.m.envoye(enCours, wifi && !(perdON && enCours == Ordre::MARCHE), t); enCours = Ordre::RIEN; lecture = true; tFin = t + latence; return; }
    enCours = a.m.ordre(); if (wifi && !a.m.reglee) a.m.reglee = true;
    if (enCours == Ordre::RIEN) { lecture = true; tFin = t + latence; return; }
    if (wifi) { allume(enCours == Ordre::MARCHE, Moulin::COUPE_S); } tFin = t + latence;
  }
  void va(uint32_t ms) {
    for (uint32_t f = t + ms / 2 * 2; t != f; t += 2) {
      if (tCoupe && t >= tCoupe) { sortie = false; tCoupe = 0; }
      force += ((tourne() ? 1 : 0) - force) * .01f; wVu += ((tourne() ? 150 : .4f) - wVu) * .002f / retardW;
      prise();
      if (t % 10 == 0) lisse += (masse() - lisse) * .04f;
      if (bt && lien && !muet && t % 100 == 0) attente.push_back({roundf((lisse - tareBt + alea() * .03f) * 10) / 10, t});
      if (bt && t % rafale == 0) { for (auto &l : attente) a.b.mesure((int32_t)lroundf(l.first / Externe::PAS), t, !a.m.tourne()); attente.clear(); }
      if (t % 12 == 0 && balance && !bt) { a.b.mesure((int32_t)((masse() + alea() * (force > .1f ? vibre : .02f) + choc) / PAS) + 5000, t, !a.m.tourne()); choc = 0; }
      if (t % 6 == 0) { a.pousse(bas, t); if (crans) { a.molette(crans, t); crans = 0; } a.m.pas(t); a.pas(t); }
      if (t % 20) continue;
      float p = std::min(grains, force * debit * .02f); grains -= p; dedans += p; p = dedans * std::min(1.f, force * .02f / transit); dedans -= p; if (gobelet) cafe += p;
    }
  }
  void appui(uint32_t ms = 100) { bas = true; va(ms); bas = false; va(100); }
};
