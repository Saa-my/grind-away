// What is shown, depending on the state of the application.
#pragma once
#include <stdio.h>
#include "app.h"
#include "display.h"

constexpr uint16_t BLANC = rvb(0xF4F1EA), GRIS = rvb(0x8C8982), OMBRE = rvb(0x26251F), VERT = rvb(0x5FD38A), AMBRE = rvb(0xF2B04C), ROUGE = rvb(0xFF6B57);

inline void dixieme(char *s, size_t n, float v) { snprintf(s, n, "%.1f", v); if (!strcmp(s, "-0.0")) strcpy(s, "0.0"); }

inline void vuePesee(const Appli &a, uint32_t t, Liste &l) {
  char s[44];
  bool la = a.b.presente(t), prete = la && a.b.pas > 0;
  l.texte(20, 20, PETITE, GRIS, a.r.support ? "Fork" : "Tray");
  if (prete && !a.b.sature) { if (float g = a.b.poids(); fabsf(g) < 99.95f) dixieme(s, sizeof s, g); else snprintf(s, sizeof s, "%.0f", g); }   // from 100 g the decimal no longer fits
  else strcpy(s, "--.-");
  l.texte(326, 60, GRANDE, prete ? BLANC : GRIS, s, true);
  l.texte(334, 131, MOYENNE, GRIS, "g");
  uint32_t d = a.m.duree / 1000; snprintf(s, sizeof s, "%u:%02u", (unsigned)(d / 60 % 100), (unsigned)(d % 60));
  l.texte(516, 20, MOYENNE, a.m.tourne() ? BLANC : GRIS, s, true);
  if (!a.m.calibre()) strcpy(s, "---"); else snprintf(s, sizeof s, "%d", a.m.tourne() ? (a.m.trmin() + 5) / 10 * 10 : a.r.vitesse);
  l.texte(516, 94, MOYENNE, BLANC, s, true);
  l.texte(516, 144, PETITE, GRIS, "rpm", true);

  uint16_t c = GRIS; const char *e = "Ready";
  switch (a.m.etat) {
    case EtatMoulin::DEMARRE: e = "Starting"; c = AMBRE; break;
    case EtatMoulin::MARCHE: e = a.cycle == Cycle::PURGE ? "Finishing" : "Grinding"; c = VERT; break;
    case EtatMoulin::FREINE: e = "Stopping"; c = AMBRE; break;
    case EtatMoulin::PANNE_DEPART: e = "No rotation: use the red button"; c = ROUGE; break;
    case EtatMoulin::PANNE_ARRET: e = "Still running: use the red button"; c = ROUGE; break;
    default:
      if (t - a.tMessage < 4000 && *a.message) { e = a.message; c = AMBRE; }
      else if (a.cycle == Cycle::PESE) e = "Weighing";
      else if (a.attendKnocker()) { e = "Tap the knocker"; c = AMBRE; }
      else if (!la) e = "No scale";
      else if (!prete) e = "Scale not calibrated";
      else if (a.b.sature) { e = "Too heavy"; c = ROUGE; }
  }
  if (a.m.etat == EtatMoulin::MARCHE && t - a.tMessage < 4000 && *a.message) { e = a.message; c = AMBRE; }
  l.texte(20, 204, PETITE, c, e);
  if (a.r.avecDoseur || a.r.auPoids) {
    dixieme(s, sizeof s, a.r.dose / 10.f); strcat(s, " g"); l.texte(516, 204, PETITE, (a.r.avecDoseur ? a.doseurVu(t) : prete) ? BLANC : GRIS, s, true);
    if (a.cycle == Cycle::DOSE || a.cycle == Cycle::PURGE || a.cycle == Cycle::POIDS) { int p = a.avancement() * 496; l.pave(20, 232, p > 496 ? 496 : p & ~1, 4, VERT); }
  }
}

inline void vueMenu(const Appli &a, uint32_t t, Liste &l) {
  static const char *const NOMS[NB_LIGNES] = {"Mode", "Dose", "Weighing on", "Calibrate scale", "Scale type", "Calibrate speed", "Pair the doser", "Doser speed", "Back"};
  int haut = a.ligne < 2 ? 0 : a.ligne > NB_LIGNES - 3 ? NB_LIGNES - 5 : a.ligne - 2;
  bool regle = a.vue == Vue::REGLAGE;
  l.pave(8, 6 + (a.ligne - haut) * 40, 520, 38, OMBRE);
  for (int i = haut; i < haut + 5; i++) {
    char s[24] = ""; bool ici = i == a.ligne; int y = 16 + (i - haut) * 40; uint16_t f = ici ? OMBRE : 0;
    if (i == L_MODE) strcpy(s, a.r.avecDoseur ? "Doser" : a.r.auPoids ? "By weight" : "Manual");
    if (i == L_DOSE) { dixieme(s, sizeof s, a.r.dose / 10.f); strcat(s, " g"); }
    if (i == L_SUPPORT) strcpy(s, a.r.support ? "Fork" : "Tray");
    if (i == L_BALANCE) strcpy(s, a.b.pas > 0 ? "done" : "to do");
    if (i == L_SOURCE) strcpy(s, a.x.actif ? "Bluetooth" : "wired");
    if (i == L_VITESSE) strcpy(s, a.r.dLent != a.r.dVite ? "done" : "to do");
    if (i == L_APPAIRAGE) strcpy(s, a.r.appaire ? "paired" : "to do");
    if (i == L_TR_DOSEUR) snprintf(s, sizeof s, "%d rpm", a.r.trDoseur);
    l.texte(24, y, PETITE, ici ? BLANC : GRIS, NOMS[i], false, f);
    l.texte(512, y, PETITE, ici && regle ? AMBRE : ici ? BLANC : GRIS, s, true, f);
  }
  l.texte(24, 214, PETITE, AMBRE, t - a.tMessage < 4000 ? a.message : regle ? "Turn to set, press to confirm" : "");
}

inline void vueRecherche(const Appli &a, uint32_t t, Liste &l) {
  int n = a.liste.n + 2, haut = a.ligne > 4 ? a.ligne - 4 : 0;             // five lines at a time
  l.pave(8, 6 + (a.ligne - haut) * 40, 520, 38, OMBRE);
  for (int i = haut; i < n && i < haut + 5; i++) {
    char s[23]; snprintf(s, sizeof s, "%s", i == 0 ? "Wired scale" : i == n - 1 ? "Back" : a.liste.t[i - 1].nom);
    bool ici = i == a.ligne; l.texte(24, 16 + (i - haut) * 40, PETITE, ici ? BLANC : GRIS, s, false, ici ? OMBRE : 0);
  }
  bool mot = t - a.tMessage < 4000 && *a.message; l.texte(24, 214, PETITE, mot ? AMBRE : GRIS, mot ? a.message : "Searching for Bluetooth scales");
}

inline void vueGuide(const Appli &a, uint32_t t, Liste &l) {
  char s[44] = ""; const char *titre, *un, *deux = "";
  if (a.vue == Vue::BALANCE) {
    titre = a.r.support ? "Scale, fork" : "Scale, tray";
    if (a.etape) { snprintf(s, sizeof s, "Place %d g, then press", a.masse); un = s; deux = "Turn to change the mass"; } else un = "Empty the support, then press";
  } else if (a.vue == Vue::VITESSE) {
    static const char *const UN[] = {"Speed knob to its slowest stop", "Measuring the slowest speed", "Speed knob to its fastest stop", "Measuring the fastest speed", "Speed knob to the middle", "Screen looks for both speeds"};
    titre = a.etape ? "Grinder speed" : "Grinder speed, no beans inside"; un = UN[a.etape];
    deux = a.etape & 1 ? "Press to stop" : a.m.tourne() ? "Wait: the motor is stopping" : "Then press: the motor will run";
  } else { titre = "Doser"; un = "Hold the doser button for 3 s"; deux = "Searching"; }
  l.texte(24, 24, PETITE, GRIS, titre);
  l.texte(24, 84, PETITE, BLANC, un);
  l.texte(24, 124, PETITE, GRIS, deux);
  l.texte(24, 204, PETITE, t - a.tMessage < 4000 ? AMBRE : GRIS, t - a.tMessage < 4000 && *a.message ? a.message : "Long press: exit");
}

inline void compose(const Appli &a, uint32_t t, Liste &l) {
  l.n = 0;
  if (a.vue == Vue::PESEE) vuePesee(a, t, l); else if (a.vue == Vue::MENU || a.vue == Vue::REGLAGE) vueMenu(a, t, l); else if (a.vue == Vue::RECHERCHE) vueRecherche(a, t, l); else vueGuide(a, t, l);
}
