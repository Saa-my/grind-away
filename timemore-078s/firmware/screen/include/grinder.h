// 078S motor: contact across the original button (start/stop toggle), speed, reading of one Hall sensor.
// Speed: until K is raised, the original speed knob drives the motherboard. Once calibrated, the screen takes over, but it never
// leaves the range between the two mechanical stops of that knob: nobody knows if the motherboard has a limit of its own.
// Only the Hall signal says whether the motor turns: a pulse is never sent without knowing what it will do.
#pragma once
#include <stdint.h>

enum class EtatMoulin : uint8_t { ARRET, DEMARRE, MARCHE, FREINE, PANNE_DEPART, PANNE_ARRET };

struct Moulin {
  static constexpr int TR_MIN = 800, TR_MAX = 1400;
  static constexpr uint32_t CONTACT_MS = 300, DEPART_MS = 2500, RELANCE_MS = 3000, ARRET_MS = 6000, SILENCE_MS = 400;
  static constexpr uint32_t FILTRE_MS = 800, TROP_MS = 500, REPOS_MS = 1000;

  EtatMoulin etat = EtatMoulin::ARRET;
  float hz = 0, impTour = 0, trim = 0;        // impTour = Hall pulses per turn, 0 = speed not calibrated yet
  float dLent = 0, dVite = 0, hzVite = 0;     // learned: PWM ratios that give the slow stop and the fast stop of the original knob, Hall frequency at the fast stop
  float force = -1;                           // calibration: PWM ratio sent as is, -1 = follows the setpoint
  int consigne = 1100;
  bool prend = false;                         // K: the voltage of the screen replaces the original speed knob
  bool trop = false;                          // event: faster than the original grinder, calibration erased
  bool inattendu = false, franc = false;      // event: rotation the screen did not ask for; franc: from a real standstill, so the red button
  uint32_t debut = 0, duree = 0;

  bool tourne() const { return hz > 8; }
  int trmin() const { return impTour > 0 ? (int)(hz * 60 / impTour + .5f) : 0; }
  bool contact(uint32_t t) const { return actif && t - impulsion < CONTACT_MS; }
  bool calibre() const { return impTour > 0 && hzVite > 0 && dLent != dVite; }
  float rapport() const {
    if (force >= 0) return force > 1 ? 1 : force;
    if (!calibre()) return .5f;
    float f = (consigne - TR_MIN) / float(TR_MAX - TR_MIN) + trim;
    return dLent + (dVite - dLent) * (f < 0 ? 0 : f > 1 ? 1 : f);
  }
  void demarre(uint32_t t) {
    if (tourne() || etat == EtatMoulin::DEMARRE || etat == EtatMoulin::FREINE) return;
    appuie(t); etat = EtatMoulin::DEMARRE; annule = false;
  }
  void arrete(uint32_t t) {
    if (etat == EtatMoulin::DEMARRE) { annule = true; return; }        // the stop pulse goes out as soon as the Hall signal confirms rotation
    if (!tourne() || etat == EtatMoulin::FREINE) return;
    appuie(t); etat = EtatMoulin::FREINE; hzArret = hz; relance = false;
  }
  void acquitte() { if (etat == EtatMoulin::PANNE_DEPART) etat = EtatMoulin::ARRET; }
  // n = total count of Hall edges, us = time of the last edge
  void pas(uint32_t t, uint32_t n, uint32_t us) {
    if (!vuPas) { vuPas = true; tHall = tVeut = tTrop = t; }
    float dt = (t - tPas) / 1000.f; tPas = t;
    if (n != nVu) { nVu = n; tHall = t; }
    if (t - tHall > SILENCE_MS) { hz = 0; suivi = false; }
    else if (!suivi) { suivi = true; n0 = n; us0 = us; }
    else if (n - n0 >= 3) { hz = (n - n0) * 1e6f / (us - us0); n0 = n; us0 = us; }
    if (force < 0 && !calibre()) tVeut = t;
    prend = t - tVeut > FILTRE_MS;            // the filter of the link board must have settled first
    if (!prend || force >= 0 || hz < hzVite * 1.06f) tTrop = t;
    else if (t - tTrop > TROP_MS) { dLent = dVite = 0; prend = false; trop = true; arrete(t); }
    if (etat == EtatMoulin::ARRET && t - tHall > REPOS_MS) repos = true;
    switch (etat) {
      case EtatMoulin::DEMARRE:
        if (tourne()) { marche(t); if (annule && !contact(t)) arrete(t); }
        else if (t - impulsion > DEPART_MS) etat = annule ? EtatMoulin::ARRET : EtatMoulin::PANNE_DEPART;
        break;
      case EtatMoulin::MARCHE:
        duree = t - debut;
        if (!tourne()) etat = EtatMoulin::ARRET;
        else if (annule && t - impulsion > 2 * CONTACT_MS) { annule = false; arrete(t); }
        else if (prend && force < 0 && duree > 1500 && dt < .2f) {
          trim += (consigne - trmin()) / float(TR_MAX - TR_MIN) * dt * .3f; trim = trim > .15f ? .15f : trim < -.15f ? -.15f : trim;
        }
        break;
      case EtatMoulin::FREINE:
        if (!tourne()) etat = EtatMoulin::ARRET;
        else if (!relance && t - impulsion > RELANCE_MS && hz > hzArret * .85f) { relance = true; appuie(t); }   // running at full speed: the press was missed
        else if (t - impulsion > ARRET_MS) etat = EtatMoulin::PANNE_ARRET;
        break;
      default:
        if (tourne() && etat != EtatMoulin::PANNE_ARRET) { inattendu = true; franc = etat == EtatMoulin::ARRET && repos && (!actif || t - impulsion > ARRET_MS); annule = false; marche(t); }   // original button, or ESP32 restarted while grinding
        else if (!tourne() && etat == EtatMoulin::PANNE_ARRET) etat = EtatMoulin::ARRET;
    }
  }

private:
  void appuie(uint32_t t) { impulsion = t; actif = true; }
  void marche(uint32_t t) { etat = EtatMoulin::MARCHE; debut = t; duree = 0; repos = false; }
  uint32_t impulsion = 0, tPas = 0, tHall = 0, nVu = 0, n0 = 0, us0 = 0, tVeut = 0, tTrop = 0;
  float hzArret = 0;
  bool actif = false, annule = false, relance = false, suivi = false, vuPas = false, repos = false;
};
