// Drawing without hardware: a list of items, the difference from the previous list, and the drawing into a small buffer.
// Only the changed rectangles go to the display. RGB565 colours, already in the byte order of the SPI port.
#pragma once
#include <stdint.h>
#include <string.h>
#include "font.h"

constexpr int LARGEUR = 240, HAUTEUR = 240;
constexpr uint16_t rvb(uint32_t c) { uint16_t v = (c >> 8 & 0xF800) | (c >> 5 & 0x7E0) | (c >> 3 & 0x1F); return (uint16_t)(v << 8 | v >> 8); }
enum : uint8_t { GRANDE, MOYENNE, PETITE, PAVE };

struct Rect { int16_t x0, y0, x1, y1; };                    // x1 and y1 excluded
struct Element { Rect r; int16_t x, y; uint8_t police; uint16_t encre, fond; char t[44]; };

inline int lettre(const char *&s) {                          // UTF-8 on one or two bytes
  uint8_t a = *s++; return a < 0x80 || !*s ? a : (a & 0x1F) << 6 | (*s++ & 0x3F);
}
inline const Glyphe &glyphe(uint8_t p, int c) {
  const Glyphe *g = GLYPHES + POLICES[p].premier; int a = 0, z = POLICES[p].nombre - 1;
  while (a < z) { int m = (a + z) / 2; if (g[m].c < c) a = m + 1; else z = m; }
  return g[a];
}
inline int longueur(uint8_t p, const char *s) { int l = 0; while (*s) l += glyphe(p, lettre(s)).av; return l; }

inline bool coupe(Rect &a, const Rect &b) { if (b.x0 > a.x0) a.x0 = b.x0; if (b.y0 > a.y0) a.y0 = b.y0; if (b.x1 < a.x1) a.x1 = b.x1; if (b.y1 < a.y1) a.y1 = b.y1; return a.x0 < a.x1 && a.y0 < a.y1; }
inline void etend(Rect &a, const Rect &b) { if (b.x0 < a.x0) a.x0 = b.x0; if (b.y0 < a.y0) a.y0 = b.y0; if (b.x1 > a.x1) a.x1 = b.x1; if (b.y1 > a.y1) a.y1 = b.y1; }
inline Rect cadre(const Glyphe &g, int x, int y) { return {(int16_t)(x + g.dx), (int16_t)(y + g.dy), (int16_t)(x + g.dx + g.w), (int16_t)(y + g.dy + g.h)}; }

struct Liste {
  Element e[24]; int n = 0;
  void centre(int y, uint8_t p, uint16_t encre, const char *s, uint16_t fond = 0) { texte(LARGEUR / 2 - longueur(p, s) / 2, y, p, encre, s, false, fond); }
  void pave(int x, int y, int w, int h, uint16_t c) { if (n < 24 && w > 0) e[n++] = {{(int16_t)x, (int16_t)y, (int16_t)(x + w), (int16_t)(y + h)}, 0, 0, PAVE, c, 0, ""}; }
  // x = left edge, or right edge when droite is true; y = top of the digits
  void texte(int x, int y, uint8_t p, uint16_t encre, const char *s, bool droite = false, uint16_t fond = 0) {
    if (n == 24 || !*s) return;
    Element &a = e[n++]; memset(&a, 0, sizeof a); strncpy(a.t, s, sizeof a.t - 1); a.police = p; a.encre = encre; a.fond = fond;
    if (droite) x -= longueur(p, a.t);
    a.x = x; a.y = y; a.r = {LARGEUR, HAUTEUR, 0, 0};
    for (const char *q = a.t; *q;) { const Glyphe &g = glyphe(p, lettre(q)); etend(a.r, cadre(g, x, y)); x += g.av; }
  }
};

// Writes to z the rectangles to redraw, with even edges as the display requires. Returns their count.
inline int difference(const Liste &a, const Liste &b, Rect z[24]) {
  int n = 0;
  for (int i = 0; i < (a.n > b.n ? a.n : b.n); i++) {
    if (i < a.n && i < b.n && !memcmp(&a.e[i], &b.e[i], sizeof(Element))) continue;
    Rect r = i < b.n ? b.e[i].r : a.e[i].r;
    if (i < a.n && i < b.n) {
      const Element &p = a.e[i], &q = b.e[i];
      if (p.police == q.police && p.police != PAVE && p.encre == q.encre && p.fond == q.fond && p.x == q.x && p.y == q.y) {
        const char *s = p.t, *t = q.t; int x = p.x, u = x; r = {LARGEUR, HAUTEUR, 0, 0};       // only the letters that change
        while (*s || *t) {
          const Glyphe *g = *s ? &glyphe(p.police, lettre(s)) : nullptr, *h = *t ? &glyphe(q.police, lettre(t)) : nullptr;
          if (g != h || x != u) { if (g) etend(r, cadre(*g, x, p.y)); if (h) etend(r, cadre(*h, u, q.y)); }
          x += g ? g->av : 0; u += h ? h->av : 0;
        }
      } else etend(r, p.r);
    }
    if (!coupe(r, {0, 0, LARGEUR, HAUTEUR})) continue;
    r.x0 &= ~1; r.y0 &= ~1; r.x1 = (r.x1 + 1) & ~1; r.y1 = (r.y1 + 1) & ~1;
    z[n++] = r;
  }
  return n;
}

// Draws the part of the list that falls inside z; buffer of (width of z) x (height of z) pixels.
inline void peins(const Liste &l, const Rect &z, uint16_t *tampon) {
  int w = z.x1 - z.x0; memset(tampon, 0, (size_t)w * (z.y1 - z.y0) * 2);
  for (int i = 0; i < l.n; i++) {
    const Element &e = l.e[i]; Rect r = e.r;
    if (!coupe(r, z)) continue;
    if (e.police == PAVE) { for (int y = r.y0; y < r.y1; y++) { uint16_t *p = tampon + (y - z.y0) * w - z.x0; for (int x = r.x0; x < r.x1; x++) p[x] = e.encre; } continue; }
    uint16_t teinte[16];
    auto droit = [](uint16_t v) { return (uint16_t)(v << 8 | v >> 8); };
    int a = droit(e.fond), b = droit(e.encre);
    for (int k = 0; k < 16; k++) { auto m = [&](int d, int q) { int u = a >> d & q, v = b >> d & q; return (u + (v - u) * k / 15) << d; }; teinte[k] = droit((uint16_t)(m(11, 31) | m(5, 63) | m(0, 31))); }
    int x = e.x;
    for (const char *s = e.t; *s;) {
      const Glyphe &g = glyphe(e.police, lettre(s)); Rect c = cadre(g, x, e.y); int gx = c.x0, gy = c.y0; x += g.av;
      if (!coupe(c, z)) continue;
      for (int y = c.y0; y < c.y1; y++) {
        const uint8_t *d = POINTS + g.debut + (y - gy) * ((g.w + 1) / 2); uint16_t *p = tampon + (y - z.y0) * w - z.x0;
        for (int q = c.x0; q < c.x1; q++) { int k = q - gx, v = k & 1 ? d[k >> 1] & 15 : d[k >> 1] >> 4; if (v) p[q] = teinte[v]; }
      }
    }
  }
}
