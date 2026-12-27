// Bluetooth scales of the shops: names, services, commands and weight frames. No hardware here, everything is tested on the computer.
// The formats come from the makers' documents and from open projects, listed in docs/bluetooth-scales.md. No code was copied from them.
// A frame that is damaged, in ounces or out of range gives no weight. The program then sees a silent scale, which is the safe side.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// These numbers are saved in the settings: add new ones at the end, never change the order.
enum class Proto : uint8_t { AUCUN, BOOKOO, ACAIA, DECENT, DIFLUID, TIMEMORE_DOT, TIMEMORE_BASIC, TIMEMORE, VARIA, EUREKA, FELICITA, ECLAIR,
  BLACKCOFFEE, HIROIA, SKALE, SMARTCHEF, WEIGHMASTER, FUTULA, WEIGHMYBRU, DIY_PYTHON, DIY_RUST, NB };
constexpr int NB_PROTOS = (int)Proto::NB;

// --- names. The first line that fits wins, so the longer names come first.
enum class Ou : uint8_t { DEBUT, DEDANS, EXACT };                       // at the start, anywhere, at the start with the same capitals
struct Nom { const char *t; Ou ou; Proto p; };                          // t in small letters, except for EXACT
constexpr Nom NOMS_BLE[] = {
  {"bookoo_em", Ou::DEDANS, Proto::AUCUN},                              // a pressure gauge, not a scale
  {"bookoo", Ou::DEBUT, Proto::BOOKOO}, {"bkscale", Ou::DEBUT, Proto::BOOKOO},
  {"acaia", Ou::DEBUT, Proto::ACAIA}, {"lunar", Ou::DEBUT, Proto::ACAIA}, {"pearl", Ou::DEBUT, Proto::ACAIA}, {"pyxis", Ou::DEBUT, Proto::ACAIA},
  {"proch", Ou::DEBUT, Proto::ACAIA}, {"cinco", Ou::DEBUT, Proto::ACAIA}, {"umbra", Ou::DEBUT, Proto::ACAIA},
  {"decent", Ou::DEBUT, Proto::DECENT}, {"espressiscale", Ou::DEBUT, Proto::DECENT}, {"decenza", Ou::DEBUT, Proto::DECENT},
  {"microbalance", Ou::DEDANS, Proto::DIFLUID}, {"Mb", Ou::EXACT, Proto::DIFLUID},
  {"timemore scale", Ou::DEDANS, Proto::TIMEMORE}, {"basic3", Ou::DEDANS, Proto::TIMEMORE_BASIC}, {"basic 3", Ou::DEDANS, Proto::TIMEMORE_BASIC},
  {"timemore basic", Ou::DEDANS, Proto::TIMEMORE_BASIC}, {"timemore_basic", Ou::DEDANS, Proto::TIMEMORE_BASIC},
  {"timemore_dot", Ou::DEDANS, Proto::TIMEMORE_DOT}, {"timemore dot", Ou::DEDANS, Proto::TIMEMORE_DOT}, {"dot", Ou::DEBUT, Proto::TIMEMORE_DOT}, {"tes017", Ou::DEDANS, Proto::TIMEMORE_DOT},
  {"aku mini", Ou::DEDANS, Proto::VARIA}, {"varia aku", Ou::DEDANS, Proto::VARIA}, {"aku scale", Ou::DEDANS, Proto::VARIA},
  {"cfs-9002", Ou::DEBUT, Proto::EUREKA}, {"lsj-001", Ou::DEBUT, Proto::EUREKA}, {"eureka", Ou::DEBUT, Proto::EUREKA}, {"precisa", Ou::DEBUT, Proto::EUREKA}, {"solo barista", Ou::DEDANS, Proto::EUREKA},
  {"felicita", Ou::DEBUT, Proto::FELICITA}, {"ecompass", Ou::DEBUT, Proto::FELICITA}, {"eclair-", Ou::DEBUT, Proto::ECLAIR},
  {"blackcoffee", Ou::DEBUT, Proto::BLACKCOFFEE}, {"my_scale", Ou::DEBUT, Proto::BLACKCOFFEE}, {"hiroia", Ou::DEBUT, Proto::HIROIA}, {"skale", Ou::DEBUT, Proto::SKALE},
  {"smartchef", Ou::DEBUT, Proto::SMARTCHEF}, {"weighmaster", Ou::DEBUT, Proto::WEIGHMASTER}, {"mantabrew", Ou::DEBUT, Proto::WEIGHMASTER},
  {"lfsmart scale", Ou::DEBUT, Proto::FUTULA}, {"lefu", Ou::DEBUT, Proto::FUTULA}, {"weighmybru", Ou::DEBUT, Proto::WEIGHMYBRU},
  {"mpy-coffee", Ou::DEBUT, Proto::DIY_PYTHON}, {"coffee-scale", Ou::DEBUT, Proto::DIY_RUST},
};
constexpr int NB_NOMS = sizeof NOMS_BLE / sizeof *NOMS_BLE;

inline Proto protocole(const char *nom) {
  auto commence = [](const char *s, const char *t, bool exact) {
    for (; *t; s++, t++) if ((!exact && *s >= 'A' && *s <= 'Z' ? *s + 32 : *s) != *t) return false;
    return true; };
  for (const Nom &m : NOMS_BLE) for (const char *s = nom; *s; s++) {
    if (commence(s, m.t, m.ou == Ou::EXACT)) return m.p;
    if (m.ou != Ou::DEDANS) break;
  }
  return Proto::AUCUN;
}

// --- where to read and write. With several lines for one protocol, the first service found on the scale is used.
struct Gatt { Proto p; const char *service, *lit, *ecrit; bool umbra; };
constexpr Gatt GATTS[] = {
  {Proto::BOOKOO, "0FFE", "FF11", "FF12", false},
  {Proto::ACAIA, "1820", "2A80", "2A80", false},
  {Proto::ACAIA, "49535343-FE7D-4AE5-8FA9-9FAFD205E455", "49535343-1E4D-4BD9-BA61-23C647249616", "49535343-8841-43F4-A8D4-ECBE34729BB3", false},
  {Proto::ACAIA, "0000FE40-CC7A-482A-984A-7F2ED5B3E58F", "0000FE42-8E22-4541-9D4C-21EDAE82ED19", "0000FE41-8E22-4541-9D4C-21EDAE82ED19", true},
  {Proto::DECENT, "FFF0", "FFF4", "36F5", false},
  {Proto::DIFLUID, "00EE", "AA01", "AA01", false}, {Proto::DIFLUID, "00DD", "AA01", "AA01", false},
  {Proto::TIMEMORE_DOT, "FFF0", "FFF1", "FFF2", false}, {Proto::TIMEMORE_BASIC, "FFF0", "FFF1", "FFF2", false},
  {Proto::TIMEMORE, "181D", "2A9D", "553F4E49-BF21-4468-9C6C-0E4FB5B17697", false},
  {Proto::VARIA, "FFF0", "FFF1", "FFF2", false}, {Proto::EUREKA, "FFF0", "FFF1", "FFF2", false}, {Proto::FELICITA, "FFE0", "FFE1", "FFE1", false},
  {Proto::ECLAIR, "B905EAEA-2E63-0E04-7582-7913F10D8F81", "AD736C5F-BBC9-1F96-D304-CB5D5F41E160", "4F9A45BA-8E1B-4E07-E157-0814D393B968", false},
  {Proto::BLACKCOFFEE, "FFB0", "FFB2", "FFB1", false},
  {Proto::HIROIA, "06C31822-8682-4744-9211-FEBC93E3BECE", "06C31824-8682-4744-9211-FEBC93E3BECE", "06C31823-8682-4744-9211-FEBC93E3BECE", false},
  {Proto::SKALE, "FF08", "EF81", "EF80", false}, {Proto::SMARTCHEF, "FFF0", "FFF1", nullptr, false},
  {Proto::WEIGHMASTER, "FFF0", "FFF4", "FFF1", false}, {Proto::FUTULA, "FFF0", "FFF4", "FFF1", false},
  {Proto::WEIGHMYBRU, "6E400001-B5A3-F393-E0A9-E50E24DCCA9E", "6E400002-B5A3-F393-E0A9-E50E24DCCA9E", "6E400003-B5A3-F393-E0A9-E50E24DCCA9E", false},
  {Proto::DIY_PYTHON, "1815", "2A59", nullptr, false}, {Proto::DIY_RUST, "181D", "2A9D", nullptr, false},
};

// --- what the scale must receive: once after the connection, in this order, then every REPETE_MS for the lines marked repete.
// Only starts, grams and signs of life. The tare is always done by the program, so no tare command is ever sent.
constexpr uint32_t REPETE_MS = 2000;
struct Commande { Proto p; bool repete, surLecture; uint8_t n, d[20]; }; // surLecture: written to the characteristic that gives the weight
constexpr Commande COMMANDES[] = {
  {Proto::ACAIA, false, false, 20, {0xEF, 0xDD, 0x0B, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x68, 0x3B}},
  {Proto::ACAIA, true, false, 7, {0xEF, 0xDD, 0x00, 0x02, 0x00, 0x02, 0x00}},
  {Proto::ACAIA, true, false, 14, {0xEF, 0xDD, 0x0C, 0x09, 0x00, 0x01, 0x01, 0x02, 0x02, 0x05, 0x03, 0x04, 0x15, 0x06}},
  {Proto::ACAIA, true, false, 6, {0xEF, 0xDD, 0x06, 0x00, 0x00, 0x00}},
  {Proto::DECENT, false, false, 7, {0x03, 0x0A, 0x01, 0x01, 0x00, 0x01, 0x08}}, {Proto::DECENT, true, false, 7, {0x03, 0x0A, 0x03, 0xFF, 0xFF, 0x00, 0x0A}},
  {Proto::DIFLUID, false, false, 7, {0xDF, 0xDF, 0x01, 0x04, 0x01, 0x00, 0xC4}}, {Proto::DIFLUID, false, false, 7, {0xDF, 0xDF, 0x01, 0x00, 0x01, 0x01, 0xC1}},
  {Proto::DIFLUID, true, false, 6, {0xDF, 0xDF, 0x03, 0x05, 0x00, 0xC6}},
  {Proto::TIMEMORE_DOT, false, false, 9, {0xA5, 0x5A, 0x03, 0x06, 0x00, 0x01, 0x00, 0xE8, 0xA7}}, {Proto::TIMEMORE_DOT, false, false, 10, {0xA5, 0x5A, 0x03, 0x08, 0x00, 0x02, 0x01, 0x00, 0xEB, 0x31}},
  {Proto::TIMEMORE_BASIC, false, false, 9, {0xA5, 0x5A, 0x03, 0x06, 0x00, 0x01, 0x00, 0xE8, 0xA7}}, {Proto::TIMEMORE_BASIC, false, false, 10, {0xA5, 0x5A, 0x03, 0x08, 0x00, 0x02, 0x01, 0x00, 0xEB, 0x31}},
  {Proto::TIMEMORE, false, true, 2, {0x02, 0x00}}, {Proto::TIMEMORE, true, true, 1, {0x00}},
  {Proto::ECLAIR, true, false, 3, {0x43, 0x00, 0x00}},
  {Proto::SKALE, false, false, 1, {0xED}}, {Proto::SKALE, false, false, 1, {0xEC}}, {Proto::SKALE, false, false, 1, {0x03}},
  {Proto::FUTULA, false, false, 11, {0xFD, 0x00, 0x04, 0, 0, 0, 0, 0, 0, 0, 0xF9}},
};

// --- frames to grams
class Decodeur {
 public:
  static constexpr float MAXI = 5000;                                   // more than this is a damaged frame, not a weight
  void debut(Proto q, bool u = false) { p = q; umbra = u; onces = false; n = 0; }
  // One notification. True when it holds a weight, in grams; with several weights, the last one.
  bool lit(const uint8_t *d, size_t l, float &g) {
    float v = 0; bool ok = p == Proto::ACAIA || p == Proto::TIMEMORE_DOT || p == Proto::TIMEMORE_BASIC ? suite(d, l, v) : seule(d, l, v);
    if (!ok || !(fabsf(v) <= MAXI)) return false;
    g = v; return true;
  }

 private:
  Proto p = Proto::AUCUN; bool umbra = false, onces = false; uint8_t h[160]; size_t n = 0;

  static uint8_t ouX(const uint8_t *d, size_t a, size_t z) { uint8_t x = 0; while (a < z) x ^= d[a++]; return x; }
  static float be32(const uint8_t *d) { return (float)(int32_t)((uint32_t)d[0] << 24 | (uint32_t)d[1] << 16 | (uint32_t)d[2] << 8 | d[3]); }
  static float le32(const uint8_t *d) { return (float)(int32_t)((uint32_t)d[3] << 24 | (uint32_t)d[2] << 16 | (uint32_t)d[1] << 8 | d[0]); }
  static float be24(const uint8_t *d) { return (float)((uint32_t)d[0] << 16 | (uint32_t)d[1] << 8 | d[2]); }

  // Scales that send whole frames, one or several in a notification
  bool seule(const uint8_t *d, size_t l, float &g) {
    switch (p) {
      case Proto::BOOKOO: case Proto::WEIGHMYBRU:
        if (l != 20 || d[0] != 3 || d[1] != 0x0B || (d[6] != 0x2B && d[6] != 0x2D) || ouX(d, 0, 19) != d[19]) return false;
        g = be24(d + 7) / (d[6] == 0x2D ? -100 : 100); return true;
      case Proto::DECENT:
        if ((l != 7 && l != 10) || d[0] != 3 || (d[1] != 0xCE && d[1] != 0xCA) || (d[l - 1] && ouX(d, 0, l - 1) != d[l - 1])) return false;
        g = (int16_t)(d[2] << 8 | d[3]) / 10.f; return true;
      case Proto::DIFLUID: {
        if (l < 19 || d[0] != 0xDF || d[1] != 0xDF || d[2] != 3 || d[3] || d[4] < 13 || l < d[4] + 6u || d[17]) return false;       // d[17]: 0 for grams
        uint8_t s = 0; for (int i = 0; i < d[4] + 5; i++) s += d[i];
        if (s != d[d[4] + 5]) return false;
        g = be32(d + 5) / 10; return true; }
      case Proto::TIMEMORE: if (l != 9 || d[0] != 0x10) return false; g = le32(d + 5) / 10; return true;                               // the first number is the dripper
      case Proto::VARIA: {
        bool ok = false;
        for (size_t i = 0; i + 4 <= l && d[i] == 0xFA;) {
          size_t t = d[i + 2] + 4u; if (i + t > l) break;
          const uint8_t *m = d + i; i += t;
          if (m[1] == 1 && m[2] == 3 && ouX(m, 1, 6) == m[6]) { g = ((m[3] & 15) << 16 | m[4] << 8 | m[5]) / (m[3] & 16 ? -100.f : 100.f); ok = true; }
        }
        return ok; }
      case Proto::EUREKA: if (l != 11) return false; g = (d[8] << 8 | d[7]) / (d[6] ? -10.f : 10.f); return true;
      case Proto::FELICITA: {
        if (l != 18 || (d[2] != '+' && d[2] != '-') || (d[9] | 32) == 'o' || (d[10] | 32) == 'z') return false;
        int v = 0; for (int i = 3; i < 9; i++) { if (d[i] < '0' || d[i] > '9') return false; v = v * 10 + d[i] - '0'; }
        g = v / (d[2] == '-' ? -100.f : 100.f); return true; }
      case Proto::ECLAIR: if (l != 10 || d[0] != 0x57 || ouX(d, 1, 9) != d[9]) return false; g = le32(d + 1) / 1000; return true;
      case Proto::BLACKCOFFEE:
        if (l < 15) return false;
        g = ((uint32_t)(d[3] & 15) << 24 | (uint32_t)d[4] << 16 | (uint32_t)d[5] << 8 | d[6]) / (d[2] >> 4 == 8 || d[2] >> 4 == 12 ? -1000.f : 1000.f); return true;
      case Proto::HIROIA: if (l < 7 || d[0] > 8) return false; g = ((d[5] << 8 | d[4]) - (d[6] == 0xFF ? 65536 : 0)) / 10.f; return true;
      case Proto::SKALE: if (l < 3) return false; g = (int16_t)(d[2] << 8 | d[1]) / 10.f; return true;
      case Proto::SMARTCHEF: if (l < 9) return false; g = (d[5] << 8 | d[6]) / (d[3] > 10 ? -10.f : 10.f); return true;
      case Proto::WEIGHMASTER: if (l < 7 || d[0] != 1 || d[1] != 2) return false; g = be24(d + 4) / (d[3] & 16 ? -10 : 10); return true;
      case Proto::FUTULA: if (l < 9) return false; g = (d[4] << 8 | d[3]) / (d[5] ? -10.f : 10.f); return true;
      case Proto::DIY_PYTHON: if (l < 2) return false; g = (int16_t)(d[0] << 8 | d[1]) / 100.f; return true;
      case Proto::DIY_RUST: if (l < 4) return false; g = be32(d) / 100; return true;
      default: return false;
    }
  }

  // Scales that can cut a frame between two notifications: Acaia and Timemore with the A5 5A header
  bool suite(const uint8_t *d, size_t l, float &g) {
    bool ok = false;
    while (l) {
      size_t k = sizeof h - n; if (k > l) k = l;
      memcpy(h + n, d, k); n += k; d += k; l -= k;
      size_t i = 0;
      while (i < n) { size_t t = p == Proto::ACAIA ? acaia(h + i, n - i, g, ok) : timemore(h + i, n - i, g, ok); if (!t) break; i += t; }
      n -= i; memmove(h, h + i, n);
    }
    return ok;
  }
  // Both return the number of bytes used, or 0 to wait for the rest of the frame.
  size_t acaia(const uint8_t *d, size_t l, float &g, bool &ok) {
    if (d[0] != 0xEF || (l > 1 && d[1] != 0xDD)) return 1;
    if (l < 4) return 0;
    if (d[3] > 64 || !d[3]) return 2;
    size_t t = d[3] + 5u; if (l < t) return 0;
    uint8_t c[2] = {0, 0}; for (size_t i = 3; i < t - 2; i++) c[(i - 3) & 1] += d[i];
    if (c[0] != d[t - 2] || c[1] != d[t - 1]) return 2;
    if (d[2] == 8 && d[3] >= 3) onces = d[5] == 5;
    if (d[2] == 0x0C && d[3] >= 8 && d[4] == 5 && !onces) {
      const uint8_t *w = d + 5; if (w[4] < 1 || w[4] > 4) return t;
      float v = umbra ? w[2] << 8 | w[3] : w[2] << 16 | w[1] << 8 | w[0];
      for (int i = 0; i < w[4]; i++) v /= 10;
      g = w[5] & 2 ? -v : v; ok = true;
    }
    return t;
  }
  size_t timemore(const uint8_t *d, size_t l, float &g, bool &ok) {
    if (d[0] != 0xA5 || (l > 1 && d[1] != 0x5A)) return 1;
    if (l < 6) return 0;
    if (d[4] || d[5] > 64) return 2;
    size_t t = d[5] + 8u; if (l < t) return 0;
    uint16_t c = 0xFFFF; for (size_t i = 0; i < t - 2; i++) { c ^= d[i]; for (int b = 0; b < 8; b++) c = c & 1 ? c >> 1 ^ 0xA001 : c >> 1; }
    if ((d[t - 2] || d[t - 1]) && (d[t - 2] != c >> 8 || d[t - 1] != (c & 255))) return 2;                                             // the Dot leaves its checksum at zero
    if ((d[2] == 1 || d[2] == 2) && d[3] == 1 && d[5] >= 8) { g = be32(d + 6) / 10; ok = true; }
    return t;
  }
};
