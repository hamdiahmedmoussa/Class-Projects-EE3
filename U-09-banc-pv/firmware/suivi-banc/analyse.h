/*
  LES CALCULS DU BANC (rien ici ne dépend de l'ESP32)
  Testés sur ordinateur : tests/test_banc.cpp. Formules : docs/calculs.md, sections 5 à 12.

  Voies : 0 = P1 (référence, nettoyée), 1 = P2 (jamais nettoyée), 2 = P3 (refroidie), 3 = P4 (autre technologie).
  Une valeur inconnue vaut NAN : elle n'entre dans aucun calcul.
*/
#pragma once
#include <math.h>

const int NB_VOIES = 4;
const double G_CLAIR = 600;            // W/m² : au-dessous, la mesure de poussière n'est pas fiable
const int DEBUT_MIDI = 10 * 60;        // fenêtre de mesure, en minutes depuis minuit : de 10 h…
const int FIN_MIDI = 14 * 60;          // … à 14 h
const int MESURES_MIN = 30;            // il faut 30 minutes claires pour qu'une journée compte

struct Mesure {                        // un panneau, moyenne d'une minute
  double u = NAN, i = NAN, p = NAN, isc = NAN, t = NAN;
};

/** Éclairement (W/m²) d'après le courant de court-circuit de la cellule de référence. */
inline double eclairement(double iRef, double iRefStc) { return iRefStc > 0 ? fmax(0, 1000.0 * iRef / iRefStc) : NAN; }

/** Isc ramené à 1000 W/m² et 25 °C, et à l'échelle de P1 (facteur k mesuré pendant l'intercalibration). */
inline double iscNormalise(double isc, double k, double g, double t) {
  if (!(g > 0) || !(k > 0)) return NAN;
  return isc / (k * g / 1000.0) / (1 + 0.0005 * (t - 25));
}

/** Médiane des n premières valeurs. ATTENTION : trie le tableau. */
inline double mediane(float* v, int n) {
  if (n <= 0) return NAN;
  for (int i = 1; i < n; i++) {        // tri par insertion : 240 valeurs au plus, une fois par jour
    const float x = v[i];
    int j = i - 1;
    for (; j >= 0 && v[j] > x; j--) v[j + 1] = v[j];
    v[j + 1] = x;
  }
  return n % 2 ? v[n / 2] : (v[n / 2 - 1] + v[n / 2]) / 2.0;
}

/** Intervalle le plus économique entre deux nettoyages (jours). s : perte par jour (0,003 = 0,3 %). */
inline double intervalleOptimal(double coutFdj, double s, double kwhJour, double prixKwh) {
  const double d = s * kwhJour * prixKwh;
  return d > 0 && coutFdj > 0 ? sqrt(2 * coutFdj / d) : NAN;
}

/** Résultat d'une journée. Les rapports sont BRUTS (sans k) : ils servent aussi à l'intercalibration. */
struct BilanJour {
  int minutes = 0;                     // minutes claires retenues
  double i1 = NAN;                     // Isc de P1 normalisé (A)
  double k[NB_VOIES] = {1, NAN, NAN, NAN};    // Isc,i / Isc,1
  double kP[NB_VOIES] = {1, NAN, NAN, NAN};   // P,i / P,1
  bool valable() const { return minutes >= MESURES_MIN && !isnan(i1); }
};

/** Perte de P2 due à la poussière, en % (P1 étant propre). k2 : facteur d'intercalibration. */
inline double pertePoussierePct(const BilanJour& b, double k2) { return b.valable() && k2 > 0 ? (1 - b.k[1] / k2) * 100 : NAN; }

/** Gain de puissance de la voie i sur P1, en %, une fois retiré l'écart de fabrication. */
inline double gainPuissancePct(const BilanJour& b, int i, double kP) { return b.valable() && kP > 0 ? (b.kP[i] / kP - 1) * 100 : NAN; }

/** Range les minutes claires de 10 h à 14 h, puis en donne les médianes : un nuage ne fausse pas une médiane. */
class Midi {
 public:
  void vider() { n = 0; }
  int nombre() const { return n; }

  void ajouter(int minute, double g, const Mesure m[NB_VOIES]) {
    if (minute < DEBUT_MIDI || minute >= FIN_MIDI || !(g > G_CLAIR) || n >= MAX) return;
    const double i1 = iscNormalise(m[0].isc, 1, g, m[0].t);
    if (!(i1 > 0)) return;
    v[0][n] = i1;
    for (int i = 1; i < NB_VOIES; i++) {
      v[i][n] = iscNormalise(m[i].isc, 1, g, m[i].t) / i1;
      v[NB_VOIES - 1 + i][n] = m[0].p > 0 ? m[i].p / m[0].p : NAN;
    }
    n++;
  }

  BilanJour bilan() const {
    BilanJour b;
    b.minutes = n;
    b.i1 = med(0);
    for (int i = 1; i < NB_VOIES; i++) {
      b.k[i] = med(i);
      b.kP[i] = med(NB_VOIES - 1 + i);
    }
    return b;
  }

 private:
  static const int MAX = FIN_MIDI - DEBUT_MIDI;
  float v[2 * NB_VOIES - 1][MAX];
  int n = 0;

  /** Médiane d'une série sans ses valeurs inconnues ; NAN si moins de 30 valeurs. */
  double med(int serie) const {
    static float tri[MAX];
    int nb = 0;
    for (int i = 0; i < n; i++)
      if (!isnan(v[serie][i])) tri[nb++] = v[serie][i];
    return nb >= MESURES_MIN ? mediane(tri, nb) : NAN;
  }
};

/**
 * Gain d'un passage de brosse : trois mesures avant, trois après. P2, jamais brossé, sert de témoin.
 * Résultat refusé si la lumière a changé de plus de 1 % entre-temps.
 */
class GainNettoyage {
 public:
  static const int N = 3;
  void vider() { avant = apres = 0; }
  void ajouterAvant(double isc1, double isc2) { if (avant < N) { a1[avant] = isc1; a2[avant++] = isc2; } }
  void ajouterApres(double isc1, double isc2) { if (apres < N) { b1[apres] = isc1; b2[apres++] = isc2; } }

  /** En % ; NAN si le résultat n'est pas fiable. */
  double gainPct() const {
    if (avant < N || apres < N) return NAN;
    double mini = a2[0], maxi = a2[0], ra = 0, rb = 0;
    for (int i = 0; i < N; i++) {
      if (!(a1[i] > 0.05) || !(a2[i] > 0.05) || !(b1[i] > 0.05) || !(b2[i] > 0.05)) return NAN;   // trop sombre, ou capteur muet
      mini = fmin(mini, fmin(a2[i], b2[i]));
      maxi = fmax(maxi, fmax(a2[i], b2[i]));
      ra += a1[i] / a2[i];
      rb += b1[i] / b2[i];
    }
    return maxi / mini > 1.01 ? NAN : (rb / ra - 1) * 100;
  }

 private:
  double a1[N], a2[N], b1[N], b2[N];
  int avant = 0, apres = 0;
};
