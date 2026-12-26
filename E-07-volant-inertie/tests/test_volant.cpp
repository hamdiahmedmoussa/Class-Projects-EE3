/*
  TESTS DU VOLANT (tachymètre, états, sécurités, coupure simulée)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_volant.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_volant.cpp && ./test
*/
#include <cstdio>
#include "../firmware/volant_banc/banc.h"
#include "../firmware/volant_banc/simulation.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }
constexpr float J = 0.0247f;

constexpr int testTachy() {
  Tachy t;
  VERIFIE(vitesse(t, 12345) == 0 && !tachyPerdu(t, 12345));
  uint32_t us = 4294900000u;                                          // micros() repasse par zéro pendant le test
  for (int i = 0; i < 6; i++) {
    surTour(t, us);
    surTour(t, us + 1500);                                            // rebond : ignoré
    us += 20000;
  }
  us -= 20000;
  VERIFIE(proche(vitesse(t, us + 1000), 3000, 1));
  VERIFIE(!tachyPerdu(t, us + 60000) && tachyPerdu(t, us + 101000));
  VERIFIE(vitesse(t, us + 100000) < 700 && vitesse(t, us + 2100000) == 0);
  // Arrêt naturel : tours de plus en plus longs, pas de fausse alarme.
  Tachy l;
  uint32_t p = 150000, x = 0;
  while (p < 1900000) {
    surTour(l, x);
    VERIFIE(!tachyPerdu(l, x + p));
    x += p;
    p += p / 8;
  }
  VERIFIE(proche(energieCinetique(3000, J), 1219, 2));                // docs/calculs.md : ≈ 1,2 kJ
  return 0;
}
static_assert(testTachy() == 0);

/** Fait tourner le banc simulé jusqu'à ce que l'état change (ou « max » secondes). Pas de 10 ms. */
constexpr float jusque(Banc& b, VolantSimule& v, Etat fin, float max) {
  float t = 0;
  while (t < max && b.etat != fin) {
    avancer(v, moteurPermis(b) ? b.consigne : 0, freinSerre(b), 0.01f, J);
    Entrees e;
    e.trMin = v.w / 0.1047198f;
    e.alimV = v.reseau ? 24 : 0;
    e.busV = v.busV;
    e.busA = v.busA;
    e.sortieV = v.sortieV;
    suivre(b, e, 3000, 0.5f, false, 10);
    t += 0.01f;
  }
  return t;
}

constexpr int testCycle() {
  Banc b;
  VolantSimule v;
  VERIFIE(!demarrer(b, 3000));                                        // pas armé
  VERIFIE(armer(b, Entrees{}, 0.5f) == nullptr && demarrer(b, 3000));
  const float charge = jusque(b, v, Etat::Maintien, 200);
  VERIFIE(b.etat == Etat::Maintien && charge > 40 && charge < 150 && b.defaut == Defaut::Aucun);
  jusque(b, v, Etat::Arret, 20);                                      // 20 s de maintien
  VERIFIE(b.etat == Etat::Maintien && proche(v.w / 0.1047198, 3000, 80));
  // Coupure (E7) : ≈ 57 s à 5 W d'après docs/calculs.md.
  v.reseau = false;
  jusque(b, v, Etat::Coupure, 1);
  VERIFIE(b.etat == Etat::Coupure && b.consigne == 0 && !freinSerre(b));
  const float tenue = jusque(b, v, Etat::Freinage, 200);
  VERIFIE(proche(tenue, 57, 9) && b.defaut == Defaut::Aucun);
  VERIFIE(proche(v.w / 0.1047198, 1520, 80));
  jusque(b, v, Etat::Arret, 300);
  VERIFIE(b.etat == Etat::Arret && v.w * 9.55f < 31);
  return 0;
}
static_assert(testCycle() == 0);

constexpr int testFrein() {
  VolantSimule v;
  v.w = 314.16f;
  float t = 0;
  while (v.w > 31.4f && t < 200) {
    avancer(v, 0, true, 0.01f, J);
    t += 0.01f;
  }
  VERIFIE(proche(t, 62, 12));                                         // docs/calculs.md : ≈ 62 s
  VERIFIE(proche(pertes(3000, 2750, 25.7f, J), 7.6, 0.2) && !mesure(pertes(3000, 2750, 0, J)));
  return 0;
}
static_assert(testFrein() == 0);

constexpr Banc enMarche(Etat etat) {
  Banc b;
  b.arme = true;
  b.etat = etat;
  b.cible = 3000;
  b.consigne = 60;
  return b;
}
constexpr int testSecurites() {
  Entrees ok;
  ok.trMin = 2900;
  for (int cas = 0; cas < 10; cas++) {
    Banc b = enMarche(Etat::Maintien);
    suivre(b, ok, 3000, 0.5f, false, 10);
    VERIFIE(moteurPermis(b) && !freinSerre(b));
    Entrees e = ok;
    Defaut attendu = Defaut::Aucun;
    int fois = 1;
    if (cas == 0) { e.boutonRelache = false; attendu = Defaut::Bouton; }
    if (cas == 1) { e.trMin = 3151; attendu = Defaut::Survitesse; }
    if (cas == 2) { e.tachyPerdu = true; attendu = Defaut::TachyPerdu; }
    if (cas == 3) { e.busV = 28.5f; attendu = Defaut::Surtension; }
    if (cas == 4) { e.busA = 8.5f; attendu = Defaut::Surintensite; }
    if (cas == 5) { e.moteur = 71; attendu = Defaut::Temperature; }
    if (cas == 6) { e.vibrationG = 0.6f; attendu = Defaut::Vibration; fois = 30; }
    if (cas == 7) { e.busA = ABSENT; attendu = Defaut::CapteurMuet; fois = 50; }
    if (cas == 8) { e.trMin = 0; attendu = Defaut::Bloque; fois = 400; }
    if (cas == 9) { e.moteur = ABSENT; attendu = Defaut::CapteurMuet; fois = 1000; }
    for (int i = 0; i < fois - 1; i++) suivre(b, e, 3000, 0.5f, false, 10);
    VERIFIE(b.defaut == Defaut::Aucun);
    suivre(b, e, 3000, 0.5f, false, 10);
    VERIFIE(b.defaut == attendu && !moteurPermis(b) && freinSerre(b) && b.consigne == 0 && !b.arme);
    VERIFIE(!demarrer(b, 1000));
  }
  // La phase limite la vitesse, même si on demande plus.
  VERIFIE(limitePhase(1) == 1000 && limitePhase(2) == 1500 && limitePhase(3) == 3000 && limitePhase(4) == 0);
  Banc p = enMarche(Etat::Charge);
  p.consigne = 0;
  Entrees e;
  for (int i = 0; i < 3000; i++) {
    e.trMin = 940;
    suivre(p, e, 1000, 0.5f, false, 10);
  }
  VERIFIE(p.consigne < 1000 / VITESSE_VIDE_MAX * 100 + 10.1f);        // jamais plus de 10 % au-dessus du besoin
  // Trop de courant : la consigne baisse.
  Banc c = enMarche(Etat::Charge);
  e.busA = 5;
  suivre(c, e, 3000, 0.5f, false, 10);
  VERIFIE(c.consigne < 60);
  // Coupure : un creux de 2 ms est ignoré, 4 ms suffisent.
  Banc k = enMarche(Etat::Maintien);
  e = ok;
  e.alimV = 10;
  suivre(k, e, 3000, 0.5f, false, 2);
  VERIFIE(moteurPermis(k) && k.consigne > 0);
  suivre(k, e, 3000, 0.5f, false, 2);
  VERIFIE(k.etat == Etat::Coupure && k.consigne == 0);
  Banc r = k;
  for (int i = 0; i < 100; i++) {
    suivre(k, ok, 3000, 0.5f, false, 10);
    suivre(r, ok, 3000, 0.5f, true, 10);
  }
  VERIFIE(k.etat == Etat::Freinage && moteurPermis(r));
  return 0;
}
static_assert(testSecurites() == 0);

constexpr int testArmement() {
  for (int cas = 0; cas < 8; cas++) {
    Banc b;
    Entrees e;
    if (cas == 0) e.trMin = 40;
    if (cas == 1) e.boutonRelache = false;
    if (cas == 2) e.alimV = ABSENT;
    if (cas == 3) e.busA = ABSENT;
    if (cas == 4) e.sortieV = ABSENT;
    if (cas == 5) e.vibrationG = ABSENT;
    if (cas == 6) e.moteur = ABSENT;
    if (cas == 7) e.roulementMax = 55;
    VERIFIE(armer(b, e, 0.5f) != nullptr && !b.arme && !demarrer(b, 1000));
  }
  Banc b;
  b.defaut = Defaut::Vibration;
  VERIFIE(armer(b, Entrees{}, 0.5f) == nullptr && b.defaut == Defaut::Aucun);
  Entrees appuye;
  appuye.boutonRelache = false;
  suivre(b, appuye, 1000, 0.5f, false, 10);
  VERIFIE(!demarrer(b, 1000));                                        // le bouton désarme aussi à l'arrêt
  return 0;
}
static_assert(testArmement() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
