/*
  UNE JOURNÉE IMAGINAIRE pour essayer la station sans capteur (logique pure).
  Valeurs INVENTÉES, proches des estimations de docs/calculs.md : ce ne sont PAS des résultats.
*/
#pragma once
#include "physique.h"

struct Simulation {
  double chaleur = 0;                   // le module chauffe et refroidit avec du retard
  double bouteille[2] = {0, 0};
  double vrai[2] = {0, 0};              // eau vraiment produite depuis le début, pour vérifier le bilan
  uint32_t minutes = 0;
  bool mechesSeches = false, fuiteSel = false, sondePerdue = false;   // pannes provoquées
};

/** Une minute de plus. minuteDuJour : 0 à 1439. */
constexpr Mesures avancerSimulation(Simulation& s, int minuteDuJour, bool ventilateur) {
  const double x = (minuteDuJour / 60.0 - 12) / 6;
  const double soleil = x > -1 && x < 1 ? 950 * (1 - x * x) * (1 - x * x) : 0;   // ≈ 6,1 kWh/m² par jour
  s.chaleur += (soleil - s.chaleur) * 0.02;
  const double debit[2] = {s.mechesSeches ? 0 : 0.00603 * s.chaleur, 0.000493 * s.chaleur};
  const bool onVide = minuteDuJour == 13 * 60 || minuteDuJour == 19 * 60;
  s.minutes++;

  Mesures m;
  for (int i = 0; i < 2; i++) {
    if (onVide) s.bouteille[i] = 0;
    s.bouteille[i] += debit[i];
    s.vrai[i] += debit[i];
    m.masse[i] = (float)(s.bouteille[i] + (int)(s.minutes % 3) - 1);             // bruit de ± 1 g
  }
  const double k = s.chaleur / 950;
  m.tAir = (float)(27 + 8 * k);
  m.hrAir = (float)(75 - 30 * k);
  m.tCaisson = (float)(28 + 45 * k);
  m.hrCaisson = 40;
  m.tSortie = (float)(27 + 13 * k);
  m.hrSortie = 90;
  m.tAbsorbeur = (float)(27 + (s.mechesSeches ? 110 : 55) * k);
  for (int i = 0; i < 4; i++) m.sondes[i] = (float)(27 + (45 - 9 * i) * k);
  m.sondes[EAU_MER] = 28;
  m.sondes[LIT] = (float)(27 + 55 * k);
  m.sondes[CONDENSEUR_B] = (float)(27 + 12 * k);
  m.sondes[BOITIER] = s.sondePerdue ? ABSENT : (float)(28 + 12 * k);
  m.tds = s.fuiteSel ? 400 : 12;
  m.eclairement = (float)soleil;
  m.puissance = ventilateur ? 1.7f : 0.5f;
  m.batterie = 13.2f;
  return m;
}
