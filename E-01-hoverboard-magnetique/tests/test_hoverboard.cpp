/*
  TESTS DU HOVERBOARD (rampe, armement, arrêts, lacet, balayage)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_hoverboard.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_hoverboard.cpp && ./test
*/
#include <cstdio>
#include "../firmware/hoverboard_banc/rotors.h"
#include "../firmware/hoverboard_banc/simulation.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr PointEsc TABLE[] = {{500, 1150}, {8800, 2000}};
constexpr Reglages BANC{false, 6000}, PLANCHE{true, 6000};

constexpr Entrees normales(float tours) {
  Entrees e;
  e.boutonOk = e.hommeMort = true;
  e.tours[0] = e.tours[1] = tours;
  e.courantA = 10;
  e.tensionV = 12;
  e.plaqueC = 35;
  e.moteurC[0] = e.moteurC[1] = 45;
  return e;
}
constexpr void tourner(Rotors& r, const Entrees& e, const Reglages& g, uint32_t& t, uint32_t dureeMs) {
  for (const uint32_t fin = t + dureeMs; t < fin; t += 5) etapeRotors(r, e, g, t, 5);
}
constexpr Rotors enMarche(const Reglages& g, uint32_t& t) {
  Rotors r;
  armer(r, normales(0), g, t);
  tourner(r, normales(0), g, t, 3005);
  return r;
}

constexpr int testConversion() {
  VERIFIE(consigneVersUs(0, TABLE, 2) == 1000 && consigneVersUs(200, TABLE, 2) == 1150);
  VERIFIE(consigneVersUs(4650, TABLE, 2) == 1575 && consigneVersUs(20000, TABLE, 2) == 2000);
  VERIFIE(proche(toursMin(10000, 2000), 6000, 0.1) && toursMin(10000, 600000) == 0);
  VERIFIE(proche(toursMin(10000, 20000), 3000, 0.1));                 // il ralentit
  return 0;
}
static_assert(testConversion() == 0);

constexpr int testArmementEtRampe() {
  uint32_t t = 1000;
  Rotors r;
  demanderVitesse(r, 5000, BANC);
  VERIFIE(r.cible == 0 && impulsion(r, 0, BANC, TABLE, 2) == 1000);   // désarmé : rien ne passe
  VERIFIE(armer(r, normales(0), BANC, t) == Raison::Aucune);
  tourner(r, normales(0), BANC, t, 2900);
  demanderVitesse(r, 5000, BANC);
  VERIFIE(r.etat == Etat::Armement && r.cible == 0 && impulsion(r, 0, BANC, TABLE, 2) == 1000);
  tourner(r, normales(0), BANC, t, 200);
  VERIFIE(r.etat == Etat::Marche && impulsion(r, 0, BANC, TABLE, 2) == 1000);

  demanderVitesse(r, 5000, BANC);
  tourner(r, normales(1000), BANC, t, 5000);
  VERIFIE(proche(r.consigne, 1000, 5));                               // 200 tr/min par seconde
  VERIFIE(impulsion(r, 0, BANC, TABLE, 2) > 1150 && impulsion(r, 1, BANC, TABLE, 2) == 1000);   // banc : un seul rotor
  demanderVitesse(r, 9000, BANC);
  VERIFIE(proche(r.cible, 5700, 1));                                  // jamais au-dessus de la limite

  // Armement refusé.
  Rotors s;
  Entrees e = normales(0);
  e.boutonOk = false;
  VERIFIE(armer(s, e, BANC, t) == Raison::Bouton && s.etat == Etat::Desarme);
  e = normales(0);
  e.moteurC[0] = ABSENT;
  VERIFIE(armer(s, e, BANC, t) == Raison::SondeAbsente);
  e = normales(0);
  e.moteurC[1] = ABSENT;
  VERIFIE(armer(s, e, BANC, t) == Raison::Aucune);                    // le banc n'a qu'un moteur
  return 0;
}
static_assert(testArmementEtRampe() == 0);

/** Chaque anomalie arrête les deux rotors dans le délai prévu, et l'arrêt reste verrouillé. */
constexpr int testArrets() {
  struct Cas { Raison raison; uint32_t delaiMs; };
  constexpr Cas CAS[] = {{Raison::Bouton, 5}, {Raison::Liaison, 5}, {Raison::Demande, 5}, {Raison::Survitesse, 5}, {Raison::Courant, 150},
                         {Raison::TachymetreMuet, 2000}, {Raison::EcartVitesse, 500}, {Raison::MesureElectrique, 3000}, {Raison::SondeAbsente, 3000},
                         {Raison::Tension, 5}, {Raison::PlaqueChaude, 5}, {Raison::MoteurChaud, 5}};
  for (const Cas& c : CAS) {
    uint32_t t = 0;
    Rotors r = enMarche(PLANCHE, t);
    demanderVitesse(r, 3000, PLANCHE);
    r.consigne = 3000;
    Entrees e = normales(3000);
    tourner(r, e, PLANCHE, t, 1000);
    VERIFIE(r.etat == Etat::Marche && impulsion(r, 1, PLANCHE, TABLE, 2) > 1300);
    switch (c.raison) {
      case Raison::Bouton: e.boutonOk = false; break;
      case Raison::Liaison: e.silenceLiaisonMs = 201; break;
      case Raison::Demande: e.hommeMort = false; break;
      case Raison::Survitesse: e.tours[1] = 6001; break;
      case Raison::Courant: e.courantA = 36; break;
      case Raison::TachymetreMuet: e.tours[0] = e.tours[1] = 0; break;
      case Raison::EcartVitesse: e.tours[1] = 2200; break;
      case Raison::MesureElectrique: e.courantA = ABSENT; break;
      case Raison::SondeAbsente: e.plaqueC = ABSENT; break;
      case Raison::Tension: e.tensionV = 10.4f; break;
      case Raison::PlaqueChaude: e.plaqueC = 61; break;
      case Raison::MoteurChaud: e.moteurC[1] = 81; break;
      default: break;
    }
    if (c.delaiMs > 5) {
      tourner(r, e, PLANCHE, t, c.delaiMs - 10);
      VERIFIE(r.etat == Etat::Marche);
      tourner(r, e, PLANCHE, t, 10);
    } else {
      tourner(r, e, PLANCHE, t, 5);
    }
    VERIFIE(r.etat == Etat::Arret && r.raison == c.raison);
    VERIFIE(impulsion(r, 0, PLANCHE, TABLE, 2) == 1000 && impulsion(r, 1, PLANCHE, TABLE, 2) == 1000);
    // Verrouillé : ni une consigne, ni un armement, ni un réarmement rotors en mouvement.
    demanderVitesse(r, 3000, PLANCHE);
    armer(r, normales(0), PLANCHE, t);
    VERIFIE(r.etat == Etat::Arret && !rearmer(r, normales(500), PLANCHE));
    VERIFIE(rearmer(r, normales(0), PLANCHE) && r.etat == Etat::Desarme && r.cible == 0);
  }
  return 0;
}
static_assert(testArrets() == 0);

constexpr int testLacet() {
  Lacet l;
  VERIFIE(proche(regulerLacet(l, 20, 5, 0, 0.1f), 100, 0.01) && proche(regulerLacet(l, -20, 5, 0, 0.1f), -100, 0.01));
  for (int i = 0; i < 1000; i++) regulerLacet(l, 100, 5, 5, 0.1f);
  VERIFIE(regulerLacet(l, 100, 5, 5, 0.1f) == 600);                   // borné, l'intégrale aussi
  VERIFIE(regulerLacet(l, ABSENT, 5, 5, 0.1f) == 0 && l.integrale == 0);
  Rotors r;
  r.etat = Etat::Marche;
  r.consigne = 4000;
  r.ecartLacet = 200;
  VERIFIE(impulsion(r, 0, PLANCHE, TABLE, 2) == consigneVersUs(4100, TABLE, 2) && impulsion(r, 1, PLANCHE, TABLE, 2) == consigneVersUs(3900, TABLE, 2));
  return 0;
}
static_assert(testLacet() == 0);

/** Balayage complet sur le banc imaginaire : 6 paliers, portance croissante, puis arrêt en douceur. Pas de 20 ms. */
constexpr int testBalayage() {
  Simulation s;
  uint32_t t = 0;
  Rotors r;
  armer(r, mesurerSimulation(s), BANC, t);
  Balayage b;
  int paliers = 0;
  double precedente = 0;
  for (; t < 120000; t += 20) {
    const int us[2] = {impulsion(r, 0, BANC, TABLE, 2), impulsion(r, 1, BANC, TABLE, 2)};
    avancerSimulation(s, us, 0.02f);
    const Entrees e = mesurerSimulation(s);
    etapeRotors(r, e, BANC, t, 20);
    VERIFIE(r.etat != Etat::Arret);
    if (r.etat == Etat::Marche && paliers == 0 && !b.palier) b.palier = 1;
    if (etapeBalayage(b, r, BANC, t, e.tours[0], s.force, s.watts, 12)) {
      paliers++;
      VERIFIE(proche(b.tours / b.n, vitessePalier(paliers, BANC), 300) && b.force / b.nForce > precedente);
      precedente = b.force / b.nForce;
      palierSuivant(b, r, BANC);
    }
  }
  VERIFIE(paliers == 6 && r.cible == 0 && r.consigne == 0);
  VERIFIE(precedente > 9);                                            // ordre de grandeur de calculs.md à 3 mm
  return 0;
}
static_assert(testBalayage() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
