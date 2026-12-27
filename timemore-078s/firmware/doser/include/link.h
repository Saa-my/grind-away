// Radio messages (ESP-NOW) between the grinder screen and the doser. Both sides use this same file.
#pragma once
#include <stdint.h>
#include <string.h>

constexpr uint8_t LIAISON_VERSION = 1, LIAISON_CANAL = 1;   // if the screen also uses Wi-Fi, both must share this channel
// To start: ARRET (stop) once, then MARCHE (run) every 500 ms. To restart after any stop: ARRET first.
constexpr uint32_t LIAISON_PERDUE_MS = 2000;                // with no news from the screen, the doser stops

enum class Type : uint8_t { APPAIRAGE = 1, MARCHE = 2, ARRET = 3, ETAT = 4 };

struct __attribute__((packed)) Ordre {      // screen to doser
  uint8_t signe[2] = {'D', 'S'};
  uint8_t version = LIAISON_VERSION;
  Type type = Type::ARRET;
  uint8_t tr_min = 0;                       // 5 to 25
  uint16_t dose_dixiemes = 0;               // stop after this many tenths of a turn, 0 = no limit
};

struct __attribute__((packed)) Compte {     // doser to screen, 5 times per second
  uint8_t signe[2] = {'D', 'S'};
  uint8_t version = LIAISON_VERSION;
  Type type = Type::ETAT;
  uint8_t etat = 0;                         // enum Etat in doser.h
  uint8_t consigne = 0, mesure = 0;         // tr/min
  uint16_t dixiemes = 0;                    // turns made since the start, in tenths
  uint16_t batterie_mv = 0;
};

inline bool lire(const uint8_t *d, int n, Ordre &o) {
  if (n != (int)sizeof(Ordre)) return false;
  memcpy(&o, d, sizeof o);
  return o.signe[0] == 'D' && o.signe[1] == 'S' && o.version == LIAISON_VERSION &&
         (o.type == Type::APPAIRAGE || o.type == Type::MARCHE || o.type == Type::ARRET);
}
inline bool lire(const uint8_t *d, int n, Compte &c) {
  if (n != (int)sizeof(Compte)) return false;
  memcpy(&c, d, sizeof c);
  return c.signe[0] == 'D' && c.signe[1] == 'S' && c.version == LIAISON_VERSION && c.type == Type::ETAT;
}
