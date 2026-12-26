/*
  CONDUITE DU VÉHICULE (logique pure, testée dans tests/test_route.cpp)
  Le bouton lance une course ; elle finit au bout de la piste, ou au moindre doute.
*/
#pragma once
#include <stdint.h>

constexpr uint32_t COURSE_MAX_MS = 15000;                  // 1,2 m à 0,1 m/s = 12 s
constexpr uint32_t PISTE_MUETTE_MS = 500;
constexpr float SUPERCOND_MIN_V = 2.2f;
constexpr float RAMPE_PAR_S = 200;                         // de 0 à 100 % en 0,5 s

enum class Arret : uint8_t { Aucun, FinDePiste, Urgence, Radio, Tension, Duree, Bouton };
struct Course {
  bool enCours = false;
  Arret arret = Arret::Aucun;
  uint32_t debutMs = 0;
  float pourcent = 0;                                      // envoyé aux moteurs
};

constexpr void finir(Course& c, Arret a) {
  c.enCours = false;
  c.arret = a;
  c.pourcent = 0;                                          // arrêt net : le véhicule ne pèse que 250 g
}
constexpr bool demarrer(Course& c, float supercondV, uint32_t agePisteMs, uint8_t ordre, uint32_t ms) {
  c.arret = !(supercondV >= SUPERCOND_MIN_V + 0.3f) ? Arret::Tension                         // vrai aussi si la mesure manque
            : agePisteMs > PISTE_MUETTE_MS         ? Arret::Radio
            : ordre == 2                           ? Arret::Urgence
                                                   : Arret::Aucun;
  if (c.arret != Arret::Aucun) return false;
  c.enCours = true;
  c.debutMs = ms;
  c.pourcent = 0;
  return true;
}
/** ordre : 0 rien, 1 fin de piste, 2 arrêt d'urgence. */
constexpr void suivreCourse(Course& c, float consigne, float supercondV, uint32_t agePisteMs, uint8_t ordre, uint32_t ms, float dt) {
  if (!c.enCours) {
    c.pourcent = 0;
    return;
  }
  if (ordre == 2) return finir(c, Arret::Urgence);
  if (ordre == 1 && ms - c.debutMs > 500) return finir(c, Arret::FinDePiste);              // pas l'ordre du passage d'avant
  if (agePisteMs > PISTE_MUETTE_MS) return finir(c, Arret::Radio);
  if (!(supercondV >= SUPERCOND_MIN_V)) return finir(c, Arret::Tension);
  if (ms - c.debutMs >= COURSE_MAX_MS) return finir(c, Arret::Duree);
  const float but = consigne < 0 ? 0 : consigne > 100 ? 100 : consigne;
  c.pourcent = c.pourcent + RAMPE_PAR_S * dt < but ? c.pourcent + RAMPE_PAR_S * dt : but;
}

constexpr const char* nomArret(Arret a) {
  switch (a) {
    case Arret::Aucun: return "";
    case Arret::FinDePiste: return "fin de piste";
    case Arret::Urgence: return "arrêt demandé par la piste";
    case Arret::Radio: return "piste muette";
    case Arret::Tension: return "supercondensateurs trop bas, ou non mesurés";
    case Arret::Duree: return "15 s de course";
    case Arret::Bouton: return "bouton";
  }
  return "?";
}
