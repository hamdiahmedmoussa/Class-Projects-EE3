/*
  UNE ÉOLIENNE IMAGINAIRE (logique pure). Vent tiré au hasard autour d'une moyenne, rotor avec de
  l'inertie, courbe de puissance ESTIMÉE de docs/calculs.md (0,049 · v³, plafond 85 W).
  Elle vérifie la logique ; elle ne prévoit PAS la production.
*/
#pragma once
#include "energie.h"

struct Simulation {
  float ventMoyen = 6;                 // réglable au clavier
  uint32_t hasard = 12345;
  float ecart = 0;                     // rafales : l'écart à la moyenne varie lentement
  float vent = 0, tours = 0, eolienW = 0, busV = 0, solaireW = 0;
  bool anemometreCasse = false, hallCasse = false, batterieDebranchee = false;
};

constexpr void avancerSimulation(Simulation& s, bool freinDesserre, float heure) {
  s.hasard = s.hasard * 1664525u + 1013904223u;
  const float tirage = (float)(s.hasard >> 16) / 32768.0f - 1;            // entre -1 et 1
  s.ecart = 0.9f * s.ecart + 0.1f * tirage * s.ventMoyen;
  s.vent = s.ventMoyen + s.ecart;
  if (s.vent < 0) s.vent = 0;
  // Batterie débranchée : rien ne retient le rotor, il va deux fois plus vite.
  const float cible = !freinDesserre ? s.vent * 1.5f : s.vent < 3 ? 0 : 15.3f * s.vent * (s.batterieDebranchee ? 2 : 1);
  s.tours += (cible - s.tours) * (freinDesserre ? 0.1f : 0.5f);
  if (s.tours < 1) s.tours = 0;
  const float v = s.tours / 15.3f;
  s.eolienW = freinDesserre && !s.batterieDebranchee && v >= 3.5f ? 0.049f * v * v * v : 0;
  if (s.eolienW > 85) s.eolienW = 85;
  s.busV = !freinDesserre ? 0.5f : s.batterieDebranchee ? s.tours * 6 * 0.053f : s.eolienW > 0 ? 15 : s.tours * 6 * 0.053f;
  const float x = (heure - 12) / 6;
  s.solaireW = x > -1 && x < 1 ? 75 * (1 - x * x) : 0;
}
