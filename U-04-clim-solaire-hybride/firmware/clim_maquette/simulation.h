/*
  UNE MAQUETTE IMAGINAIRE (logique pure) : pièce, bac, glace, panneaux, batterie, réseau.
  Modèle très simple avec les valeurs ESTIMÉES de docs/calculs.md. Il sert à vérifier la logique du
  programme, PAS à prévoir les performances.
*/
#pragma once
#include "energie.h"

struct Simulation {
  double tPiece = 30, tBac = 20, glaceKg = 0;
  double soc = 50;
  double tExt = 30;
  double reseau230Wh = 0;
  float pSolaire = 0, pReseau = 0, pCharges = 0, tension = 13.2f;
  // Pannes provoquées
  bool nuage = false, capteurPieceAbsent = false, relaisColle = false;
};

/** heure : 0 à 24, avec décimales. */
constexpr void avancerSimulation(Simulation& s, const Froid& f, float heure, float dt) {
  const float x = (heure - 12) / 6, y = (heure - 14) / 10;
  s.tExt = 38 - 8 * (y * y < 1 ? y * y : 1);
  double soleil = x > -1 && x < 1 ? 160 * (1 - x * x) : 0;                  // W, 2 panneaux
  if (s.nuage) soleil *= 0.08;

  // ---- Chaleur ----
  const double cop = 1.5 + 0.05 * s.tBac > 1.8 ? 1.8 : (1.5 + 0.05 * s.tBac < 1.2 ? 1.2 : 1.5 + 0.05 * s.tBac);
  const double froid = f.compresseur ? 50 * cop : 0;
  const double versPiece = f.pompe ? 3.0 * (s.tPiece - s.tBac) : 0;
  s.tPiece += (1.2 * (s.tExt - s.tPiece) + 5 + (f.pompe ? 2 : 0) - versPiece) * dt / 12500;
  // La glace se forme ou fond selon l'écart entre le bac et 0 °C.
  double gel = -20 * s.tBac;
  if ((gel > 0 && s.glaceKg >= 1.5) || (gel < 0 && s.glaceKg <= 0)) gel = 0;
  s.glaceKg += gel * dt / 334000;
  s.tBac += (0.35 * (s.tExt - s.tBac) + versPiece + (f.pompe ? 8 : 0) + gel - froid) * dt / 19500;

  // ---- Électricité ----
  s.pCharges = 1.5f + (f.compresseur ? 50 : 0) + (f.pompe ? 7 : 0);
  s.pSolaire = (float)(s.soc >= 100 && soleil > s.pCharges ? s.pCharges : soleil);    // batterie pleine : le MPPT freine
  const bool reseauPossible = f.reseauAutorise || s.relaisColle;
  double manque = s.pCharges - s.pSolaire;
  s.pReseau = s.relaisColle && !f.reseauAutorise ? 5 : 0;
  if (reseauPossible && s.soc <= 10 && manque > 0) s.pReseau = (float)manque;          // la diode laisse passer
  manque -= s.pReseau;
  s.soc -= 100 * manque * dt / 3600 / 256;
  if (s.soc > 100) s.soc = 100;
  if (s.soc < 0) s.soc = 0;
  s.reseau230Wh += s.pReseau / 0.87 * dt / 3600;
  s.tension = s.soc >= 100 ? 14.2f : s.soc > 20 ? 13.2f : s.soc > 8 ? 12.9f : 12.4f;
}

constexpr EntreesFroid mesurerSimulation(const Simulation& s, float heure, Choix choix) {
  EntreesFroid e;
  e.choix = choix;
  e.heure = (int)heure;
  e.tPiece = s.capteurPieceAbsent ? ABSENT : (float)s.tPiece;
  e.tBac = (float)s.tBac;
  e.tBatterie = (float)s.tExt;
  e.tBoitier = (float)s.tExt + 8;
  e.energieValide = true;
  e.pSolaire = s.pSolaire;
  e.soc = (float)s.soc;
  e.tensionBus = s.tension;
  e.iReseau = s.pReseau / s.tension;
  return e;
}
