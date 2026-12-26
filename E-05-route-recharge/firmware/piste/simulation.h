/*
  VÉHICULE SIMULÉ (essai S0) : valeurs estimées de docs/calculs.md, § 8 et 11 (cas prudent, k × 0,85).
*/
#pragma once
#include "route.h"

/** Puissance reçue (W) quand le récepteur est à x mètres du centre de la bobine allumée. */
constexpr float puissanceSimulee(float x) {
  constexpr float P[] = {4.5f, 3.4f, 1.4f, 0.3f, 0, 0};    // tous les 10 mm
  const float d = (x < 0 ? -x : x) * 100;
  if (d >= 5) return 0;
  const int i = (int)d;
  return P[i] + (P[i + 1] - P[i]) * (d - i);
}

struct VehiculeSimule {
  float position = -1;                     // du récepteur ; bobine n à n × 80 mm ; −1 = pas sur la piste
  float vitesse = 0;
  float supercondV = 3.5f;
  float energieJ = 0, puissanceW = 0;
};
/** Avance de dt. Renvoie le capteur franchi par l'aimant (40 mm devant), 0 sinon. */
constexpr int avancer(VehiculeSimule& v, int bobine, float dt) {
  const float avant = v.position + PAS_M / 2;
  v.position += v.vitesse * dt;
  const float apres = v.position + PAS_M / 2;
  v.puissanceW = bobine ? puissanceSimulee(v.position - bobine * PAS_M) : 0;
  v.energieJ += v.puissanceW * dt;
  const float consommee = v.vitesse > 0 ? 1.9f : 0.4f;
  v.supercondV += (v.puissanceW * 0.85f - consommee) * dt / (12.5f * v.supercondV);
  for (int n = 1; n <= NB_BOBINES; n++) if (avant < n * PAS_M && apres >= n * PAS_M) return n;
  return 0;
}
/** Puissance prise au bus : pertes fixes (bobine 1,1 W, onduleur 0,3 W) et reste du trajet. */
constexpr float entreeSimulee(const VehiculeSimule& v, int bobine) { return bobine ? 1.4f + v.puissanceW / 0.85f : 0.1f; }
