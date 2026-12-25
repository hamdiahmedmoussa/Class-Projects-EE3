/*
  BATTERIE, USAGES PRIORITAIRES ET BILAN JOUR / NUIT (logique pure, testée dans tests/test_eolienne.cpp)
*/
#pragma once
#include "frein.h"

constexpr float CAPACITE_AH = 50;

struct Batterie {
  float soc = 50;                      // % ; 50 supposés jusqu'à la première charge complète
  uint32_t pleineS = 0, basseS = 0;
};

/** courantA > 0 : la batterie se charge. La tension d'une LiFePO4 est trop plate : on compte les Ah. */
constexpr void compterCharge(Batterie& b, float courantA, float tension, float secondes) {
  b.soc += 100 * courantA * secondes / 3600 / CAPACITE_AH;
  compter(b.pleineS, tension >= 14.0f && courantA > -0.5f && courantA < 2.5f);
  compter(b.basseS, tension < 12.2f);
  if (b.pleineS >= 60) b.soc = 100;
  if (b.basseS >= 30 && b.soc > 10) b.soc = 10;            // le comptage s'était trompé
  if (b.soc > 100) b.soc = 100;
  if (b.soc < 0) b.soc = 0;
}

struct Charges { bool prioritaire = false, secondaire = false; };

/** Prioritaire coupée à 15 % (retour 20 %), secondaire à 50 % (retour 55 %). */
constexpr void deciderCharges(Charges& c, float soc) {
  if (soc <= 15) c.prioritaire = false;
  else if (soc >= 20) c.prioritaire = true;
  if (soc <= 50) c.secondaire = false;
  else if (soc >= 55) c.secondaire = true;
}

/** Nuit : le soleil est couché d'après le calcul ET le panneau ne donne plus rien. */
constexpr bool faitNuit(float heure, Soleil s, float courantPanneauA) {
  return (heure < s.lever || heure >= s.coucher) && !(courantPanneauA >= 0.05f);
}

/** Une journée de mesure va d'un lever de soleil au suivant : elle contient UNE nuit entière. t : heure locale. */
constexpr long numeroJour(long long t, Soleil s) {
  const long jour = (long)(t / 86400);
  return (t % 86400) / 3600.0 >= s.lever ? jour : jour - 1;
}

struct Bilan {
  long jour = -1;
  double eolienJourWh = 0, eolienNuitWh = 0, solaireWh = 0, batterieWh = 0;
  double ventJour = 0, ventNuit = 0;   // sommes, à diviser par les secondes
  uint32_t secondesJour = 0, secondesNuit = 0;
  uint32_t marcheS = 0, freinages = 0;
  float rafaleMax = 0, toursMax = 0, socMin = 100, boitierMax = ABSENT, batterieMaxC = ABSENT;
};

struct Instant {
  bool nuit = false, marche = false;
  float vent = 0, rafale = 0, tours = 0, eolienW = ABSENT, solaireW = ABSENT, batterieW = ABSENT, soc = 50;
};
constexpr void ajouterInstant(Bilan& b, const Instant& i, float secondes) {
  const double h = secondes / 3600;
  const uint32_t s = (uint32_t)(secondes + 0.5f);
  if (present(i.eolienW)) (i.nuit ? b.eolienNuitWh : b.eolienJourWh) += i.eolienW * h;
  if (present(i.solaireW)) b.solaireWh += i.solaireW * h;
  if (present(i.batterieW)) b.batterieWh += i.batterieW * h;
  (i.nuit ? b.ventNuit : b.ventJour) += (double)i.vent * s;
  (i.nuit ? b.secondesNuit : b.secondesJour) += s;
  if (i.marche) b.marcheS += s;
  if (i.rafale > b.rafaleMax) b.rafaleMax = i.rafale;
  if (i.tours > b.toursMax) b.toursMax = i.tours;
  if (i.soc < b.socMin) b.socMin = i.soc;
}

/** INA228 : 20 bits signés, rangés dans 3 octets. */
constexpr int32_t decoderIna228(uint8_t a, uint8_t b, uint8_t c) {
  const int32_t v = (int32_t)(((uint32_t)a << 16 | b << 8 | c) >> 4);
  return v & 0x80000 ? v - 0x100000 : v;
}
