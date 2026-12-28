/*
  L'ÉNERGIE À BORD (logique pure : rien ici ne dépend de l'ESP32 ; testée dans tests/test_bord.cpp)

    ARRÊT ──(armé par une personne, pile demandée)──► VENTILATION 10 s ──► DÉMARRAGE (vanne) ──► PILE (vanne + relais)
      ▲                                                                                              │
      └────────────── FERMETURE (relais coupé, vanne fermée, ventilateur 30 s) ◄─────────────────────┘
    Une anomalie, dans n'importe quel état : ALARME. Tout est coupé, sauf le ventilateur. Une personne doit la lever.

  Principes, les mêmes que pour la station :
    - l'hydrogène ne s'ouvre jamais sans qu'une personne ait tenu le bouton 3 s, sur place ;
    - un capteur de sécurité absent est traité comme un danger ;
    - l'arrêt d'urgence coupe AUSSI la vanne par le câblage, sans ce programme.
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");
constexpr bool present(float x) { return x == x; }

// --- Seuils. À REMPLACER par ceux du fabricant de la pile avant le premier hydrogène. ---
constexpr float PRESSION_MAX_BAR = 1.0f;                   // relative, entre le détendeur et la pile
constexpr float PILE_MAX_C = 65, CARTOUCHE_MAX_C = 45;
constexpr float MQ8_HAUSSE_V = 0.4f;                       // au-dessus de l'air propre : une indication, pas une mesure
constexpr float CELLULE_MIN_V = 0.45f;                     // au-dessous, la pile s'abîme : on la soulage
constexpr float CELLULE_PRETE_V = 0.80f;                   // à vide, l'hydrogène est arrivé
constexpr uint32_t CHAUFFE_MQ8_S = 300, VENTILATION_S = 10, DEMARRAGE_MAX_S = 20, FERMETURE_S = 30;
constexpr uint32_t SESSION_MAX_S = 5 * 3600;               // ensuite, une personne doit réarmer
constexpr uint32_t SILENCE_PI_S = 10;                      // Raspberry Pi muet : arrêt normal de la pile

// --- Hydrogène compté par la loi de Faraday (docs/calculs.md, section 4) ---
constexpr float FARADAY = 96485, NL_PAR_MOL = 22.414f, PURGES = 1.10f;
constexpr float WH_PAR_NL = 1.25f;                         // sur le bus : 25 Wh pour 20 NL (ESTIMATION, à mesurer à l'essai H4)
constexpr float nlParSeconde(float ampereS, int cellules) { return ampereS > 0 ? cellules * ampereS / (2 * FARADAY) * NL_PAR_MOL * PURGES : 0; }

enum class Etat : uint8_t { Arret, Ventilation, Demarrage, Pile, Fermeture, Alarme };
enum class Cause : uint8_t { Aucune, ArretUrgence, Mq8, Mq8Absent, Surpression, PressionAbsente, PileChaude, CartoucheChaude, SondeAbsente, MesureAbsente, PasDeDemarrage };
enum class Refus : uint8_t { Aucun, Interdit, PasArme, Chauffe, CartouchesVides, PileFatiguee };

constexpr const char* nomEtat(Etat e) {
  constexpr const char* N[] = {"arret", "ventilation", "demarrage", "pile", "fermeture", "ALARME"};
  return N[(int)e];
}
constexpr const char* nomCause(Cause c) {
  constexpr const char* N[] = {"aucune", "arret d'urgence", "hydrogene detecte (MQ-8)", "MQ-8 absent", "surpression", "capteur de pression absent",
                               "pile trop chaude", "cartouche trop chaude", "sonde de temperature absente", "mesure electrique absente", "la pile ne demarre pas"};
  return N[(int)c];
}
constexpr const char* nomRefus(Refus r) {
  constexpr const char* N[] = {"", "hydrogene interdit dans config.h", "pas arme : tenir le bouton 3 s", "MQ-8 en chauffe (5 min)", "cartouches vides", "tension de la pile trop basse"};
  return N[(int)r];
}

struct Mesures {
  bool arretUrgenceRelache = false;                        // contact fermé
  float mq8 = ABSENT;                                      // V, aux bornes du capteur
  float pression = ABSENT;                                 // bar
  float pileC = ABSENT, cartoucheC = ABSENT;
  float pileV = ABSENT, pileA = ABSENT;
};

struct Bord {
  Etat etat = Etat::Arret;
  Cause cause = Cause::Aucune;
  Refus refus = Refus::Aucun;                              // pourquoi la pile n'est pas en marche
  bool arme = false, demande = false;
  bool parLePi = false;                                    // la demande vient du Raspberry Pi : elle doit être répétée
  uint32_t dansEtatS = 0, allumageS = 0, sessionS = 0, silencePiS = 0, faibleS = 0;
  float mq8Propre = ABSENT;
  float litres = 0;                                        // NL restants dans les cartouches
};

constexpr bool vanneOuverte(const Bord& b) { return b.etat == Etat::Demarrage || b.etat == Etat::Pile; }
constexpr bool relaisFerme(const Bord& b) { return b.etat == Etat::Pile; }
constexpr bool ventiler(const Bord& b) { return b.etat != Etat::Arret; }

constexpr Cause chercherCause(const Bord& b, const Mesures& m) {
  if (!m.arretUrgenceRelache) return Cause::ArretUrgence;
  if (!present(m.mq8)) return Cause::Mq8Absent;
  if (m.mq8 > b.mq8Propre + MQ8_HAUSSE_V) return Cause::Mq8;             // faux tant que l'air propre est inconnu
  if (!present(m.pression)) return Cause::PressionAbsente;
  if (m.pression >= PRESSION_MAX_BAR) return Cause::Surpression;
  if (!present(m.pileC) || !present(m.cartoucheC)) return Cause::SondeAbsente;
  if (m.pileC > PILE_MAX_C) return Cause::PileChaude;
  if (m.cartoucheC > CARTOUCHE_MAX_C) return Cause::CartoucheChaude;
  if (!present(m.pileV) || !present(m.pileA)) return Cause::MesureAbsente;
  return Cause::Aucune;
}

constexpr void passer(Bord& b, Etat e, Cause c = Cause::Aucune) {
  b.etat = e;
  b.cause = c;
  b.dansEtatS = 0;
}

constexpr Refus chercherRefus(const Bord& b, bool autorise) {
  if (!autorise) return Refus::Interdit;
  if (!b.arme) return Refus::PasArme;
  if (b.allumageS < CHAUFFE_MQ8_S) return Refus::Chauffe;
  if (b.litres <= 0) return Refus::CartouchesVides;
  return Refus::Aucun;
}

/** Bouton tenu 3 s, par une personne : lève une alarme dont la cause a disparu, arme et démarre, ou arrête et désarme. */
constexpr void bouton(Bord& b, const Mesures& m) {
  if (b.etat == Etat::Alarme) {
    if (chercherCause(b, m) == Cause::Aucune) passer(b, Etat::Arret);
    return;                                                // lever l'alarme ne réarme pas : il faut un second appui
  }
  b.arme = b.demande = !b.arme;
  b.parLePi = false;
  b.sessionS = 0;
}

/** Demande du Raspberry Pi, à répéter au moins toutes les 10 s. Sans effet si personne n'a armé. */
constexpr void demanderPi(Bord& b, bool marche) {
  if (!b.arme) return;
  b.demande = marche;
  b.parLePi = true;
  b.silencePiS = 0;
}

/** Cartouches changées ou pesées : seulement vanne fermée. Vrai si accepté. */
constexpr bool nouveauxLitres(Bord& b, float nl) {
  if (b.etat != Etat::Arret || !(nl >= 0 && nl <= 80)) return false;     // 4 cartouches de 20 NL au plus
  b.litres = nl;
  return true;
}

/** Une seconde de plus. */
constexpr void etapeBord(Bord& b, const Mesures& m, bool autorise, int cellules) {
  b.dansEtatS++;
  b.allumageS++;
  if (b.allumageS == CHAUFFE_MQ8_S) b.mq8Propre = m.mq8;                 // l'air propre s'apprend une fois, avant tout hydrogène
  if (b.arme && ++b.sessionS >= SESSION_MAX_S) b.arme = b.demande = false;
  if (b.parLePi && ++b.silencePiS > SILENCE_PI_S) b.demande = false;

  const Cause cause = chercherCause(b, m);
  if (b.etat == Etat::Alarme) {
    if (cause != Cause::Aucune) b.cause = cause;
    return;
  }
  if (cause != Cause::Aucune && autorise) {                              // sans hydrogène autorisé, les capteurs peuvent manquer
    b.arme = b.demande = false;
    return passer(b, Etat::Alarme, cause);
  }
  if (vanneOuverte(b)) {
    const float nl = nlParSeconde(m.pileA, cellules);
    b.litres = b.litres > nl ? b.litres - nl : 0;
  }
  const Refus r = chercherRefus(b, autorise);
  const bool marche = b.demande && r == Refus::Aucun;
  if (b.demande) b.refus = r;

  switch (b.etat) {
    case Etat::Arret:
      if (marche) passer(b, Etat::Ventilation);
      else if (b.demande && !b.parLePi) b.arme = b.demande = false;      // refusé : jamais de démarrage en retard, il faut appuyer de nouveau
      break;
    case Etat::Ventilation:
      if (!marche) passer(b, Etat::Arret);
      else if (b.dansEtatS >= VENTILATION_S) passer(b, Etat::Demarrage);
      break;
    case Etat::Demarrage:
      if (!marche) passer(b, Etat::Fermeture);
      else if (m.pileV >= cellules * CELLULE_PRETE_V) { b.faibleS = 0; passer(b, Etat::Pile); }
      else if (b.dansEtatS >= DEMARRAGE_MAX_S) { b.arme = b.demande = false; passer(b, Etat::Alarme, Cause::PasDeDemarrage); }
      break;
    case Etat::Pile:
      b.faibleS = m.pileV < cellules * CELLULE_MIN_V ? b.faibleS + 1 : 0;
      if (b.faibleS >= 3) { b.demande = b.arme = false; b.refus = Refus::PileFatiguee; passer(b, Etat::Fermeture); }
      else if (!marche) passer(b, Etat::Fermeture);
      break;
    case Etat::Fermeture:
      if (b.dansEtatS >= FERMETURE_S) passer(b, Etat::Arret);
      break;
    case Etat::Alarme: break;
  }
}

// ------------------------------------------------------------------ Hacheur de freinage (appelé 100 fois par seconde)
constexpr float HACHEUR_ON_V = 14.8f, HACHEUR_OFF_V = 14.4f;
constexpr uint32_t HACHEUR_MAX_MS = 20000;                 // la résistance chauffe : repos obligatoire ensuite

struct Hacheur {
  bool actif = false, repos = false;
  uint32_t dureeMs = 0;
  constexpr bool etape(float busV, uint32_t dtMs) {
    if (repos) {
      dureeMs = dureeMs > dtMs ? dureeMs - dtMs : 0;
      if (dureeMs == 0) repos = false;
      return actif = false;
    }
    if (!present(busV)) actif = false;
    else if (busV >= HACHEUR_ON_V) actif = true;
    else if (busV <= HACHEUR_OFF_V) actif = false;
    dureeMs = actif ? dureeMs + dtMs : (dureeMs > dtMs ? dureeMs - dtMs : 0);
    if (dureeMs >= HACHEUR_MAX_MS) { repos = true; actif = false; }
    return actif;
  }
};

// ------------------------------------------------------------------ Batterie tampon et énergie restante
struct Tampon {
  float soc = 50;                                          // %
  bool sur = false;                                        // faux tant que la batterie n'a pas été vue pleine
  uint32_t pleineS = 0;
  /** amperes > 0 = charge. Une fois par seconde. */
  constexpr void etape(float volts, float amperes, float capaciteAh) {
    if (!present(volts) || !present(amperes)) return;
    soc += amperes / 36 / capaciteAh;
    soc = soc < 0 ? 0 : soc > 100 ? 100 : soc;
    // La pile charge jusqu'à 13,6 V, soit environ 90 % : c'est le point de repère.
    pleineS = volts >= 13.5f && amperes > -0.2f && amperes < 0.5f ? pleineS + 1 : 0;
    if (pleineS >= 600) { soc = 90; sur = true; pleineS = 0; }
  }
};
constexpr float energieRestante(float litres, float soc, float capaciteAh) { return litres * WH_PAR_NL + soc / 100 * capaciteAh * 12.8f; }

// ------------------------------------------------------------------ Trames avec le Raspberry Pi : $...*HH, HH = OU exclusif (comme les roues)
constexpr uint8_t sommeTrame(const char* t) {
  uint8_t s = 0;
  for (; *t && *t != '*'; t++) s ^= (uint8_t)*t;
  return s;
}
constexpr int chiffreHexa(char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; }
/** ligne commence par $ ; vraie si la somme est juste et si rien ne la suit. */
constexpr bool trameJuste(const char* ligne) {
  if (*ligne != '$') return false;
  const char* e = ligne + 1;
  while (*e && *e != '*') e++;
  if (*e != '*' || chiffreHexa(e[1]) < 0 || chiffreHexa(e[2]) < 0 || e[3]) return false;
  return chiffreHexa(e[1]) * 16 + chiffreHexa(e[2]) == sommeTrame(ligne + 1);
}
