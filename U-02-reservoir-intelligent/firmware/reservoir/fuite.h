/*
  LA DÉTECTION DE FUITE (logique pure, testée dans tests/test_reservoir.cpp ; calculs.md §10)

  Le bilan :  eau perdue = pompé − distribué − variation du réservoir.
  On suit un seul nombre, X = pompé − distribué − litres dans le réservoir. Sans fuite, X est
  constant. S'il monte de 5, c'est que 5 litres ont disparu.

  surveillerFuite() est appelée une fois par minute. Quatre alertes :
    Rupture    : plus de 20 L perdus en 5 min (surveillée tout le temps)
    Heure      : plus de 4 L en 1 h glissante, pompe arrêtée (+ 5 % de l'eau distribuée : erreur du débitmètre)
    Nuit       : plus de 4 L entre 1 h et 7 h, sans pompage ni distribution
    Permanente : le débit distribué n'est jamais nul entre 1 h et 4 h (fuite APRÈS le compteur, ≥ 1 L/min)
*/
#pragma once
#include <stdint.h>

enum class Fuite : uint8_t { Aucune, Rupture, Heure, Nuit, Permanente };

const int FENETRE_HEURE = 61;     // 61 points = 60 minutes
const int FENETRE_RUPTURE = 6;    // 6 points = 5 minutes
const int CONFIRMATIONS = 3;      // minutes de suite au-dessus du seuil (les vagues ne déclenchent rien)

struct ReglagesFuite {
  float seuilL;                   // 4 L
  float seuilRuptureL;            // 20 L en 5 min
  float erreurDebitmetre;         // 0,05 = 5 %
};

struct SurveillanceFuite {
  double x[FENETRE_HEURE] = {};
  double distribue[FENETRE_HEURE] = {};
  int nb = 0;
  double xRupture[FENETRE_RUPTURE] = {};
  int nbRupture = 0;
  int minutesArret = 0;           // minutes depuis l'arrêt de la pompe (l'eau se calme pendant 2 min)
  int confirmeHeure = 0, confirmeNuit = 0;
  bool nuitEnCours = false;
  double xNuit = 0;
  bool debitNuitEnCours = false;
  int minutesDebit = 0, minutesObservees = 0;
  double dernierDistribue = 0;
  bool premier = true;
  Fuite alerte = Fuite::Aucune;   // reste affichée jusqu'à l'acquittement
  float estimationLh = 0;
};

constexpr void ajouterPoint(double* t, int& nb, int taille, double v) {
  if (nb == taille) {
    for (int i = 1; i < taille; i++) t[i - 1] = t[i];
    nb--;
  }
  t[nb++] = v;
}

constexpr void declarerFuite(SurveillanceFuite& s, Fuite f, float litresParHeure) {
  // Une rupture remplace une petite fuite ; sinon, on garde la première alerte.
  if (s.alerte != Fuite::Aucune && f != Fuite::Rupture) return;
  s.alerte = f;
  s.estimationLh = litresParHeure;
}

/** heure : 0 à 23, ou -1 si l'horloge n'est pas réglée (la surveillance de nuit est alors arrêtée). */
constexpr void surveillerFuite(SurveillanceFuite& s, const ReglagesFuite& r, double pompeL, double distribueL,
                               double reservoirL, bool pompeEnMarche, int heure) {
  const double x = pompeL - distribueL - reservoirL;
  const double distribueMinute = s.premier ? 0 : distribueL - s.dernierDistribue;
  s.dernierDistribue = distribueL;
  s.premier = false;

  // 1. Rupture de tuyau.
  ajouterPoint(s.xRupture, s.nbRupture, FENETRE_RUPTURE, x);
  const double perte5min = x - s.xRupture[0];
  if (perte5min > r.seuilRuptureL) declarerFuite(s, Fuite::Rupture, (float)(perte5min * 60 / (s.nbRupture - 1)));

  // 2. Fenêtre glissante d'une heure, seulement pompe arrêtée depuis 2 minutes.
  s.minutesArret = pompeEnMarche ? 0 : s.minutesArret + 1;
  if (s.minutesArret <= 2) {
    s.nb = 0;
    s.confirmeHeure = 0;
  } else {
    int nbX = s.nb;
    ajouterPoint(s.x, nbX, FENETRE_HEURE, x);
    ajouterPoint(s.distribue, s.nb, FENETRE_HEURE, distribueL);
    const double perte = x - s.x[0];
    const double seuil = r.seuilL + r.erreurDebitmetre * (distribueL - s.distribue[0]);
    s.confirmeHeure = perte > seuil ? s.confirmeHeure + 1 : 0;
    if (s.confirmeHeure >= CONFIRMATIONS) declarerFuite(s, Fuite::Heure, (float)(perte * 60 / (s.nb - 1)));
  }

  // 3. Nuit : on repart de zéro si quelqu'un tire de l'eau ou si la pompe tourne.
  if (heure >= 1 && heure < 7 && s.minutesArret > 2 && distribueMinute < 0.01) {
    if (!s.nuitEnCours) {
      s.nuitEnCours = true;
      s.xNuit = x;
      s.confirmeNuit = 0;
    }
    s.confirmeNuit = x - s.xNuit > r.seuilL ? s.confirmeNuit + 1 : 0;
    if (s.confirmeNuit >= CONFIRMATIONS) declarerFuite(s, Fuite::Nuit, 0);
  } else {
    s.nuitEnCours = false;
  }

  // 4. Débit jamais nul entre 1 h et 4 h.
  if (heure >= 1 && heure < 4) {
    if (!s.debitNuitEnCours) {
      s.debitNuitEnCours = true;
      s.minutesDebit = s.minutesObservees = 0;
    }
    s.minutesObservees++;
    if (distribueMinute >= 0.01) s.minutesDebit++;
  } else if (s.debitNuitEnCours) {
    s.debitNuitEnCours = false;
    // Presque toute la plage doit avoir été observée (pas après un redémarrage à 3 h 50).
    if (heure == 4 && s.minutesObservees >= 170 && s.minutesDebit == s.minutesObservees)
      declarerFuite(s, Fuite::Permanente, 0);
  }
}

/** L'alerte est effacée et toutes les fenêtres repartent de zéro. */
constexpr void acquitterFuite(SurveillanceFuite& s) { s = SurveillanceFuite{}; }

constexpr const char* nomFuite(Fuite f) {
  switch (f) {
    case Fuite::Aucune: return "";
    case Fuite::Rupture: return "Rupture probable : le réservoir se vide très vite";
    case Fuite::Heure: return "Fuite entre les deux débitmètres";
    case Fuite::Nuit: return "Petite fuite vue pendant la nuit";
    case Fuite::Permanente: return "Le débit ne s'arrête jamais la nuit : fuite après le compteur ?";
  }
  return "?";
}
