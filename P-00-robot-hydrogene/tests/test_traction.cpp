/*
  TESTS DES ROUES DU ROBOT (arrêts, vitesse, position, messages)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 -fconstexpr-loop-limit=10000000 tests/test_traction.cpp
*/
#include <cstdio>
#include <initializer_list>
#include "../firmware/robot_traction/traction.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr Reglages rapide() {
  Reglages r;
  r.impulsionsParTour = 2640;
  r.vitesseMax = 0.5f;
  return r;
}
constexpr Reglages REG = rapide();
static_assert(reglagesValides(REG));
static_assert(!reglagesValides(Reglages{}));                          // impulsions par tour pas remplies
constexpr bool tropRapideRefuse() { Reglages r = rapide(); r.vitesseMax = 0.6f; return !reglagesValides(r); }
static_assert(tropRapideRefuse());

/** Un robot imaginaire et sa logique. */
struct Banc {
  Robot r;
  Simulation s;
  Entrees e;
  constexpr void tourner(float secondes, float v, float w, uint32_t age = 20) {
    e.v = v;
    e.w = w;
    e.ageConsigneMs = age;
    for (int i = 0; i < (int)(secondes * 100 + 0.5f); i++) {
      simuler(s, r, e, REG);
      etape(r, e, REG);
    }
  }
  constexpr Refus armer() {
    simuler(s, r, e, REG);
    e.rearmer = true;
    const Refus x = etape(r, e, REG);
    e.rearmer = false;
    return x;
  }
  constexpr bool commandeNulle() const { return r.g.commande == 0 && r.d.commande == 0; }
};
constexpr Banc pret() {
  Banc b;
  b.s.obstacle = 100;
  b.e.v = 0;
  b.armer();
  b.tourner(0.1f, 0, 0);
  return b;
}

constexpr int testArmement() {
  Banc b;
  b.s.obstacle = 100;
  b.tourner(2, 0.5f, 0);
  VERIFIE(b.r.cause == Cause::AArmer && b.commandeNulle() && b.s.avant == 0);     // rien ne bouge à l'allumage
  VERIFIE(b.armer() == Refus::Aucun && b.r.cause == Cause::Aucune);
  b.tourner(2, 0.5f, 0);
  VERIFIE(b.r.limite == Limite::AttendZero && b.s.avant == 0);                    // l'ancienne consigne ne le fait pas partir
  b.tourner(0.1f, 0, 0);
  b.tourner(1, 0.5f, 0);
  VERIFIE(b.s.avant > 0.1f);
  return 0;
}
static_assert(testArmement() == 0);

constexpr int testVitesse() {
  for (float v : {0.05f, 0.2f, 0.5f, -0.3f}) {
    Banc b = pret();
    b.tourner(3, v, 0);
    VERIFIE(b.r.cause == Cause::Aucune);
    VERIFIE(proche(b.s.vg, v, 0.02) && proche(b.s.vd, v, 0.02));
    float maximum = 0;
    for (int i = 0; i < 200; i++) {
      b.tourner(0.01f, v, 0);
      if (absolu(b.s.vg) > maximum) maximum = absolu(b.s.vg);
    }
    VERIFIE(maximum < absolu(v) + 0.02f);
    b.tourner(2, 0, 0);                                                           // arrêt normal
    VERIFIE(b.commandeNulle() && proche(b.s.vg, 0, 0.01));
  }
  Banc b = pret();
  b.tourner(3, 5, 0);                                                             // consigne folle : limitée
  VERIFIE(b.s.vg < 0.52f);
  b.tourner(2, ABSENT, ABSENT);                                                   // consigne illisible : arrêt
  VERIFIE(proche(b.s.vg, 0, 0.01));
  // Marche avant puis arrière : pas de fausse alarme.
  b = pret();
  b.tourner(2, 0.5f, 0);
  b.tourner(3, -0.5f, 0);
  VERIFIE(b.r.cause == Cause::Aucune && proche(b.s.vg, -0.5, 0.02));
  // Virage à pleine vitesse : aucune roue au-dessus de 0,5 m/s, même virage.
  b = pret();
  b.tourner(3, 0.5f, 1);
  VERIFIE(b.s.vd < 0.52f && b.s.vg < b.s.vd);
  VERIFIE(proche((b.s.vd - b.s.vg) / 0.45 / ((b.s.vd + b.s.vg) / 2), 2, 0.1));
  return 0;
}
static_assert(testVitesse() == 0);

constexpr int testLiaison() {
  Banc b = pret();
  b.tourner(2, 0.5f, 0);
  const float x = b.s.avant;
  b.tourner(0.5f, 0.5f, 0, 201);
  VERIFIE(b.r.limite == Limite::Liaison && absolu(b.s.vg) < 0.05f && b.s.avant - x < 0.17f);
  b.tourner(1, 0.5f, 0, 201);
  VERIFIE(b.commandeNulle());
  b.tourner(1, 0.3f, 0, 200);                                                     // la liaison revient : pas de verrou
  VERIFIE(b.r.limite == Limite::Aucune && b.s.vg > 0.25f);
  return 0;
}
static_assert(testLiaison() == 0);

constexpr int testVerrous() {
  for (int k = 0; k < 3; k++) {
    Banc b = pret();
    b.tourner(2, 0.5f, 0);
    const float x = b.s.avant;
    bool Simulation::*const pannes[] = {&Simulation::urgence, &Simulation::choc, &Simulation::incline};
    const Cause causes[] = {Cause::Urgence, Cause::PareChocs, Cause::Inclinaison};
    const Refus refus[] = {Refus::Urgence, Refus::PareChocs, Refus::Inclinaison};
    b.s.*pannes[k] = true;
    b.tourner(0.02f, 0.5f, 0);
    if (k == 0) VERIFIE(b.r.cause == causes[k] && b.commandeNulle());             // urgence : tout de suite
    if (k == 1) VERIFIE(b.r.cause == causes[k]);
    b.tourner(0.8f, 0.5f, 0);
    VERIFIE(b.r.cause == causes[k]);
    if (k) VERIFIE(absolu(b.s.vg) < 0.03f && b.s.avant - x < (k == 1 ? 0.16f : 0.26f));
    b.tourner(1, 0.5f, 0);
    VERIFIE(b.commandeNulle());
    VERIFIE(b.armer() == refus[k] && b.r.cause == causes[k]);                     // cause présente : refus
    b.s.*pannes[k] = false;
    b.tourner(3, 0.5f, 0);
    VERIFIE(b.r.cause == causes[k] && b.commandeNulle());                         // cause partie : ne repart PAS seul
    VERIFIE(b.armer() == Refus::Aucun);
    b.tourner(1, 0.5f, 0);
    VERIFIE(b.commandeNulle());
    b.tourner(0.1f, 0, 0);
    b.tourner(1, 0.5f, 0);
    VERIFIE(b.s.vg > 0.3f);
  }
  // Un cahot ou un parasite d'une seule lecture ne verrouille pas ; l'arrêt d'urgence passe devant tout.
  Banc b = pret();
  b.s.choc = true;
  b.tourner(0.01f, 0.2f, 0);
  b.s.choc = false;
  b.s.incline = true;
  b.tourner(0.1f, 0.2f, 0);
  b.s.incline = false;
  b.tourner(0.5f, 0.2f, 0);
  VERIFIE(b.r.cause == Cause::Aucune);
  VERIFIE(b.armer() == Refus::Aucun && !b.commandeNulle());                       // réarmer en marche ne change rien
  b.s.choc = true;
  b.tourner(0.1f, 0.2f, 0);
  b.s.urgence = true;
  b.tourner(0.01f, 0.2f, 0);
  VERIFIE(b.r.cause == Cause::Urgence && b.commandeNulle());
  // Tous les fils débranchés : on ne peut pas armer.
  Robot nu;
  Entrees vide;
  vide.rearmer = true;
  VERIFIE(etape(nu, vide, REG) == Refus::Urgence && nu.cause != Cause::Aucune);
  return 0;
}
static_assert(testVerrous() == 0);

constexpr int testCodeurs() {
  for (float v : {0.04f, 0.2f, 0.5f}) {
    Banc b = pret();
    b.s.codeurCoupe = true;
    float maximum = 0;
    for (int i = 0; i < 300; i++) {
      b.tourner(0.01f, v, 0);
      if (b.s.vg > maximum) maximum = b.s.vg;
    }
    VERIFIE(b.r.cause == Cause::RoueBloquee && b.commandeNulle());
    VERIFIE(maximum < 0.6f && b.s.avant < 0.5f);                                  // pas d'emballement
  }
  Banc b = pret();
  b.s.codeurInverse = true;
  b.tourner(1.5f, 0.3f, 0);
  VERIFIE(b.r.cause == Cause::CodeurInverse && b.commandeNulle() && b.s.avant < 0.3f);
  b = pret();
  b.s.bloquee = true;
  b.tourner(1.5f, 0.3f, 0);
  VERIFIE(b.r.cause == Cause::RoueBloquee);
  // Codeur coupé en pleine marche.
  b = pret();
  b.tourner(2, 0.5f, 0);
  b.s.codeurCoupe = true;
  b.tourner(1, 0.5f, 0);
  VERIFIE(b.r.cause == Cause::RoueBloquee);
  // Descente qui emballe le robot.
  b = pret();
  b.s.vg = b.s.vd = 1.5f;
  b.tourner(0.05f, 0, 0);
  VERIFIE(b.r.cause == Cause::TropVite && b.commandeNulle());
  return 0;
}
static_assert(testCodeurs() == 0);

constexpr int testObstacles() {
  Banc b = pret();
  b.s.obstacle = b.s.avant + 3;
  b.tourner(15, 0.5f, 0);
  const float reste = b.s.obstacle - b.s.avant;
  VERIFIE(reste > 0.25f && reste < 0.36f && absolu(b.s.vg) < 0.03f && b.r.limite == Limite::Obstacle);
  VERIFIE(b.r.cause == Cause::Aucune);
  const float cap = b.s.cap;
  b.tourner(1, 0.5f, 0.5f);                                                       // tourner sur place reste possible
  VERIFIE(b.s.cap > cap + 0.2f);
  b = pret();
  b.s.obstacle = b.s.avant + 0.32f;
  b.tourner(3, -0.3f, 0);                                                         // reculer aussi
  VERIFIE(b.s.avant < -0.5f);
  // Quelqu'un passe à 45 cm devant le robot lancé : arrêt avant de le toucher.
  b = pret();
  b.tourner(3, 0.5f, 0);
  b.s.obstacle = b.s.avant + 0.45f;
  b.tourner(2, 0.5f, 0);
  VERIFIE(b.s.obstacle - b.s.avant > 0.25f);
  // Accostage : lent, jusqu'à 3 cm.
  b = pret();
  b.s.obstacle = b.s.avant + 0.4f;
  b.e.accostage = true;
  b.tourner(4, 0.5f, 0);
  VERIFIE(b.s.vg < 0.06f && b.s.vg > 0.03f);
  b.tourner(20, 0.5f, 0);
  const float quai = b.s.obstacle - b.s.avant;
  VERIFIE(quai > 0.015f && quai < 0.05f);
  // Laser muet : pas d'avance ; inclinaison muette : 0,2 m/s.
  b = pret();
  for (int i = 0; i < 300; i++) {
    b.e.v = 0.5f;
    b.e.w = 0;
    simuler(b.s, b.r, b.e, REG);
    b.e.avant = ABSENT;
    etape(b.r, b.e, REG);
  }
  VERIFIE(b.r.limite == Limite::LaserMuet && b.s.avant == 0);
  for (int i = 0; i < 300; i++) {
    simuler(b.s, b.r, b.e, REG);
    b.e.inclinaison = ABSENT;
    etape(b.r, b.e, REG);
  }
  VERIFIE(proche(b.s.vg, 0.2, 0.02) && b.r.limite == Limite::InclinaisonMuette);
  return 0;
}
static_assert(testObstacles() == 0);

constexpr int testPosition() {
  // Un tour de roue des deux côtés = 0,4712 m.
  Robot r;
  Entrees e;
  e.impulsionsG = e.impulsionsD = 264;
  for (int i = 0; i < 10; i++) mesurer(r, e, REG);
  VERIFIE(proche(r.x, 0.4712, 0.001) && proche(r.y, 0, 1e-4) && proche(r.parcouru, 0.4712, 0.001));
  // Quart de tour à gauche sur place, sans BNO085 : chaque roue fait (π/2) × 0,225 = 0,3534 m = 1980 impulsions.
  Robot q;
  e.impulsionsG = -198;
  e.impulsionsD = 198;
  for (int i = 0; i < 10; i++) mesurer(q, e, REG);
  VERIFIE(proche(q.cap, 1.5708, 0.002) && proche(q.x, 0, 1e-3));
  // Avec le BNO085, il est cru plutôt que les roues, même au passage de 180°.
  Robot b;
  b.cap = 3.1f;
  e.impulsionsG = e.impulsionsD = 0;
  e.lacet = 3.1f;
  mesurer(b, e, REG);
  e.lacet = -3.1f;
  mesurer(b, e, REG);
  VERIFIE(proche(b.cap, -3.1, 1e-3));
  // Carré de 1 m : retour au départ.
  Banc c = pret();
  for (int i = 0; i < 4; i++) {
    const float but = c.r.parcouru + 1;
    while (c.r.parcouru < but - 0.09f) c.tourner(0.01f, 0.3f, 0);
    c.tourner(1, 0, 0);
    const float cap = c.r.cap;
    while (angleCourt(c.r.cap - cap) < 1.5708f - 0.05f) c.tourner(0.01f, 0, 0.5f);
    c.tourner(1, 0, 0);
  }
  VERIFIE(proche(c.r.x, 0, 0.1) && proche(c.r.y, 0, 0.1) && proche(c.r.parcouru, 4, 0.1));
  VERIFIE(proche(c.r.x, c.s.avant, 0.01));                                        // la position calculée suit la vraie
  return 0;
}
static_assert(testPosition() == 0);

constexpr int testMessages() {
  // Exemple de la fiche technique du BNO085.
  uint8_t t[19] = {0xAA, 0xAA, 0xDE, 0x01, 0x00, 0x92, 0xFF, 0x25, 0x08, 0x8D, 0xFE, 0xEC, 0xFF, 0xD1, 0x03, 0x00, 0x00, 0x00, 0xE7};
  Attitude a;
  VERIFIE(decoderRvc(t, a));
  VERIFIE(proche(a.lacet, 0.01, 1e-4) && proche(a.tangage, -1.10, 1e-4) && proche(a.roulis, 20.85, 1e-3));
  t[7]++;
  VERIFIE(!decoderRvc(t, a));
  VERIFIE(sommeTrame("A*41") == 'A' && trameValide("$A*41"));
  VERIFIE(!trameValide("$A*42") && !trameValide("$A") && !trameValide("$A*4") && !trameValide("$A*411") && !trameValide("A*41") && !trameValide(""));
  VERIFIE(proche(vitessePermise(0.8f, 0.3f), 0.632, 0.001) && vitessePermise(0.3f, 0.3f) == 0 && vitessePermise(ABSENT, 0.3f) == 0);
  VERIFIE(proche(inclinaisonTotale(3, 4), 5, 1e-4));
  return 0;
}
static_assert(testMessages() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
