/*
  TESTS DE LA MAIN (postures, garde de la position, dosage de la force, limite de courant)
  Exécutés PAR LE COMPILATEUR (static_assert). Même commande que test_emg.cpp.
*/
#include <cstdio>
#include "../firmware/main_bionique/doigts.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr Commande ordre(Geste g, float intensite) {
  Commande c;
  c.geste = g;
  c.intensite = intensite;
  c.courant = 1;
  return c;
}
constexpr void tourner(MainBionique& m, const Commande& c, int ms) { for (int t = 0; t < ms; t += 20) etapeMain(m, c, 20); }

constexpr int testPostures() {
  MainBionique m;
  tourner(m, ordre(FERMER, 1), 400);
  VERIFIE(proche(m.position[0], 50, 0.1));                           // progressif : 0,8 s pour toute la course (≤ 1 s, E11)
  tourner(m, ordre(FERMER, 1), 400);
  for (float p : m.position) VERIFIE(p == 100);
  tourner(m, ordre(POINTER, 1), 1000);
  VERIFIE(m.position[1] == 0 && m.position[2] == 100);
  tourner(m, ordre(OUVRIR, 0.3f), 1000);
  for (float p : m.position) VERIFIE(p == 0);
  tourner(m, ordre(FERMER, 0.5f), 2000);
  for (float p : m.position) VERIFIE(proche(p, 50, 0.01));           // S0 : « fermer 50 % » sans capteur de force
  return 0;
}
static_assert(testPostures() == 0);

/** Repos, liaison perdue ou contact douteux : la main garde l'objet, sans serrer plus. */
constexpr int testGarde() {
  for (int cas = 0; cas < 3; cas++) {
    MainBionique m;
    tourner(m, ordre(FERMER, 1), 400);
    Commande c = ordre(OUVRIR, 1);
    if (cas == 0) c.geste = REPOS;
    if (cas == 1) c.silenceMs = 301;
    if (cas == 2) c.douteux = true;
    tourner(m, c, 5000);
    for (float p : m.position) VERIFIE(proche(p, 50, 0.1));
  }
  return 0;
}
static_assert(testGarde() == 0);

/** Un objet imaginaire touché à 60 % : la force monte ensuite de 1 N par %. */
constexpr float objet(const MainBionique& m) { return m.position[0] > 60 ? m.position[0] - 60 : 0; }

constexpr int testForce() {
  float obtenues[3] = {};
  const float intensites[3] = {0, 0.4f, 1};
  for (int k = 0; k < 3; k++) {
    MainBionique m;
    float maxi = 0;
    for (int t = 0; t < 6000; t += 20) {
      Commande c = ordre(FERMER, intensites[k]);
      c.force = objet(m);
      etapeMain(m, c, 20);
      if (objet(m) > maxi) maxi = objet(m);
    }
    obtenues[k] = objet(m);
    const float cible = FORCE_MIN_N + (FORCE_MAX_N - FORCE_MIN_N) * intensites[k];
    VERIFIE(obtenues[k] >= cible - 0.1f && maxi < cible + 3);        // pas de coup de bélier sur l'objet
  }
  VERIFIE(obtenues[0] < 5 && obtenues[1] > 7 && obtenues[1] < 10 && obtenues[2] >= 14.9f);   // trois niveaux distincts (E7)
  return 0;
}
static_assert(testForce() == 0);

constexpr int testCourant() {
  MainBionique m;
  tourner(m, ordre(FERMER, 1), 400);
  Commande c = ordre(FERMER, 1);
  c.courant = 5;
  tourner(m, c, 180);
  VERIFIE(!m.limite);                                                // une pointe brève au démarrage est normale
  tourner(m, c, 20);
  VERIFIE(m.limite);
  const float p = m.position[0];
  tourner(m, ordre(FERMER, 1), 2000);
  VERIFIE(m.position[0] == p);                                       // ne resserre pas tout seul
  tourner(m, ordre(OUVRIR, 1), 1000);
  VERIFIE(!m.limite && m.position[0] == 0);
  return 0;
}
static_assert(testCourant() == 0);

constexpr int testConversions() {
  VERIFIE(impulsionUs(0, 0, 180) == 500 && impulsionUs(100, 0, 180) == 2500 && impulsionUs(50, 20, 160) == 1500);
  VERIFIE(impulsionUs(50, 160, 20) == 1500 && impulsionUs(200, 0, 180) == 2500);
  VERIFIE(!present(forceFsr(1000, 0)) && forceFsr(10, 5) == 0 && proche(forceFsr(1650, 5), 5, 0.001));
  return 0;
}
static_assert(testConversions() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
