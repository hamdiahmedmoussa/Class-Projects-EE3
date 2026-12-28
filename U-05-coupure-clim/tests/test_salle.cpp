/*
  TESTS DE LA SALLE DE CLASSE (arrêt programmé, prolonger, temps évité, cumul par mois, règles)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_salle.cpp
*/
#include <cstdio>
#include "../firmware/coupure-clim/regles.h"
#include "../firmware/coupure-clim/salle.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }
constexpr ReglagesArret A{18 * 60, 10, 30};

/** Fait passer le temps, seconde par seconde. Renvoie la minute du premier événement cherché, ou -1. */
struct Horloge { int s; };
constexpr int attendre(Arret& a, Horloge& h, int finMin, bool clim, EvenementArret cherche) {
  int trouve = -1;
  for (; h.s < finMin * 60; h.s++) if (etapeArret(a, A, h.s / 86400, h.s % 86400 / 60, clim, 1) == cherche && trouve < 0) trouve = h.s / 60;
  return trouve;
}

constexpr int testArret() {
  Arret a;
  Horloge h{8 * 3600};
  VERIFIE(attendre(a, h, 17 * 60 + 50, true, EvenementArret::DebutPreavis) == -1);
  Arret b = a;
  Horloge k = h;
  VERIFIE(attendre(a, h, 17 * 60 + 55, true, EvenementArret::DebutPreavis) == 17 * 60 + 50);
  VERIFIE(a.preavis && minutesAvantArret(a, A, 17 * 60 + 54) == 6);
  VERIFIE(attendre(a, h, 24 * 60 - 1, true, EvenementArret::Eteindre) == 18 * 60);
  VERIFIE(a.fait && !a.preavis);                                      // rallumée ensuite : on la laisse
  VERIFIE(attendre(a, h, 42 * 60 + 30, true, EvenementArret::Eteindre) == 24 * 60 + 18 * 60);   // et le lendemain, de nouveau

  // Prolonger deux fois : 18 h 30, puis 19 h, chaque fois avec un nouveau préavis.
  VERIFIE(!prolongerArret(b, A, 17 * 60));                            // hors préavis : rien à prolonger
  attendre(b, k, 17 * 60 + 52, true, EvenementArret::Rien);
  VERIFIE(prolongerArret(b, A, 17 * 60 + 52) && !b.preavis && minutesAvantArret(b, A, 17 * 60 + 52) == -1);
  VERIFIE(attendre(b, k, 18 * 60 + 25, true, EvenementArret::DebutPreavis) == 18 * 60 + 20);
  VERIFIE(prolongerArret(b, A, 18 * 60 + 25));
  VERIFIE(attendre(b, k, 20 * 60, true, EvenementArret::Eteindre) == 19 * 60);

  // Boîtier allumé à 21 h, clim oubliée : préavis complet, puis arrêt.
  Arret t;
  Horloge soir{21 * 3600};
  VERIFIE(attendre(t, soir, 22 * 60, true, EvenementArret::Eteindre) == 21 * 60 + 10);
  // Clim éteinte à 18 h, rallumée à 19 h pour un cours du soir : pas d'arrêt.
  Arret c;
  Horloge q{17 * 3600};
  attendre(c, q, 19 * 60, false, EvenementArret::Rien);
  VERIFIE(attendre(c, q, 23 * 60, true, EvenementArret::Eteindre) == -1);
  // Heure inconnue ou arrêt désactivé : jamais rien.
  Arret d;
  VERIFIE(etapeArret(d, A, 0, -1, true, 1) == EvenementArret::Rien && etapeArret(d, ReglagesArret{}, 0, 1200, true, 1) == EvenementArret::Rien);
  // Jamais après minuit.
  Arret m;
  m.jour = 0;
  m.preavis = true;
  m.report = 5 * 60 + 40;                                             // 23 h 40
  VERIFIE(!prolongerArret(m, A, 23 * 60 + 35) && m.preavis);
  return 0;
}
static_assert(testArret() == 0);

constexpr int testCumuls() {
  Evite e;
  VERIFIE(compterEvite(e, 100) == 0);
  e.actif = true;
  uint32_t total = 0;
  for (int i = 0; i < 24 * 60; i++) total += compterEvite(e, 60);
  VERIFIE(total == EVITE_MAX_S && !e.actif);                          // oubliée toute la nuit : 3 h, pas 24

  Cumuls c;
  VERIFIE(suivreMois(c, 2026, 12) && !suivreMois(c, 2026, 12));
  ajouterTemps(c.liste[0], true, true, 0, 3600);
  ajouterTemps(c.liste[0], true, false, 0, 900);
  ajouterTemps(c.liste[0], false, false, 1800, 1800);
  VERIFIE(c.liste[0].allumeeS == 4500 && c.liste[0].videS == 900 && c.liste[0].eviteS == 1800);
  VERIFIE(!suivreMois(c, 2026, 11) && c.liste[0].allumeeS == 4500);   // horloge reculée : rien n'est perdu
  VERIFIE(suivreMois(c, 2027, 1) && c.liste[0].allumeeS == 0 && c.liste[1].allumeeS == 4500 && c.liste[1].mois == 12);
  for (int i = 2; i <= 13; i++) suivreMois(c, 2027 + (i > 12), i > 12 ? 1 : i);
  VERIFIE(c.liste[11].annee == 2027 && c.liste[11].mois == 2);        // 12 mois gardés
  VERIFIE(proche(kwhClim(44 * 3600, 1200, 0.8), 42.24, 0.01));        // 2 h par jour, 22 jours : docs/calculs.md

  char nom[TAILLE_SALLE] = {};
  nettoyerSalle("Salle <B>\"12\"; é", nom);
  VERIFIE(nom[0] == 'S' && nom[6] == 'B' && nom[7] == '1' && nom[8] == '2');
  return 0;
}
static_assert(testCumuls() == 0);

constexpr int testRegles() {
  constexpr Reglages R{15, 0, 0, 24, 32, 45};                         // début = fin : plus de plage protégée
  for (int m = 0; m < 1440; m++) VERIFIE(!estLaNuit(m, 0, 0) && !estLaNuit(m, 180, 180));
  VERIFIE(estLaNuit(200, 180, 240) && !estLaNuit(240, 180, 240) && estLaNuit(1400, 1320, 420) && !estLaNuit(-1, 1320, 420));
  VERIFIE(decider({true, 25, false, 15, 60, 23 * 60, 27, false}, R).action == Action::Eteindre);
  VERIFIE(decider({true, 25, false, 14, 60, 600, 27, false}, R).action == Action::Rien);
  VERIFIE(decider({true, 25, true, 0, 60, 600, 27, false}, R).action == Action::Rien);
  VERIFIE(decider({true, 18, true, 0, 60, 600, 27, false}, R).action == Action::RemonterConsigne);
  VERIFIE(decider({true, 25, true, 0, 60, 600, 33, false}, R).alerteSurchauffe);
  return 0;
}
static_assert(testRegles() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
