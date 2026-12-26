/*
  SABLE SIMULÉ (essai S0) : modèle à une température de docs/calculs.md. Des ESTIMATIONS, pas des mesures.
*/
#pragma once
#include "sable.h"

struct SableSimule {
  float sable = 35, fil = 35, sortie = 35;
  float puissanceW = 0;
};
constexpr float AIR_SIMULE = 35, UA = 0.45f, UN_CIRCUIT_W = 280;
constexpr void avancer(SableSimule& s, float chauffe, float soufflante, float dt, float capacite) {
  s.puissanceW = chauffe * UN_CIRCUIT_W;
  const float airWK = soufflante / 100 * 0.9f;             // ≈ 220 W au départ à 100 %
  const float efficacite = soufflante > 0 ? 1 - 0.25f * soufflante / 100 : 0;                // l'air rapide sort moins chaud
  s.sortie += ((soufflante > 0 ? AIR_SIMULE + efficacite * (s.sable - AIR_SIMULE) : s.sable * 0.5f + AIR_SIMULE * 0.5f) - s.sortie) * (dt < 20 ? dt / 20 : 1);
  s.sable += (s.puissanceW - (UA + airWK) * (s.sable - AIR_SIMULE)) * dt / capacite;
  s.fil += (s.sable + s.puissanceW * 0.9f - s.fil) * (dt < 120 ? dt / 120 : 1);
}
