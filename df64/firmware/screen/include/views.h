// What is shown, depending on the state of the application. The display is round: texts are centred and short.
#pragma once
#include <stdio.h>
#include "app.h"
#include "display.h"

constexpr uint16_t BLANC = rvb(0xF4F1EA), GRIS = rvb(0x9A968E), OMBRE = rvb(0x2B2A24), VERT = rvb(0x5FD38A), AMBRE = rvb(0xF2B04C), ROUGE = rvb(0xFF6B57);

inline void dixieme(char *s, size_t n, float v) { snprintf(s, n, "%.1f", v); if (!strcmp(s, "-0.0")) strcpy(s, "0.0"); }

inline void lignes(Liste &l, int y, uint16_t c, const char *e) {           // one line, or two if the text has ": " or is too long for the circle
  if (longueur(PETITE, e) <= 170) { l.centre(y, PETITE, c, e); return; }
  const char *q = e + strlen(e) / 2, *z = q; while (*z && *z != ' ') z++; while (q > e && *q != ' ') q--;
  if (const char *d = strstr(e, ": ")) q = d + 1; else if (*z && z - e - (int)strlen(e) / 2 < (int)strlen(e) / 2 - (q - e)) q = z;
  char s[44]; snprintf(s, sizeof s, "%.*s", (int)(q - e), e); l.centre(y, PETITE, c, s); l.centre(y + 21, PETITE, c, q + 1);
}

inline void vuePesee(const Appli &a, uint32_t t, Liste &l) {
  char s[44];
  bool la = a.b.presente(t), prete = la && a.b.pas > 0, dose = a.r.auPoids && prete;
  l.centre(24, PETITE, GRIS, a.r.support ? "Portafilter" : "Cup");
  if (prete && !a.b.sature) { if (float g = a.b.poids(); fabsf(g) < 99.95f) dixieme(s, sizeof s, g); else snprintf(s, sizeof s, "%.0f", g); }
  else strcpy(s, "--.-");
  l.centre(48, GRANDE, prete ? BLANC : GRIS, s);
  if (a.cycle == Cycle::POIDS) { l.pave(40, 124, 160, 4, OMBRE); int p = a.avancement() * 160; l.pave(40, 124, p > 160 ? 160 : p & ~1, 4, VERT); }
  uint32_t d = a.m.duree / 1000; snprintf(s, sizeof s, "%u:%02u", (unsigned)(d / 60 % 100), (unsigned)(d % 60));
  l.texte(204, 136, MOYENNE, a.m.tourne() ? BLANC : GRIS, s, true);
  if (a.r.auPoids) { dixieme(s, sizeof s, a.r.dose / 10.f); strcat(s, " g"); } else strcpy(s, "-");
  l.texte(36, 136, MOYENNE, dose ? AMBRE : GRIS, s);

  uint16_t c = GRIS; const char *e = "Ready";
  bool mot = t - a.tMessage < 4000 && *a.message;
  switch (a.m.etat) {
    case EtatMoulin::DEMARRE: e = "Starting"; c = AMBRE; break;
    case EtatMoulin::MARCHE: e = "Grinding"; c = VERT; if (mot) { e = a.message; c = AMBRE; } break;
    case EtatMoulin::FREINE: e = "Stopping"; c = AMBRE; break;
    case EtatMoulin::PANNE_DEPART: e = "No power: button in?"; c = ROUGE; break;
    case EtatMoulin::PANNE_ARRET: e = "Still on: use the button"; c = ROUGE; break;
    default:
      if (mot) { e = a.message; c = AMBRE; }
      else if (a.cycle == Cycle::PESE) e = "Weighing";
      else if (!a.m.vue(t)) { e = "No plug"; c = AMBRE; }
      else if (!la) e = "No scale";
      else if (!prete) e = "Scale: calibrate";
      else if (a.b.sature) { e = "Too heavy"; c = ROUGE; }
  }
  lignes(l, 172, c, e);
}

inline void rangee(Liste &l, int y, bool ici, const char *nom, const char *val) {
  uint16_t f = ici ? OMBRE : 0, c = ici ? BLANC : GRIS; if (ici) l.pave(28, y - 6, 184, 30, OMBRE);
  l.texte(34, y, PETITE, c, nom, false, f); if (*val) l.texte(206, y, PETITE, c, val, true, f);
}

inline void vueMenu(const Appli &a, uint32_t t, Liste &l) {
  static const char *const NOMS[NB_LIGNES] = {"Stop", "Weigh", "Scale", "Scale type", "Back"};
  int haut = a.ligne > 3 ? a.ligne - 3 : 0;                                // four lines at a time
  for (int i = haut; i < haut + 4; i++) {
    const char *s = i == L_MODE ? a.r.auPoids ? "at the dose" : "by hand" : i == L_SUPPORT ? a.r.support ? "portafilter" : "cup" : i == L_BALANCE ? a.b.pas > 0 ? "calibrated" : "calibrate" : i == L_SOURCE ? a.x.actif ? "Bluetooth" : "wired" : "";
    rangee(l, 60 + (i - haut) * 32, i == a.ligne, NOMS[i], s);
  }
  l.centre(24, PETITE, GRIS, "Menu");
  if (t - a.tMessage < 4000 && *a.message) l.centre(191, PETITE, AMBRE, a.message);
}

inline void vueRecherche(const Appli &a, uint32_t t, Liste &l) {
  int n = a.liste.n + 2, haut = a.ligne > 3 ? a.ligne - 3 : 0;
  for (int i = haut; i < n && i < haut + 4; i++) {
    char s[23]; snprintf(s, sizeof s, "%s", i == 0 ? "Wired scale" : i == n - 1 ? "Back" : a.liste.t[i - 1].nom);
    while (longueur(PETITE, s) > 170) s[strlen(s) - 1] = 0;
    rangee(l, 60 + (i - haut) * 32, i == a.ligne, s, "");
  }
  l.centre(24, PETITE, GRIS, "Scale type");
  bool mot = t - a.tMessage < 4000 && *a.message; l.centre(191, PETITE, mot ? AMBRE : GRIS, mot ? a.message : "Searching");
}

inline void vueBalance(const Appli &a, uint32_t t, Liste &l) {
  char s[24]; snprintf(s, sizeof s, "%d g", a.masse);
  l.centre(24, PETITE, GRIS, a.r.support ? "Portafilter" : "Cup");
  l.centre(64, PETITE, BLANC, a.etape ? "Place this mass:" : "Empty the scale,");
  if (a.etape) l.centre(96, MOYENNE, AMBRE, s);
  l.centre(a.etape ? 138 : 90, PETITE, BLANC, "then press");
  if (a.etape) l.centre(164, PETITE, GRIS, "Turn to change");
  bool mot = t - a.tMessage < 4000 && *a.message; l.centre(191, PETITE, mot ? AMBRE : GRIS, mot ? a.message : "Hold: exit");
}

inline void compose(const Appli &a, uint32_t t, Liste &l) {
  l.n = 0;
  if (a.vue == Vue::PESEE) vuePesee(a, t, l); else if (a.vue == Vue::MENU) vueMenu(a, t, l); else if (a.vue == Vue::RECHERCHE) vueRecherche(a, t, l); else vueBalance(a, t, l);
}
