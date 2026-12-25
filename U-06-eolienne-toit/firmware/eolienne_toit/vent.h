/*
  LE VENT ET LES VITESSES (logique pure, testée dans tests/test_eolienne.cpp)
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure absente : jamais remplacée par 0
constexpr bool present(double x) { return x == x; }
constexpr double PI_ = 3.14159265358979;

// ================== FRÉQUENCE D'UN CAPTEUR À IMPULSIONS ==================
/*
  Compter les impulsions pendant 1 s serait trop grossier (0,67 m/s par impulsion). On divise le
  nombre d'impulsions par le temps EXACT entre la première et la dernière.
*/
struct Tachymetre {
  uint32_t dernierUs = 0;              // instant de la dernière impulsion connue
  float hz = 0;
  bool enMouvement = false;
};

/** n impulsions depuis l'appel d'avant, la dernière à l'instant dernierUs. */
constexpr void suivreFrequence(Tachymetre& t, uint32_t n, uint32_t dernierUs, uint32_t maintenantUs) {
  if (n > 0) {
    // Après un arrêt, l'intervalle depuis l'ancienne impulsion ne veut rien dire : on attend la suivante.
    if (t.enMouvement && dernierUs != t.dernierUs) t.hz = n * 1e6f / (uint32_t)(dernierUs - t.dernierUs);
    t.enMouvement = true;
    t.dernierUs = dernierUs;
    return;
  }
  const float silence = (uint32_t)(maintenantUs - t.dernierUs) * 1e-6f;
  if (!t.enMouvement || silence > 3) {
    t.enMouvement = false;
    t.hz = 0;
  } else if (silence > 0 && t.hz > 1 / silence) {
    t.hz = 1 / silence;                // la vitesse baisse : elle est au plus d'une impulsion par « silence »
  }
}

/** Droite d'étalonnage de l'essai E1. À l'arrêt, le vent est 0 (pas « b »). */
constexpr float vitesseVent(float hz, float a, float b) { return hz > 0 ? a * hz + b : 0; }

/** Vitesse spécifique du rotor (R = 0,5 m). ABSENT par vent trop faible. */
constexpr float lambda(float toursMin, float vent) {
  return vent >= 2 ? (float)(toursMin * 2 * PI_ / 60 * 0.5 / vent) : ABSENT;
}

// ================== GIROUETTE (SEN-15901, 10 kΩ vers 3,3 V) ==================
/** Résistance (ohms) pour chacune des 16 directions, de 22,5 en 22,5 degrés depuis le nord. */
constexpr float OHMS_GIROUETTE[16] = {33000, 6570, 8200, 891, 1000, 688, 2200, 1410, 3900, 3140, 16000, 14120, 120000, 42120, 64900, 21880};

/** Tension lue → direction en degrés, ou ABSENT si la girouette est débranchée ou en court-circuit. */
constexpr float directionVent(float millivolts) {
  if (millivolts < 150 || millivolts > 3150) return ABSENT;
  int meilleur = 0;
  float ecartMin = 1e9f;
  for (int i = 0; i < 16; i++) {
    const float attendu = 3300 * OHMS_GIROUETTE[i] / (OHMS_GIROUETTE[i] + 10000);
    const float ecart = millivolts > attendu ? millivolts - attendu : attendu - millivolts;
    if (ecart < ecartMin) {
      ecartMin = ecart;
      meilleur = i;
    }
  }
  return meilleur * 22.5f;
}

// ================== STATISTIQUES ==================
/** Une valeur par seconde : moyenne 10 min, rafale 3 s, turbulence, et résumé de la minute. */
struct StatVent {
  uint16_t cm[600] = {};               // cm/s (des entiers : la somme glissante reste exacte)
  int nb = 0, suivante = 0;
  uint32_t somme = 0;
  uint64_t sommeCarres = 0;
  float rafale = 0;                    // moyenne des 3 dernières secondes
  // Minute en cours
  int nMinute = 0;
  double sommeMinute = 0, carresMinute = 0, x = 0, y = 0;
  float rafaleMinute = 0;
};

constexpr void ajouterVent(StatVent& s, float v, float direction) {
  if (v > 100) v = 100;
  const uint16_t c = (uint16_t)(v * 100 + 0.5f);
  if (s.nb == 600) {
    const uint32_t vieux = s.cm[s.suivante];
    s.somme -= vieux;
    s.sommeCarres -= vieux * vieux;
  } else {
    s.nb++;
  }
  s.cm[s.suivante] = c;
  s.somme += c;
  s.sommeCarres += (uint32_t)c * c;
  s.suivante = (s.suivante + 1) % 600;

  const int n = s.nb < 3 ? s.nb : 3;
  uint32_t trois = 0;
  for (int i = 1; i <= n; i++) trois += s.cm[(s.suivante - i + 600) % 600];
  s.rafale = trois / 100.0f / n;

  s.nMinute++;
  s.sommeMinute += v;
  s.carresMinute += (double)v * v;
  if (s.rafale > s.rafaleMinute) s.rafaleMinute = s.rafale;
  if (present(direction)) {            // moyenne de vecteurs : entre 350° et 10°, la moyenne est 0°, pas 180°
    s.x += v * __builtin_cos(direction * PI_ / 180);
    s.y += v * __builtin_sin(direction * PI_ / 180);
  }
}

constexpr float moyenne10(const StatVent& s) { return s.nb ? s.somme / 100.0f / s.nb : ABSENT; }
constexpr double ecartType(double somme, double carres, double n) {
  const double m = somme / n, variance = carres / n - m * m;
  return variance > 0 ? __builtin_sqrt(variance) : 0;
}
/** σ / moyenne sur 10 min, seulement si le vent dépasse 2 m/s et que la fenêtre est pleine. */
constexpr float turbulence10(const StatVent& s) {
  if (s.nb < 600 || moyenne10(s) < 2) return ABSENT;
  return (float)(ecartType(s.somme, (double)s.sommeCarres, s.nb) / (s.somme / (double)s.nb));
}

struct MinuteVent {
  float moyenne = ABSENT, ecart = ABSENT, rafale = ABSENT, direction = ABSENT;
  int secondes = 0;
};
/** Résumé de la minute, puis remise à zéro. */
constexpr MinuteVent finirMinute(StatVent& s) {
  MinuteVent m;
  m.secondes = s.nMinute;
  if (s.nMinute) {
    m.moyenne = (float)(s.sommeMinute / s.nMinute);
    m.ecart = (float)ecartType(s.sommeMinute, s.carresMinute, s.nMinute);
    m.rafale = s.rafaleMinute;
    if (s.x * s.x + s.y * s.y > 0.01) {
      const double d = __builtin_atan2(s.y, s.x) * 180 / PI_;
      m.direction = (float)(d < -0.05 ? d + 360 : (d < 0 ? 0 : d));
    }
  }
  s.nMinute = 0;
  s.sommeMinute = s.carresMinute = s.x = s.y = 0;
  s.rafaleMinute = 0;
  return m;
}

// ================== LEVER ET COUCHER DU SOLEIL (méthode simplifiée de la NOAA) ==================
struct Soleil { float lever, coucher; };   // heures locales, avec décimales

/** jour : 1 à 366. Latitude et longitude en degrés (nord et est positifs). Précision : quelques minutes. */
constexpr Soleil leverCoucher(int jour, double latitude, double longitude, double fuseau) {
  const double g = 2 * PI_ / 365 * (jour - 1);
  const double equation = 229.18 * (0.000075 + 0.001868 * __builtin_cos(g) - 0.032077 * __builtin_sin(g)
                                    - 0.014615 * __builtin_cos(2 * g) - 0.040849 * __builtin_sin(2 * g));   // minutes
  const double declinaison = 0.006918 - 0.399912 * __builtin_cos(g) + 0.070257 * __builtin_sin(g)
                             - 0.006758 * __builtin_cos(2 * g) + 0.000907 * __builtin_sin(2 * g)
                             - 0.002697 * __builtin_cos(3 * g) + 0.00148 * __builtin_sin(3 * g);
  const double lat = latitude * PI_ / 180;
  // 90,833° : le bord du soleil à l'horizon, réfraction de l'air comprise.
  const double angle = __builtin_acos(__builtin_cos(90.833 * PI_ / 180) / (__builtin_cos(lat) * __builtin_cos(declinaison))
                                      - __builtin_tan(lat) * __builtin_tan(declinaison)) * 180 / PI_;
  const double midi = 720 - 4 * longitude - equation + 60 * fuseau;
  return {(float)((midi - 4 * angle) / 60), (float)((midi + 4 * angle) / 60)};
}
