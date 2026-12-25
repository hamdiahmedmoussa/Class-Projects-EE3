/*
  L'EAU PRODUITE ET LE BILAN DU JOUR (logique pure, testée dans tests/test_station.cpp)
  Une journée va de 6 h à 6 h : le distillateur produit encore un peu le soir (docs/essais.md).
*/
#pragma once
#include "physique.h"

const int HEURE_DEBUT_JOUR = 6;
constexpr double KWH_PAR_KG = 2.4 / 3.6;     // chaleur latente : 2,4 MJ pour évaporer 1 kg d'eau

/** Numéro de la journée de mesure. t : secondes depuis 1970, à l'heure de Djibouti. */
constexpr long numeroJour(long long t) { return (long)((t - HEURE_DEBUT_JOUR * 3600) / 86400); }

// ================== PESÉE CONTINUE ==================
/*
  La bouteille se remplit de quelques grammes par minute. Si la masse saute (on vide la bouteille,
  on la change, on s'appuie dessus), ce n'est pas de l'eau produite : on attend 3 pesées calmes,
  puis on repart de la nouvelle masse. Les petites variations + et − du bruit s'annulent toutes seules.
*/
constexpr float SAUT_G = 30;                 // au-delà, en une minute : manipulation
constexpr float HAUSSE_MAX_G_MIN = 15;       // après une coupure, on accepte 15 g de plus par minute d'absence
constexpr float CALME_G = 15;

struct Pesee {
  bool prete = false;
  float retenue = 0;                     // dernière masse acceptée
  float attenteMin = 0;                  // temps depuis cette masse
  int calmes = 0;
  float precedente = 0, debutCalme = 0;
};

/** Une nouvelle pesée. Renvoie les grammes d'eau produits depuis la pesée d'avant. */
constexpr double peser(Pesee& p, float masse, float minutes) {
  p.attenteMin += minutes;
  if (!present(masse)) return 0;
  if (!p.prete) {
    p = Pesee{};
    p.prete = true;
    p.retenue = masse;
    return 0;
  }
  const float ecart = masse - p.retenue;
  const float hausseMax = SAUT_G + (p.attenteMin > 1 ? HAUSSE_MAX_G_MIN * (p.attenteMin - 1) : 0);
  double produit = 0;
  bool accepte = ecart > -SAUT_G && ecart < hausseMax;
  if (accepte) {
    produit = ecart;
  } else {
    const float d = masse - p.precedente;
    if (p.calmes > 0 && d < CALME_G && d > -CALME_G) {
      p.calmes++;
    } else {
      p.calmes = 1;
      p.debutCalme = masse;
    }
    p.precedente = masse;
    if (p.calmes >= 3) {
      accepte = true;
      produit = masse - p.debutCalme;    // l'eau tombée pendant qu'on attendait le calme
    }
  }
  if (accepte) {
    p.retenue = masse;
    p.attenteMin = 0;
    p.calmes = 0;
  }
  return produit;
}

// ================== BILAN ==================
struct Moyenne {
  double somme = 0;
  uint32_t n = 0;
};
constexpr void ajouter(Moyenne& m, double x) {
  if (!present(x)) return;
  m.somme += x;
  m.n++;
}
constexpr double valeur(const Moyenne& m) { return m.n ? m.somme / m.n : (double)ABSENT; }
constexpr void garderMax(float& max, float x) {
  if (present(x) && !(max >= x)) max = x;
}

struct Bilan {
  long jour = -1;
  float minutes = 0;                     // minutes réellement mesurées (1440 = journée complète)
  float minutesSoleil = 0;               // minutes où l'éclairement a été mesuré
  double eauG[2] = {0, 0};
  double soleilWh = 0;                   // Wh/m²
  double electriciteWh = 0;
  float minutesElec = 0;
  float minutesVentilateur = 0;
  Moyenne tds, tNuit, hrNuit, eauAirNuit;
  float absorbeurMax = ABSENT, litMax = ABSENT, boitierMax = ABSENT, airMax = ABSENT;
};

/** Ajoute une mesure qui représente « minutes » minutes (au plus 5 : un long trou n'est pas inventé). */
constexpr void ajouterMesure(Bilan& b, Pesee (&pesees)[2], const Mesures& m, float minutes, bool nuit, bool ventilateur) {
  const float duree = minutes < 5 ? minutes : 5;
  b.minutes += duree;
  for (int i = 0; i < 2; i++) b.eauG[i] += peser(pesees[i], m.masse[i], minutes);
  if (present(m.eclairement)) {
    b.soleilWh += m.eclairement * duree / 60;
    b.minutesSoleil += duree;
  }
  if (present(m.puissance)) {
    b.electriciteWh += m.puissance * duree / 60;
    b.minutesElec += duree;
  }
  if (ventilateur) b.minutesVentilateur += duree;
  if (present(m.masse[0]) && m.masse[0] > 50) ajouter(b.tds, m.tds);   // la sonde doit tremper
  if (nuit) {
    ajouter(b.tNuit, m.tAir);
    ajouter(b.hrNuit, m.hrAir);
    if (present(m.tAir) && present(m.hrAir)) ajouter(b.eauAirNuit, humiditeAbsolue(m.tAir, m.hrAir));
  }
  garderMax(b.absorbeurMax, m.tAbsorbeur);
  garderMax(b.litMax, m.sondes[LIT]);
  garderMax(b.boitierMax, m.sondes[BOITIER]);
  garderMax(b.airMax, m.tAir);
}

/** Journée exploitable : au moins 23 h de mesures, soleil compris. */
constexpr bool complete(const Bilan& b) { return b.minutes >= 1380 && b.minutesSoleil >= 1380; }

struct Indicateurs {
  double litres = ABSENT, litresParM2 = ABSENT, rendementPct = ABSENT, kwhSolaireParL = ABSENT;
};
/** Indicateurs de calculs.md § 2.1. En dessous de 10 g d'eau, « par litre » n'a pas de sens. */
constexpr Indicateurs indicateurs(const Bilan& b, int bouteille, double surfaceM2) {
  Indicateurs r;
  r.litres = b.eauG[bouteille] / 1000;
  r.litresParM2 = r.litres / surfaceM2;
  const double recuKwh = b.soleilWh / 1000 * surfaceM2;
  if (recuKwh > 0.01) r.rendementPct = 100 * r.litres * KWH_PAR_KG / recuKwh;
  if (b.eauG[bouteille] >= 10 && recuKwh > 0.01) r.kwhSolaireParL = recuKwh / r.litres;
  return r;
}
constexpr double kwhElectriqueParL(const Bilan& b) {
  const double g = b.eauG[0] + b.eauG[1];
  return g >= 10 && b.minutesElec > 0 ? b.electriciteWh / g : (double)ABSENT;   // Wh/g = kWh/kg
}
