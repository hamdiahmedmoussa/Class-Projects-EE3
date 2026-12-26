/*
  TESTS DE L'ENREGISTREUR (vitesse, thermocouple, pression, travail p-V, alarmes)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_stirling.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_stirling.cpp && ./test
*/
#include <cstdio>
#include "../firmware/stirling_mesures/mesures.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr int testVitesse() {
  Index x;
  uint32_t us = 4294700000u;                                          // micros() repasse par zéro pendant le test
  VERIFIE(vitesse(x, us) == 0);
  for (int i = 0; i < 9; i++) {
    surIndex(x, us);
    surIndex(x, us + 900);                                            // rebond
    us += 125000;
  }
  VERIFIE(proche(vitesse(x, us), 480, 0.1));                          // scénario S0
  VERIFIE(vitesse(x, us + 3000000) == 0);
  surIndex(x, us + 5000000);
  VERIFIE(vitesse(x, us + 5000000) == 0);                             // un seul passage : pas encore de vitesse
  surIndex(x, us + 5250000);
  VERIFIE(proche(vitesse(x, us + 5250000), 240, 0.1));
  return 0;
}
static_assert(testVitesse() == 0);

constexpr int testCapteurs() {
  VERIFIE(proche(thermocouple(0x64001900u), 1600, 0.01));             // exemples de la fiche technique du MAX31855
  VERIFIE(proche(thermocouple(0x01900000u), 25, 0.01));
  VERIFIE(proche(thermocouple(0xFFFC0000u), -0.25, 0.01));
  VERIFIE(!mesure(thermocouple(0x01910001u)) && !mesure(thermocouple(0)) && !mesure(thermocouple(0xFFFFFFFFu)));
  VERIFIE(proche(pressionKPa(1172), 101.2, 0.3));                     // 5 × (0,004 × 101,2 − 0,04) = 1,824 V avant le diviseur
  VERIFIE(!mesure(pressionKPa(10)) && !mesure(pressionKPa(3250)));
  return 0;
}
static_assert(testCapteurs() == 0);

/** Boucle p = 101 + a sin θ + b cos θ, sur « tours » tours ; decalage : erreur d'angle ; sens : ±1. */
constexpr float travail(float a, float b, float decalage, int sens, bool pointsFaux) {
  Cycle c;
  for (int i = 0; i < 480; i++) {                                     // 2 tours, 240 points par tour
    const double t = sens * i * DEUX_PI / 240.0;
    if (pointsFaux && i % 240 == 239) {
      ajouter(c, 3.1f, 119, 0.13f);                                   // point faux au passage 360° → 0°
      continue;
    }
    ajouter(c, replier((float)t + decalage), (float)(101 + a * __builtin_sin(t) + b * __builtin_cos(t)), 0.13f);
  }
  if (pointsFaux && c.rejetes != 2) return -1000;
  return travailIndique(c, 100.0f);                                   // bielle très longue : formule exacte connue
}
constexpr int testTravail() {
  VERIFIE(proche(volume(0, 0.075f) * 1e6, 0, 0.001) && proche(volume(DEUX_PI / 2, 0.075f) * 1e6, 37.70, 0.02));
  VERIFIE(proche(volume(DEUX_PI / 4, 0.075f), 1.256637e-3 * (0.015 + 0.075 - 0.0734847), 1e-9));
  // W = π × a × S × r = π × 17 000 Pa × 1,2566e-3 m² × 0,015 m = 1,007 J
  VERIFIE(proche(travail(17, 0, 0, 1, false), 1.007, 0.01));
  VERIFIE(proche(travail(17, 18, 0, 1, false), 1.007, 0.01));         // la partie en phase avec le volume ne compte pas
  VERIFIE(proche(travail(0, 18, 0, 1, false), 0, 0.01));
  VERIFIE(proche(travail(17, 18, 0, 1, true), 1.007, 0.015));
  VERIFIE(proche(travail(17, 18, 0, -1, false), -1.007, 0.01));   // même courbe parcourue à l'envers : le gaz freine
  const float decale = travail(17, 18, 0.0524f, 1, false);            // 3° d'erreur d'angle : ≈ 6 % d'erreur, d'où la correction du retard
  VERIFIE(decale < 0.96f || decale > 1.05f);
  Cycle vide;
  ajouter(vide, 1, 100, 0.1f);
  VERIFIE(!mesure(travailIndique(vide, 0.075f)));
  return 0;
}
static_assert(testTravail() == 0);

constexpr int testChaleur() {
  VERIFIE(proche(chaleurRejetee(1, 30, 31.43f), 100, 0.5) && !mesure(chaleurRejetee(ABSENT, 30, 31)));
  VERIFIE(proche(puissanceCalorimetre(30, 90, 125), 210, 1) && !mesure(puissanceCalorimetre(30, ABSENT, 60)));
  return 0;
}
static_assert(testChaleur() == 0);

constexpr int testAlarmes() {
  Surveillance s;
  VERIFIE(surveiller(s, 450, 35, 480, true) == Alarme::Aucune);
  VERIFIE(surveiller(s, 485, 35, 480, true) == Alarme::TeteBientot && !defocaliser(s.alarme));
  VERIFIE(surveiller(s, 501, 71, 1300, true) == Alarme::TeteChaude && defocaliser(s.alarme));
  VERIFIE(surveiller(s, 495, 35, 480, true) == Alarme::TeteChaude);   // pas de va-et-vient autour du seuil
  VERIFIE(surveiller(s, 489, 35, 480, true) == Alarme::TeteBientot);
  VERIFIE(surveiller(s, 300, 71, 480, true) == Alarme::Eau && surveiller(s, 300, 35, 1201, true) == Alarme::Vitesse);
  VERIFIE(surveiller(s, 300, ABSENT, 480, true) == Alarme::Aucune);
  // Sonde de la tête perdue : 3 s en chauffe ; rien à froid.
  surveiller(s, ABSENT, 35, 480, true);
  VERIFIE(surveiller(s, ABSENT, 35, 480, true) == Alarme::Aucune && surveiller(s, ABSENT, 35, 480, true) == Alarme::SondeTete);
  VERIFIE(surveiller(s, ABSENT, 35, 0, false) == Alarme::Aucune);
  return 0;
}
static_assert(testAlarmes() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
