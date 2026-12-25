/*
  UN RÉFRIGÉRATEUR IMAGINAIRE (logique pure), avec les valeurs ESTIMÉES de docs/calculs.md.
  Il vérifie la logique ; il ne prouve PAS que les vaccins restent entre 2 et 8 °C.
*/
#pragma once
#include "bilan.h"

struct Simulation {
  double glaceKg = 8, tBain = 4, tProduit = 5;
  float tExt = 35, panneauV = 0, compresseurW = 0;
  bool sansSoleil = false, sondeLimiteAbsente = false, couvercleOuvert = false, produitGele = false;
};

constexpr void avancerSimulation(Simulation& s, bool autorise, float heure, float secondes) {
  const float x = (heure - 12) / 6;
  const float soleil = !s.sansSoleil && x > -1 && x < 1 ? 1000 * (1 - x * x) : 0;    // W/m²
  s.panneauV = soleil > 20 ? 36 : 0;
  // Le thermostat mécanique (en série) coupe si la glace dépasse nettement l'anneau prévu.
  s.compresseurW = autorise && soleil > 300 && s.glaceKg < 16 ? 100 : 0;
  double wh = (COP * s.compresseurW - (UA * (s.tExt - s.tBain) + 0.4 + (s.couvercleOuvert ? 150 : 0))) * secondes / 3600;   // froid net
  if (s.glaceKg > 0 || (wh > 0 && s.tBain <= 4)) {
    s.glaceKg += wh / FUSION_WH_KG;
    if (s.glaceKg < 0) s.glaceKg = 0;
  } else {
    s.tBain -= wh * 3600 / (64 * 4180);                    // plus de glace : les 64 L d'eau se réchauffent
  }
  const double equilibre = s.tBain + 0.9 + (s.couvercleOuvert ? 10 : 0);
  s.tProduit += (equilibre - s.tProduit) * secondes / 7200;
}

constexpr Temperatures mesurerSimulation(const Simulation& s) {
  Temperatures t;
  t.produit = s.produitGele ? 1.5f : (float)s.tProduit;
  t.haut = t.produit + 0.5f;
  t.bas = t.produit - 0.3f;
  t.limite = s.sondeLimiteAbsente ? ABSENT : s.glaceKg >= GLACE_MAX_KG ? -0.7f : s.glaceKg > 13.5 ? 0.5f : 2.0f;
  t.fond = (float)s.tBain;
  t.hautBain = s.glaceKg > 0 ? 0.5f : (float)s.tBain + 1;
  t.coffre = 6;
  t.exterieur = s.tExt;
  t.boitier = s.tExt + 6;
  return t;
}
