// What the screen does: gestures, menu, scale calibration, dose by weight. No hardware needed, tested by test/logic.cpp.
#pragma once
#include <stdlib.h>
#include "ble_scales.h"
#include "scale.h"
#include "plug.h"
#include "prediction.h"

enum class Geste : uint8_t { RIEN, APPUI, COURT, LONG, TRES_LONG };
struct Bouton {                             // 15 ms debounce
  Geste pas(bool brut, uint32_t t) {
    if (brut != avant) { avant = brut; tBrut = t; }
    if (avant != bas && t - tBrut >= 15) {
      bas = avant;
      if (bas) { tBas = t; dit = 0; return Geste::APPUI; }
      return dit ? Geste::RIEN : Geste::COURT;
    }
    if (bas && dit == 0 && t - tBas > 600) { dit = 1; return Geste::LONG; }
    if (bas && dit == 1 && t - tBas > 2000) { dit = 2; return Geste::TRES_LONG; }
    return Geste::RIEN;
  }
  void mange() { dit = 3; }                 // the press has already stopped the grinder
private:
  bool avant = false, bas = false; uint8_t dit = 0; uint32_t tBrut = 0, tBas = 0;
};

struct Reglages {                           // saved as is: change VERSION if the layout changes
  static constexpr uint16_t VERSION = 1;
  uint16_t version = VERSION;
  int16_t dose = 180;                       // tenths of a gram
  uint8_t support = 0, doses = 0;           // support: 0 cup, 1 portafilter
  bool auPoids = true;                      // the grinder stops by itself at the dose
  float pas[2] = {0, 0};
  float gSeconde = 1.3f, delai = 1;         // assumed, then learned at each dose: g per second, s between the stop order and the end of the fall
};

struct Externe {                            // the Bluetooth scale, saved apart from Reglages so the wired calibration never changes
  static constexpr uint16_t VERSION = 1;
  static constexpr float PAS = .01f;        // its weight is stored in hundredths of a gram
  uint16_t version = VERSION;
  bool actif = false;                       // false: wired scale
  Proto p = Proto::AUCUN;
  uint8_t type = 0, mac[6] = {};            // address type (public or random), then address
  char nom[23] = "";
  uint8_t doses = 0; float delai = 1.3f;    // assumed, then learned: longer than with the wired scale, because the weight arrives late
};
struct Recherche {                          // the scales found, in order of arrival
  static constexpr int N = 8;
  Externe t[N]; int n = 0;
  bool ajoute(const char *nom, uint8_t type, const uint8_t *mac) {
    Proto p = protocole(nom); if (p == Proto::AUCUN || n == N) return false;
    for (int i = 0; i < n; i++) if (!memcmp(t[i].mac, mac, 6)) return false;
    Externe &e = t[n++] = Externe(); e.actif = true; e.p = p; e.type = type; memcpy(e.mac, mac, 6);
    snprintf(e.nom, sizeof e.nom, "%s", nom); for (char *c = e.nom; *c; c++) if (*c < 32 || *c > 126) *c = '?';
    return true;
  }
};

enum class Vue : uint8_t { PESEE, MENU, BALANCE, RECHERCHE };
enum class Cycle : uint8_t { REPOS, POIDS, PESE };
enum Ligne : uint8_t { L_MODE, L_SUPPORT, L_BALANCE, L_SOURCE, L_RETOUR, NB_LIGNES };

struct Appli {
  static constexpr uint32_t SOMBRE_MS = 45000, NOIR_MS = 300000, VIDE_MS = 8000, TARI_MS = 5000;
  Reglages r;
  Externe x, choix;                         // the scale in use, and the one to save before the restart
  Recherche liste;
  bool redemarre = false;                   // main.cpp saves choix and restarts once the motor is stopped
  Moulin m;
  Balance b;
  Prevision p;
  Vue vue = Vue::PESEE;
  Cycle cycle = Cycle::REPOS;
  int ligne = 0, etape = 0, masse = 100;
  const char *message = ""; uint32_t tMessage = 0;
  bool aEnregistrer = false;

  void charge() {
    b.pas = x.actif ? Externe::PAS : r.pas[r.support];
    if (x.actif && b.cadence != 10) { b.cadence = 10; b.tare(0); }      // once: start from the zero of the scale itself
  }
  void trouve(const char *nom, uint8_t type, const uint8_t *mac) {
    if (vue == Vue::RECHERCHE && liste.ajoute(nom, type, mac) && ligne == liste.n) ligne++;      // "Back" moves down: the highlight stays on it
  }
  float cible() const { return r.dose / 10.f; }
  float debit() const { return p.debit(1); }
  float prevu() const { return p.g + debit() * (x.actif ? x.delai : r.delai); }               // weight expected if stopped now
  float avancement() const { return (p.perdue ? b.poids() : p.g) / cible(); }
  int veille(uint32_t t) const { return t - tActif < SOMBRE_MS ? 0 : t - tActif < NOIR_MS ? 1 : 2; }
  void dit(const char *s, uint32_t t) { message = s; tMessage = t; }

  void molette(int n, uint32_t t) {
    bool noir = veille(t) == 2; tActif = t; if (noir || redemarre) return;
    if (vue == Vue::PESEE) { r.dose = borne(r.dose + 5 * n, 50, 400); aEnregistrer = true; }
    else if (vue == Vue::MENU) ligne = borne(ligne + n, 0, NB_LIGNES - 1);
    else if (vue == Vue::RECHERCHE) ligne = borne(ligne + n, 0, liste.n + 1);
    else if (etape == 1) masse = borne(masse + 10 * n, 20, 500);
  }
  void pousse(bool bas, uint32_t t) {        // raw state of the knob, at each turn of the main loop
    Geste g = bouton.pas(bas, t);
    if (g == Geste::APPUI && m.tourne()) { m.arrete(t); bouton.mange(); tActif = t; } else geste(g, t);
  }
  // after m.pas(), about every 20 ms
  void pas(uint32_t t) {
    if (x.actif) b.muette = cycle == Cycle::POIDS && p.parti ? 1500 : 5000;      // some scales say nothing while the weight does not change
    if (m.tourne() || cycle != Cycle::REPOS) tActif = t;
    if (b.presente(t) && fabsf(b.poids() - poidsVu) > 1) { poidsVu = b.poids(); tActif = t; }
    if (!m.tourne()) { if (b.stable) { auRepos = b.moyenne; tRepos = t; } else if (t - tRepos > 1500) auRepos = b.moyenne; }
    if (m.fin != Fin::VOULUE) {
      dit(m.fin == Fin::BASCULE ? "Stopped at the grinder" : m.fin == Fin::PRISE ? "Stopped by the plug" : m.fin == Fin::PERDUE ? "Plug lost: use the button" : "55 s: stopped", t);
      m.fin = Fin::VOULUE;
    }
    if (m.inattendu) {                       // same cycle as a press on the knob
      m.inattendu = false;
      if (vue == Vue::PESEE) { prepare(t); if (b.presente(t)) b.tare(auRepos); }      // weight before the motor started: the vibration does not count
    }
    if (cycle == Cycle::POIDS) {
      if (m.etat == EtatMoulin::DEMARRE) { tSuit = tMesure = tCoule = tSous = t; return; }
      if (m.etat == EtatMoulin::PANNE_DEPART) cycle = Cycle::REPOS;
      else if (m.etat != EtatMoulin::MARCHE) pese(t);                                 // stopped by hand, by the plug or by the grinder button
      else if (suit(t)) { if (!p.perdue) { coupe = true; gCoupe = p.g; qCoupe = debit(); } m.arrete(t); pese(t); }
      else if (p.perdue) return;
      else if (!p.parti) { if (m.duree > VIDE_MS) { dit("No coffee falls", t); m.arrete(t); pese(t); } }
      else if (p.g < 3 || p.g > gCoule + .5f) { tCoule = t; gCoule = p.g; }
      else if (t - tCoule > TARI_MS) { dit("No more beans", t); m.arrete(t); pese(t); }
    } else if (cycle == Cycle::PESE) {
      if (m.etat == EtatMoulin::MARCHE || t - tEtape > 15000) cycle = Cycle::REPOS;
      else if (m.etat == EtatMoulin::ARRET && t - tEtape > 2000 && b.presente(t) && b.pas > 0 && b.stable) {
        if (coupe && qCoupe > .05f) {
          uint8_t &nd = x.actif ? x.doses : r.doses; float &d = x.actif ? x.delai : r.delai, vu = (b.poids() - gCoupe) / qCoupe;
          bool loin = nd > 2 && fabsf(vu - d) > .4f * d, ignore = loin && !ecart; ecart = loin;      // a single outlier does not count: beans ran out just before the stop
          if (vu > -1 && vu < 8 && !ignore) { if (nd < 4) nd++; d = fminf(6, fmaxf(.1f, d + (vu - d) / nd)); r.gSeconde += (qCoupe - r.gSeconde) * .5f; aEnregistrer = true; }
        }
        cycle = Cycle::REPOS;
      }
    }
  }

private:
  static int borne(int v, int a, int z) { return v < a ? a : v > z ? z : v; }
  void geste(Geste g, uint32_t t) {
    if (g == Geste::RIEN) return;
    if (g == Geste::APPUI) { avale = veille(t) == 2; tActif = t; return; }
    tActif = t; if (avale || redemarre) return;          // the first press only wakes the screen
    if (g == Geste::TRES_LONG) { if (vue == Vue::PESEE && !m.tourne()) { vue = Vue::MENU; ligne = 0; } return; }
    if (g == Geste::LONG) { if (vue == Vue::PESEE) tare(t); else if (vue == Vue::RECHERCHE) source(liste.n + 1, t); else { charge(); vue = vue == Vue::MENU ? Vue::PESEE : Vue::MENU; } return; }
    if (vue == Vue::PESEE) { if (m.etat == EtatMoulin::PANNE_DEPART) m.acquitte(); else lance(t); }
    else if (vue == Vue::MENU) choisit(t);
    else if (vue == Vue::RECHERCHE) source(ligne, t);
    else if (!b.presente(t)) dit("No scale", t);
    else if (!b.stable) dit("Wait: not steady", t);
    else if (etape == 0) { b.tare(); etape = 1; }
    else if (b.etalonne(masse)) { r.pas[r.support] = b.pas; aEnregistrer = true; vue = Vue::MENU; dit("Calibrated", t); }
    else dit("No weight seen", t);
  }
  void tare(uint32_t t) { if (b.presente(t)) { b.tare(); dit("Tare", t); } else dit("No scale", t); }
  void lance(uint32_t t) {
    if (cycle != Cycle::REPOS) return;                                               // while weighing, a late press does not restart
    if (!m.demarre(t)) { if (m.etat == EtatMoulin::ARRET) dit(m.vue(t) ? "Plug not ready" : "No plug", t); return; }
    prepare(t); if (b.presente(t)) b.tare();
  }
  void prepare(uint32_t t) {
    bool poids = r.auPoids && b.presente(t) && b.pas > 0 && !b.sature; coupe = false; gCoule = 0;
    p.debut(r.gSeconde); mesuresVues = b.mesures; tSuit = tMesure = tCoule = tSous = t;
    cycle = poids ? Cycle::POIDS : Cycle::REPOS;
    if (r.auPoids && !poids) dit("No scale: press to stop", t);
  }
  void pese(uint32_t t) { cycle = Cycle::PESE; tEtape = t; }
  // Tracks the falling coffee; true when it is time to stop.
  bool suit(uint32_t t) {
    bool avant = p.perdue; p.avance(1, (t - tSuit) / 1000.f); tSuit = t;
    if (b.mesures != mesuresVues) { p.pese((b.brut - b.zero) * b.pas, b.poids(), (t - tMesure) / 1000.f); mesuresVues = b.mesures; tMesure = t; }
    if (!b.presente(t) || b.sature) p.perdue = true;
    if (p.perdue && !avant) dit(x.actif ? "Weight lost: stopped" : "Weight lost: press to stop", t);
    if (p.perdue && x.actif) return true;                                            // the link or the zero of the scale is gone: no way to know the dose
    if (!p.perdue) return p.parti && prevu() >= cible();
    if (!b.presente(t) || b.poids() < cible() || b.poids() > cible() + 5) tSous = t;   // fallback without prediction: dose seen for 0.5 s in a row
    return t - tSous > 500;
  }
  void source(int i, uint32_t t) {           // line of the search view: wired scale, scales found, back
    bool retour = i > liste.n;
    if (x.actif && (retour || (i > 0 && !memcmp(liste.t[i - 1].mac, x.mac, 6)))) { vue = Vue::MENU; ligne = L_SOURCE; return; }
    choix = i > 0 && !retour ? liste.t[i - 1] : Externe();
    redemarre = true; dit("Restarting", t);  // the radio is set up again for this scale, and only at power-up
  }
  void choisit(uint32_t t) {
    etape = 0;
    switch (ligne) {
      case L_MODE: r.auPoids = !r.auPoids; aEnregistrer = true; break;
      case L_SUPPORT: r.support ^= 1; charge(); aEnregistrer = true; break;
      case L_BALANCE: if (x.actif) dit("Not needed", t); else vue = Vue::BALANCE; break;
      case L_SOURCE: vue = Vue::RECHERCHE; ligne = liste.n = 0; if (x.actif) liste.ajoute(x.nom, x.type, x.mac); break;
      default: vue = Vue::PESEE;
    }
  }

  Bouton bouton;
  uint32_t tActif = 0, tEtape = 0, tRepos = 0, tSuit = 0, tMesure = 0, tCoule = 0, tSous = 0, mesuresVues = 0;
  float gCoule = 0, gCoupe = 0, qCoupe = 0, poidsVu = 0, auRepos = 0;
  bool avale = false, coupe = false, ecart = false;
};
