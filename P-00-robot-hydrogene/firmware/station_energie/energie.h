/*
  BATTERIE, BILAN DU JOUR ET STATION IMAGINAIRE (logique pure, testée dans tests/test_station.cpp)
*/
#pragma once
#include "hydrogene.h"

constexpr float CAPACITE_AH = 100;

struct Batterie {
  float soc = 50;                      // % ; 50 supposés jusqu'à la première charge complète
  uint32_t pleineS = 0, basseS = 0;
};

/** courantA > 0 : la batterie se charge. La tension d'une LiFePO4 est trop plate : on compte les Ah. */
constexpr void compterCharge(Batterie& b, float courantA, float tension) {
  b.soc += 100 * courantA / 3600 / CAPACITE_AH;
  b.pleineS = tension >= 14.0f && courantA > -1 && courantA < 5 ? b.pleineS + 1 : 0;
  b.basseS = tension < 12.2f ? b.basseS + 1 : 0;
  if (b.pleineS >= 60) b.soc = 100;
  if (b.basseS >= 30 && b.soc > 10) b.soc = 10;            // le comptage s'était trompé
  if (b.soc > 100) b.soc = 100;
  if (b.soc < 0) b.soc = 0;
}

struct Bilan {
  uint32_t date = 0;                   // 20261225
  double solaireWh = 0, eolienWh = 0, batterieWh = 0, electrolyseurWh = 0;
  double ventSomme = 0;
  uint32_t mesuresS = 0, productionS = 0, alarmes = 0;
  float litres = 0;                    // NL ESTIMÉS
  float panneauMax = ABSENT, pressionMax = 0, cartoucheMax = ABSENT, socMin = 100;
};

/** Énergie dépensée par NL et rendement PCI de l'électrolyseur, à partir d'une cartouche PESÉE (essais H2, H3). */
constexpr double litresDepuisMasse(double grammes) { return grammes / 0.0899; }
constexpr double whParLitre(double wh, double nl) { return nl > 0 ? wh / nl : (double)ABSENT; }
constexpr double rendementPci(double wh, double nl) { return wh > 0 ? 100 * nl * 3.00 / wh : (double)ABSENT; }

// ================== SIMULATION ==================
/** Valeurs INVENTÉES, proches des estimations de docs/calculs.md. Aucun hydrogène, aucune sortie commandée. */
struct Simulation {
  float solaireW = 0, eolienW = 0, electrolyseurW = 0, soc = 70, pression = 1.6f, cartouche = 32, vent = 5;
  bool fuite = false, sansEau = false, urgence = false, surpression = false;
};
constexpr void avancerSimulation(Simulation& s, const Production& p, float heure) {
  const float x = (heure - 12) / 6;
  s.solaireW = x > -1 && x < 1 ? 190 * (1 - x * x) : 0;
  s.eolienW = 24;
  s.electrolyseurW = electrolyseurEnMarche(p) ? 120 : 0;
  s.soc += (s.solaireW + s.eolienW - s.electrolyseurW - 1) / 3600 / 1280 * 100;
  if (s.soc > 100) s.soc = 100;
  if (s.soc < 0) s.soc = 0;
  // Le plateau de l'hydrure dépend de la température ; la pression monte pendant le remplissage.
  const float cible = electrolyseurEnMarche(p) ? 4 + p.litres / 20 * 3 : 1.6f;
  s.pression += (cible - s.pression) * 0.01f;
  s.cartouche += ((electrolyseurEnMarche(p) ? 38 : 32) - s.cartouche) * 0.001f;
}
constexpr Mesures mesurerSimulation(const Simulation& s) {
  Mesures m;
  m.arretUrgenceRelache = !s.urgence;
  m.detecteurOk = true;
  m.mq8[0] = s.fuite ? 2.0f : 1.0f;
  m.mq8[1] = 1.1f;
  m.pression[0] = s.surpression ? 11 : s.pression;
  m.pression[1] = s.pression;
  m.cartoucheC = s.cartouche;
  m.eau = !s.sansEau;
  m.electriqueOk = true;
  m.soc = s.soc;
  return m;
}
