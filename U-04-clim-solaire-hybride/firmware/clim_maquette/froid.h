/*
  LA MACHINE À ÉTATS DU FROID (logique pure, testée dans tests/test_clim.cpp)
  etapeFroid() est appelée une fois par seconde. Elle ne touche à aucune broche : elle décide
  du compresseur, de la pompe (avec le ventilateur) et de l'autorisation du réseau.

    NUIT (21 h - 8 h) ──(soleil)──► CHARGE_SOLAIRE ◄──(12 h - 15 h, soleil fort)──► PRE_REFROIDISSEMENT
          │ (10 h, pas de soleil)        │ (16 h, ou 30 min sans soleil)                    │
          └──────────────► RESTITUTION ◄─┴──────────────────────────────────────────────────┘
                               │ (pièce > 28 °C et bac > 10 °C)      le soleil revient avant 16 h → CHARGE_SOLAIRE
                               ▼
                         APPOINT_RESEAU
    REFERENCE : journée de comparaison, choisie sur la page.   DEFAUT : tout arrêté, réseau autorisé.

  LA RÈGLE DU PROJET : la glace n'est JAMAIS fabriquée avec le réseau. Le compresseur ne descend
  sous 0 °C que dans les modes solaires, et le réseau y est coupé tant qu'il tourne.
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure absente : jamais remplacée par 0
constexpr bool present(double x) { return x == x; }

enum class Mode : uint8_t { Nuit, ChargeSolaire, PreRefroidissement, Restitution, AppointReseau, Reference, Defaut, Arret };
enum class Choix : uint8_t { Automatique, Reference, Arret };   // choisi sur la page
enum class Defaut : uint8_t { Aucun, Horloge, CapteurPiece, CapteurBac, CapteurSecurite, CapteurEnergie, BoitierChaud, BatterieChaude };

// --- Réglages (à ajuster pendant les essais) ---
constexpr float SOLEIL_W = 40, SOLEIL_SOC = 60;            // il y a du soleil : P > 40 W OU batterie > 60 %
constexpr float SANS_SOLEIL_W = 20, SANS_SOLEIL_SOC = 50;  // il n'y en a plus : P < 20 W ET batterie < 50 %
constexpr float SOLEIL_FORT_W = 80, SOLEIL_FORT_SOC = 80;  // de quoi pré-refroidir
constexpr float PIECE_JOUR = 25, PIECE_PRE = 23, PIECE_SOIR = 26, HYSTERESIS = 0.3f;
constexpr float GLACE_BAS = -4, GLACE_HAUT = -2;           // bac pendant la fabrication de glace
constexpr float DIRECT_BAS = 4, DIRECT_HAUT = 6;           // bac en « clim directe » : pas de glace
constexpr uint32_t COMPRESSEUR_MIN_S = 300;                // 5 min de marche, 5 min d'arrêt au minimum
constexpr uint32_t NUAGE_MAX_S = 1800;

struct EntreesFroid {
  Choix choix = Choix::Automatique;
  int heure = -1;                                          // -1 : horloge pas réglée
  float tPiece = ABSENT, tBac = ABSENT, tBatterie = ABSENT, tBoitier = ABSENT;
  bool energieValide = false;                              // les trois INA226 répondent
  float pSolaire = 0, soc = 50, tensionBus = 13;
  float iReseau = 0;                                       // A fournis par le réseau (INA226 n° 2)
};

struct Froid {
  Mode mode = Mode::Nuit;
  Defaut defaut = Defaut::Aucun;
  bool compresseur = false;
  bool pompe = false;
  bool reseauAutorise = true;
  bool batterieFaible = false;
  bool demandeBac = false;                                 // thermostat du bac
  uint32_t compresseurDepuisS = 0;                         // temps depuis le dernier changement (0 à l'allumage : prudence)
  uint32_t soleilS = 0, sansSoleilS = 0, epuiseeS = 0, sansDefautS = 0, reseauColleS = 0;
};

constexpr bool modeSolaire(Mode m) { return m == Mode::ChargeSolaire || m == Mode::PreRefroidissement || m == Mode::Restitution; }
constexpr bool reseauColle(const Froid& f) { return f.reseauColleS >= 30; }

constexpr Defaut chercherDefaut(const EntreesFroid& e) {
  if (!present(e.tPiece)) return Defaut::CapteurPiece;
  if (!present(e.tBac)) return Defaut::CapteurBac;
  if (!present(e.tBatterie) || !present(e.tBoitier)) return Defaut::CapteurSecurite;
  if (!e.energieValide) return Defaut::CapteurEnergie;
  if (e.tBoitier > 60) return Defaut::BoitierChaud;
  if (e.tBatterie > 50) return Defaut::BatterieChaude;
  if (e.heure < 0) return Defaut::Horloge;
  return Defaut::Aucun;
}

constexpr Mode modeSuivant(const Froid& f, const EntreesFroid& e) {
  if (e.choix == Choix::Arret) return Mode::Arret;
  if (f.defaut != Defaut::Aucun) return Mode::Defaut;
  if (f.mode == Mode::Defaut && f.sansDefautS < 300) return Mode::Defaut;   // la cause a disparu depuis 5 min ?
  if (e.choix == Choix::Reference) return Mode::Reference;
  if (e.heure >= 21 || e.heure < 8) return Mode::Nuit;

  const bool plusDeSoleil = f.sansSoleilS >= NUAGE_MAX_S;
  switch (f.mode) {
    case Mode::ChargeSolaire:
      if (e.heure >= 16 || plusDeSoleil) return Mode::Restitution;
      if (e.heure >= 12 && e.heure < 15 && (e.pSolaire > SOLEIL_FORT_W || e.soc > SOLEIL_FORT_SOC)) return Mode::PreRefroidissement;
      return f.mode;
    case Mode::PreRefroidissement:
      if (e.heure >= 16 || plusDeSoleil) return Mode::Restitution;
      return e.heure >= 15 ? Mode::ChargeSolaire : f.mode;
    case Mode::Restitution:
    case Mode::AppointReseau:
      if (e.heure < 16 && f.soleilS >= 300) return Mode::ChargeSolaire;
      return f.epuiseeS >= 60 ? Mode::AppointReseau : f.mode;
    default:                                               // le matin, ou un redémarrage en pleine journée
      if (e.heure < 16 && f.soleilS >= 60) return Mode::ChargeSolaire;
      return e.heure >= 10 ? Mode::Restitution : Mode::Nuit;
  }
}

constexpr float consignePiece(Mode m) {
  switch (m) {
    case Mode::ChargeSolaire:
    case Mode::Reference: return PIECE_JOUR;
    case Mode::PreRefroidissement: return PIECE_PRE;
    default: return PIECE_SOIR;
  }
}

constexpr void compter(uint32_t& s, bool vrai) { s = vrai ? s + 1 : 0; }

/** Une seconde de plus. */
constexpr void etapeFroid(Froid& f, const EntreesFroid& e) {
  // ---- Ce qui se passe depuis combien de temps ----
  f.compresseurDepuisS++;
  compter(f.soleilS, e.energieValide && (e.pSolaire > SOLEIL_W || e.soc > SOLEIL_SOC));
  compter(f.sansSoleilS, !e.energieValide || (e.pSolaire < SANS_SOLEIL_W && e.soc < SANS_SOLEIL_SOC));
  compter(f.epuiseeS, e.tPiece > 28 && e.tBac > 10);
  compter(f.reseauColleS, !f.reseauAutorise && e.iReseau > 0.1f);
  f.defaut = chercherDefaut(e);
  compter(f.sansDefautS, f.defaut == Defaut::Aucun);
  if (e.soc < 15 || e.tensionBus < 12.7f) f.batterieFaible = true;
  else if (e.soc > 30 && e.tensionBus > 13.0f) f.batterieFaible = false;

  // ---- Mode ----
  const Mode avant = f.mode;
  f.mode = modeSuivant(f, e);
  const bool solaire = modeSolaire(f.mode);
  const bool referenceActive = f.mode == Mode::Reference && e.heure >= 9 && e.heure < 21;
  const bool direct = f.mode == Mode::AppointReseau || referenceActive;

  // ---- Compresseur ----
  const float bas = solaire ? GLACE_BAS : DIRECT_BAS, haut = solaire ? GLACE_HAUT : DIRECT_HAUT;
  if (e.tBac <= bas) f.demandeBac = false;
  else if (e.tBac >= haut) f.demandeBac = true;
  else if (f.mode != avant && !solaire) f.demandeBac = false;

  bool voulu = f.demandeBac && (solaire || direct);
  const bool interdit = solaire && (f.batterieFaible || reseauColle(f));
  if (interdit) voulu = false;
  if (f.mode == Mode::Restitution) {                       // seulement avec le soleil qui reste, et jamais après 18 h
    if (e.heure >= 18 || f.sansSoleilS >= 60 || (!f.compresseur && f.soleilS < 60)) voulu = false;
  }
  const bool arretImmediat = interdit || f.mode != avant || !(solaire || direct);
  if (voulu != f.compresseur && (f.compresseurDepuisS >= COMPRESSEUR_MIN_S || (!voulu && arretImmediat))) {
    f.compresseur = voulu;
    f.compresseurDepuisS = 0;
  }

  // ---- Réseau : interdit dans les modes solaires, sauf batterie faible (le compresseur est alors déjà arrêté) ----
  f.reseauAutorise = !solaire || (f.batterieFaible && !f.compresseur);

  // ---- Pièce : pompe + ventilateur ----
  const float consigne = consignePiece(f.mode);
  if (!(solaire || direct) || !(e.tBac < e.tPiece - 2)) f.pompe = false;   // un bac tiède ne refroidit rien
  else if (e.tPiece > consigne + HYSTERESIS) f.pompe = true;
  else if (e.tPiece < consigne - HYSTERESIS) f.pompe = false;
}

constexpr const char* nomMode(Mode m) {
  switch (m) {
    case Mode::Nuit: return "Nuit";
    case Mode::ChargeSolaire: return "Charge solaire";
    case Mode::PreRefroidissement: return "Pré-refroidissement";
    case Mode::Restitution: return "Restitution de la glace";
    case Mode::AppointReseau: return "Appoint du réseau";
    case Mode::Reference: return "Journée de référence";
    case Mode::Defaut: return "Défaut";
    case Mode::Arret: return "Arrêt demandé";
  }
  return "?";
}
constexpr const char* nomDefaut(Defaut d) {
  switch (d) {
    case Defaut::Aucun: return "";
    case Defaut::Horloge: return "horloge pas réglée";
    case Defaut::CapteurPiece: return "capteur de la pièce absent";
    case Defaut::CapteurBac: return "sonde du bac absente";
    case Defaut::CapteurSecurite: return "sonde de la batterie ou du boîtier absente";
    case Defaut::CapteurEnergie: return "mesure électrique absente";
    case Defaut::BoitierChaud: return "boîtier au-dessus de 60 °C";
    case Defaut::BatterieChaude: return "batterie au-dessus de 50 °C";
  }
  return "?";
}
