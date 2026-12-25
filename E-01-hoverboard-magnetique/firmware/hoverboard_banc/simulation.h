/*
  UN BANC IMAGINAIRE (logique pure), avec le modèle de docs/calculs.md : portance = F0·v² / (v² + w²).
  Valeurs ESTIMÉES : la vraie courbe se mesure en E3.
*/
#pragma once
#include "rotors.h"

struct Simulation {
  float tours[2] = {0, 0};
  float force = 0, watts = 0, plaque = 30, moteur = 32;
  bool boutonAppuye = false, tachyCoupe = false, plaqueChaude = false, survitesse = false;
};

/** us : impulsions envoyées aux deux ESC. dt en secondes. */
constexpr void avancerSimulation(Simulation& s, const int (&us)[2], float dt) {
  s.force = s.watts = 0;
  for (int i = 0; i < 2; i++) {
    const float cible = us[i] <= 1100 ? 0 : (us[i] - 1100) * 8800.0f / 900 * (s.survitesse ? 1.6f : 1);
    s.tours[i] += (cible - s.tours[i]) * dt / 0.4f;
    if (cible <= 0 && s.tours[i] < 100) s.tours[i] = 0;    // frottement : il finit par s'arrêter
    const float v = s.tours[i] * 0.10472f * 0.04f;         // vitesse des aimants (m/s), rayon moyen de 40 mm
    const float f = 20 * v * v / (v * v + 15.2f * 15.2f);  // aluminium, 3 mm de hauteur
    s.force += f;
    s.watts += f * 15.2f / 0.75f;
  }
}
constexpr Entrees mesurerSimulation(const Simulation& s) {
  Entrees e;
  e.boutonOk = !s.boutonAppuye;
  e.hommeMort = true;
  for (int i = 0; i < 2; i++) {
    e.tours[i] = s.tachyCoupe ? 0 : s.tours[i];
    e.moteurC[i] = s.moteur;
  }
  e.tensionV = 12;
  e.courantA = s.watts / 12 + 0.3f;
  e.plaqueC = s.plaqueChaude ? 61 : s.plaque;
  return e;
}
