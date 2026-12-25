/*
  TESTS DE LA STATION D'ÉNERGIE (sécurité hydrogène, capteurs, batterie, journée simulée)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_station.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_station.cpp && ./test
*/
#include <cstdio>
#include "../firmware/station_energie/energie.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr Mesures normales() {
  Mesures m;
  m.arretUrgenceRelache = m.detecteurOk = m.eau = m.electriqueOk = true;
  m.mq8[0] = 1.0f;
  m.mq8[1] = 1.2f;
  m.pression[0] = m.pression[1] = 3;
  m.cartoucheC = 35;
  m.soc = 80;
  return m;
}
constexpr Refus tourner(Production& p, const Mesures& m, int secondes, float watts = 120) {
  Refus r = Refus::Aucun;
  for (int i = 0; i < secondes; i++) r = etapeProduction(p, m, false, watts, true, 20);
  return r;
}
constexpr Refus appuyer(Production& p, const Mesures& m) { return etapeProduction(p, m, true, 0, true, 20); }
constexpr bool toutCoupe(const Production& p) { return !vanneOuverte(p) && !electrolyseurEnMarche(p); }

constexpr Production enProduction() {
  Production p;
  tourner(p, normales(), 300);
  appuyer(p, normales());
  tourner(p, normales(), 60);
  return p;
}

constexpr int testSequence() {
  Production p;
  VERIFIE(appuyer(p, normales()) == Refus::Chauffe && p.etat == Etat::Attente);
  tourner(p, normales(), 2000);
  VERIFIE(p.etat == Etat::Attente && toutCoupe(p));                   // ne démarre JAMAIS toute seule
  appuyer(p, normales());
  VERIFIE(p.etat == Etat::Ventilation && toutCoupe(p) && ventiler(p));
  tourner(p, normales(), 59);
  VERIFIE(toutCoupe(p));
  tourner(p, normales(), 1);
  VERIFIE(electrolyseurEnMarche(p) && vanneOuverte(p));
  appuyer(p, normales());                                             // arrêt normal : l'électrolyseur d'abord
  VERIFIE(p.etat == Etat::Fin && !electrolyseurEnMarche(p) && vanneOuverte(p));
  tourner(p, normales(), 10);
  VERIFIE(p.etat == Etat::Attente && toutCoupe(p));

  // Quantité demandée : 20 NL × 5,5 Wh = 110 Wh, soit 55 min à 120 W.
  p = enProduction();
  int s = 0;
  while (electrolyseurEnMarche(p) && s < 20000) {
    tourner(p, normales(), 1);
    s++;
  }
  VERIFIE(proche(s, 3300, 10) && proche(p.litres, 20, 0.1));
  // Durée maximale de la session.
  p = enProduction();
  tourner(p, normales(), 4 * 3600 - 1, 1);
  VERIFIE(electrolyseurEnMarche(p));
  tourner(p, normales(), 1, 1);
  VERIFIE(!electrolyseurEnMarche(p));
  return 0;
}
static_assert(testSequence() == 0);

/** Chaque anomalie coupe tout en une seconde, dans chaque état, et reste verrouillée. */
constexpr int testAlarmes() {
  for (int k = 0; k < 12; k++) {
    Mesures m = normales();
    Cause attendue = Cause::Aucune;
    switch (k) {
      case 0: m.arretUrgenceRelache = false; attendue = Cause::ArretUrgence; break;
      case 1: m.detecteurOk = false; attendue = Cause::DetecteurCertifie; break;
      case 2: m.mq8[0] = 1.45f; attendue = Cause::Mq8; break;
      case 3: m.mq8[1] = 1.65f; attendue = Cause::Mq8; break;
      case 4: m.mq8[1] = ABSENT; attendue = Cause::Mq8Absent; break;
      case 5: m.pression[0] = 10; attendue = Cause::Surpression; break;
      case 6: m.pression[1] = 12; attendue = Cause::Surpression; break;
      case 7: m.pression[1] = ABSENT; attendue = Cause::PressionAbsente; break;
      case 8: m.cartoucheC = 46; attendue = Cause::CartoucheChaude; break;
      case 9: m.cartoucheC = ABSENT; attendue = Cause::SondeAbsente; break;
      case 10: m.electriqueOk = false; attendue = Cause::MesureElectrique; break;
      default: m.pression[0] = ABSENT; attendue = Cause::PressionAbsente; break;
    }
    Production p = enProduction();
    VERIFIE(electrolyseurEnMarche(p));
    tourner(p, m, 1);
    VERIFIE(p.etat == Etat::Alarme && p.cause == attendue && toutCoupe(p) && ventiler(p));
    appuyer(p, m);
    VERIFIE(p.etat == Etat::Alarme);                                  // la cause est toujours là : refusé
    tourner(p, normales(), 2000);
    VERIFIE(p.etat == Etat::Alarme && toutCoupe(p));                  // pas de redémarrage sans quelqu'un
    appuyer(p, normales());
    VERIFIE(p.etat == Etat::Attente && toutCoupe(p));                 // acquitter ne relance PAS la production

    p = Production{};                                                 // la même anomalie en attente et en ventilation
    tourner(p, m, 1);
    VERIFIE(p.etat == Etat::Alarme || attendue == Cause::Mq8);        // MQ-8 : l'air propre n'est pas encore connu
    p = Production{};
    tourner(p, normales(), 300);
    appuyer(p, normales());
    tourner(p, m, 1);
    VERIFIE(p.etat == Etat::Alarme && toutCoupe(p));
  }
  return 0;
}
static_assert(testAlarmes() == 0);

constexpr int testRefus() {
  Production p;
  tourner(p, normales(), 300);
  Mesures m = normales();
  m.soc = 55;
  VERIFIE(appuyer(p, m) == Refus::BatterieBasse && p.etat == Etat::Attente);   // il faut 60 % pour démarrer
  m = normales();
  m.eau = false;
  VERIFIE(appuyer(p, m) == Refus::PasDEau);
  m = normales();
  m.pression[1] = 8.5f;
  VERIFIE(appuyer(p, m) == Refus::PressionHaute);
  // Hydrogène interdit dans config.h : aucun démarrage, quoi qu'il arrive.
  VERIFIE(etapeProduction(p, normales(), true, 0, false, 20) == Refus::Interdit && toutCoupe(p));

  // En marche : 55 % suffit, 49 % arrête normalement (sans alarme).
  p = enProduction();
  m = normales();
  m.soc = 55;
  tourner(p, m, 100);
  VERIFIE(electrolyseurEnMarche(p));
  m.soc = 49;
  VERIFIE(tourner(p, m, 1) == Refus::BatterieBasse && p.etat == Etat::Fin);
  p = enProduction();
  m = normales();
  m.pression[0] = 8;
  VERIFIE(tourner(p, m, 1) == Refus::PressionHaute && p.etat == Etat::Fin);
  p = enProduction();
  m = normales();
  m.eau = false;
  VERIFIE(tourner(p, m, 1) == Refus::PasDEau && !electrolyseurEnMarche(p));
  return 0;
}
static_assert(testRefus() == 0);

constexpr int testCapteurs() {
  VERIFIE(pressionBar(0.5f) == 0 && proche(pressionBar(2.5f), 15, 0.001) && proche(pressionBar(4.5f), 30, 0.001));
  VERIFIE(!present(pressionBar(0)) && !present(pressionBar(5)) && !present(pressionBar(ABSENT)));
  VERIFIE(!present(mq8Volts(0)) && !present(mq8Volts(5)) && mq8Volts(1) == 1);
  // Essai H0 : la nuit refroidit le circuit de 35 à 25 °C. Ce n'est pas une fuite.
  const float froid = (6 + 1.013f) * 298.15f / 308.15f - 1.013f;
  VERIFIE(proche(pertePourcent(6, 35, froid, 25), 0, 0.01));
  VERIFIE(proche(pertePourcent(6, 30, 5.93f, 30), 1, 0.01));
  // calculs.md § 1 : 20 NL ≈ 1,8 g ; 5,5 Wh/NL ≈ 55 % PCI.
  VERIFIE(proche(litresDepuisMasse(1.8), 20, 0.1) && proche(rendementPci(5.5, 1), 54.5, 0.1) && proche(whParLitre(110, 20), 5.5, 0.001));
  Batterie b;
  for (int i = 0; i < 3600; i++) compterCharge(b, 10, 13.4f);         // 10 Ah sur 100
  VERIFIE(proche(b.soc, 60, 0.1));
  for (int i = 0; i < 60; i++) compterCharge(b, 1, 14.2f);
  VERIFIE(b.soc == 100);
  return 0;
}
static_assert(testCapteurs() == 0);

/** De 8 h à 18 h : une session de 20 NL le matin, puis une fuite pendant la deuxième. */
constexpr int testJournee() {
  Simulation s;
  Production p;
  float premiere = 0;
  for (int t = 8 * 3600; t < 16 * 3600; t++) {
    avancerSimulation(s, p, t / 3600.0f);
    s.fuite = t >= 15 * 3600 && t < 16 * 3600;
    const bool bouton = t == 9 * 3600 || t == 14 * 3600 + 1800;
    etapeProduction(p, mesurerSimulation(s), bouton, s.electrolyseurW, true, 20);
    if (t == 12 * 3600) {
      premiere = p.litres;
      VERIFIE(p.etat == Etat::Attente);
    }
    if (t == 15 * 3600 - 1) VERIFIE(electrolyseurEnMarche(p));
    if (t >= 15 * 3600) VERIFIE(p.etat == Etat::Alarme && toutCoupe(p));
  }
  VERIFIE(proche(premiere, 20, 0.1));
  VERIFIE(p.cause == Cause::Mq8 && s.pression < PRESSION_ARRET_BAR);
  return 0;
}
static_assert(testJournee() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
