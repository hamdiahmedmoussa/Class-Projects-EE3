/*
  TESTS DU BRASSARD (filtres, caractéristiques, contact, classement, vote)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_emg.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_emg.cpp && ./test
*/
#include <cstdio>
#include "../firmware/brassard_emg/emg.h"
#include "../firmware/brassard_emg/modele_lda.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr int testCoefficients() {                                   // valeurs de calculs.md § 4.1
  const Biquad h = passeHaut(20, 0.7071), n = coupeBande(50, 30);
  VERIFIE(proche(h.b0, 0.95654, 1e-4) && proche(h.b1, -1.91309, 1e-4) && proche(h.a1, -1.91120, 1e-4) && proche(h.a2, 0.91498, 1e-4));
  VERIFIE(proche(n.b0, 0.99740, 1e-4) && proche(n.a1, -1.97024, 1e-4) && proche(n.a2, 0.99480, 1e-4));
  return 0;
}
static_assert(testCoefficients() == 0);

/** Un sinus de fréquence f (Hz) autour de 1 320 mV, pendant n mesures. */
constexpr void sinus(Canal& c, double f, double amplitude, int n) {
  for (int i = 0; i < n; i++) ajouter(c, (float)(1320 + amplitude * __builtin_sin(2 * PI_ * f * i / FS + 0.3)));
}

constexpr int testCaracteristiques() {
  Canal c;
  sinus(c, 100, 100, 1200);                                          // 100 Hz : dans la bande utile
  Caracteristiques r = calculer(c, 5);
  VERIFIE(proche(r.mav, 63.7, 2) && proche(r.rms, 70.7, 2));         // 2/π et 1/√2 de l'amplitude ; le continu est enlevé
  VERIFIE(proche(r.zc, 40, 1) && proche(r.ssc, 40, 1));              // 100 Hz pendant 0,2 s : 40 passages par zéro
  VERIFIE(proche(r.wl, 4 * 100 * 20, 200) && r.part50 < 0.02f && r.partSature == 0);
  VERIFIE(calculer(c, 500).zc == 0);                                 // le seuil écarte les petits mouvements
  Canal lent;
  sinus(lent, 2, 100, 1200);                                         // câble qui bouge : presque supprimé
  VERIFIE(calculer(lent, 5).rms < 3);
  return 0;
}
static_assert(testCaracteristiques() == 0);

constexpr int testContact() {
  Caracteristiques c[NB_CANAUX];
  Canal bon, secteur, colle;
  sinus(bon, 120, 200, 1200);
  sinus(secteur, 50, 200, 1200);
  for (int i = 0; i < 1200; i++) ajouter(colle, i % 50 ? 1320 : 3200);
  c[0] = calculer(bon, 5);
  c[1] = calculer(secteur, 5);
  c[2] = calculer(colle, 5);
  VERIFIE(c[1].part50 > 0.9f);
  VERIFIE(controlerContact(c, 3) == (2 | 4 | 8));                    // canal 2 : secteur ; canal 3 : saturation
  VERIFIE(controlerContact(c, 1) == 0);
  return 0;
}
static_assert(testContact() == 0);

constexpr Calibration calibree() {
  Calibration k;
  k.faite = true;
  for (int i = 0; i < NB_CANAUX; i++) {
    k.mavRepos[i] = 5;
    k.rmsRepos[i] = 6;
    k.mavMax[i] = 105;
  }
  return k;
}

constexpr int testDeuxSites() {
  const Calibration k = calibree();
  VERIFIE(intensite(k, 0, 55) == 0.5f && intensite(k, 0, 1) == 0 && intensite(k, 0, 500) == 1);
  Caracteristiques c[NB_CANAUX];
  c[0].mav = c[1].mav = 5;
  VERIFIE(decider(MODELE, k, c).geste == REPOS);
  c[0].mav = 65;
  const Decision f = decider(MODELE, k, c);
  VERIFIE(f.geste == FERMER && proche(f.intensite, 0.6, 0.001));
  c[0].mav = 10;
  c[1].mav = 85;
  VERIFIE(decider(MODELE, k, c).geste == OUVRIR);
  c[0].mav = c[1].mav = 80;                                          // les deux muscles ensemble : on ne choisit pas
  VERIFIE(decider(MODELE, k, c).geste == REPOS);
  VERIFIE(decider(MODELE, Calibration{}, c).geste == REPOS);         // pas calibré : rien ne bouge
  return 0;
}
static_assert(testDeuxSites() == 0);

constexpr int testLda() {
  Modele m = {};
  m.entraine = true;
  m.nbCanaux = 3;
  for (float& e : m.ecart) e = 10;
  for (float& x : m.moyenne) x = 20;
  m.appris[OUVRIR] = m.appris[FERMER] = true;
  m.poids[OUVRIR][4] = 1;                                            // MAV du canal 2
  m.poids[FERMER][0] = 1;                                            // MAV du canal 1
  m.biais[POINTER] = 1000;                                           // geste jamais appris : ne doit jamais sortir
  Caracteristiques c[NB_CANAUX];
  c[0].mav = 60;
  c[1].mav = 30;
  VERIFIE(decider(m, calibree(), c).geste == FERMER && proche(decider(m, calibree(), c).intensite, 0.55, 0.001));
  c[1].mav = 90;
  VERIFIE(decider(m, calibree(), c).geste == OUVRIR);
  return 0;
}
static_assert(testLda() == 0);

constexpr int testVote() {
  Vote v;
  VERIFIE(voter(v, FERMER) == REPOS);                                // une seule décision ne suffit pas
  VERIFIE(voter(v, FERMER) == FERMER);
  VERIFIE(voter(v, PINCE) == FERMER && voter(v, FERMER) == FERMER);  // erreur isolée supprimée
  VERIFIE(voter(v, REPOS) == FERMER && voter(v, REPOS) == REPOS);
  return 0;
}
static_assert(testVote() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
