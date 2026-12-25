/*
  MOUVEMENT DES DOIGTS ET DOSAGE DE LA FORCE (logique pure, testée dans tests/test_doigts.cpp)
  0 % = doigt tendu, 100 % = doigt plié (comme E-02).

  Règle de prudence : au repos, sans radio ou avec un contact douteux, la main GARDE sa position.
  Elle ne lâche pas l'objet et ne serre pas plus.
*/
#pragma once
#include <stdint.h>

constexpr float ABSENT = __builtin_nanf("");               // mesure absente : jamais remplacée par 0
constexpr bool present(double x) { return x == x; }

enum Geste : uint8_t { REPOS, OUVRIR, FERMER, PINCE, POINTER, NB_GESTES };
constexpr const char* NOM_GESTE[NB_GESTES] = {"repos", "ouvrir", "fermer", "pince", "pointer"};

constexpr int NB_DOIGTS = 5;                               // pouce, index, majeur, annulaire, auriculaire
constexpr float PAS_PCT = 2.5f;                            // par 20 ms : course complète en 0,8 s
constexpr float COURANT_MAX_A = 4;
constexpr float FORCE_MIN_N = 3, FORCE_MAX_N = 15;         // consigne de force pour 0 et 100 % d'intensité
constexpr uint32_t LIAISON_MAX_MS = 300;

struct Commande {
  Geste geste = REPOS;
  float intensite = 0;                 // 0 à 1
  bool douteux = false;                // contact douteux, ou brassard pas calibré
  uint32_t silenceMs = 0;              // depuis le dernier paquet
  float force = ABSENT;                // N, le plus fort des deux FSR ; ABSENT s'ils ne sont pas étalonnés
  float courant = ABSENT;              // A
};

struct MainBionique {
  float position[NB_DOIGTS] = {};      // % envoyés aux servos
  uint32_t surintensiteMs = 0;
  bool limite = false;                 // courant trop fort : on a relâché
  Geste enCours = REPOS;
};

/** Position finale de chaque doigt. Sans mesure de force, l'intensité dose la position. */
constexpr float posture(Geste g, int doigt, float intensite, bool forceMesuree) {
  const float serre = forceMesuree ? 100 : 100 * intensite;
  switch (g) {
    case OUVRIR: return 0;
    case FERMER: return serre;
    case PINCE: return doigt <= 1 ? (forceMesuree ? 85 : 65 * (0.6f + 0.4f * intensite)) : 100;
    case POINTER: return doigt == 1 ? 0 : 100;
    default: return 0;
  }
}
constexpr bool serrer(Geste g, int doigt) { return g == FERMER || (g == PINCE && doigt <= 1); }   // doigts qui tiennent l'objet

constexpr bool obeir(const Commande& c) { return c.silenceMs <= LIAISON_MAX_MS && !c.douteux && c.geste != REPOS; }

/** Toutes les 20 ms. */
constexpr void etapeMain(MainBionique& m, const Commande& c, uint32_t pasMs) {
  // La limite de courant passe avant tout, même quand on garde la position.
  m.surintensiteMs = c.courant > COURANT_MAX_A ? m.surintensiteMs + pasMs : 0;
  if (m.surintensiteMs >= 200) {
    for (float& p : m.position) p = p > 5 ? p - 5 : 0;
    m.surintensiteMs = 0;
    m.limite = true;
  }
  if (!obeir(c)) return;
  if (c.geste != m.enCours) m.limite = false;
  m.enCours = c.geste;

  const bool mesuree = present(c.force);
  const float cible = FORCE_MIN_N + (FORCE_MAX_N - FORCE_MIN_N) * c.intensite;
  for (int d = 0; d < NB_DOIGTS; d++) {
    float but = posture(c.geste, d, c.intensite, mesuree);
    if (serrer(c.geste, d) && but > m.position[d]) {
      if (m.limite) continue;                              // ne pas resserrer juste après une surintensité
      if (mesuree && c.force >= cible) {                   // assez serré ; trop serré : on relâche doucement
        if (c.force > 1.3f * cible) m.position[d] -= 0.5f;
        if (m.position[d] < 0) m.position[d] = 0;
        continue;
      }
    }
    const float ecart = but - m.position[d];
    // Près de l'objet (contact détecté), on ferme 5 fois plus lentement pour ne pas l'écraser.
    const float pas = ecart > 0 && mesuree && c.force > 0.3f ? PAS_PCT / 5 : PAS_PCT;
    m.position[d] += ecart > pas ? pas : ecart < -PAS_PCT ? -PAS_PCT : ecart;
  }
}

/** % → impulsion du servo (500 à 2 500 µs pour 180°), avec les angles de la calibration. */
constexpr int impulsionUs(float pourcent, float ouvert, float ferme) {
  const float p = pourcent < 0 ? 0 : pourcent > 100 ? 100 : pourcent;
  float a = ouvert + (ferme - ouvert) * p / 100;
  a = a < 0 ? 0 : a > 180 ? 180 : a;
  return (int)(500 + a * 2000 / 180 + 0.5f);
}

/** FSR 402 dans un pont avec 10 kΩ : la conductance est à peu près proportionnelle à la force. k se mesure en E5. */
constexpr float forceFsr(float millivolts, float k) {
  if (!(k > 0) || millivolts > 3250) return ABSENT;
  if (millivolts < 30) return 0;
  return k * millivolts / (3300 - millivolts);
}
