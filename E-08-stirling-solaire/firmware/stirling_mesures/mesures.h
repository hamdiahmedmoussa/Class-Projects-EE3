/*
  CALCULS DE L'ENREGISTREUR (logique pure, testée dans tests/test_stirling.cpp)
  Vitesse, thermocouples, pression, diagramme p-V, chaleur, alarmes.
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure manquante : jamais 0
constexpr bool mesure(float x) { return x == x; }
constexpr float DEUX_PI = 6.2831853f;

// ================== VITESSE (un aimant sur le volant) ==================
constexpr uint32_t TOUR_MIN_US = 25000;                    // 2 400 tr/min : le moteur ne peut pas, donc rebond
struct Index {
  uint32_t instants[6] = {};
  int n = 0, i = 0;
};
constexpr void surIndex(Index& x, uint32_t us) {
  if (x.n) {
    const uint32_t p = us - x.instants[(x.i + 5) % 6];
    if (p < TOUR_MIN_US) return;
    if (p > 3000000) x.n = 0;                              // le moteur s'était arrêté
  }
  x.instants[x.i] = us;
  x.i = (x.i + 1) % 6;
  if (x.n < 6) x.n++;
}
/** tr/min, moyenne sur 5 tours au plus ; 0 après 3 s sans index. */
constexpr float vitesse(const Index& x, uint32_t us) {
  if (x.n < 2) return 0;
  const uint32_t dernier = x.instants[(x.i + 5) % 6], premier = x.instants[(x.i + 6 - x.n) % 6];
  if (us - dernier > 3000000) return 0;
  return 60e6f * (x.n - 1) / (uint32_t)(dernier - premier);
}

// ================== CAPTEURS ==================
/** MAX31855 : 32 bits. ABSENT si le thermocouple est coupé, en court-circuit, ou si la puce ne répond pas. */
constexpr float thermocouple(uint32_t brut) {
  if (brut == 0 || brut == 0xFFFFFFFF || (brut & 0x00010007)) return ABSENT;
  return ((int32_t)brut >> 18) * 0.25f;
}
/** MPX4250AP sous 5 V, derrière le diviseur 10 kΩ / 18 kΩ → kPa. */
constexpr float pressionKPa(float mV) {
  const float u = mV * 1e-3f * 28 / 18;
  if (u < 0.1f || u > 4.95f) return ABSENT;                // débranché ou saturé
  return (u / 5 + 0.04f) / 0.004f;
}

// ================== DIAGRAMME p-V ==================
constexpr float SURFACE_PISTON = 1.256637e-3f;             // Ø 40 mm
constexpr float MANIVELLE_M = 0.015f;
constexpr double racine(double x) { return __builtin_sqrt(x); }

/** Volume balayé par le piston (m³), 0 au point mort haut. Le déplaceur ne change pas le volume total d'un moteur gamma. */
constexpr float volume(float angle, float bielle) {
  const double s = MANIVELLE_M * __builtin_sin(angle);
  return (float)(SURFACE_PISTON * (MANIVELLE_M * (1 - __builtin_cos(angle)) + bielle - racine((double)bielle * bielle - s * s)));
}
constexpr float replier(float a) {                         // entre 0 et 2π
  while (a < 0) a += DEUX_PI;
  while (a >= DEUX_PI) a -= DEUX_PI;
  return a;
}
constexpr float ecartAngle(float a, float b) {             // entre −π et π
  const float d = replier(a - b);
  return d > DEUX_PI / 2 ? d - DEUX_PI : d;
}

constexpr int NB_CASES = 72;                               // une case = 5°
struct Cycle {
  float somme[NB_CASES] = {};
  uint16_t nombre[NB_CASES] = {};
  float dernierAngle = ABSENT;
  float avance = 0;                                        // angle total parcouru, avec son signe
  uint16_t rejetes = 0;
};
/**
  Range un point (angle du codeur, pression). pasMax : avance maximale plausible entre deux points.
  Au passage 360° → 0°, le codeur analogique donne un point faux au milieu de l'échelle : il est rejeté.
*/
constexpr void ajouter(Cycle& c, float angle, float kPa, float pasMax) {
  if (!mesure(kPa)) return;
  if (mesure(c.dernierAngle)) {
    const float d = ecartAngle(angle, c.dernierAngle);
    if (d > pasMax || d < -pasMax) {
      c.rejetes++;
      c.dernierAngle = ABSENT;                             // le point suivant repart de zéro
      return;
    }
    c.avance += d;
  }
  c.dernierAngle = angle;
  int k = (int)(replier(angle) / DEUX_PI * NB_CASES);
  if (k >= NB_CASES) k = NB_CASES - 1;
  c.somme[k] += kPa;
  c.nombre[k]++;
}
/** Travail indiqué ∮ p dV d'un tour (J), positif si le gaz pousse. ABSENT si une case est vide. */
constexpr float travailIndique(const Cycle& c, float bielle) {
  double w = 0;
  for (int k = 0; k < NB_CASES; k++) {
    const int s = (k + 1) % NB_CASES;
    if (!c.nombre[k] || !c.nombre[s]) return ABSENT;
    const float p1 = c.somme[k] / c.nombre[k], p2 = c.somme[s] / c.nombre[s];
    const float v1 = volume((k + 0.5f) * DEUX_PI / NB_CASES, bielle), v2 = volume((k + 1.5f) * DEUX_PI / NB_CASES, bielle);
    w += (p1 + p2) * 500.0 * (v2 - v1);                    // kPa → Pa, trapèzes
  }
  return (float)(c.avance < 0 ? -w : w);                   // le moteur peut tourner dans l'autre sens
}

// ================== CHALEUR ==================
constexpr float chaleurRejetee(float litresMin, float entree, float sortie) { return litresMin / 60 * 4186 * (sortie - entree); }
/** Calorimètre en aluminium de 0,486 kg (essai E3). */
constexpr float puissanceCalorimetre(float t1, float t2, float dureeS) { return dureeS > 0 ? 0.486f * 900 * (t2 - t1) / dureeS : ABSENT; }

// ================== ALARMES ==================
constexpr float TETE_MAX = 500, TETE_ATTENTION = 480, VITESSE_MAX = 1200, EAU_MAX = 70;
enum class Alarme : uint8_t { Aucune, TeteBientot, Eau, Vitesse, SondeTete, TeteChaude };           // de la moins à la plus grave
struct Surveillance {
  Alarme alarme = Alarme::Aucune;
  uint8_t sondeAbsente = 0;                                // secondes de suite
};
/** Une fois par seconde. enChauffe : la tête a déjà dépassé 100 °C (ou essai lancé). */
constexpr Alarme surveiller(Surveillance& s, float tete, float eau, float trMin, bool enChauffe) {
  s.sondeAbsente = mesure(tete) ? 0 : s.sondeAbsente < 200 ? s.sondeAbsente + 1 : s.sondeAbsente;
  const Alarme avant = s.alarme;
  Alarme a = Alarme::Aucune;
  if (tete > TETE_ATTENTION - (avant == Alarme::TeteBientot ? 10 : 0)) a = Alarme::TeteBientot;
  if (eau > EAU_MAX - (avant == Alarme::Eau ? 3 : 0)) a = Alarme::Eau;
  if (trMin > VITESSE_MAX - (avant == Alarme::Vitesse ? 50 : 0)) a = Alarme::Vitesse;
  if (enChauffe && s.sondeAbsente >= 3) a = Alarme::SondeTete;                                      // on ne sait plus si elle fond
  if (tete > TETE_MAX - (avant == Alarme::TeteChaude ? 10 : 0)) a = Alarme::TeteChaude;
  s.alarme = a;
  return a;
}
constexpr bool defocaliser(Alarme a) { return a > Alarme::TeteBientot; }
constexpr const char* nomAlarme(Alarme a) {
  switch (a) {
    case Alarme::Aucune: return "";
    case Alarme::TeteBientot: return "tete proche de 500 C";
    case Alarme::Eau: return "eau > 70 C";
    case Alarme::Vitesse: return "vitesse > 1200";
    case Alarme::SondeTete: return "sonde tete muette";
    case Alarme::TeteChaude: return "tete > 500 C";
  }
  return "?";
}
