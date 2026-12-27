/*
  LES CALCULS ÉLECTRIQUES (sans rien qui dépende de l'ESP32)
  Ce fichier est testé sur ordinateur : voir tests/test_mesure.cpp et tests/test_facture.cpp.

  Rappel : la pince SCT-013-030 donne une TENSION alternative proportionnelle au courant
  (1 V efficace pour 30 A efficaces). On la décale à +1,65 V pour que l'ESP32, qui ne lit
  que des tensions positives, puisse la mesurer. On retire donc d'abord ce décalage
  (la moyenne), puis on calcule la valeur efficace (RMS).
*/
#pragma once
#include <math.h>
#include <stddef.h>

/**
 * Valeur efficace (RMS) d'un signal, après avoir retiré sa moyenne (le décalage de 1,65 V).
 * RMS = racine( moyenne( (x - moyenne)² ) )
 * Les échantillons doivent couvrir un nombre ENTIER de périodes (ex. 10 périodes à 50 Hz = 200 ms).
 */
constexpr double valeurEfficace(const float* echantillons, size_t n) {
  if (n == 0) return 0;
  double somme = 0;
  for (size_t i = 0; i < n; i++) somme += echantillons[i];
  const double moyenne = somme / n;

  double carres = 0;
  for (size_t i = 0; i < n; i++) {
    const double ecart = echantillons[i] - moyenne;
    carres += ecart * ecart;
  }
  return sqrt(carres / n);
}

/**
 * Courant efficace (A) à partir de la tension efficace de la pince (V).
 * ampereParVolt : 30 pour une SCT-013-030. calibration : 1.0, puis ajusté avec un multimètre.
 * seuil : en dessous, on affiche 0 (le bruit électrique donne toujours quelques dizaines de mA).
 */
constexpr double courantEfficace(double tensionPinceV, double ampereParVolt, double calibration, double seuil) {
  const double courant = tensionPinceV * ampereParVolt * calibration;
  return courant < seuil ? 0 : courant;
}

/** Énergie (kWh) consommée par une puissance (W) pendant une durée (s). 1 kWh = 3 600 000 J. */
constexpr double energieKWh(double puissanceW, double dureeS) {
  return puissanceW * dureeS / 3600000.0;
}

// ================== VERSION 2 : TENSION ET COURANT ENSEMBLE ==================
struct Secteur {
  double tension = 0, courant = 0;          // V, A (efficaces)
  double active = 0, apparente = 0;         // W (ce que compte EdD), VA
  double reactive = 0, facteur = 1;         // var, sans unité
  bool tensionMesuree = false, pinceInversee = false;
};

/** Tout déduire de U, I et P. Sans adaptateur 9 V : tension supposée, et P = S × facteur supposé. */
constexpr Secteur completer(double u, double i, double p, bool mesuree) {
  Secteur s;
  s.tension = u;
  s.courant = i;
  s.apparente = u * i;
  s.pinceInversee = p < 0;                  // la pince est montée dans l'autre sens : sans gravité
  s.active = p < 0 ? -p : p;
  if (s.active > s.apparente) s.active = s.apparente;
  s.facteur = s.apparente > 0 ? s.active / s.apparente : 1;
  s.reactive = sqrt(s.apparente * s.apparente - s.active * s.active);
  s.tensionMesuree = mesuree;
  return s;
}

/**
 * Puissance active moyenne (u × i), les deux signaux étant lus EN ALTERNANCE : i0 u0 i1 u1 …
 * retard : à quel endroit prendre le courant pour chaque tension, en nombre d'échantillons de courant.
 * 0,5 = au milieu entre deux lectures, donc au même instant que la tension. À ajuster en T7 si l'adaptateur décale la tension.
 * Le signal se répète (nombre entier de périodes) : après le dernier échantillon, on revient au premier.
 */
constexpr double puissanceActive(const float* u, const float* i, size_t n, double retard = 0.5) {
  if (n == 0) return 0;
  double mu = 0, mi = 0;
  for (size_t k = 0; k < n; k++) {
    mu += u[k];
    mi += i[k];
  }
  mu /= n;
  mi /= n;
  int entier = (int)retard;
  if (retard < entier) entier--;
  const double part = retard - entier;
  double somme = 0;
  for (size_t k = 0; k < n; k++) {
    const size_t a = (size_t)(((long)k + entier) % (long)n + (long)n) % n, b = (a + 1) % n;
    somme += (u[k] - mu) * (i[a] * (1 - part) + i[b] * part - mi);
  }
  return somme / n;
}
