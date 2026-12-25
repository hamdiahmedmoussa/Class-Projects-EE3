/*
  SÉCURITÉ DE L'HYDROGÈNE (logique pure, testée dans tests/test_station.cpp)
  etapeProduction() est appelée une fois par seconde.

    ATTENTE ──(bouton 3 s, tout est normal)──► VENTILATION (60 s) ──► PRODUCTION ──► PURGE_FIN (10 s) ──► ATTENTE
       ▲                                                  │ une seule anomalie, dans n'importe quel état
       └──(bouton 3 s, la cause a disparu)── ALARME ◄─────┘

  Principes :
    - la production ne démarre JAMAIS toute seule : quelqu'un doit appuyer, sur place ;
    - une alarme coupe tout dans la seconde et reste verrouillée ;
    - un capteur absent est traité comme un danger ;
    - l'arrêt d'urgence et le détecteur certifié coupent AUSSI par le câblage, sans ce programme.
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure absente : jamais remplacée par 0
constexpr bool present(double x) { return x == x; }

// --- Seuils. À REMPLACER par ceux du fabricant (électrolyseur, cartouches) avant le premier hydrogène. ---
constexpr float PRESSION_ARRET_BAR = 8, PRESSION_ALARME_BAR = 10;      // pressions relatives
constexpr float CARTOUCHE_MAX_C = 45;
constexpr float MQ8_HAUSSE_V = 0.4f;                       // au-dessus de l'air propre : indication, pas une mesure
constexpr float SOC_DEMARRAGE = 60, SOC_ARRET = 50;
constexpr uint32_t VENTILATION_S = 60, FIN_S = 10;
constexpr uint32_t CHAUFFE_MQ8_S = 300;
constexpr uint32_t SESSION_MAX_S = 4 * 3600;               // ensuite, quelqu'un doit appuyer de nouveau
constexpr float WH_PAR_NL = 5.5f;                          // ESTIMATION, à remplacer par la mesure H2

enum class Etat : uint8_t { Attente, Ventilation, Production, Fin, Alarme };
enum class Cause : uint8_t {
  Aucune, ArretUrgence, DetecteurCertifie, Mq8, Mq8Absent, Surpression, PressionAbsente, CartoucheChaude, SondeAbsente, MesureElectrique
};
enum class Refus : uint8_t { Aucun, Interdit, Chauffe, BatterieBasse, PasDEau, PressionHaute, QuantiteAtteinte };

struct Mesures {
  bool arretUrgenceRelache = false;                        // contact fermé
  bool detecteurOk = false;                                // contact NF du détecteur certifié
  float mq8[2] = {ABSENT, ABSENT};                         // V, aux bornes du capteur
  float pression[2] = {ABSENT, ABSENT};                    // bar : sortie de l'électrolyseur, cartouches
  float cartoucheC = ABSENT;                               // la plus chaude
  bool eau = false;
  bool electriqueOk = false;
  float soc = 0;
};

struct Production {
  Etat etat = Etat::Attente;
  Cause cause = Cause::Aucune;
  uint32_t dansEtatS = 0;
  uint32_t depuisAllumageS = 0;
  uint32_t sessionS = 0;
  float mq8Propre[2] = {ABSENT, ABSENT};                   // tension dans l'air propre, apprise après la chauffe
  float litres = 0;                                        // NL ESTIMÉS de la session
};

constexpr bool ventiler(const Production& p) { return p.etat != Etat::Attente; }
constexpr bool vanneOuverte(const Production& p) { return p.etat == Etat::Production || p.etat == Etat::Fin; }
constexpr bool electrolyseurEnMarche(const Production& p) { return p.etat == Etat::Production; }

constexpr Cause chercherCause(const Production& p, const Mesures& m) {
  if (!m.arretUrgenceRelache) return Cause::ArretUrgence;
  if (!m.detecteurOk) return Cause::DetecteurCertifie;
  for (float v : m.mq8) if (!present(v)) return Cause::Mq8Absent;
  for (int i = 0; i < 2; i++) if (m.mq8[i] > p.mq8Propre[i] + MQ8_HAUSSE_V) return Cause::Mq8;   // faux tant que l'air propre est inconnu
  for (float b : m.pression) if (!present(b)) return Cause::PressionAbsente;
  for (float b : m.pression) if (b >= PRESSION_ALARME_BAR) return Cause::Surpression;
  if (!present(m.cartoucheC)) return Cause::SondeAbsente;
  if (m.cartoucheC > CARTOUCHE_MAX_C) return Cause::CartoucheChaude;
  if (!m.electriqueOk) return Cause::MesureElectrique;
  return Cause::Aucune;
}

/** Pourquoi on ne peut pas (ou plus) produire, sans que ce soit une alarme. */
constexpr Refus chercherRefus(const Production& p, const Mesures& m, bool autorise, float quantiteMaxNl, bool demarrage) {
  if (!autorise) return Refus::Interdit;
  if (p.depuisAllumageS < CHAUFFE_MQ8_S) return Refus::Chauffe;
  if (!m.eau) return Refus::PasDEau;
  if (m.soc < (demarrage ? SOC_DEMARRAGE : SOC_ARRET)) return Refus::BatterieBasse;
  for (float b : m.pression) if (b >= PRESSION_ARRET_BAR) return Refus::PressionHaute;
  if (!demarrage && p.litres >= quantiteMaxNl) return Refus::QuantiteAtteinte;
  return Refus::Aucun;
}

constexpr void passer(Production& p, Etat e, Cause c) {
  p.etat = e;
  p.cause = c;
  p.dansEtatS = 0;
}

/**
 * Une seconde de plus. bouton : appui de 3 s qui vient d'être reconnu. watts : puissance de l'électrolyseur.
 * autorise : HYDROGENE_AUTORISE de config.h. Renvoie la raison d'un refus ou d'un arrêt normal.
 */
constexpr Refus etapeProduction(Production& p, const Mesures& m, bool bouton, float watts, bool autorise, float quantiteMaxNl) {
  p.dansEtatS++;
  p.depuisAllumageS++;
  // L'air propre s'apprend une seule fois, à la fin de la chauffe et avant toute production.
  if (p.depuisAllumageS == CHAUFFE_MQ8_S) for (int i = 0; i < 2; i++) p.mq8Propre[i] = m.mq8[i];

  const Cause cause = chercherCause(p, m);
  if (p.etat == Etat::Alarme) {
    if (cause != Cause::Aucune) p.cause = cause;           // on montre la cause actuelle
    else if (bouton) passer(p, Etat::Attente, Cause::Aucune);
    return Refus::Aucun;
  }
  // Sans hydrogène autorisé, l'installation est encore en construction : les capteurs manquent, c'est normal.
  if (cause != Cause::Aucune && autorise) {
    passer(p, Etat::Alarme, cause);
    return Refus::Aucun;
  }

  switch (p.etat) {
    case Etat::Attente:
      if (bouton) {
        const Refus r = chercherRefus(p, m, autorise, quantiteMaxNl, true);
        if (r != Refus::Aucun) return r;
        p.litres = 0;
        p.sessionS = 0;
        passer(p, Etat::Ventilation, Cause::Aucune);
      }
      return Refus::Aucun;
    case Etat::Ventilation:
      if (bouton) passer(p, Etat::Attente, Cause::Aucune);
      else if (p.dansEtatS >= VENTILATION_S) passer(p, Etat::Production, Cause::Aucune);
      return Refus::Aucun;
    case Etat::Production: {
      p.sessionS++;
      if (watts > 0) p.litres += watts / 3600 / WH_PAR_NL;
      const Refus r = chercherRefus(p, m, autorise, quantiteMaxNl, false);
      if (bouton || r != Refus::Aucun || p.sessionS >= SESSION_MAX_S) passer(p, Etat::Fin, Cause::Aucune);
      return r;
    }
    case Etat::Fin:                                        // électrolyseur coupé, la vanne se ferme ensuite
      if (p.dansEtatS >= FIN_S) passer(p, Etat::Attente, Cause::Aucune);
      return Refus::Aucun;
    case Etat::Alarme: break;
  }
  return Refus::Aucun;
}

// ================== CAPTEURS ==================
/** Capteur 0,5 - 4,5 V pour 0 - 30 bar. Hors de cette plage : fil coupé ou court-circuit. */
constexpr float pressionBar(float volts) {
  if (!(volts >= 0.3f && volts <= 4.7f)) return ABSENT;
  const float b = (volts - 0.5f) / 4 * 30;
  return b > 0 ? b : 0;
}
/** MQ-8 : une tension presque nulle ou à fond n'est pas une mesure. */
constexpr float mq8Volts(float volts) { return volts > 0.05f && volts < 4.9f ? volts : ABSENT; }

/** Essai H0 : perte de pression en %, corrigée de la température. Pressions relatives (bar), températures (°C). */
constexpr float pertePourcent(float p1, float t1, float p2, float t2) {
  const float a1 = p1 + 1.013f, a2 = (p2 + 1.013f) * (t1 + 273.15f) / (t2 + 273.15f);
  return 100 * (a1 - a2) / a1;
}

constexpr const char* nomEtat(Etat e) {
  switch (e) {
    case Etat::Attente: return "ATTENTE";
    case Etat::Ventilation: return "VENTILATION";
    case Etat::Production: return "PRODUCTION";
    case Etat::Fin: return "FIN";
    case Etat::Alarme: return "ALARME";
  }
  return "?";
}
constexpr const char* nomCause(Cause c) {
  switch (c) {
    case Cause::Aucune: return "";
    case Cause::ArretUrgence: return "arret d'urgence";
    case Cause::DetecteurCertifie: return "DETECTEUR D'HYDROGENE";
    case Cause::Mq8: return "HYDROGENE (MQ-8)";
    case Cause::Mq8Absent: return "capteur MQ-8 absent";
    case Cause::Surpression: return "surpression";
    case Cause::PressionAbsente: return "capteur de pression absent";
    case Cause::CartoucheChaude: return "cartouche trop chaude";
    case Cause::SondeAbsente: return "sonde de cartouche absente";
    case Cause::MesureElectrique: return "mesure electrique absente";
  }
  return "?";
}
constexpr const char* nomRefus(Refus r) {
  switch (r) {
    case Refus::Aucun: return "";
    case Refus::Interdit: return "hydrogene interdit (HYDROGENE_AUTORISE false, essai S0 pas fait)";
    case Refus::Chauffe: return "les capteurs MQ-8 chauffent (5 min)";
    case Refus::BatterieBasse: return "batterie trop basse";
    case Refus::PasDEau: return "plus d'eau";
    case Refus::PressionHaute: return "pression d'arret atteinte";
    case Refus::QuantiteAtteinte: return "quantite demandee atteinte";
  }
  return "?";
}
