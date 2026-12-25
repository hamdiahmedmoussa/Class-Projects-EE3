/*
  DU TEMPS D'ÉCHO AUX LITRES (logique pure : rien ici ne dépend de l'ESP32, tout est testé
  dans tests/test_reservoir.cpp).
*/
#pragma once

/** Vitesse du son dans l'air (m/s). +3,5 % entre 20 et 40 °C : sans correction, 3,5 cm d'erreur sur 1 m. */
constexpr float vitesseSon(float temperatureC) { return 331.3f + 0.606f * temperatureC; }

/** Durée aller-retour de l'écho (µs) → distance (cm). */
constexpr float distanceCm(float echoUs, float temperatureC) {
  return echoUs * 1e-6f * vitesseSon(temperatureC) * 100.0f / 2.0f;
}

/** Médiane des n valeurs (le tableau est trié sur place). Une lecture folle ne change pas le résultat. */
constexpr float mediane(float* v, int n) {
  for (int i = 1; i < n; i++) {
    const float x = v[i];
    int j = i - 1;
    while (j >= 0 && v[j] > x) { v[j + 1] = v[j]; j--; }
    v[j + 1] = x;
  }
  return n % 2 ? v[n / 2] : (v[n / 2 - 1] + v[n / 2]) / 2.0f;
}

struct PointEtalonnage { float hauteurCm; float litres; };

/** Hauteur d'eau → litres, par interpolation dans la table de l'essai E10 (hauteurs croissantes). */
constexpr float hauteurVersLitres(float h, const PointEtalonnage* table, int n) {
  if (h <= table[0].hauteurCm) return table[0].litres;
  for (int i = 1; i < n; i++) {
    if (h <= table[i].hauteurCm) {
      const float part = (h - table[i - 1].hauteurCm) / (table[i].hauteurCm - table[i - 1].hauteurCm);
      return table[i - 1].litres + part * (table[i].litres - table[i - 1].litres);
    }
  }
  return table[n - 1].litres;
}
