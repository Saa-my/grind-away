// Computer test of the Bluetooth scale formats: names, weight frames, commands, damaged frames.
// "official" frames are copied from the maker's documents. The others are built from the formats listed in docs/bluetooth-scales.md.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <vector>
#include "ble_scales.h"

using Octets = std::vector<uint8_t>;
static bool pese(Decodeur &d, const Octets &o, float &g) { return d.lit(o.data(), o.size(), g); }
static void vaut(Proto p, const Octets &o, float attendu, bool umbra = false) {
  Decodeur d; d.debut(p, umbra); float g = -999; bool ok = pese(d, o, g);
  if (!ok || fabsf(g - attendu) > .006f) { printf("protocol %d: read %d, %.3f g instead of %.3f g\n", (int)p, ok, g, attendu); assert(false); }
}
static void refuse(Proto p, const Octets &o) { Decodeur d; d.debut(p); float g; if (pese(d, o, g)) { printf("protocol %d: bad frame read as %.3f g\n", (int)p, g); assert(false); } }
static Octets avecXor(Octets o, size_t de = 0) { uint8_t x = 0; for (size_t i = de; i < o.size(); i++) x ^= o[i]; o.push_back(x); return o; }
static Octets bookoo(int centiemes) { int a = abs(centiemes); return avecXor({3, 0x0B, 0, 0, 0, 1, (uint8_t)(centiemes < 0 ? 0x2D : 0x2B), (uint8_t)(a >> 16), (uint8_t)(a >> 8), (uint8_t)a, 0x2B, 0, 0, 80, 0, 0, 0, 0, 0}); }
static Octets acaia(uint8_t type, Octets charge) {
  uint8_t c[2] = {0, 0}; charge.insert(charge.begin(), (uint8_t)(charge.size() + 1)); for (size_t i = 0; i < charge.size(); i++) c[i & 1] += charge[i];
  Octets o = {0xEF, 0xDD, type}; o.insert(o.end(), charge.begin(), charge.end()); o.push_back(c[0]); o.push_back(c[1]); return o;
}

int main() {
  // names
  struct { const char *nom; Proto p; } noms[] = {
    {"BOOKOO_SC 1234", Proto::BOOKOO}, {"BOOKOO_SC_U 1234", Proto::BOOKOO}, {"BOOKOO_EM 1234", Proto::AUCUN}, {"LUNAR-1A2B3C", Proto::ACAIA}, {"PEARLS-1234", Proto::ACAIA}, {"PYXIS-12", Proto::ACAIA},
    {"UMBRA-12", Proto::ACAIA}, {"Decent Scale", Proto::DECENT}, {"EspressiScale", Proto::DECENT}, {"Microbalance", Proto::DIFLUID}, {"Microbalance Ti", Proto::DIFLUID}, {"TIMEMORE DOT", Proto::TIMEMORE_DOT},
    {"TIMEMORE_Dot", Proto::TIMEMORE_DOT}, {"Mb Ti", Proto::DIFLUID}, {"TES017", Proto::TIMEMORE_DOT}, {"Timemore Basic3", Proto::TIMEMORE_BASIC}, {"Timemore Scale", Proto::TIMEMORE}, {"AKU MINI SCALE", Proto::VARIA}, {"CFS-9002", Proto::EUREKA}, {"LSJ-001", Proto::EUREKA},
    {"FELICITA", Proto::FELICITA}, {"ECLAIR-AB12", Proto::ECLAIR}, {"BLACKCOFFEE", Proto::BLACKCOFFEE}, {"MY_SCALE", Proto::BLACKCOFFEE}, {"HIROIA JIMMY", Proto::HIROIA}, {"Skale", Proto::SKALE},
    {"smartchef", Proto::SMARTCHEF}, {"WeighMaster", Proto::WEIGHMASTER}, {"Mantabrew ECS-02", Proto::WEIGHMASTER}, {"LFSmart Scale", Proto::FUTULA}, {"WeighMyBru", Proto::WEIGHMYBRU},
    {"mpy-coffee", Proto::DIY_PYTHON}, {"coffee-scale", Proto::DIY_RUST}, {"", Proto::AUCUN}, {"JBL Flip 5", Proto::AUCUN}, {"Echo Dot-3AB", Proto::AUCUN}, {"MB Air", Proto::AUCUN}, {"My Lunar lamp", Proto::AUCUN}};
  for (auto &n : noms) if (protocole(n.nom) != n.p) { printf("name %s: protocol %d instead of %d\n", n.nom, (int)protocole(n.nom), (int)n.p); assert(false); }

  // weights
  vaut(Proto::BOOKOO, bookoo(1805), 18.05f); vaut(Proto::BOOKOO, bookoo(-1234), -12.34f); vaut(Proto::BOOKOO, bookoo(70000), 700); vaut(Proto::WEIGHMYBRU, bookoo(1805), 18.05f);
  { Octets o = bookoo(1805); o[19] ^= 1; refuse(Proto::BOOKOO, o); o = bookoo(1805); o.pop_back(); refuse(Proto::BOOKOO, o); o = bookoo(1805); o[1] = 0x0A; refuse(Proto::BOOKOO, o); }
  vaut(Proto::DIFLUID, {0xDF, 0xDF, 3, 0, 0x0D, 0, 0, 2, 0xF8, 0, 0, 0, 0, 0, 0x0A, 0x27, 0xB0, 0, 0xA9}, 76);                                                                // official
  refuse(Proto::DIFLUID, {0xDF, 0xDF, 1, 0, 1, 1, 0xC1}); refuse(Proto::DIFLUID, {0xDF, 0xDF, 3, 5, 8, 5, 0x64, 1, 0, 0, 0, 0, 0, 0x38});                                       // official: a setting, the battery
  refuse(Proto::DIFLUID, {0xDF, 0xDF, 3, 0, 0x0D, 0, 0, 2, 0xF8, 0, 0, 0, 0, 0, 0x0A, 0x27, 0xB0, 1, 0xAA});                                                                    // ounces
  vaut(Proto::ACAIA, acaia(0x0C, {5, 0x0D, 7, 0, 0, 2, 0}), 18.05f); vaut(Proto::ACAIA, acaia(0x0C, {5, 0xB4, 0, 0, 0, 1, 2}), -18); vaut(Proto::ACAIA, acaia(0x0C, {5, 0, 0, 7, 0x0D, 2, 0}), 18.05f, true);
  refuse(Proto::ACAIA, acaia(0x0C, {6, 0x0D, 7, 0, 0, 2, 0})); refuse(Proto::ACAIA, acaia(0x0C, {5, 0x0D, 7, 0, 0, 9, 0}));
  { Octets o = acaia(0x0C, {5, 0x0D, 7, 0, 0, 2, 0}); o[5] ^= 4; refuse(Proto::ACAIA, o); }
  { Decodeur d; d.debut(Proto::ACAIA); float g = 0; Octets o = acaia(0x0C, {5, 0x0D, 7, 0, 0, 2, 0});                                                                             // cut in two notifications, with bytes in front
    assert(!pese(d, {1, 2, 0xEF, 0xDD, 0x0C}, g)); assert(pese(d, Octets(o.begin() + 3, o.end()), g) && fabsf(g - 18.05f) < .01f);
    assert(!pese(d, {0xEF, 0xDD, 0x0C}, g)); d.debut(Proto::ACAIA); assert(!pese(d, Octets(o.begin() + 3, o.end()), g));                                                         // half a frame does not survive a disconnection
    assert(!pese(d, acaia(8, {0x50, 5, 0, 0, 0, 0}), g) && !pese(d, o, g)); assert(!pese(d, acaia(8, {0x50, 2, 0, 0, 0, 0}), g) && pese(d, o, g)); }                             // set to ounces, then to grams
  vaut(Proto::DECENT, avecXor({3, 0xCE, 0, 180, 0, 0}), 18); vaut(Proto::DECENT, avecXor({3, 0xCA, 0xFF, 0x4C, 0, 0}), -18); vaut(Proto::DECENT, avecXor({3, 0xCE, 0, 180, 0, 0, 0, 0, 0}), 18);
  refuse(Proto::DECENT, {3, 0xCE, 0, 180, 0, 0, 0x11}); refuse(Proto::DECENT, avecXor({3, 0x0A, 0, 0, 80, 0}));
  for (Proto p : {Proto::TIMEMORE_DOT, Proto::TIMEMORE_BASIC}) {
    vaut(p, {0xA5, 0x5A, 1, 1, 0, 9, 0, 0, 0, 180, 0, 0, 0, 0, 0, 0, 0}, 18); vaut(p, {0xA5, 0x5A, 1, 1, 0, 9, 0xFF, 0xFF, 0xFF, 0x4C, 0, 0, 0, 0, 0, 0, 0}, -18); refuse(p, {0xA5, 0x5A, 1, 5, 0, 2, 3, 0x40, 0, 0});
    Decodeur d; d.debut(p); float g = 0; assert(!pese(d, {0xA5}, g) && !pese(d, {0x5A, 1, 1, 0, 9, 0, 0, 0}, g) && pese(d, {180, 0, 0, 0, 0, 0, 0, 0}, g) && fabsf(g - 18) < .01f); }
  vaut(Proto::TIMEMORE, {0x10, 0, 0, 0, 0, 180, 0, 0, 0}, 18); vaut(Proto::TIMEMORE, {0x10, 0, 0, 0, 0, 0x4C, 0xFF, 0xFF, 0xFF}, -18); refuse(Proto::TIMEMORE, {0x11, 0, 0, 0, 0, 180, 0, 0, 0});
  vaut(Proto::VARIA, {0xFA, 1, 3, 0, 7, 0x0D, 1 ^ 3 ^ 7 ^ 0x0D}, 18.05f); vaut(Proto::VARIA, {0xFA, 1, 3, 0x10, 7, 0x0D, 1 ^ 3 ^ 0x10 ^ 7 ^ 0x0D}, -18.05f);
  vaut(Proto::VARIA, {0xFA, 0x85, 1, 80, 0x85 ^ 1 ^ 80, 0xFA, 1, 3, 0, 7, 0x0D, 1 ^ 3 ^ 7 ^ 0x0D}, 18.05f); refuse(Proto::VARIA, {0xFA, 1, 3, 0, 7, 0x0D, 0});
  vaut(Proto::EUREKA, {0xAA, 9, 0x41, 0, 0, 0, 0, 180, 0, 0, 0}, 18); vaut(Proto::EUREKA, {0xAA, 9, 0x41, 0, 0, 0, 1, 180, 0, 0, 0}, -18); refuse(Proto::EUREKA, {0xAA, 9, 0x41, 0, 0, 0, 0, 180, 0, 0});
  vaut(Proto::FELICITA, {1, 2, '+', '0', '0', '1', '8', '0', '5', ' ', 'g', 0, 0, 0, 0, 143, 0, 0}, 18.05f); vaut(Proto::FELICITA, {1, 2, '-', '0', '0', '1', '8', '0', '5', ' ', 'g', 0, 0, 0, 0, 143, 0, 0}, -18.05f);
  refuse(Proto::FELICITA, {1, 2, '+', '0', '0', 'x', '8', '0', '5', ' ', 'g', 0, 0, 0, 0, 143, 0, 0}); refuse(Proto::FELICITA, {1, 2, '+', '0', '0', '0', '0', '6', '4', 'o', 'z', 0, 0, 0, 0, 143, 0, 0});
  { Octets c = avecXor({0x57, 0xDC, 5, 0, 0, 0x88, 0x13, 0, 0}, 1); vaut(Proto::ECLAIR, c, 1.5f); c[9] ^= 1; refuse(Proto::ECLAIR, c); refuse(Proto::ECLAIR, {0x57, 1}); }
  vaut(Proto::BLACKCOFFEE, {0, 0, 0, 0, 0, 0x46, 0x82, 0, 0, 0, 0, 0, 0, 0, 0}, 18.05f); vaut(Proto::BLACKCOFFEE, {0, 0, 0x81, 0, 0, 0x46, 0x82, 0, 0, 0, 0, 0, 0, 0, 0}, -18.05f);
  vaut(Proto::HIROIA, {1, 0, 0, 0, 180, 0, 0}, 18); vaut(Proto::HIROIA, {1, 0, 0, 0, 0x4C, 0xFF, 0xFF}, -18); refuse(Proto::HIROIA, {9, 0, 0, 0, 180, 0, 0});                      // mode above 8: ounces
  vaut(Proto::SKALE, {0, 180, 0, 0}, 18); vaut(Proto::SKALE, {0, 0x4C, 0xFF, 0}, -18); vaut(Proto::SMARTCHEF, {0, 0, 0, 0, 0, 0, 180, 0, 0}, 18); vaut(Proto::SMARTCHEF, {0, 0, 0, 11, 0, 0, 180, 0, 0}, -18);
  vaut(Proto::WEIGHMASTER, {1, 2, 0, 0x80, 0, 0, 180}, 18); vaut(Proto::WEIGHMASTER, {1, 2, 0, 0x90, 0, 0, 180}, -18); refuse(Proto::WEIGHMASTER, {1, 3, 0, 0x80, 0, 0, 180});
  vaut(Proto::FUTULA, {0, 0, 0, 180, 0, 0, 0, 0, 0}, 18); vaut(Proto::FUTULA, {0, 0, 0, 180, 0, 1, 0, 0, 0}, -18);
  vaut(Proto::DIY_PYTHON, {7, 0x0D}, 18.05f); vaut(Proto::DIY_PYTHON, {0xF8, 0xF3}, -18.05f); vaut(Proto::DIY_RUST, {0, 0, 7, 0x0D}, 18.05f);
  refuse(Proto::DIY_RUST, {0x7F, 0, 0, 0}); refuse(Proto::ECLAIR, avecXor({0x57, 0, 0, 0, 0x80, 0, 0, 0, 0}, 1));                                                                    // not a weight a kitchen scale can show

  // each protocol has somewhere to read, and each command respects its own format
  for (int k = 1; k < NB_PROTOS; k++) { bool lu = false; for (const Gatt &g : GATTS) lu |= (int)g.p == k; assert(lu); }
  int nBat = 0; for (const Commande &c : COMMANDES) {
    assert(c.n && c.n <= sizeof c.d); bool ecrit = false; for (const Gatt &g : GATTS) ecrit |= g.p == c.p && (c.surLecture || g.ecrit); assert(ecrit); nBat += c.repete;
    uint8_t s = 0, x = 0; for (int i = 0; i < c.n - 1; i++) { s += c.d[i]; x ^= c.d[i]; }
    if (c.p == Proto::DIFLUID) assert(c.d[4] == c.n - 6 && s == c.d[c.n - 1]);
    if (c.p == Proto::DECENT) assert(x == c.d[c.n - 1]);
    if (c.p == Proto::ACAIA) { uint8_t q[2] = {0, 0}; for (int i = 3; i < c.n - 2; i++) q[(i - 3) & 1] += c.d[i]; assert(q[0] == c.d[c.n - 2] && q[1] == c.d[c.n - 1]); }
    if (c.p == Proto::TIMEMORE_DOT || c.p == Proto::TIMEMORE_BASIC) { uint16_t r = 0xFFFF; for (int i = 0; i < c.n - 2; i++) { r ^= c.d[i]; for (int b = 0; b < 8; b++) r = r & 1 ? r >> 1 ^ 0xA001 : r >> 1; } assert(c.d[5] == c.n - 8 && r >> 8 == c.d[c.n - 2] && (r & 255) == c.d[c.n - 1]); }
  }
  assert(nBat >= 5);

  // any bytes, in any order: never a crash, never an impossible weight
  srand(1); const uint8_t DEBUTS[][3] = {{3, 0x0B, 0}, {0xEF, 0xDD, 0x0C}, {0xA5, 0x5A, 1}, {0xDF, 0xDF, 3}, {0xFA, 1, 3}, {0x57, 0, 0}, {3, 0xCE, 0}};
  for (int k = 0; k < NB_PROTOS + 2; k++) { Decodeur d; d.debut((Proto)k, k & 1); for (int j = 0; j < 60000; j++) { Octets o(rand() % 65); for (auto &x : o) x = rand(); if (o.size() > 3 && j & 1) memcpy(o.data(), DEBUTS[rand() % 7], 3); float g = 0; if (pese(d, o, g)) assert(fabsf(g) <= Decodeur::MAXI); } }
  printf("scales: all good, %d protocols, %d names\n", NB_PROTOS - 1, NB_NOMS);
}
