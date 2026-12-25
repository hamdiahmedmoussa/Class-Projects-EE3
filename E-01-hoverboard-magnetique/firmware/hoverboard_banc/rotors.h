/*
  COMMANDE DES ROTORS ET ARRÊTS DE SÉCURITÉ (logique pure, testée dans tests/test_hoverboard.cpp)

    DESARME ──(a, rien d'anormal, consigne 0)──► ARMEMENT (1 000 µs pendant 3 s) ──► MARCHE
       ▲                                                          │ la moindre anomalie, ou « x »
       └──(r, rotors arrêtés, cause disparue)── ARRET ◄───────────┘

  Un rotor aimanté à 6 000 tr/min est dangereux : tout doute (capteur muet, liaison perdue) = ARRET.
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure absente : jamais remplacée par 0
constexpr bool present(double x) { return x == x; }

constexpr int US_ARRET = 1000, US_MAX = 2000;
constexpr uint32_t ARMEMENT_MS = 3000, LIAISON_MAX_MS = 200;
constexpr float RAMPE_PAR_S = 200;                         // tr/min par seconde
constexpr float COURANT_MAX_A = 35, TENSION_MIN_V = 10.5f; // 3 éléments × 3,5 V
constexpr float PLAQUE_MAX_C = 60, MOTEUR_MAX_C = 80;

enum class Etat : uint8_t { Desarme, Armement, Marche, Arret };
enum class Raison : uint8_t {
  Aucune, Demande, Bouton, Liaison, Survitesse, TachymetreMuet, EcartVitesse, Courant, Tension, MesureElectrique, PlaqueChaude, MoteurChaud, SondeAbsente
};

struct Reglages {
  bool planche = false;                // true : deux rotors, télécommande « homme mort » obligatoire
  float limiteToursMin = 6000;
};

struct Entrees {
  bool boutonOk = false;               // contact NF fermé ; fil coupé = arrêt
  uint32_t silenceLiaisonMs = 0;       // depuis le dernier paquet de la télécommande
  bool hommeMort = false;              // bouton de la télécommande tenu
  float tours[2] = {0, 0};             // mesurés
  float courantA = ABSENT, tensionV = ABSENT;
  float plaqueC = ABSENT, moteurC[2] = {ABSENT, ABSENT};
};

struct Rotors {
  Etat etat = Etat::Desarme;
  Raison raison = Raison::Aucune;
  uint32_t depuisMs = 0;
  float cible = 0;                     // tr/min demandés
  float consigne = 0;                  // tr/min envoyés, après la rampe
  float ecartLacet = 0;                // différence entre les deux rotors (planche)
  int direct = 0;                      // µs imposées (essais E1 et E2), 0 = non
  uint32_t anomalieMs[4] = {0, 0, 0, 0};   // durée : courant, tachymètre, écart, mesures absentes
};

// ================== VITESSE → LARGEUR D'IMPULSION ==================
struct PointEsc { float tours; int us; };
/** Table de l'essai E1, vitesses croissantes. Interpolation linéaire. */
constexpr int consigneVersUs(float tours, const PointEsc* t, int n) {
  if (tours <= 0) return US_ARRET;
  if (tours <= t[0].tours) return t[0].us;                 // sous la première vitesse, le moteur ne tourne pas rond
  for (int i = 1; i < n; i++) {
    if (tours <= t[i].tours) return (int)(t[i - 1].us + (tours - t[i - 1].tours) / (t[i].tours - t[i - 1].tours) * (t[i].us - t[i - 1].us) + 0.5f);
  }
  return t[n - 1].us;
}
constexpr int borner(int us) { return us < US_ARRET ? US_ARRET : us > US_MAX ? US_MAX : us; }

/** Vitesse à partir du temps entre deux passages du repère (µs). Rien depuis 0,5 s : arrêt. */
constexpr float toursMin(uint32_t periodeUs, uint32_t silenceUs) {
  if (silenceUs > 500000 || periodeUs == 0) return 0;
  const uint32_t p = silenceUs > periodeUs ? silenceUs : periodeUs;   // il ralentit : au plus cette vitesse
  return 60e6f / p;
}

// ================== SÉCURITÉ ==================
constexpr void duree(uint32_t& d, bool vrai, uint32_t pas) { d = vrai ? d + pas : 0; }

constexpr Raison verifier(Rotors& r, const Entrees& e, const Reglages& g, uint32_t pasMs) {
  if (!e.boutonOk) return Raison::Bouton;
  if (g.planche && e.silenceLiaisonMs > LIAISON_MAX_MS) return Raison::Liaison;
  if (g.planche && r.etat == Etat::Marche && !e.hommeMort) return Raison::Demande;
  const int nb = g.planche ? 2 : 1;
  const float vitesseMax = e.tours[0] > e.tours[1] ? e.tours[0] : e.tours[1];
  if (vitesseMax > g.limiteToursMin) return Raison::Survitesse;

  duree(r.anomalieMs[0], e.courantA > COURANT_MAX_A, pasMs);
  if (r.anomalieMs[0] >= 150) return Raison::Courant;
  // On demande au moins 1 500 tr/min et un tachymètre ne voit rien : fil coupé, hélice bloquée ou rotor parti.
  bool muet = false;
  for (int i = 0; i < nb; i++) if (e.tours[i] < 300) muet = true;
  duree(r.anomalieMs[1], muet && (r.consigne > 1500 || r.direct > 1300), pasMs);
  if (r.anomalieMs[1] >= 2000) return Raison::TachymetreMuet;
  // Planche : deux rotors commandés pareil doivent tourner presque pareil. Sinon, l'un se desserre ou frotte.
  const float ecart = e.tours[0] > e.tours[1] ? e.tours[0] - e.tours[1] : e.tours[1] - e.tours[0];
  duree(r.anomalieMs[2], g.planche && vitesseMax > 1500 && ecart > 0.25f * vitesseMax, pasMs);
  if (r.anomalieMs[2] >= 500) return Raison::EcartVitesse;

  bool sondeAbsente = !present(e.plaqueC);
  for (int i = 0; i < nb; i++) if (!present(e.moteurC[i])) sondeAbsente = true;
  const bool electriqueAbsent = !present(e.courantA) || !present(e.tensionV);
  duree(r.anomalieMs[3], sondeAbsente || electriqueAbsent, pasMs);
  if (r.anomalieMs[3] >= 3000) return electriqueAbsent ? Raison::MesureElectrique : Raison::SondeAbsente;
  if (e.tensionV < TENSION_MIN_V) return Raison::Tension;
  if (e.plaqueC > PLAQUE_MAX_C) return Raison::PlaqueChaude;
  for (int i = 0; i < nb; i++) if (e.moteurC[i] > MOTEUR_MAX_C) return Raison::MoteurChaud;
  return Raison::Aucune;
}

constexpr void arreter(Rotors& r, Raison raison, uint32_t maintenant) {
  r = Rotors{};                        // consigne et cible remises à zéro
  r.etat = Etat::Arret;
  r.raison = raison;
  r.depuisMs = maintenant;
}

/** Armer : refusé si une mesure manque, si un seuil est dépassé ou si une consigne traîne. */
constexpr Raison armer(Rotors& r, const Entrees& e, const Reglages& g, uint32_t maintenant) {
  if (r.etat != Etat::Desarme) return r.raison;
  Rotors essai;
  const Raison cause = verifier(essai, e, g, 3000);        // 3000 : une mesure absente refuse tout de suite
  if (cause != Raison::Aucune) return cause;
  r = Rotors{};
  r.etat = Etat::Armement;
  r.depuisMs = maintenant;
  return Raison::Aucune;
}

/** Après un arrêt : seulement rotors immobiles et cause disparue. */
constexpr bool rearmer(Rotors& r, const Entrees& e, const Reglages& g) {
  if (r.etat != Etat::Arret || e.tours[0] > 0 || e.tours[1] > 0) return false;
  Rotors essai;
  if (verifier(essai, e, g, 3000) != Raison::Aucune) return false;
  r = Rotors{};
  return true;
}

constexpr void demanderVitesse(Rotors& r, float tours, const Reglages& g) {
  if (r.etat != Etat::Marche) return;
  const float plafond = g.limiteToursMin * 0.95f;          // marge sous la coupure
  r.direct = 0;
  r.cible = tours < 0 ? 0 : tours > plafond ? plafond : tours;
}

/** À appeler toutes les 5 ms. */
constexpr void etapeRotors(Rotors& r, const Entrees& e, const Reglages& g, uint32_t maintenant, uint32_t pasMs) {
  if (r.etat == Etat::Desarme || r.etat == Etat::Arret) return;
  const Raison cause = verifier(r, e, g, pasMs);
  if (cause != Raison::Aucune) {
    arreter(r, cause, maintenant);
    return;
  }
  if (r.etat == Etat::Armement) {
    if (maintenant - r.depuisMs >= ARMEMENT_MS) r.etat = Etat::Marche;
    return;
  }
  const float pas = RAMPE_PAR_S * pasMs / 1000;
  if (r.consigne < r.cible) r.consigne = r.consigne + pas < r.cible ? r.consigne + pas : r.cible;
  else if (r.consigne > r.cible) r.consigne = r.consigne - 5 * pas > r.cible ? r.consigne - 5 * pas : r.cible;   // on ralentit plus vite
}

/** Largeur d'impulsion du rotor i (0 ou 1). Hors MARCHE : toujours 1 000 µs. */
constexpr int impulsion(const Rotors& r, int i, const Reglages& g, const PointEsc* table, int n) {
  if (r.etat != Etat::Marche || (i == 1 && !g.planche)) return US_ARRET;
  if (r.direct) return borner(r.direct);
  if (r.consigne <= 0) return US_ARRET;
  return borner(consigneVersUs(r.consigne + (i == 0 ? 0.5f : -0.5f) * r.ecartLacet, table, n));
}

// ================== LACET (planche) ==================
struct Lacet { float integrale = 0; };
/** Correcteur PI : rotation mesurée (°/s) → écart de vitesse entre les rotors (tr/min), limité à ± 600. */
constexpr float regulerLacet(Lacet& l, float degresParS, float kp, float ki, float dtS) {
  if (!present(degresParS)) {
    l.integrale = 0;
    return 0;
  }
  const float limite = 600;
  l.integrale += ki * degresParS * dtS;
  if (l.integrale > limite) l.integrale = limite;
  if (l.integrale < -limite) l.integrale = -limite;
  const float s = kp * degresParS + l.integrale;
  return s > limite ? limite : s < -limite ? -limite : s;
}

// ================== BALAYAGE DE LA COURBE PORTANCE / VITESSE ==================
struct Balayage {
  int palier = 0;                      // 0 = inactif, 1 à 6
  uint32_t arriveeMs = 0;              // consigne atteinte à cet instant
  bool arrive = false;
  double tours = 0, force = 0, watts = 0, volts = 0;
  int n = 0, nForce = 0;
};
constexpr int NB_PALIERS = 6;
constexpr uint32_t STABILISATION_MS = 4000, MESURE_MS = 6000;
constexpr float vitessePalier(int palier, const Reglages& g) {
  const float pas = g.limiteToursMin * 0.95f / NB_PALIERS;
  return palier * pas < 1000 * palier ? palier * pas : 1000.0f * palier;
}

/** Renvoie vrai quand un palier vient de finir : ses moyennes sont prêtes. */
constexpr bool etapeBalayage(Balayage& b, Rotors& r, const Reglages& g, uint32_t maintenant, float tours, float force, float watts, float volts) {
  if (!b.palier) return false;
  if (r.etat != Etat::Marche) {
    b = Balayage{};                    // un arrêt de sécurité annule le balayage
    return false;
  }
  demanderVitesse(r, vitessePalier(b.palier, g), g);
  if (r.consigne != r.cible) return false;
  if (!b.arrive) {
    b.arrive = true;
    b.arriveeMs = maintenant;
  }
  const uint32_t d = maintenant - b.arriveeMs;
  if (d < STABILISATION_MS) return false;
  if (d < STABILISATION_MS + MESURE_MS) {
    b.tours += tours;
    b.watts += watts;
    b.volts += volts;
    b.n++;
    if (present(force)) {
      b.force += force;
      b.nForce++;
    }
    return false;
  }
  return b.n > 0;
}
constexpr void palierSuivant(Balayage& b, Rotors& r, const Reglages& g) {
  const int p = b.palier + 1;
  b = Balayage{};
  if (p <= NB_PALIERS) b.palier = p;
  else demanderVitesse(r, 0, g);
}

constexpr const char* nomEtat(Etat e) {
  switch (e) {
    case Etat::Desarme: return "DESARME";
    case Etat::Armement: return "ARMEMENT";
    case Etat::Marche: return "MARCHE";
    case Etat::Arret: return "ARRET";
  }
  return "?";
}
constexpr const char* nomRaison(Raison r) {
  switch (r) {
    case Raison::Aucune: return "";
    case Raison::Demande: return "demande (touche x ou bouton relâché)";
    case Raison::Bouton: return "bouton d'arrêt appuyé, ou fil coupé";
    case Raison::Liaison: return "liaison avec la télécommande perdue";
    case Raison::Survitesse: return "vitesse maximale dépassée";
    case Raison::TachymetreMuet: return "tachymètre muet alors que le rotor est commandé";
    case Raison::EcartVitesse: return "les deux rotors ne tournent pas à la même vitesse";
    case Raison::Courant: return "courant trop fort";
    case Raison::Tension: return "tension trop basse (batterie vide ?)";
    case Raison::MesureElectrique: return "INA226 absent";
    case Raison::PlaqueChaude: return "plaque trop chaude";
    case Raison::MoteurChaud: return "moteur trop chaud";
    case Raison::SondeAbsente: return "sonde de température absente";
  }
  return "?";
}
