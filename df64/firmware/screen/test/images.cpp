// Writes each screen as a PPM image. Checks that nothing falls outside the round glass and that partial drawing equals full drawing.
#include <cassert>
#include <cstdio>
#include <vector>
#include "views.h"
static std::vector<uint16_t> vue(LARGEUR * HAUTEUR), entier(LARGEUR * HAUTEUR); static Liste avant; static uint16_t tampon[LARGEUR * HAUTEUR];
static void montre(const Appli &a, uint32_t t, const char *nom = nullptr) {
  static Liste l; compose(a, t, l); Rect z[24]; int n = difference(avant, l, z);
  for (int i = 0; i < n; i++) { Rect b = z[i]; peins(l, b, tampon); int w = b.x1 - b.x0; for (int j = b.y0; j < b.y1; j++) memcpy(&vue[j * LARGEUR + b.x0], tampon + (j - b.y0) * w, w * 2); }
  avant = l; peins(l, {0, 0, LARGEUR, HAUTEUR}, entier.data()); assert(vue == entier);
  for (int y = 0; y < HAUTEUR; y++) for (int x = 0; x < LARGEUR; x++) if (float u = x - 119.5f, v = y - 119.5f; vue[y * LARGEUR + x] && u * u + v * v > 116 * 116) { printf("outside the circle: %s at %d %d\n", nom ? nom : a.message, x, y); assert(false); }
  if (!nom) return;
  char s[80]; snprintf(s, sizeof s, "/tmp/df64_%s.ppm", nom); FILE *f = fopen(s, "wb"); fprintf(f, "P6 %d %d 255\n", LARGEUR, HAUTEUR);
  for (uint16_t p : vue) { p = p << 8 | p >> 8; uint8_t c[3] = {(uint8_t)((p >> 11) * 255 / 31), (uint8_t)((p >> 5 & 63) * 255 / 63), (uint8_t)((p & 31) * 255 / 31)}; fwrite(c, 1, 3, f); }
  fclose(f);
}
int main() {
  Appli a; uint32_t t = 100000; montre(a, t, "no_plug"); auto prise = [&] { a.m.recoit(false, 0, t); };
  a.b.pas = .001f; auto pese = [&](float g) { for (int i = 0; i < 45; i++) a.b.mesure((int32_t)(g * 1000), t += 12, false); prise(); };
  pese(0); montre(a, t, "ready"); a.r.dose = 400; for (float g : {-128.4f, -88.8f, 188.f, 88.8f}) { pese(g); montre(a, t); } a.r.dose = 180; a.r.support = 1; montre(a, t); a.r.support = 0;
  a.m.etat = EtatMoulin::MARCHE; a.m.duree = 8000; a.cycle = Cycle::POIDS; pese(9.7f); a.p.g = 9.7f; a.m.etat = EtatMoulin::MARCHE; montre(a, t, "grinding"); a.cycle = Cycle::REPOS;
  for (auto e : {EtatMoulin::DEMARRE, EtatMoulin::FREINE, EtatMoulin::PANNE_DEPART, EtatMoulin::PANNE_ARRET}) { a.m.etat = e; montre(a, t, e == EtatMoulin::PANNE_ARRET ? "still_on" : nullptr); } a.m.etat = EtatMoulin::ARRET;
  for (const char *m : {"Stopped at the grinder", "Stopped by the plug", "Plug lost: use the button", "55 s: stopped", "No coffee falls", "No more beans", "No scale: press to stop", "Weight lost: press to stop", "Plug not ready", "No plug", "Tare", "Calibrated", "Wait: not steady", "No weight seen", "No scale"}) for (Vue v : {Vue::PESEE, Vue::MENU, Vue::BALANCE}) { a.vue = v; if (v != Vue::PESEE && strlen(m) > 16) continue; a.dit(m, t); montre(a, t); }
  t += 5000; pese(0); a.r.support = 1; a.vue = Vue::MENU; for (a.ligne = 0; a.ligne < NB_LIGNES; a.ligne++) montre(a, t, a.ligne ? nullptr : "menu"); a.ligne = 0; a.r.auPoids = false; a.b.pas = 0; montre(a, t); a.r.auPoids = true; a.b.pas = .001f; a.r.support = 0;
  a.vue = Vue::BALANCE; montre(a, t); a.etape = 1; montre(a, t, "calibrate"); a.etape = 0;
  a.vue = Vue::RECHERCHE; montre(a, t, "search_empty"); uint8_t mac[6] = {}; for (const char *n : {"BOOKOO_SC 123456", "LUNAR-1A2B3C", "TIMEMORE_Dot", "Decent Scale", "WWWWWWWWWWWWWWWWWWWWWW LUNAR", "LUNAR WWWWWWWWWWWWWWW", "FELICITA", "AKU MINI SCALE", "Skale"}) { mac[0]++; a.liste.ajoute(n, 0, mac); }
  for (a.ligne = 0; a.ligne < a.liste.n + 2; a.ligne++) montre(a, t, a.ligne == 1 ? "search" : a.ligne == 6 ? "search_end" : nullptr); a.ligne = 0; a.x.actif = true; montre(a, t); a.vue = Vue::MENU; a.ligne = 4; montre(a, t, "menu_end"); a.dit("Not needed", t); montre(a, t);
  a.vue = Vue::PESEE; for (const char *m : {"Weight lost: stopped", "Restarting"}) { a.dit(m, t); montre(a, t); }
  puts("images: all inside the circle");
}
