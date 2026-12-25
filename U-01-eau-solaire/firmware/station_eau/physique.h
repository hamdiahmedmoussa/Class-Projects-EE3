/*
  LES FORMULES ET LE DÉCODAGE DES CAPTEURS (logique pure, testée dans tests/test_station.cpp)
  Une mesure absente vaut toujours ABSENT (« pas un nombre »), jamais 0 : un zéro inventé
  fausserait les moyennes et les bilans.
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");
constexpr bool present(double x) { return x == x; }     // ABSENT n'est égal à rien, même pas à lui-même

const int NB_SONDES = 8;
enum Sonde { PLAQUE_2, PLAQUE_3, PLAQUE_4, PLAQUE_5, EAU_MER, LIT, CONDENSEUR_B, BOITIER };
constexpr const char* NOM_SONDE[NB_SONDES] = {"plaque2", "plaque3", "plaque4", "plaque5", "eau_mer", "lit", "condenseur_B", "boitier"};

/** Toutes les mesures d'une minute. */
struct Mesures {
  float tAir = ABSENT, hrAir = ABSENT;            // SHT31 n° 1, dehors à l'ombre
  float tCaisson = ABSENT, hrCaisson = ABSENT;    // SHT31 n° 2, caisson dessiccant
  float tSortie = ABSENT, hrSortie = ABSENT;      // SHT31 n° 3, sortie du condenseur
  float tAbsorbeur = ABSENT;                      // thermocouple
  float sondes[NB_SONDES] = {ABSENT, ABSENT, ABSENT, ABSENT, ABSENT, ABSENT, ABSENT, ABSENT};
  float masse[2] = {ABSENT, ABSENT};              // g d'eau dans les bouteilles 1 et 2
  float tds = ABSENT;                             // mg/L
  float eclairement = ABSENT;                     // W/m²
  float puissance = ABSENT;                       // W consommés par la station
  float batterie = ABSENT;                        // V
};

// ---------- Air humide (calculs.md § 0) ----------
/** Pression de vapeur saturante (kPa), formule de Tetens. */
constexpr double pressionSaturante(double t) { return 0.6108 * __builtin_exp(17.27 * t / (t + 237.3)); }

/** Grammes d'eau par m³ d'air. hr en %. */
constexpr double humiditeAbsolue(double t, double hr) {
  return hr / 100 * pressionSaturante(t) * 1000 / (461.5 * (t + 273.15)) * 1000;
}

/** Point de rosée (°C). hr en %. */
constexpr double pointDeRosee(double t, double hr) {
  if (!(hr > 0)) return ABSENT;
  const double g = __builtin_log(hr / 100) + 17.27 * t / (237.3 + t);
  return 237.3 * g / (17.27 - g);
}

// ---------- Salinité ----------
/** Tension du capteur TDS (V) → mg/L à 25 °C. Courbe donnée par DFRobot (SEN0244), k = étalonnage (essai M0). */
constexpr double salinite(double volts, double temperature, double k) {
  const double v = volts / (1 + 0.02 * (temperature - 25));
  return (133.42 * v * v * v - 255.86 * v * v + 857.39 * v) * 0.5 * k;
}

// ---------- Décodage des capteurs numériques ----------
/** Somme de contrôle du SHT31 (CRC-8, polynôme 0x31). */
constexpr uint8_t crcSht31(uint8_t a, uint8_t b) {
  uint8_t crc = 0xFF;
  const uint8_t octets[2] = {a, b};
  for (uint8_t o : octets) {
    crc ^= o;
    for (int i = 0; i < 8; i++) crc = crc & 0x80 ? (uint8_t)(crc << 1) ^ 0x31 : (uint8_t)(crc << 1);
  }
  return crc;
}

/** 32 bits du MAX31855 → °C, ou ABSENT si le thermocouple est débranché ou en court-circuit. */
constexpr float decoderThermocouple(uint32_t trame) {
  if (trame == 0 || trame == 0xFFFFFFFF || (trame & 0x00010000)) return ABSENT;
  int32_t v = trame >> 18;                        // 14 bits signés, 0,25 °C par unité
  if (v & 0x2000) v -= 0x4000;
  return v * 0.25f;
}

/** 24 bits signés du HX711. */
constexpr int32_t decoderBalance(uint32_t brut) { return brut & 0x800000 ? (int32_t)brut - 0x1000000 : (int32_t)brut; }

/** Médiane (le tableau est trié sur place) : une rafale de vent ne change pas la pesée. */
constexpr int32_t mediane(int32_t* v, int n) {
  for (int i = 1; i < n; i++) {
    const int32_t x = v[i];
    int j = i - 1;
    while (j >= 0 && v[j] > x) { v[j + 1] = v[j]; j--; }
    v[j + 1] = x;
  }
  return v[n / 2];
}
