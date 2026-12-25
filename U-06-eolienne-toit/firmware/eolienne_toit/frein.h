/*
  LA SÉCURITÉ : MACHINE À ÉTATS DU FREIN (logique pure, testée dans tests/test_eolienne.cpp)
  etapeFrein() est appelée une fois par seconde. Le frein n'est desserré QUE dans l'état MARCHE.
  Si ce programme s'arrête, le frein se serre tout seul par le câblage (sécurité positive).
*/
#pragma once
#include "vent.h"

enum class Etat : uint8_t { Demarrage, Marche, FreinVentFort, FreinSurvitesse, FreinTension, Maintenance, Defaut };
enum class Cause : uint8_t {
  Aucune, VentMoyen, Rafale, Survitesse, Emballement, TensionBus, TensionBatterie, BatterieChaude,
  MesureElectrique, AnemometreMuet, HallMuet, TroisSurvitesses
};

// --- Seuils (README § 10 ; les baisser provisoirement pour l'essai E8) ---
constexpr float VENT_MOYEN_MAX = 15, RAFALE_MAX = 20;
constexpr float VENT_MOYEN_RETOUR = 12, RAFALE_RETOUR = 17;
constexpr float TOURS_MAX = 250, LAMBDA_MAX = 1.5f;
constexpr float BUS_MAX_V = 40, BATTERIE_MAX_V = 14.6f, BATTERIE_MAX_C = 50;

struct MesuresFrein {
  float vent = 0;                      // m/s, dernière seconde
  float ventMinute = 0;                // moyenne de la dernière minute environ
  float moyenne10 = 0, rafale = 0;
  float tours = 0;                     // tr/min du rotor
  bool electriqueOk = false;           // les trois mesures de courant répondent
  float busV = 0, batterieV = 0, eolienW = 0;
  float batterieC = ABSENT;            // sonde absente : simple alarme
};

struct Frein {
  Etat etat = Etat::Demarrage;
  Cause cause = Cause::Aucune;
  uint32_t dansEtatS = 0;
  uint32_t capteursOkS = 0, electriqueAbsentS = 0, anemometreMuetS = 0, hallMuetS = 0;
  uint32_t calmeS = 0, tensionOkS = 0, emballementS = 0;
  int survitessesDuJour = 0;
};

constexpr bool desserre(const Frein& f) { return f.etat == Etat::Marche; }
constexpr bool vitesseFreineeTropHaute(const Frein& f, float tours) {   // frein peu efficace : alarme (E12)
  return !desserre(f) && f.dansEtatS > 60 && tours > 60;
}

constexpr void compter(uint32_t& s, bool vrai) { s = vrai ? s + 1 : 0; }
constexpr void passer(Frein& f, Etat e, Cause c) {
  f.etat = e;
  f.cause = c;
  f.dansEtatS = 0;
}

constexpr Cause chercherVentFort(const MesuresFrein& m) {
  if (m.moyenne10 > VENT_MOYEN_MAX) return Cause::VentMoyen;
  return m.rafale > RAFALE_MAX ? Cause::Rafale : Cause::Aucune;
}
constexpr Cause chercherTension(const MesuresFrein& m) {
  if (!m.electriqueOk) return Cause::Aucune;
  if (m.busV > BUS_MAX_V) return Cause::TensionBus;
  if (m.batterieV > BATTERIE_MAX_V) return Cause::TensionBatterie;
  return m.batterieC > BATTERIE_MAX_C ? Cause::BatterieChaude : Cause::Aucune;
}

/** Une seconde de plus. */
constexpr void etapeFrein(Frein& f, const MesuresFrein& m) {
  f.dansEtatS++;
  compter(f.electriqueAbsentS, !m.electriqueOk);
  compter(f.anemometreMuetS, m.vent <= 0 && m.tours > 60);          // le rotor tourne, donc il y a du vent
  compter(f.hallMuetS, m.eolienW > 5 && m.tours <= 0);              // il produit, donc il tourne
  compter(f.capteursOkS, m.electriqueOk && f.anemometreMuetS == 0 && f.hallMuetS == 0);
  compter(f.calmeS, m.moyenne10 < VENT_MOYEN_RETOUR && m.rafale <= RAFALE_RETOUR);
  const Cause tension = chercherTension(m), vent = chercherVentFort(m);
  compter(f.tensionOkS, m.electriqueOk && tension == Cause::Aucune);
  // Le rotor a de l'inertie : dans une accalmie, λ monte sans danger. On compare donc au vent d'une minute.
  const float l = lambda(m.tours, m.ventMinute);
  compter(f.emballementS, desserre(f) && m.tours > 100 && l > LAMBDA_MAX);

  if (f.etat == Etat::Maintenance || f.etat == Etat::Defaut) return;   // sortie manuelle seulement

  // ---- Capteurs ----
  if (f.electriqueAbsentS >= 10 && f.etat != Etat::Demarrage) return passer(f, Etat::Defaut, Cause::MesureElectrique);
  if (f.anemometreMuetS >= 30) return passer(f, Etat::Defaut, Cause::AnemometreMuet);
  if (f.hallMuetS >= 10) return passer(f, Etat::Defaut, Cause::HallMuet);

  // ---- Seuils : serrer ----
  if (desserre(f)) {
    if (m.tours > TOURS_MAX || f.emballementS >= 10) {
      const Cause c = m.tours > TOURS_MAX ? Cause::Survitesse : Cause::Emballement;
      if (++f.survitessesDuJour >= 3) return passer(f, Etat::Defaut, Cause::TroisSurvitesses);
      return passer(f, Etat::FreinSurvitesse, c);
    }
    if (vent != Cause::Aucune) return passer(f, Etat::FreinVentFort, vent);
    if (tension != Cause::Aucune) return passer(f, Etat::FreinTension, tension);
    return;
  }

  // ---- Desserrer : la cause a disparu ET rien d'autre n'est au-dessus d'un seuil ----
  if (vent != Cause::Aucune || tension != Cause::Aucune || !m.electriqueOk) return;
  const bool pret = f.etat == Etat::Demarrage       ? f.capteursOkS >= 30 && f.dansEtatS >= 30
                    : f.etat == Etat::FreinVentFort   ? f.calmeS >= 600
                    : f.etat == Etat::FreinSurvitesse ? f.dansEtatS >= 1800 && f.calmeS >= 600
                                                      : f.tensionOkS >= 300;
  if (pret) passer(f, Etat::Marche, Cause::Aucune);
}

/** Bouton (appui long) ou commandes m / r. */
constexpr void demanderMaintenance(Frein& f) { passer(f, Etat::Maintenance, Cause::Aucune); }
constexpr void rearmer(Frein& f) {
  f = Frein{};                         // repart de DEMARRAGE : 30 s de contrôle des capteurs
}

constexpr const char* nomEtat(Etat e) {
  switch (e) {
    case Etat::Demarrage: return "DEMARRAGE";
    case Etat::Marche: return "MARCHE";
    case Etat::FreinVentFort: return "FREIN_VENT_FORT";
    case Etat::FreinSurvitesse: return "FREIN_SURVITESSE";
    case Etat::FreinTension: return "FREIN_TENSION";
    case Etat::Maintenance: return "MAINTENANCE";
    case Etat::Defaut: return "DEFAUT";
  }
  return "?";
}
constexpr const char* nomCause(Cause c) {
  switch (c) {
    case Cause::Aucune: return "";
    case Cause::VentMoyen: return "vent moyen trop fort";
    case Cause::Rafale: return "rafale";
    case Cause::Survitesse: return "rotor trop rapide";
    case Cause::Emballement: return "rotor qui s'emballe";
    case Cause::TensionBus: return "tension eolienne trop haute";
    case Cause::TensionBatterie: return "tension batterie trop haute";
    case Cause::BatterieChaude: return "batterie trop chaude";
    case Cause::MesureElectrique: return "mesure electrique absente";
    case Cause::AnemometreMuet: return "anemometre muet";
    case Cause::HallMuet: return "capteur du rotor muet";
    case Cause::TroisSurvitesses: return "3 survitesses dans la journee";
  }
  return "?";
}
