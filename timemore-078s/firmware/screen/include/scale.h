// Weighing filter for HX711 (10 readings/s), NAU7802 (80 readings/s) or a Bluetooth scale (5 to 10 readings/s). No hardware needed.
#pragma once
#include <math.h>
#include <stdint.h>

struct Balance {
  static constexpr int N = 40;
  uint32_t muette = 500;                      // ms without a reading before the scale counts as absent
  int cadence = 80;                           // readings per second, 80 or 10
  float pas = 0;                              // grams per converter count, 0 = not calibrated
  float zero = 0, moyenne = 0;
  bool stable = false, sature = false;
  float brut = 0; uint32_t mesures = 0;       // last unfiltered reading, and the reading count

  void mesure(int32_t v, uint32_t t, bool suitZero) {
    if (!presente(t)) n = 0;                  // sensor is back: forget the old history
    const int plein = cadence < 80 ? 10 : N, court = cadence < 80 ? 3 : 8;   // 1 s or 0.5 s
    h[i] = v; i = (i + 1) % N; if (n < plein) n++;
    tVu = t; vu = true; brut = v; mesures++; sature = v > 8300000 || v < -8300000;
    double s = 0, r = 0; int32_t bas = v, haut = v;
    for (int k = 1; k <= n; k++) { int32_t x = h[(i - k + N) % N]; s += x; if (k <= court) r += x; bas = x < bas ? x : bas; haut = x > haut ? x : haut; }
    double recent = r / (n < court ? n : court); float g = pas > 0 ? pas : 1 / 1000.f;
    stable = n == plein && (haut - bas) * g < .5f && fabs(recent - s / n) * g < (cadence < 80 ? .15f : .05f);
    moyenne = stable ? s / n : recent;        // smooth at rest, fast when the load changes
    if (suitZero && stable && !zeroFait) tare();   // power-up: whatever is on the scale counts as zero
    if (suitZero && stable && fabsf(poids()) < .1f) { float e = moyenne - zero, m = .02f / cadence / g; zero += e > m ? m : e < -m ? -m : e; }   // thermal drift, 0.02 g/s at most
  }
  bool presente(uint32_t t) const { return vu && t - tVu < muette; }
  void perd() { vu = false; }                 // link cut: absent at once
  float poids() const { return (moyenne - zero) * pas; }
  void tare() { tare(moyenne); }
  void tare(float z) { zero = z; zeroFait = true; }
  bool etalonne(float masse) {                // after an empty tare, with a known mass on the scale
    float d = moyenne - zero;
    if (!stable || sature || d < masse * 100) return false;   // fewer than 100 counts per gram: load cell wired wrong or upside down
    pas = masse / d; return true;
  }

private:
  int32_t h[N] = {};
  int n = 0, i = 0;
  uint32_t tVu = 0;
  bool vu = false, zeroFait = false;
};
