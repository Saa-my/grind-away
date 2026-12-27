// Doser logic, no hardware needed: tested on a computer (test/logic.cpp).
#pragma once
#include <stdint.h>

enum class Etat : uint8_t { ARRET, MARCHE, RECUL, BLOQUE, BATTERIE };

struct Doseur {
  static constexpr int TR_MIN = 5, TR_MAX = 25;
  static constexpr uint32_t DUREE_MAX_MS = 300000, GRACE_MS = 800, COINCE_MS = 400, RECUL_MS = 700, OUBLI_MS = 10000;
  static constexpr int ESSAIS = 3, BAT_BASSE_MV = 3300;

  float impulsions_tour;                    // encoder pulses per auger turn
  int consigne = 12;
  Etat etat = Etat::ARRET;
  float mesure = 0, tours = 0;

  explicit Doseur(float ipt) : impulsions_tour(ipt) {}

  void regle(int n) { consigne = n < TR_MIN ? TR_MIN : n > TR_MAX ? TR_MAX : n; }
  void demarre(uint32_t t, float dose_tours = 0) {
    if (etat == Etat::MARCHE || etat == Etat::RECUL) { dose = dose_tours; return; }
    etat = Etat::MARCHE; debut = phase = t; tours = mesure = integ = 0; coince = 0; essais = 0; dose = dose_tours;
  }
  void arrete() { etat = Etat::ARRET; mesure = 0; }
  bool tourne() const { return etat == Etat::MARCHE || etat == Etat::RECUL; }

  // Call about every 20 ms. Returns the motor command, from -1 (reverse) to 1.
  float pas(uint32_t t, uint32_t dt_ms, int impulsions, int bat_mv) {
    if (!tourne() || !dt_ms) return 0;
    bas = bat_mv < BAT_BASSE_MV ? bas + dt_ms : 0;               // a short dip at start-up does not count
    if (bas > 1000) { etat = Etat::BATTERIE; return 0; }
    if (t - debut > DUREE_MAX_MS) { arrete(); return 0; }
    float fait = impulsions / impulsions_tour, dt = dt_ms / 1000.f;
    mesure += (fait * 60 / dt - mesure) * .2f;
    if (etat == Etat::RECUL) {
      tours -= fait;
      if (t - phase < RECUL_MS) return -.9f;
      etat = Etat::MARCHE; phase = t; integ = mesure = 0; coince = 0; return 0;
    }
    tours += fait;
    if (dose > 0 && tours >= dose) { arrete(); return 0; }
    if (essais && t - dernier > OUBLI_MS) essais = 0;
    coince = (t - phase > GRACE_MS && mesure < consigne * .25f) ? coince + dt_ms : 0;
    if (coince > COINCE_MS) {
      if (essais >= ESSAIS) { etat = Etat::BLOQUE; mesure = 0; return 0; }
      essais++; dernier = phase = t; etat = Etat::RECUL; mesure = 0; return 0;
    }
    float e = consigne - mesure, base = consigne / 35.f + .1f;
    integ += e * dt * .06f; integ = integ > .9f ? .9f : integ < -.5f ? -.5f : integ;
    float u = base + e * .02f + integ;
    return u > 1 ? 1 : u < 0 ? 0 : u;
  }

private:
  uint32_t debut = 0, phase = 0, dernier = 0, coince = 0, bas = 0;
  float integ = 0, dose = 0;
  int essais = 0;
};
