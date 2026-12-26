/*
  QUELLE BOBINE ALLUMER, SÉCURITÉS ET BILAN D'UN PASSAGE (logique pure, testée dans tests/test_route.cpp)
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure manquante : jamais 0
constexpr bool mesure(float x) { return x == x; }

constexpr int NB_BOBINES = 8;
constexpr float PAS_M = 0.080f;                            // entre deux bobines
constexpr float VITESSE_MAX = 0.8f;                        // le véhicule fait 0,53 m/s au plus : plus vite = parasite
constexpr uint32_t SANS_PASSAGE_MS = 1000;                 // extinction sans nouveau capteur (0,1 m/s = 800 ms par pas)
constexpr uint32_t SANS_PUISSANCE_MS = 450;                // rien au-dessus de la bobine : extinction en moins de 0,5 s (X9)
constexpr float PUISSANCE_PRESENCE_W = 0.1f;
constexpr uint32_t RADIO_MAX_MS = 200;
constexpr float COURANT_MAX_A = 2.8f, TEMPERATURE_MAX = 60;
constexpr float SUPERCOND_PLEIN_V = 5.15f, SUPERCOND_REPRISE_V = 5.0f;   // module du véhicule réglé à 5,2 V
constexpr uint32_t STATIQUE_MAX_MS = 600000, STATIQUE_SANS_SONDE_MS = 60000;
constexpr float BUS_MAX_BALAYAGE_V = 7;                    // hors résonance à 15 V, le courant n'est pas maîtrisé

enum class Mode : uint8_t { Eteint, Statique, Dynamique };
enum class Defaut : uint8_t { Aucun, Bouton, Courant, Temperature, CapteurCourant, Clavier };
enum class Fin : uint8_t { Aucune, SansPassage, SansPuissance, Radio, Plein, BoutDePiste, DureeMax, Recul };

struct Mesures {
  bool boutonFerme = true;                                 // contact NF : ouvert = arrêt
  float courantA = 0;                                      // ABSENT = INA219 muet
  float temperatureMax = ABSENT;
  uint32_t ageRadioMs = 0xFFFFFFFF;
  float puissanceRecueW = ABSENT;
  float supercondV = ABSENT;
};

struct Route {
  Mode mode = Mode::Eteint;
  Defaut defaut = Defaut::Aucun;                           // bloqué jusqu'au réarmement
  Fin fin = Fin::Aucune;                                   // pourquoi la dernière bobine s'est éteinte
  int bobine = 0;                                          // 0 = aucune, sinon 1 à 8. UNE SEULE à la fois, par construction
  int capteur = 0;                                         // dernier capteur accepté
  uint32_t capteurUs = 0, allumeeMs = 0, puissanceMs = 0;
  float vitesse = ABSENT;
  bool plein = false;
  bool finDePiste = false;                                 // à envoyer au véhicule
  uint16_t suspects = 0;                                   // capteurs refusés (parasites)
};

constexpr void eteindre(Route& r, Fin f) {
  if (r.bobine) r.fin = f;
  r.bobine = 0;
}
constexpr void declencher(Route& r, Defaut d) {
  if (r.defaut == Defaut::Aucun) r.defaut = d;
  r.bobine = 0;
  r.mode = Mode::Eteint;
}
constexpr void allumer(Route& r, int n, uint32_t maintenantMs) {
  r.bobine = n;
  r.fin = Fin::Aucune;
  r.allumeeMs = r.puissanceMs = maintenantMs;
}
constexpr void changerMode(Route& r, Mode m, int n, uint32_t maintenantMs) {
  if (r.defaut != Defaut::Aucun) return;
  r.bobine = 0;
  r.capteur = 0;
  r.finDePiste = false;
  r.mode = m;
  if (m == Mode::Statique && n >= 1 && n <= NB_BOBINES) allumer(r, n, maintenantMs);
}

/**
  Le capteur n (1 à 8) a vu l'aimant, qui est 40 mm DEVANT la bobine du véhicule : allumer n éteint n − 1.
  Renvoie true si le capteur est accepté.
*/
constexpr bool surCapteur(Route& r, int n, uint32_t us, uint32_t ms, const Mesures& m) {
  if (r.mode != Mode::Dynamique || r.defaut != Defaut::Aucun || n < 1 || n > NB_BOBINES) return false;
  if (r.bobine) {                                          // passage en cours
    if (n == r.capteur) return false;                      // le même aimant, vu deux fois
    if (n < r.capteur) {                                   // recul : l'aimant n'est plus du bon côté
      eteindre(r, Fin::Recul);
      r.suspects++;
      return false;
    }
    const float dt = (uint32_t)(us - r.capteurUs) * 1e-6f;
    const float v = (n - r.capteur) * PAS_M / (dt > 1e-6f ? dt : 1e-6f);
    if (n - r.capteur > 2 || v > VITESSE_MAX) {            // au plus un capteur manqué
      r.suspects++;
      return false;
    }
    r.vitesse = v;
  } else {
    r.vitesse = ABSENT;
  }
  r.capteur = n;
  r.capteurUs = us;
  r.finDePiste = false;
  if (r.plein || m.ageRadioMs > RADIO_MAX_MS) {            // rien à recharger, ou véhicule muet
    eteindre(r, r.plein ? Fin::Plein : Fin::Radio);
    return true;
  }
  allumer(r, n, ms);
  return true;
}

/** À appeler toutes les 5 ms au plus. */
constexpr void surveiller(Route& r, const Mesures& m, uint32_t ms) {
  if (!m.boutonFerme) return declencher(r, Defaut::Bouton);
  if (mesure(m.temperatureMax) && m.temperatureMax > TEMPERATURE_MAX) return declencher(r, Defaut::Temperature);
  if (r.mode != Mode::Eteint && !mesure(m.courantA)) return declencher(r, Defaut::CapteurCourant);
  if (mesure(m.courantA) && m.courantA > COURANT_MAX_A) return declencher(r, Defaut::Courant);

  const bool radio = m.ageRadioMs <= RADIO_MAX_MS;
  if (radio && mesure(m.supercondV)) {
    if (m.supercondV >= SUPERCOND_PLEIN_V) r.plein = true;
    else if (m.supercondV < SUPERCOND_REPRISE_V) r.plein = false;
  } else if (radio) {
    r.plein = false;                                       // banc : une résistance à la place des supercondensateurs
  }
  if (!r.bobine) return;
  if (radio && r.plein) return eteindre(r, Fin::Plein);

  const uint32_t age = ms - r.allumeeMs;
  if (r.mode == Mode::Statique) {
    if (age >= (mesure(m.temperatureMax) ? STATIQUE_MAX_MS : STATIQUE_SANS_SONDE_MS)) {
      eteindre(r, Fin::DureeMax);
      r.mode = Mode::Eteint;
    }
    return;
  }
  if (!radio) return eteindre(r, Fin::Radio);
  if (mesure(m.puissanceRecueW) && m.puissanceRecueW >= PUISSANCE_PRESENCE_W) r.puissanceMs = ms;
  if (r.bobine == NB_BOBINES && mesure(r.vitesse) && age * 1e-3f * r.vitesse >= PAS_M) {   // le véhicule a dépassé la dernière bobine
    r.finDePiste = true;
    return eteindre(r, Fin::BoutDePiste);
  }
  if (ms - r.puissanceMs >= SANS_PUISSANCE_MS) return eteindre(r, Fin::SansPuissance);
  if (age >= SANS_PASSAGE_MS) return eteindre(r, Fin::SansPassage);
}

/** Réarmer : seulement si la cause a disparu. */
constexpr bool rearmer(Route& r, const Mesures& m) {
  if (!m.boutonFerme || !mesure(m.courantA) || m.courantA > COURANT_MAX_A) return false;
  if (mesure(m.temperatureMax) && m.temperatureMax > TEMPERATURE_MAX - 10) return false;
  r = Route{};
  return true;
}

// ================== BILAN D'UN PASSAGE (essai T9) ==================
struct Bilan {
  bool ouvert = false;
  uint32_t debutUs = 0, finUs = 0;
  int premier = 0, dernier = 0;
  double entreeJ = 0;
  float recueDebutJ = ABSENT, supercondDebutV = ABSENT;
};
struct Resultat { float dureeS, vitesse, entreeJ, recueJ, rendement, stockeeJ; };

constexpr void ouvrirBilan(Bilan& b, int n, uint32_t us, float recueJ, float supercondV) {
  b = Bilan{};
  b.ouvert = true;
  b.debutUs = b.finUs = us;
  b.premier = b.dernier = n;
  b.recueDebutJ = recueJ;
  b.supercondDebutV = supercondV;
}
constexpr void suivreBilan(Bilan& b, int n, uint32_t us) {
  b.dernier = n;
  b.finUs = us;
}
constexpr Resultat fermerBilan(Bilan& b, float recueJ, float supercondV, float capacite) {
  Resultat r{};
  b.ouvert = false;
  r.dureeS = (uint32_t)(b.finUs - b.debutUs) * 1e-6f;      // du premier au dernier capteur
  r.vitesse = r.dureeS > 0 ? (b.dernier - b.premier) * PAS_M / r.dureeS : ABSENT;
  r.entreeJ = (float)b.entreeJ;
  r.recueJ = recueJ - b.recueDebutJ;                       // ABSENT si l'un des deux manque
  if (r.recueJ < -0.01f) r.recueJ = ABSENT;                // le véhicule a redémarré pendant le passage
  r.rendement = r.entreeJ > 0.01f ? r.recueJ / r.entreeJ : ABSENT;
  r.stockeeJ = 0.5f * capacite * (supercondV * supercondV - b.supercondDebutV * b.supercondDebutV);
  return r;
}

constexpr const char* nomDefaut(Defaut d) {
  switch (d) {
    case Defaut::Aucun: return "aucun";
    case Defaut::Bouton: return "bouton d'arrêt";
    case Defaut::Courant: return "courant > 2,8 A";
    case Defaut::Temperature: return "température > 60 °C";
    case Defaut::CapteurCourant: return "INA219 muet";
    case Defaut::Clavier: return "arrêt au clavier";
  }
  return "?";
}
constexpr const char* nomFin(Fin f) {
  switch (f) {
    case Fin::Aucune: return "";
    case Fin::SansPassage: return "1 s sans nouveau capteur";
    case Fin::SansPuissance: return "aucune puissance reçue";
    case Fin::Radio: return "véhicule muet";
    case Fin::Plein: return "supercondensateurs pleins";
    case Fin::BoutDePiste: return "bout de piste";
    case Fin::DureeMax: return "durée maximale";
    case Fin::Recul: return "recul";
  }
  return "?";
}
