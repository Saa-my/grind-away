// Who may start the motor: local button and screen. No hardware needed, tested by test/logic.cpp.
#pragma once
#include "doser.h"
#include "link.h"

struct Commande {
  Doseur d;
  bool parRadio = false;                    // run started by the screen: stops if the screen goes silent
  // One ARRET (stop) from the screen allows ONE start by radio. A local press or a lost link never gives it back,
  // so a repeated MARCHE (run) never restarts a finished dose, a jam or a stop made with the button.
  bool radioArme = false;
  explicit Commande(float ipt) : d(ipt) {}

  void ordre(const Ordre &o, uint32_t t) {
    if (o.type == Type::ARRET) { d.arrete(); parRadio = false; radioArme = true; trRadio = 0; return; }
    if (o.type != Type::MARCHE) return;
    dernier = t;
    if (radioArme) { radioArme = false; parRadio = true; d.demarre(t, o.dose_dixiemes / 10.f); }
    if (parRadio && o.tr_min != trRadio) { trRadio = o.tr_min; d.regle(o.tr_min); }   // otherwise each repeat would erase the setting made with the knob
  }
  void appui(uint32_t t) { bool m = d.tourne(); coupe(); if (!m) d.demarre(t); }
  void coupe() { radioArme = parRadio = false; d.arrete(); }
  void surveille(uint32_t t) { if (parRadio && d.tourne() && t - dernier > LIAISON_PERDUE_MS) { d.arrete(); parRadio = false; } }

private:
  uint32_t dernier = 0;
  uint8_t trRadio = 0;
};
