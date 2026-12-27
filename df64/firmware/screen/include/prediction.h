// Predicts the weight during grinding. No hardware needed, tested by test/logic.cpp.
#pragma once
#include <math.h>

// Kalman filter: grams fallen (g) and grams per turn (gpt), here one turn is one second of grinding: this grinder has a single speed.
// Speed is part of the model: when it changes, the predicted flow changes at once, without waiting for the scale.
// Vibration noise is measured while running: the stronger it is, the more the filter relies on speed.
struct Prevision {
  float g = 0, gpt = 0, bruit = 0;            // bruit: variance of one reading, g2
  bool parti = false, perdue = false;         // parti: coffee is falling; perdue: cup touched or scale silent

  void debut(float appris) { *this = Prevision(); gpt = gpt0 = appris; bruit = 0.04f; }
  float debit(float trs) const { return parti ? gpt * trs : 0; }      // g/s
  void avance(float trs, float dt) {
    if (!parti) return;
    float n = trs * dt, q = 0.08f * gpt0;
    g += gpt * n; gg += n * (2 * gr + n * rr) + .0005f * dt; gr += n * rr; rr += q * q * dt;
  }
  void pese(float v, float lisse, float dt) {
    if (perdue) return;
    if (!parti) {
      if (lisse > 3) { doute(dt); return; }                           // coffee never arrives all at once: a cup was placed or a hand touched it
      tDoute = 0;
      if (lisse > .5f) { parti = true; g = lisse; gg = .1f; gr = 0; rr = 0.16f * gpt0 * gpt0; }
      return;
    }
    float e = v - g, s = gg + bruit;
    if (e * e > 4 && e * e > 25 * s) { doute(dt); return; }
    tDoute = 0;
    float vu = e * e - gg; bruit += ((vu > .0009f ? vu : .0009f) - bruit) * fminf(1, dt * 0.4f);
    float a = gg / s, b = gr / s;
    g += a * e; gpt = fmaxf(0, gpt + b * e); rr -= b * gr; gr -= a * gr; gg -= a * gg;
  }

private:
  void doute(float dt) { if ((tDoute += dt) > 1) perdue = true; }
  float gpt0 = 0, gg = 0, gr = 0, rr = 0, tDoute = 0;
};
