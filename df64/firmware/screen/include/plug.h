// The grinder seen through its smart plug. The original button stays pressed in, and the plug gives or cuts the power.
// The plug answers two questions: is its output on, and how many watts go through. Nothing here touches the mains.
// OFF is repeated until the plug confirms it. ON is sent once: if its answer is lost, the grinder is stopped instead.
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum class EtatMoulin : uint8_t { ARRET, DEMARRE, MARCHE, FREINE, PANNE_DEPART, PANNE_ARRET };
enum class Ordre : uint8_t { RIEN, MARCHE, ARRET };
enum class Fin : uint8_t { VOULUE, BASCULE, PRISE, PERDUE, TROP_LONG };        // why the last run ended

struct Moulin {
  static constexpr float SEUIL_W = 20;      // assumed: above it the motor runs. Measure it, see docs/checks.md
  static constexpr int COUPE_S = 60;        // the plug cuts by itself after this time, even if the screen is dead
  static constexpr uint32_t DEPART_MS = 4000, ARRET_MS = 4000, PERDUE_MS = 1500, MAX_MS = 55000, BAS_MS = 1000;

  EtatMoulin etat = EtatMoulin::ARRET;
  Fin fin = Fin::VOULUE;
  bool reglee = false;                      // the plug has accepted its safety settings since it was found
  bool inattendu = false;                   // event: the motor started and the screen did not ask for it
  bool sortie = false; float watts = 0;
  uint32_t debut = 0, duree = 0;

  bool tourne() const { return etat == EtatMoulin::DEMARRE || etat == EtatMoulin::MARCHE || etat == EtatMoulin::FREINE; }
  bool vue(uint32_t t) const { return recue && t - tVue < PERDUE_MS; }
  bool demarre(uint32_t t) {
    if (etat != EtatMoulin::ARRET || !reglee || !vue(t)) return false;
    etat = EtatMoulin::DEMARRE; fin = Fin::VOULUE; parti = false; echec = false; tEtat = t; return true;
  }
  void arrete(uint32_t t, Fin f = Fin::VOULUE) {
    if (etat != EtatMoulin::DEMARRE && etat != EtatMoulin::MARCHE) return;
    etat = EtatMoulin::FREINE; fin = f; coupe = false; tEtat = t;
  }
  void acquitte() { if (etat == EtatMoulin::PANNE_DEPART) etat = EtatMoulin::ARRET; }

  // --- used by the task that talks to the plug: ask for the order, send it, say how it went, then read the state again
  Ordre ordre() const {
    if (etat == EtatMoulin::DEMARRE && !parti) return Ordre::MARCHE;
    return etat == EtatMoulin::FREINE || etat == EtatMoulin::PANNE_ARRET ? Ordre::ARRET : Ordre::RIEN;
  }
  void envoye(Ordre o, bool ok, uint32_t t) {
    if (o == Ordre::ARRET) coupe = ok;
    if (o != Ordre::MARCHE || etat != EtatMoulin::DEMARRE) return;
    parti = true; if (!ok) arrete(t, Fin::PERDUE);
  }
  void recoit(bool on, float w, uint32_t t) {
    recue = true; tVue = t; sortie = on; watts = w; bool force = w > SEUIL_W;
    if (force) tFort = t;
    switch (etat) {
      case EtatMoulin::DEMARRE: if (parti && on && force) marche(t); break;
      case EtatMoulin::MARCHE:
        if (!on) { etat = EtatMoulin::ARRET; fin = Fin::PRISE; }                 // button or timer of the plug, or plug restarted
        else if (t - tFort > BAS_MS) arrete(t, Fin::BASCULE);                    // original button released: cut the plug too, or the button would start the motor later
        break;
      case EtatMoulin::FREINE: case EtatMoulin::PANNE_ARRET:
        if (coupe && !on && !force) { etat = echec ? EtatMoulin::PANNE_DEPART : EtatMoulin::ARRET; echec = false; }
        break;
      default: if (on && force) { inattendu = true; marche(t); }                  // button of the plug, or screen restarted while grinding
    }
  }
  void pas(uint32_t t) {
    if (etat == EtatMoulin::DEMARRE && t - tEtat > DEPART_MS) { arrete(t, Fin::BASCULE); echec = true; }
    if (etat == EtatMoulin::MARCHE) {
      duree = t - debut;
      if (!vue(t)) arrete(t, Fin::PERDUE); else if (duree > MAX_MS) arrete(t, Fin::TROP_LONG);
    }
    if (etat == EtatMoulin::FREINE && t - tEtat > ARRET_MS) etat = EtatMoulin::PANNE_ARRET;
  }

private:
  void marche(uint32_t t) { etat = EtatMoulin::MARCHE; fin = Fin::VOULUE; debut = tFort = t; duree = 0; }
  bool parti = false, coupe = false, echec = false, recue = false;
  uint32_t tEtat = 0, tVue = 0, tFort = 0;
};

// Reads the answer of Switch.GetStatus. False if one of the two values is missing: a doubtful answer counts as no answer.
// With the contactor box the watts come from EM1.GetStatus, under the name act_power, and are negative if the clamp is the wrong way round.
inline bool litEtat(const char *s, bool &on, float &w, bool contacteur = false) {
  const char *cle = contacteur ? "\"act_power\":" : "\"apower\":", *o = strstr(s, "\"output\":"), *p = strstr(s, cle);
  if (!o || !p) return false;
  o += 9; p += strlen(cle); while (*o == ' ') o++;
  char *f; w = strtof(p, &f); if (f == p || !(w > -5000 && w < 5000)) return false;
  if (w < 0) w = -w;
  on = !strncmp(o, "true", 4); return on || !strncmp(o, "false", 5);
}
