/*
  TESTS DE LA MESURE DE HOULE (vagues, puissance, moteur)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_houle.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_houle.cpp && ./test
*/
#include <cstdio>
#include "../firmware/houle_mesure/vagues.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

/** Houle régulière vue par le sonar (10 mesures par seconde), avec échos perdus ou aberrants si « sale ». */
constexpr Analyse houle(double h, double t, int secondes, float seuil, float constante, bool sale) {
  Analyse a;
  Vague v;
  for (int i = 0; i < secondes * 10; i++) {
    float d = (float)(0.8 - h / 2 * __builtin_sin(2 * 3.14159265358979 * i * 0.1 / t));
    if (sale && i % 37 == 5) d = ABSENT;
    if (sale && i % 53 == 9) d = 2.5f;                                // faux écho
    ajouterDistance(a, d, 0.1f, seuil, constante, v);
  }
  return a;
}
constexpr int testVagues() {
  const ResumeVagues b = resumer(houle(0.07, 1.03, 90, 0.005f, 20, false));
  VERIFIE(b.n > 60 && b.n < 90 && proche(b.periode, 1.03, 0.01));
  VERIFIE(proche(b.moyenne, 0.07, 0.004) && proche(b.tiers, 0.07, 0.004));
  const ResumeVagues m = resumer(houle(0.30, 3.0, 200, 0.03f, 60, true));
  VERIFIE(m.n > 40 && proche(m.periode, 3.0, 0.1) && proche(m.moyenne, 0.30, 0.02));
  VERIFIE(resumer(houle(0.006, 1, 60, 0.005f, 20, false)).n == 0);    // clapotis plus petit que le bruit
  VERIFIE(!mesure(resumer(Analyse{}).moyenne));
  VERIFIE(proche(sommet(0.8660f, 0.9945f, 0.7431f), 1, 0.01) && proche(sommet(-0.8660f, -0.9945f, -0.7431f), -1, 0.01));   // sinus vu à −30°, 6° et 42°
  VERIFIE(sommet(0.8660f, 0.9945f, 0.7431f) > 0.998f && sommet(1, 1, 1) == 1);
  // H1/3 : la moyenne du tiers le plus haut.
  Analyse t;
  for (int i = 0; i < 9; i++) t.hauteurs[i] = (i * 4 % 9 + 1) * 0.1f;
  t.n = t.nT = 9;
  VERIFIE(proche(resumer(t).tiers, 0.8, 0.001) && proche(resumer(t).moyenne, 0.5, 0.001));
  VERIFIE(proche(vagueReguliere(0.07f, 1), 4.7, 0.05) && proche(vagueMer(0.3f, 3), 132, 1));      // docs/calculs.md
  return 0;
}
static_assert(testVagues() == 0);

constexpr int testMesures() {
  VERIFIE(proche(distanceEcho(5724, 30), 1.0, 0.001) && !mesure(distanceEcho(300, 30)) && !mesure(distanceEcho(38000, 30)));
  VERIFIE(mediane(1, 9, 2) == 2 && mediane(9, 1, 2) == 2 && mediane(2, 9, 1) == 2 && mediane(1, 2, 9) == 2);
  Energie e;
  for (int i = 0; i < 100; i++) ajouterPuissance(e, i % 2 ? 10 : 0, i % 2 ? 0.2f : 0, 0.01f);
  ajouterPuissance(e, ABSENT, 0.2f, 5);                               // capteur muet 5 s : ne change pas la moyenne
  VERIFIE(proche(moyenneW(e), 1, 0.001) && proche(tensionEfficace(e), 7.071, 0.01) && e.pMax == 2 && !mesure(moyenneW(Energie{})));
  Classes c;
  classer(c, 0.071f, 0.5, 1);
  classer(c, 0.079f, 1.5, 1);
  classer(c, 3, 1, 1);
  classer(c, 0.05f, 1, 0);
  VERIFIE(c.vagues[3] == 2 && proche(c.joules[3] / c.secondes[3], 1, 1e-6) && c.vagues[9] == 1 && c.vagues[2] == 0);
  return 0;
}
static_assert(testMesures() == 0);

/** Moteur simulé : sa vitesse réelle vaut 80 % de celle prévue. */
constexpr Moteur tourner(float cible, int secondes, float force, bool capteur) {
  Moteur m;
  if (!demarrer(m, cible, 0)) return m;
  float angle = 0;
  for (int i = 1; i <= secondes * 50; i++) {
    const uint32_t ms = i * 20;
    angle += m.pourcent / 100 * 1.1f * 0.8f * 0.02f;
    if (angle >= 1) {
      angle -= 1;
      if (capteur) surTourMoteur(m, ms);
    }
    suivreMoteur(m, force, 1.1f, ms, 0.02f);
  }
  return m;
}
constexpr int testMoteur() {
  const Moteur m = tourner(0.7f, 60, 14, true);
  VERIFIE(m.marche && proche(m.frequence, 0.7, 0.02));                // corrigé malgré les 20 % d'écart
  const Moteur lent = tourner(0.2f, 90, ABSENT, true);
  VERIFIE(lent.marche && proche(lent.frequence, 0.2, 0.02));
  const Moteur sans = tourner(0.7f, 20, 14, false);
  VERIFIE(!sans.marche && sans.raison == Arret::SansTour && sans.pourcent == 0);
  VERIFIE(tourner(0.7f, 1, -81, true).raison == Arret::Force);
  Moteur x;
  VERIFIE(!demarrer(x, 1.2f, 0) && !demarrer(x, 0.1f, 0) && !demarrer(x, ABSENT, 0) && !x.marche);
  demarrer(x, 0.5f, 0);
  suivreMoteur(x, 0, 1.1f, 100, 0.1f);
  VERIFIE(x.pourcent > 1 && x.pourcent < 2);                          // rampe douce
  x.tourMs = MOTEUR_MAX_MS;
  suivreMoteur(x, 0, 1.1f, MOTEUR_MAX_MS, 0.1f);
  VERIFIE(!x.marche && x.raison == Arret::Duree);
  return 0;
}
static_assert(testMoteur() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
