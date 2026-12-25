/*
  LE BILAN DU JOUR (logique pure, testée dans tests/test_clim.cpp ; formules : README § 10, calculs.md § 5)
*/
#pragma once
#include "energie.h"

constexpr float PRIX_KWH_FDJ = 49.8f;

struct Bilan {
  uint32_t date = 0;                   // 20261225 ; 0 = date inconnue
  double solaireWh = 0, reseauWh = 0, chargesWh = 0;    // sur le bus 12 V
  uint32_t acheteWh = 0;               // côté 230 V (PZEM)
  double degresHeures = 0;
  uint32_t mesureS = 0;                // 86 400 = journée sans trou
  uint32_t confortS = 0, confortPossibleS = 0;          // pièce entre 24 et 27 °C, de 10 h à 21 h
  uint32_t preS = 0, prePossibleS = 0; // pièce à 23 ± 0,5 °C, de 12 h à 15 h
  uint32_t compresseurS = 0, demarrages = 0, alarmes = 0;
  float socDebut = ABSENT, socFin = ABSENT, glaceMaxKg = 0, tExtMax = ABSENT;
};

struct Instant {
  int heure = -1;
  float pSolaire = ABSENT, pReseau = ABSENT, pCharges = ABSENT, tPiece = ABSENT, tExt = ABSENT, soc = 50, glaceKg = 0;
  bool compresseur = false, demarrage = false;
};

constexpr void ajouterInstant(Bilan& b, const Instant& i, float secondes) {
  const double h = secondes / 3600;
  const uint32_t s = (uint32_t)(secondes + 0.5f);
  if (present(i.pSolaire) && present(i.pReseau) && present(i.pCharges)) {
    b.solaireWh += i.pSolaire * h;
    b.reseauWh += i.pReseau * h;
    b.chargesWh += i.pCharges * h;
    b.mesureS += s;
  }
  if (i.tExt > 25) b.degresHeures += (i.tExt - 25) * h;
  if (present(i.tExt) && !(b.tExtMax >= i.tExt)) b.tExtMax = i.tExt;
  if (i.heure >= 10 && i.heure < 21) {
    b.confortPossibleS += s;
    if (i.tPiece >= 24 && i.tPiece <= 27) b.confortS += s;
    // Le pré-refroidissement à 23 °C est voulu : ce n'est pas un défaut de confort.
    else if (i.heure >= 12 && i.heure < 16 && i.tPiece >= 22.5f && i.tPiece < 24) b.confortS += s;
  }
  if (i.heure >= 12 && i.heure < 15) {
    b.prePossibleS += s;
    if (i.tPiece >= 22.5f && i.tPiece <= 23.5f) b.preS += s;
  }
  if (i.compresseur) b.compresseurS += s;
  if (i.demarrage) b.demarrages++;
  if (!present(b.socDebut)) b.socDebut = i.soc;
  b.socFin = i.soc;
  if (i.glaceKg > b.glaceMaxKg) b.glaceMaxKg = i.glaceKg;
}

/** 1 − réseau / charges, en %. */
constexpr double partSolaire(const Bilan& b) { return b.chargesWh > 1 ? 100 * (1 - b.reseauWh / b.chargesWh) : (double)ABSENT; }

/** La même, en comptant à part l'énergie prise dans la batterie et pas remise à la fin de la journée. */
constexpr double partSolaireCorrigee(const Bilan& b) {
  if (!(b.chargesWh > 1) || !present(b.socDebut)) return ABSENT;
  const double pris = (b.socDebut - b.socFin) / 100 * CAPACITE_WH;
  return 100 * (1 - (b.reseauWh + (pris > 0 ? pris : 0)) / b.chargesWh);
}
constexpr double pourcent(uint32_t a, uint32_t total) { return total ? 100.0 * a / total : (double)ABSENT; }

/** kWh achetés par °C·h : le seul chiffre comparable entre deux journées de températures différentes. */
constexpr double kwhParDegreHeure(const Bilan& b) { return b.degresHeures > 1 ? b.acheteWh / 1000.0 / b.degresHeures : (double)ABSENT; }

/** Économie du jour (FDJ) par rapport aux journées E4. reference : kWh/°C·h moyen de E4, 0 = pas encore mesuré. */
constexpr double economieFdj(const Bilan& b, double reference) {
  return reference > 0 ? (reference * b.degresHeures - b.acheteWh / 1000.0) * PRIX_KWH_FDJ : (double)ABSENT;
}
