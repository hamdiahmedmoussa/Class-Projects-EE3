/*
  VOLANT SIMULÉ (essai S0) : modèle de docs/calculs.md, § 6 à 10. Des ESTIMATIONS, pas des mesures.
*/
#pragma once
#include "banc.h"

struct VolantSimule {
  float w = 0;                             // rad/s
  float angle = 0;                         // en tours
  float busV = 24, busA = 0, sortieV = 12, sortieA = 0;
  bool reseau = true;
  float chargeW = 5;
};
constexpr float KE = 0.050f;
constexpr float couplePertes(float w) { return w > 0 ? 0.006f + 0.013f + 0.005f * (w / 314.16f) * (w / 314.16f) : 0; }

/** Avance de dt secondes. Renvoie true quand la marque passe devant le capteur. */
constexpr bool avancer(VolantSimule& v, float consigne, bool frein, float dt, float j) {
  float moteurA = 0, couple = -couplePertes(v.w);
  const float g = KE * v.w - 2.0f;                         // tension derrière le pont de diodes
  if (v.reseau && consigne > 0) {
    moteurA = (consigne / 100 * VITESSE_VIDE_MAX * 0.1047198f - v.w) * 0.4f;
    moteurA = moteurA < 0 ? 0 : moteurA > 6 ? 6 : moteurA;
    couple += KE * moteurA;
  }
  if (frein && g > 0) couple -= KE * g / 2.25f;            // résistance de 2,2 Ω et bobinages
  v.busV = v.reseau ? 23.5f : g > 0 ? g : 0;
  const float demande = v.chargeW + 2.5f;                  // charge et auxiliaires
  const bool tient = v.busV > 6;                           // limite du LTC3780
  v.sortieV = tient ? 12 : 0;
  v.sortieA = tient ? v.chargeW / 12 : 0;
  const float secoursA = tient ? demande / v.busV : 0;
  if (!v.reseau) couple -= KE * secoursA;
  v.busA = v.reseau ? secoursA + moteurA * KE * v.w / 23.5f + 0.1f * moteurA : 0;
  v.w += couple / j * dt;
  if (v.w < 0) v.w = 0;
  v.angle += v.w / 6.2831853f * dt;
  if (v.angle < 1) return false;
  v.angle -= 1;
  return true;
}
