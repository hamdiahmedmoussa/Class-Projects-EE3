/*
  TESTS DE L'INTERRUPTEUR MUSICAL (limites, armement, notes, deux voix, morceaux)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_interrupteur.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_interrupteur.cpp && ./test
*/
#include <cstdio>
#include "../firmware/interrupteur_musical/limites.h"
#include "../firmware/interrupteur_musical/musique.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr int testLimites() {
  VERIFIE(limiterTon(1000, 100) == 150 && limiterTon(150, 1000) == 100 && limiterTon(100, 300) == 100);
  VERIFIE(limiterTon(5, 100) == 0);
  VERIFIE(proche(noteVersFrequence(69), 440, 0.01) && proche(noteVersFrequence(60), 261.63, 0.01) && proche(noteVersFrequence(84), 1046.5, 0.1));
  VERIFIE(noteVersFrequence(35) == 0 && noteVersFrequence(85) == 0);
  return 0;
}
static_assert(testLimites() == 0);

/** On demande n'importe quoi, le plus vite possible : la garde tient toujours les trois limites. */
constexpr int testGarde() {
  Garde g;
  uint32_t t = 4294000000u;                                           // micros() repasse par zéro pendant le test
  g.derniereUs = t;
  uint64_t allume = 0;
  uint32_t finAvant = t, dureeAvant = 0;
  for (int i = 0; i < 40000; i++) {
    t += 50;                                                          // une demande toutes les 50 µs, pendant 2 s
    const uint32_t d = permettre(g, i % 3 ? 500 : 80, t);
    VERIFIE(d <= TON_MAX_US);
    if (!d) continue;
    VERIFIE((int32_t)(t - finAvant) >= (int32_t)(2 * dureeAvant));
    finAvant = t + d;
    dureeAvant = d;
    allume += d;
  }
  VERIFIE(allume <= 2000000 / 10 + 300 && allume > 2000000 / 10 - 2000);   // 10 %, ni plus ni beaucoup moins
  // Après une longue pause, pas plus de deux rafales d'avance.
  Garde h;
  permettre(h, 1, 1000000000u);
  VERIFIE(h.reserveUs == 300);
  VERIFIE(permettre(h, 150, 1000000000u) == 150);
  VERIFIE(permettre(h, 150, 1000000440u) == 0 && permettre(h, 150, 1000000450u) == 150);     // fin à 150 µs, puis 2 × 150 µs de silence
  return 0;
}
static_assert(testGarde() == 0);

constexpr int testArmement() {
  Armement a;
  suivreArmement(a, true, true, 0);
  VERIFIE(a.etat == Etat::Arret && a.raison == Raison::CleDejaTournee);   // allumée clé tournée : refusé
  suivreArmement(a, false, true, 10);
  suivreArmement(a, true, true, 20);
  VERIFIE(a.etat == Etat::Arme);
  suivreArmement(a, true, false, 30);
  VERIFIE(a.etat == Etat::Arret && a.raison == Raison::Bouton);
  for (uint32_t t = 40; t < 5000; t += 10) suivreArmement(a, true, true, t);
  VERIFIE(a.etat == Etat::Arret);                                     // relâcher le bouton ne suffit pas
  suivreArmement(a, false, true, 5000);
  suivreArmement(a, true, true, 5010);
  VERIFIE(a.etat == Etat::Arme);
  suivreArmement(a, true, true, 5010 + ARMEMENT_MAX_MS - 1);
  VERIFIE(a.etat == Etat::Arme);
  suivreArmement(a, true, true, 5010 + ARMEMENT_MAX_MS);
  VERIFIE(a.etat == Etat::Arret && a.raison == Raison::DureeMax);
  // Bouton appuyé pendant qu'on tourne la clé : pas d'armement.
  Armement b;
  suivreArmement(b, false, false, 0);
  suivreArmement(b, true, false, 10);
  VERIFIE(b.etat == Etat::Arret);
  suivreArmement(b, true, true, 20);
  VERIFIE(b.etat == Etat::Arret);
  return 0;
}
static_assert(testArmement() == 0);

struct Ecoute { int rafales = 0, refusees = 0; uint64_t allume = 0; };
/** Joue pendant « duree » µs, avec 7 µs de retard de la minuterie, et passe par la garde comme le vrai programme. */
constexpr Ecoute ecouter(Orgue& o, float ton, double duree) {
  Ecoute e;
  Garde g;
  g.reserveUs = 300;
  double t = 0;
  while (true) {
    const double p = prochaineRafale(o);
    if (p < 0 || p > duree) return e;
    t = (p > t ? p : t) + 7;
    const uint32_t d = jouer(o, ton, t);
    if (!d) continue;
    const uint32_t permis = permettre(g, d, (uint32_t)t);
    if (!permis) e.refusees++;
    else e.rafales++;
    e.allume += permis;
  }
}

constexpr int testNotes() {
  // Une seule voix : la fréquence jouée est juste à 2 % près (exigence E10), pour toute la gamme.
  for (int n = 60; n <= 72; n++) {
    Orgue o;
    noteOn(o, n, 1, 0);
    const Ecoute e = ecouter(o, 100, 1e6);
    VERIFIE(proche(e.rafales, noteVersFrequence(n), 0.01 * noteVersFrequence(n)) && e.refusees == 0);
  }
  // Note la plus aiguë à fond : T_on réduit à 95 µs, rapport cyclique 10 %.
  Orgue aigu;
  noteOn(aigu, 84, 1, 0);
  const Ecoute a = ecouter(aigu, 150, 1e6);
  VERIFIE(a.allume <= 100300 && a.allume > 97000 && a.refusees < 15);
  // Deux voix : ≤ 10 % ensemble, et chaque note reste présente.
  Orgue deux;
  noteOn(deux, 60, 1, 0);
  noteOn(deux, 64, 1, 0);
  const Ecoute d = ecouter(deux, 150, 1e6);
  VERIFIE(d.allume <= 100300 && proche(d.rafales, 261.6 + 329.6, 12) && d.refusees < 12);
  // Une troisième note remplace la plus ancienne.
  noteOn(deux, 67, 1, 1e6);
  VERIFIE(deux.voix[0].note + deux.voix[1].note == 64 + 67);
  noteOff(deux, 64);
  noteOff(deux, 67);
  VERIFIE(prochaineRafale(deux) < 0);
  noteOn(deux, 100, 1, 0);
  VERIFIE(prochaineRafale(deux) < 0);                                 // hors limites : ignorée
  return 0;
}
static_assert(testNotes() == 0);

constexpr int testMorceaux() {
  for (const Morceau& m : MORCEAUX) {
    int total = 0;
    for (int i = 0; i < m.n; i++) {
      VERIFIE(m.notes[i].note == 0 || noteVersFrequence(m.notes[i].note) > 0);
      total += m.notes[i].huitiemes * m.crocheMs;
    }
    VERIFIE(total < 60000);                                           // bien moins que les 3 min d'armement
  }
  return 0;
}
static_assert(testMorceaux() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
