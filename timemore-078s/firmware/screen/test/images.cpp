// Writes each screen as a PPM image and checks that partial drawing gives the same image as full drawing.
#include <cassert>
#include <cstdio>
#include <vector>
#include "views.h"
using Image = std::vector<uint16_t>;
static Image vue(LARGEUR * HAUTEUR), entier(LARGEUR * HAUTEUR); static Liste avant; static long octets = 0, images = 0; static uint16_t tampon[LARGEUR * 20];
static void montre(const Appli &a, uint32_t t, const char *nom = nullptr) {
  static Liste l; compose(a, t, l); Rect z[24]; int n = difference(avant, l, z); images++;
  for (int i = 0; i < n; i++) for (int y = z[i].y0; y < z[i].y1; y += 20) {
    Rect b = z[i]; b.y0 = y; if (b.y1 > y + 20) b.y1 = y + 20; assert(!(b.x0 & 1 || b.x1 & 1 || b.y0 & 1 || b.y1 & 1));
    peins(l, b, tampon); int w = b.x1 - b.x0; octets += w * (b.y1 - b.y0) * 2; for (int j = b.y0; j < b.y1; j++) memcpy(&vue[j * LARGEUR + b.x0], tampon + (j - b.y0) * w, w * 2);
  }
  avant = l; peins(l, {0, 0, LARGEUR, HAUTEUR}, entier.data()); assert(vue == entier);
  if (!nom) return;
  char s[80]; snprintf(s, sizeof s, "/tmp/screen_%s.ppm", nom); FILE *f = fopen(s, "wb"); fprintf(f, "P6 %d %d 255\n", LARGEUR, HAUTEUR);
  for (uint16_t p : vue) { p = p << 8 | p >> 8; uint8_t c[3] = {(uint8_t)((p >> 11) * 255 / 31), (uint8_t)((p >> 5 & 63) * 255 / 63), (uint8_t)((p & 31) * 255 / 31)}; fwrite(c, 1, 3, f); }
  fclose(f);
}
int main() {
  Appli a; uint32_t t = 100000; montre(a, t, "absente");
  a.b.pas = .001f; auto pese = [&](float g) { for (int i = 0; i < 45; i++) a.b.mesure((int32_t)(g * 1000), t += 12, false); };
  pese(0); montre(a, t, "pret"); pese(18.2f); a.m.duree = 12000; montre(a, t, "poids"); pese(-128.4f); montre(a, t);
  a.m.etat = EtatMoulin::MARCHE; a.m.hz = 440; a.m.impTour = 24; a.m.hzVite = 560; a.m.dLent = .2f; a.m.dVite = .75f; a.r.avecDoseur = a.r.appaire = true; a.cycle = Cycle::DOSE; a.compte.dixiemes = 70; a.compteVu = true; a.tCompte = t; pese(9.7f); a.tCompte = t; montre(a, t, "dose");
  octets = images = 0; for (int i = 0; i < 100; i++) { pese(9.7f + i * .13f); a.tCompte = t; a.m.duree += 540; montre(a, t); }
  printf("grinding: %ld bytes per image on average, full screen %d (%.1f times less)\n", octets / images, LARGEUR * HAUTEUR * 2, LARGEUR * HAUTEUR * 2. * images / octets);
  a.m.etat = EtatMoulin::PANNE_DEPART; a.m.hz = 0; a.cycle = Cycle::REPOS; montre(a, t, "panne"); a.m.etat = EtatMoulin::ARRET;
  for (const char *m : {"No doser: press its button", "Grinder slowed: dose stopped", "No rotation: use the red button", "Still running: use the red button", "Doser battery empty", "No scale: stop by hand", "Weight disturbed: dosing by turns", "Weight disturbed: stop by hand", "No more beans", "Red button: stop by hand", "Calibrate speed first", "Too fast: calibrate speed again", "No doser: stop by hand", "Tap the knocker", "Weight lost: stopped", "Restarting"}) { printf("%d ", longueur(PETITE, m)); assert(longueur(PETITE, m) < 430); }   // does not touch the dose on the right
  a.vue = Vue::MENU; montre(a, t, "menu"); a.ligne = L_TR_DOSEUR; a.vue = Vue::REGLAGE; montre(a, t, "reglage");
  a.vue = Vue::BALANCE; a.etape = 1; montre(a, t, "balance"); a.vue = Vue::VITESSE; a.etape = 0; montre(a, t, "vitesse"); a.dit("Speed calibrated", t); montre(a, t); for (a.etape = 1; a.etape < 6; a.etape++) { char n[12]; snprintf(n, sizeof n, "vitesse%d", a.etape); montre(a, t += 5000, n); } a.vue = Vue::APPAIRAGE; montre(a, t += 5000, "appairage"); a.vue = Vue::PESEE; montre(a, t);
  a.vue = Vue::RECHERCHE; a.ligne = a.etape = 0; montre(a, t, "recherche_vide"); uint8_t mac[6] = {}; for (const char *n : {"BOOKOO_SC 123456", "LUNAR-1A2B3C", "TIMEMORE_Dot", "Decent Scale", "LUNAR WWWWWWWWWWWWWWWW", "FELICITA", "AKU MINI SCALE", "Skale"}) { mac[0]++; a.liste.ajoute(n, 0, mac); }
  assert(a.liste.n == 8); for (a.ligne = 0; a.ligne < a.liste.n + 2; a.ligne++) montre(a, t, a.ligne == 1 ? "recherche" : nullptr);
  a.x.actif = true; a.vue = Vue::MENU; for (a.ligne = 0; a.ligne < NB_LIGNES; a.ligne++) montre(a, t, a.ligne == L_SOURCE ? "menu_source" : nullptr); a.ligne = 0; a.vue = Vue::PESEE; a.dit("Weight lost: stopped", t); montre(a, t);
}
