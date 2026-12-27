// What the screen does: gestures, menu, calibrations, cycle with the doser. No hardware needed, tested by test/logic.cpp.
#pragma once
#include <stdlib.h>
#include "ble_scales.h"
#include "scale.h"
#include "doser.h"
#include "link.h"
#include "grinder.h"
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
  static constexpr uint16_t VERSION = 3;
  uint16_t version = VERSION;
  int16_t vitesse = 1100, dose = 180;       // rpm, tenths of a gram
  uint8_t support = 0, trDoseur = 12;       // support: 0 tray, 1 fork
  bool avecDoseur = false, appaire = false;
  uint8_t mac[6] = {};
  float pas[2] = {0, 0}, impTour = 0, dLent = 0, dVite = 0, hzVite = 0, gTour = 1.3f;
  bool auPoids = true;                      // without a doser: the grinder stops by itself at the dose
  float gMoulin = .065f, delai[2] = {1, 2}, retention = .2f; uint8_t doses[2] = {};   // learned at each dose: g per grinder turn, s between the stop order and the end of the fall (grinder alone, doser), g released by the knocker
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

enum class Vue : uint8_t { PESEE, MENU, REGLAGE, BALANCE, VITESSE, APPAIRAGE, RECHERCHE };
enum class Cycle : uint8_t { REPOS, LANCE, DOSE, POIDS, PURGE, PESE, KNOCKER };
enum Ligne : uint8_t { L_MODE, L_DOSE, L_SUPPORT, L_BALANCE, L_SOURCE, L_VITESSE, L_APPAIRAGE, L_TR_DOSEUR, L_RETOUR, NB_LIGNES };

struct Appli {
  static constexpr uint32_t PURGE_MS = 6000, SOMBRE_MS = 45000, NOIR_MS = 300000;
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
  Compte compte; uint32_t tCompte = 0; bool compteVu = false;
  Ordre sortie; bool aEnvoyer = false;      // sortie: the main program sends it, then sets aEnvoyer back to false

  void charge() {
    m.consigne = r.vitesse; m.impTour = r.impTour; m.dLent = r.dLent; m.dVite = r.dVite; m.hzVite = r.hzVite;
    b.pas = x.actif ? Externe::PAS : r.pas[r.support];
    if (!x.actif) return;
    r.avecDoseur = false;                   // the doser and the Bluetooth scale would share one antenna: one or the other
    if (b.cadence != 10) { b.cadence = 10; b.tare(0); }                 // once: start from the zero of the scale itself
  }
  void trouve(const char *nom, uint8_t type, const uint8_t *mac) {
    if (vue == Vue::RECHERCHE && liste.ajoute(nom, type, mac) && ligne == liste.n) ligne++;      // "Back" moves down: the highlight stays on it
  }
  bool doseurVu(uint32_t t) const { return compteVu && t - tCompte < LIAISON_PERDUE_MS; }
  bool radio() const { return vue != Vue::RECHERCHE && (r.avecDoseur || vue == Vue::APPAIRAGE); }
  uint16_t doseDixiemes() const { return (uint16_t)(r.dose / r.gTour + .5f); }
  float cible() const { return r.dose / 10.f - r.retention; }          // in the cup before the knocker tap
  float debit() const { return p.debit(toursParSeconde()); }
  // Weight expected if stopped now. Grinder alone: the faster it runs, the longer it takes to stop. Doser: the faster it runs, the faster it empties.
  float prevu() const { return p.g + debit() * (x.actif ? x.delai : r.delai[r.avecDoseur]) * allure(); }
  float avancement() const { return surPoids && !p.perdue ? p.g / cible() : cycle == Cycle::POIDS ? b.poids() / cible() : compte.dixiemes / (doseDixiemes() + 1.f); }
  bool attendKnocker() const { return cycle == Cycle::KNOCKER && w2 - w1 < .05f; }
  int veille(uint32_t t) const { return t - tActif < SOMBRE_MS ? 0 : t - tActif < NOIR_MS ? 1 : 2; }
  void dit(const char *s, uint32_t t) { message = s; tMessage = t; }
  void recoit(const Compte &c, const uint8_t *mac, uint32_t t) {
    if (vue == Vue::APPAIRAGE) { memcpy(r.mac, mac, 6); r.appaire = r.avecDoseur = aEnregistrer = true; vue = Vue::MENU; dit("Doser paired", t); }
    else if (!r.appaire || memcmp(r.mac, mac, 6)) return;
    compte = c; tCompte = t; compteVu = true;
  }

  void molette(int n, uint32_t t) {
    bool noir = veille(t) == 2; tActif = t; if (noir || redemarre) return;
    switch (vue) {
      case Vue::PESEE:
        if (!m.calibre()) { dit("Calibrate speed first", t); break; }       // the original speed knob still drives
        r.vitesse = m.consigne = borne(r.vitesse + 25 * n, Moulin::TR_MIN, Moulin::TR_MAX); aEnregistrer = true; break;
      case Vue::MENU: ligne = borne(ligne + n, 0, NB_LIGNES - 1); break;
      case Vue::RECHERCHE: ligne = borne(ligne + n, 0, liste.n + 1); break;
      case Vue::BALANCE: if (etape == 1) masse = borne(masse + 10 * n, 20, 500); break;
      case Vue::REGLAGE:
        aEnregistrer = true;
        if (ligne == L_DOSE) r.dose = borne(r.dose + 5 * n, 50, 600); else r.trDoseur = borne(r.trDoseur + n, Doseur::TR_MIN, Doseur::TR_MAX);
        break;
      default:;
    }
  }
  void geste(Geste g, uint32_t t) {
    if (g == Geste::RIEN) return;
    if (g == Geste::APPUI) { avale = veille(t) == 2; tActif = t; return; }
    tActif = t; if (avale || redemarre) return;          // the first press only wakes the screen
    if (g == Geste::TRES_LONG) { if (vue == Vue::PESEE && !m.tourne()) { vue = Vue::MENU; ligne = 0; } return; }
    if (g == Geste::LONG) {
      if (vue == Vue::PESEE) tare(t); else if (vue == Vue::RECHERCHE) source(liste.n + 1, t); else { m.force = -1; charge(); vue = vue == Vue::MENU ? Vue::PESEE : Vue::MENU; }
      return;
    }
    switch (vue) {
      case Vue::PESEE: if (m.etat == EtatMoulin::PANNE_DEPART) m.acquitte(); else lance(t); break;
      case Vue::MENU: choisit(t); break;
      case Vue::REGLAGE: vue = Vue::MENU; break;
      case Vue::APPAIRAGE: vue = Vue::MENU; break;
      case Vue::RECHERCHE: source(ligne, t); break;
      case Vue::BALANCE:
        if (!b.presente(t)) dit("No scale", t);
        else if (!b.stable) dit("Wait for a steady weight", t);
        else if (etape == 0) { b.tare(); etape = 1; }
        else if (b.etalonne(masse)) { r.pas[r.support] = b.pas; aEnregistrer = true; vue = Vue::MENU; dit("Scale calibrated", t); }
        else dit("No weight seen: check the wiring", t);
        break;
      case Vue::VITESSE:
        if (etape & 1 || m.tourne() || m.etat != EtatMoulin::ARRET) break;                   // 0, 2, 4: waiting for a press; 1, 3, 5: motor running
        m.dLent = m.dVite = m.impTour = 0; m.force = -1; somme = 0; nb = 0; etape++; tEtape = t; m.demarre(t);
        break;
    }
  }
  // after m.pas(), about every 20 ms
  void pas(uint32_t t) {
    if (x.actif) b.muette = cycle == Cycle::POIDS && p.parti ? 1500 : 5000;      // some scales say nothing while the weight does not change
    if (m.tourne() || cycle != Cycle::REPOS) tActif = t;
    if (b.presente(t) && fabsf(b.poids() - poidsVu) > 1) { poidsVu = b.poids(); tActif = t; }
    if (!m.tourne()) { if (b.stable) { auRepos = b.moyenne; tRepos = t; } else if (t - tRepos > 1500) auRepos = b.moyenne; }
    if (m.trop) { m.trop = false; r.impTour = r.dLent = r.dVite = 0; aEnregistrer = true; charge(); dit("Too fast: calibrate speed again", t); }
    if (m.inattendu) surInattendu(t);
    if (vue == Vue::VITESSE && etape) etalonneVitesse(t);
    if (vue == Vue::APPAIRAGE) { if (t - tEtape > 30000) { vue = Vue::MENU; dit("No doser found", t); } else envoie(Type::APPAIRAGE, 200, t); }
    switch (cycle) {
      case Cycle::REPOS: if (coupures) envoieArret(t); break;
      case Cycle::LANCE:
        envoie(Type::ARRET, 200, t);        // repeated while the motor starts: arms the doser even if a message is lost
        if (m.etat == EtatMoulin::MARCHE && t - tEtape > 500) { cycle = Cycle::DOSE; tEtape = t; aTourne = false; hzPlein = 0; }
        else if (m.etat != EtatMoulin::DEMARRE && m.etat != EtatMoulin::MARCHE) stoppe();
        break;
      case Cycle::DOSE: {
        hzPlein = fmaxf(hzPlein, m.hz);
        if (m.etat != EtatMoulin::MARCHE || m.hz < hzPlein * .45f) { dit("Grinder slowed: dose stopped", t); stoppe(); break; }   // original button or jammed burrs: no more beans
        envoie(Type::MARCHE, 500, t);
        Etat e = (Etat)compte.etat;
        bool actif = e == Etat::MARCHE || e == Etat::RECUL;
        bool predit = surPoids && suit(t);
        if (predit) { retient(); finDose(nullptr, t); }
        else if (surPoids && aTourne && (p.perdue || !p.parti) && compte.dixiemes >= doseDixiemes()) finDose(nullptr, t);     // scale lost or cup beside it: the dose ends on the turn count; aTourne: before it, the count belongs to the previous dose
        else if (!doseurVu(t)) finDose("Doser lost", t);
        else if (actif) aTourne = true;
        else if (aTourne || t - tEtape > 2500) finDose(e == Etat::BLOQUE ? "Doser jammed" : e == Etat::BATTERIE ? "Doser battery empty" : !aTourne ? "Doser does not start" : compte.dixiemes + 1 < doseDixiemes() ? "Dose interrupted" : nullptr, t);
        break;
      }
      case Cycle::POIDS:
        if (m.etat == EtatMoulin::DEMARRE) break;
        if (m.etat == EtatMoulin::PANNE_DEPART) cycle = Cycle::REPOS;
        else if (m.etat != EtatMoulin::MARCHE) pese(t);                                              // stopped by hand
        else if (suit(t)) { if (!p.perdue) retient(); m.arrete(t); pese(t); }
        else if (!p.parti || p.perdue || p.g < 3 || p.g > gCoule + .5f) { tCoule = t; gCoule = p.g; }
        else if (t - tCoule > 5000) { dit("No more beans", t); m.arrete(t); pese(t); }
        break;
      case Cycle::PURGE:
        if (coupures) envoieArret(t);
        if (m.etat != EtatMoulin::MARCHE) { coupe = complete = false; pese(t); }                     // stopped by hand: nothing to learn
        else if (t - tEtape > PURGE_MS) { m.arrete(t); pese(t); }
        break;
      case Cycle::PESE:
        if (m.etat == EtatMoulin::MARCHE || t - tEtape > 15000) cycle = Cycle::REPOS;
        else if (m.etat == EtatMoulin::ARRET && t - tEtape > 2000 && b.presente(t) && b.pas > 0 && b.stable) {
          w1 = w2 = b.poids();
          if (coupe && qCoupe > .05f) {
            uint8_t &n = x.actif ? x.doses : r.doses[r.avecDoseur]; float &d = x.actif ? x.delai : r.delai[r.avecDoseur], vu = (w1 - gCoupe) / qCoupe;
            bool loin = n > 2 && fabsf(vu - d) > .4f * d, ignore = loin && !ecart; ecart = loin;      // a single outlier does not count: beans ran out just before the stop
            if (vu > -1 && vu < 8 && !ignore) { if (n < 4) n++; d = fminf(6, fmaxf(.1f, d + (vu - d) / n)); if (!r.avecDoseur) r.gMoulin += (gptCoupe - r.gMoulin) * .5f; aEnregistrer = true; }
          }
          float g = compte.dixiemes ? (w1 + r.retention) * 10 / compte.dixiemes : 0;
          if (complete && g > r.gTour * .5f && g < r.gTour * 2) { r.gTour += (g - r.gTour) * .5f; aEnregistrer = true; }   // no container or container moved: ignored
          cycle = surPoids && w1 > 1 ? Cycle::KNOCKER : Cycle::REPOS; tEtape = t;
        }
        break;
      case Cycle::KNOCKER: {                  // the weight jump after the tap gives the retention
        float saut = b.poids() - w1;
        if (m.tourne() || !b.presente(t) || (b.stable && (saut < -1 || saut > .7f)) || t - tEtape > 20000) finKnocker();     // stable: the shock of the tap does not count
        else if (b.stable) w2 = b.poids();
        break;
      }
    }
  }

private:
  static int borne(int v, int a, int z) { return v < a ? a : v > z ? z : v; }
  void tare(uint32_t t) { if (b.presente(t)) { b.tare(); dit("Tare", t); } else dit("No scale", t); }
  void envoie(Type y, uint32_t periode, uint32_t t) {
    if (y == sortie.type && t - tEnvoi < periode) return;
    sortie.type = y; sortie.tr_min = r.trDoseur; sortie.dose_dixiemes = doseDixiemes() * (surPoids ? 6 : 5) / 5; tEnvoi = t; aEnvoyer = true;
  }
  void envoieArret(uint32_t t) { bool a = aEnvoyer; aEnvoyer = false; envoie(Type::ARRET, 100, t); if (aEnvoyer) coupures--; aEnvoyer |= a; }
  void stoppe() { coupures = 5; cycle = Cycle::REPOS; }
  void finDose(const char *s, uint32_t t) { complete = !s; if (s) dit(s, t); coupures = 5; cycle = Cycle::PURGE; tEtape = t; }
  void lance(uint32_t t) {
    if (cycle == Cycle::KNOCKER) finKnocker();
    if (m.tourne() || m.etat != EtatMoulin::ARRET || cycle != Cycle::REPOS) return;     // while weighing, a late press does not restart
    if (r.avecDoseur && !doseurVu(t)) { dit("No doser: press its button", t); return; }
    prepare(t);
    if (b.presente(t)) b.tare();
    m.demarre(t);
  }
  // The motor turns and the screen did not ask for it. From a standstill and at full speed, somebody pressed the red button: same cycle as a press on the screen knob.
  void surInattendu(uint32_t t) {
    bool permis = m.franc && m.calibre() && vue == Vue::PESEE && (cycle == Cycle::REPOS || cycle == Cycle::KNOCKER);
    if (m.etat != EtatMoulin::MARCHE || m.duree > 2500) { m.inattendu = false; return; }       // burrs turned by hand
    if (permis && m.trmin() < 300) return;
    m.inattendu = false;
    if (!permis) { if (vue == Vue::PESEE && (r.avecDoseur || r.auPoids)) dit("Red button: stop by hand", t); return; }
    if (r.avecDoseur && !doseurVu(t)) { dit("No doser: stop by hand", t); return; }
    if (cycle == Cycle::KNOCKER) finKnocker();
    prepare(t);
    if (b.presente(t)) b.tare(auRepos);     // weight before the rotation: the vibration does not count
  }
  void prepare(uint32_t t) {
    surPoids = (r.avecDoseur || r.auPoids) && b.presente(t) && b.pas > 0 && !b.sature; coupe = complete = false; compte.dixiemes = 0;
    p.debut(r.avecDoseur ? r.gTour : r.gMoulin); mesuresVues = b.mesures; tSuit = tMesure = tCoule = tSous = t;
    if (r.avecDoseur) { cycle = Cycle::LANCE; tEtape = t; coupures = 0; }
    else if (surPoids) cycle = Cycle::POIDS;
    else if (r.auPoids) dit("No scale: stop by hand", t);
  }
  float toursParSeconde() const { return r.avecDoseur ? (compte.mesure ? compte.mesure + .5f : 0) / 60 : m.hz / (m.impTour > 0 ? m.impTour : 24); }
  float allure() const { float v = r.vitesse / 1100.f; return .5f + .5f * (r.avecDoseur ? 1 / v : v); }   // assumed: half of the delay follows the speed, learning corrects it
  void pese(uint32_t t) { cycle = Cycle::PESE; tEtape = t; }
  void retient() { coupe = true; gCoupe = p.g; qCoupe = debit() * allure(); gptCoupe = p.gpt; }
  // Tracks the falling coffee; true when it is time to stop.
  bool suit(uint32_t t) {
    bool avant = p.perdue; p.avance(toursParSeconde(), (t - tSuit) / 1000.f); tSuit = t;
    if (b.mesures != mesuresVues) { p.pese((b.brut - b.zero) * b.pas, b.poids(), (t - tMesure) / 1000.f); mesuresVues = b.mesures; tMesure = t; }
    if (!b.presente(t) || b.sature) p.perdue = true;
    if (p.perdue && !avant) dit(x.actif ? "Weight lost: stopped" : r.avecDoseur ? "Weight disturbed: dosing by turns" : "Weight disturbed: stop by hand", t);
    if (p.perdue && x.actif) return true;                                            // the link or the zero of the scale is gone: no way to know the dose
    if (!p.perdue) return p.parti && prevu() >= cible();
    if (r.avecDoseur || !b.presente(t) || b.poids() < cible() || b.poids() > cible() + 5) tSous = t;   // fallback without prediction: dose seen for 0.5 s in a row
    return t - tSous > 500;
  }
  void finKnocker() {
    float k = w2 - w1; cycle = Cycle::REPOS;
    if (k > .05f && k < .6f) { r.retention = fminf(.5f, fmaxf(.05f, r.retention + (k - r.retention) * .4f)); aEnregistrer = true; }   // no jump: knocker not tapped, nothing to learn
  }
  void source(int i, uint32_t t) {           // line of the search view: wired scale, scales found, back
    bool retour = i > liste.n;
    if (x.actif && (retour || (i > 0 && !memcmp(liste.t[i - 1].mac, x.mac, 6)))) { vue = Vue::MENU; ligne = L_SOURCE; return; }
    choix = i > 0 && !retour ? liste.t[i - 1] : Externe();
    redemarre = true; dit("Restarting", t);  // the radio is set up again for this scale, and only at power-up
  }
  void choisit(uint32_t t) {
    etape = 0; tEtape = t;
    switch (ligne) {
      case L_MODE:                            // manual, by weight, doser if paired
        if (r.avecDoseur) r.avecDoseur = r.auPoids = false; else if (!r.auPoids) r.auPoids = true; else if (r.appaire && !x.actif) r.avecDoseur = true; else r.auPoids = false;
        aEnregistrer = true; break;
      case L_SUPPORT: r.support ^= 1; charge(); aEnregistrer = true; break;
      case L_DOSE: case L_TR_DOSEUR: vue = Vue::REGLAGE; break;
      case L_BALANCE: if (x.actif) dit("Not needed", t); else vue = Vue::BALANCE; break;
      case L_SOURCE: vue = Vue::RECHERCHE; ligne = liste.n = 0; if (x.actif) liste.ajoute(x.nom, x.type, x.mac); break;
      case L_VITESSE: vue = Vue::VITESSE; break;
      case L_APPAIRAGE: if (x.actif) dit("Doser: wired scale only", t); else vue = Vue::APPAIRAGE; break;
      default: vue = Vue::PESEE;
    }
  }
  // Runs 1 and 2: the original speed knob drives, and its two mechanical stops give the two limits, 800 and 1400 rpm.
  // Run 3: the screen drives from half the voltage, slowly, and notes the PWM ratios that give the same two speeds.
  void etalonneVitesse(uint32_t t) {
    if (!(etape & 1)) return;
    if (m.etat == EtatMoulin::DEMARRE) { tEtape = t; return; }
    if (m.etat != EtatMoulin::MARCHE) { finVitesse("Calibration interrupted", t); return; }
    if (etape < 5) {
      if (t - tEtape > 4000) { somme += m.hz; nb++; }
      if (t - tEtape < 6000) return;
      (etape == 1 ? bas : haut) = somme / nb; m.arrete(t); etape++;
      if (etape < 4) return;
      if (haut < bas) { float x = bas; bas = haut; haut = x; }                                // stops done in the other order
      if (haut < bas * 1.55f || haut > bas * 1.95f) termine("Speed knob: turn it to both stops", t);
      return;
    }
    if (m.force < 0) { if (t - tEtape > 3000) { m.force = .5f; tEtape = tCran = t; sens = 1; } return; }
    if (!m.prend) return;
    if (m.hz > haut * 1.05f || m.hz < bas * .95f) { termine("Speed left its range: check wiring", t); return; }
    if (t - tEtape < 3000 || t - tCran < 250) return;
    tCran = t;
    bool bout = sens > 0 ? m.force >= 1 : m.force <= 0; float marge = bout ? .04f : .015f;
    bool h = m.hz > haut * (1 - marge), l = m.hz < bas * (1 + marge);
    if (sens > 0 ? h || l : hautVu ? l : h) {
      if (sens > 0) { hautVu = h; d1 = m.force; sens = -1; return; }
      r.dVite = hautVu ? d1 : m.force; r.dLent = hautVu ? m.force : d1; r.hzVite = haut; r.impTour = (bas * 60 / Moulin::TR_MIN + haut * 60 / Moulin::TR_MAX) / 2;
      aEnregistrer = true; termine("Speed calibrated", t); return;
    }
    if (bout) { termine("Speed does not follow: check wiring", t); return; }
    bool pres = (sens > 0 || !hautVu ? m.hz > haut * .92f : false) || (sens > 0 || hautVu ? m.hz < bas * 1.08f : false);
    m.force = fminf(1, fmaxf(0, m.force + sens * (pres ? .0015f : .006f)));                     // slower close to a limit: the motor lags behind the voltage
  }
  void termine(const char *s, uint32_t t) { m.arrete(t); finVitesse(s, t); }
  void finVitesse(const char *s, uint32_t t) { dit(s, t); m.force = -1; m.trim = 0; charge(); vue = Vue::MENU; }

  float bas = 0, haut = 0, d1 = 0, auRepos = 0; int sens = 1; bool hautVu = false; uint32_t tRepos = 0, tCran = 0;
  uint32_t tActif = 0, tEtape = 0, tEnvoi = 0, tSuit = 0, tMesure = 0, tCoule = 0, tSous = 0, mesuresVues = 0;
  float gCoule = 0, gCoupe = 0, qCoupe = 0, gptCoupe = 0, w1 = 0, w2 = 0;
  float poidsVu = 0, hzPlein = 0, somme = 0; int nb = 0, coupures = 0;
  bool avale = false, aTourne = false, complete = false, surPoids = false, coupe = false, ecart = false;
};
