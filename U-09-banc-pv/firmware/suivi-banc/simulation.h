/*
  LE BANC INVENTÉ : soleil, nuages, chaleur et poussière, pour essayer le programme sans aucun matériel.
  Rien ici ne dépend de l'ESP32. Les valeurs viennent de docs/calculs.md ; la vitesse de la poussière est une HYPOTHÈSE.
*/
#pragma once
#include <stdint.h>
#include <initializer_list>
#include "analyse.h"

class BancSimule {
 public:
  double poussiereJour = 0.01;         // 1 % par jour : exagéré, pour voir la brosse travailler vite
  double efficaciteBrosse = 0.90;
  double salete[NB_VOIES] = {0, 0, 0, 0};   // part de lumière arrêtée
  Mesure voie[NB_VOIES];
  double iRef = 0, air = 30, humidite = 60, uBat = 13.2;

  /** Une minute de la journée. */
  void minute(int m) {
    if (m == 0) {                      // un nouveau jour : un sur cinq est nuageux
      nuageux = hasard() < 0.2;
      for (double& s : salete) s = fmin(0.5, s + poussiereJour);
    }
    const double h = m / 60.0;
    const double soleil = h > 6 && h < 18 ? pow(sin(M_PI * (h - 6) / 12), 1.2) : 0;
    const double g = 1000 * soleil * (nuageux ? 0.25 + 0.3 * hasard() : 1);
    air = 33 + 7 * sin(M_PI * (h - 8) / 12);
    humidite = 65 - 2 * (air - 33);
    uBat = 13.0 + 0.5 * soleil;
    iRef = ISC_REF * g / 1000;
    static const double k[NB_VOIES] = {1, 1.02, 0.99, 1.03};       // écarts de fabrication
    for (int i = 0; i < NB_VOIES; i++) {
      const double lumiere = g * (1 - salete[i]);
      const double t = air + (i == 2 ? 0.0247 : 0.03125) * g;       // P3 : dissipateur, plus frais de 6 °C en plein soleil
      const double isc = 1.25 * k[i] * lumiere / 1000 * (1 + 0.0005 * (t - 25)) * (1 + 0.004 * (hasard() - 0.5));
      const double p = 20 * k[i] * lumiere / 1000 * (1 - 0.004 * (t - 25));
      const double u = sqrt(p * 15);                                // charge fixe de 15 ohms
      voie[i] = {u, u > 0 ? p / u : 0, p, isc, t};
    }
  }
  void brosser() { for (int i : {0, 2, 3}) salete[i] *= 1 - efficaciteBrosse; }   // P2 est hors de la brosse

  static constexpr double ISC_REF = 0.33;

 private:
  uint32_t graine = 12345;
  bool nuageux = false;
  double hasard() { graine = graine * 1664525u + 1013904223u; return (graine >> 8) / 16777216.0; }
};
