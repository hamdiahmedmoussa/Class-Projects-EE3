/*
  TESTS DE LA LOGIQUE DU RÉSERVOIR (niveau, pompe, fuites, simulation d'une journée)

  Chaque test est exécuté PAR LE COMPILATEUR (static_assert) : si un test échoue, le fichier ne
  compile pas, et le message donne le numéro de la ligne fautive. Le compilateur de l'ESP32
  suffit donc, sans carte et sans g++ pour ordinateur :

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_reservoir.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_reservoir.cpp && ./test
*/
#include <cstdio>
#include "../firmware/reservoir/niveau.h"
#include "../firmware/reservoir/pompe.h"
#include "../firmware/reservoir/fuite.h"
#include "../firmware/reservoir/simulation.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr ReglagesPompe R{17, 12, 1, 90, 80, 15, 10, 600, 3};
constexpr ReglagesFuite RF{4, 20, 0.05f};
//                        niveau ok, %, A,    B,    INA,  V,  W, L/min, arrêt
constexpr EntreesPompe SOLEIL{true, 50, true, true, true, 20, 0, 0, false};
constexpr EntreesPompe MARCHE{true, 50, true, true, true, 17.5f, 50, 15, false};

constexpr void repeter(Pompe& p, EntreesPompe e, int n) { for (int i = 0; i < n; i++) etapePompe(p, e, R); }
/** Une pompe déjà en marche normale. */
constexpr Pompe enMarche() {
  Pompe p;
  repeter(p, SOLEIL, 601);
  repeter(p, MARCHE, 15);
  return p;
}

constexpr int testNiveau() {
  VERIFIE(proche(vitesseSon(20), 343.4, 0.1));
  VERIFIE(proche(vitesseSon(40), 355.5, 0.1));
  VERIFIE(proche(distanceCm(5824, 20), 100, 0.1));                    // 1 m à 20 °C
  VERIFIE(proche(distanceCm(5824, 40), 103.5, 0.1));                  // même écho à 40 °C : + 3,5 cm
  float a[7] = {50, 51, 400, 50.5f, 49, 0, 50.2f};                    // deux lectures folles
  VERIFIE(proche(mediane(a, 7), 50.2, 0.001));
  float b[4] = {4, 1, 3, 2};
  VERIFIE(proche(mediane(b, 4), 2.5, 0.001));
  const PointEtalonnage t[3] = {{0, 0}, {10, 20}, {80, 200}};
  VERIFIE(hauteurVersLitres(-5, t, 3) == 0);
  VERIFIE(proche(hauteurVersLitres(5, t, 3), 10, 0.001));
  VERIFIE(proche(hauteurVersLitres(45, t, 3), 110, 0.001));
  VERIFIE(hauteurVersLitres(95, t, 3) == 200);
  return 0;
}
static_assert(testNiveau() == 0);

constexpr int testDemarrage() {
  Pompe p;
  VERIFIE(!relaisFerme(p));
  repeter(p, SOLEIL, 599);
  VERIFIE(p.etat == Etat::Pause);                                     // anti-cycle aussi à la mise en route
  repeter(p, SOLEIL, 1);
  VERIFIE(p.etat == Etat::ArretNuit);
  EntreesPompe nuit = SOLEIL;
  nuit.tensionV = 0;
  repeter(p, nuit, 5000);
  VERIFIE(p.etat == Etat::ArretNuit && !relaisFerme(p));
  repeter(p, SOLEIL, 1);
  VERIFIE(p.etat == Etat::EssaiDemarrage && relaisFerme(p));
  repeter(p, MARCHE, 14);
  VERIFIE(p.etat == Etat::EssaiDemarrage);
  repeter(p, MARCHE, 1);
  VERIFIE(p.etat == Etat::Pompage && relaisFerme(p));
  return 0;
}
static_assert(testDemarrage() == 0);

constexpr int testPleinEtHysteresis() {
  Pompe p = enMarche();
  VERIFIE(p.etat == Etat::Pompage);
  EntreesPompe e = MARCHE;
  e.niveauPct = 89.9f;
  repeter(p, e, 100);
  VERIFIE(relaisFerme(p));
  e.niveauPct = 90;
  repeter(p, e, 1);
  VERIFIE(!relaisFerme(p) && p.cause == Cause::Plein);
  e = SOLEIL;
  e.niveauPct = 80;                                                   // pas encore SOUS 80 %
  repeter(p, e, 5000);
  VERIFIE(p.etat == Etat::Pause);
  e.niveauPct = 79;
  repeter(p, e, 2);
  VERIFIE(relaisFerme(p));                                            // anti-cycle déjà passé
  return 0;
}
static_assert(testPleinEtHysteresis() == 0);

constexpr int testFlotteurs() {
  Pompe p = enMarche();
  EntreesPompe e = MARCHE;
  e.noeudA = e.noeudB = false;                                        // flotteur haut : les deux nœuds tombent
  repeter(p, e, 1);
  VERIFIE(p.etat == Etat::Pause && p.cause == Cause::FlotteurHaut);   // et PAS « cuve basse vide »
  e.noeudA = e.noeudB = true;
  e.niveauPct = 85;                                                   // une vague referme le flotteur
  repeter(p, e, 2000);
  VERIFIE(!relaisFerme(p));

  p = enMarche();
  e = MARCHE;
  e.noeudB = false;
  repeter(p, e, 1);
  VERIFIE(p.etat == Etat::Defaut && p.cause == Cause::FlotteurBas);
  VERIFIE(!acquitter(p, e));                                          // cuve toujours vide : refusé
  repeter(p, SOLEIL, 5000);
  VERIFIE(p.etat == Etat::Defaut);                                    // l'eau revient : on attend quand même
  VERIFIE(acquitter(p, SOLEIL));
  VERIFIE(p.etat == Etat::Pause);
  return 0;
}
static_assert(testFlotteurs() == 0);

constexpr int testCapteursAbsents() {
  Pompe p = enMarche();
  EntreesPompe e = MARCHE;
  e.niveauValide = false;
  repeter(p, e, 1);
  VERIFIE(p.etat == Etat::Defaut && p.cause == Cause::CapteurNiveau);
  p = enMarche();
  e = MARCHE;
  e.energieValide = false;
  repeter(p, e, 1);
  VERIFIE(p.etat == Etat::Defaut && p.cause == Cause::CapteurEnergie);
  return 0;
}
static_assert(testCapteursAbsents() == 0);

constexpr int testMarcheASec() {
  Pompe p = enMarche();
  EntreesPompe sec = MARCHE;
  sec.debitLmin = 0;
  repeter(p, sec, 9);
  VERIFIE(relaisFerme(p));
  repeter(p, sec, 1);
  VERIFIE(!relaisFerme(p) && p.cause == Cause::DebitNul && p.echecs == 1);   // 10 s (exigence : ≤ 12 s)

  // Au démarrage aussi : jamais plus de 10 s à sec, puis défaut au 3e échec.
  for (int essai = 2; essai <= 3; essai++) {
    repeter(p, SOLEIL, 601);
    VERIFIE(p.etat == Etat::EssaiDemarrage);
    repeter(p, sec, 10);
    VERIFIE(!relaisFerme(p));
  }
  VERIFIE(p.etat == Etat::Defaut && p.cause == Cause::TroisEchecs);

  // Un creux de débit de quelques secondes n'arrête rien.
  p = enMarche();
  for (int i = 0; i < 20; i++) { repeter(p, sec, 5); repeter(p, MARCHE, 1); }
  VERIFIE(p.etat == Etat::Pompage);
  return 0;
}
static_assert(testMarcheASec() == 0);

constexpr int testSoleilFaible() {
  // 20 matins gris de suite : jamais de défaut.
  Pompe p;
  EntreesPompe gris = MARCHE;
  gris.tensionV = 9;
  gris.puissanceW = 4;
  gris.debitLmin = 0;
  for (int i = 0; i < 20; i++) {
    repeter(p, SOLEIL, 601);
    VERIFIE(p.etat == Etat::EssaiDemarrage);
    repeter(p, gris, 10);
    VERIFIE(p.etat == Etat::Pause && p.cause == Cause::SoleilFaible);
  }
  VERIFIE(p.echecs == 0);
  // Pompe débranchée : la tension reste haute, c'est un vrai échec.
  EntreesPompe coupee = SOLEIL;
  repeter(p, SOLEIL, 601);
  repeter(p, coupee, 10);
  VERIFIE(p.cause == Cause::PompeNeTirePas && p.echecs == 1);
  return 0;
}
static_assert(testSoleilFaible() == 0);

constexpr int testArretForceEtMinuterie() {
  Pompe p = enMarche();
  EntreesPompe e = MARCHE;
  e.arretForce = true;
  repeter(p, e, 5000);
  VERIFIE(p.etat == Etat::Pause && p.cause == Cause::ArretForce);
  VERIFIE(!marcheAVideEvitee(p, e, 12));                              // arrêt voulu : rien d'évité
  p = enMarche();
  VERIFIE(!marcheAVideEvitee(p, MARCHE, 12));
  e = MARCHE;
  e.niveauPct = 95;
  repeter(p, e, 1);
  VERIFIE(marcheAVideEvitee(p, e, 12));
  VERIFIE(!marcheAVideEvitee(p, e, 16) && !marcheAVideEvitee(p, e, -1));
  return 0;
}
static_assert(testArretForceEtMinuterie() == 0);

/** Minutes avant l'alerte pour une fuite donnée, pompe arrêtée (-1 : pas d'alerte). */
constexpr int minutesAvantAlerte(double fuiteLh, int heureDebut, int minutes, Fuite attendue, double bruitL) {
  SurveillanceFuite s;
  for (int m = 0; m < minutes; m++) {
    const double bruit = m % 2 ? bruitL : -bruitL;
    surveillerFuite(s, RF, 0, 0, 150 - fuiteLh * m / 60.0 + bruit, false, (heureDebut + m / 60) % 24);
    if (s.alerte != Fuite::Aucune) return s.alerte == attendue ? m : -2;
  }
  return -1;
}

constexpr int testFuites() {
  const int cinq = minutesAvantAlerte(5, 14, 120, Fuite::Heure, 0);
  VERIFIE(cinq >= 48 && cinq <= 58);                                  // exigence : moins d'une heure
  const int un = minutesAvantAlerte(1, 0, 8 * 60, Fuite::Nuit, 0);
  VERIFIE(un >= 60 + 240 && un <= 60 + 260);                          // 1 L/h : vers 5 h du matin
  VERIFIE(minutesAvantAlerte(1, 9, 8 * 60, Fuite::Heure, 0) == -1);   // le jour : trop petite, pas d'alerte
  VERIFIE(minutesAvantAlerte(0, 0, 24 * 60, Fuite::Aucune, 1.3) == -1); // capteur bruité à ± 1,3 L : rien
  const int rupture = minutesAvantAlerte(600, 14, 60, Fuite::Rupture, 0);
  VERIFIE(rupture >= 2 && rupture <= 5);
  VERIFIE(minutesAvantAlerte(5, -1, 120, Fuite::Heure, 0) != -2);
  return 0;
}
static_assert(testFuites() == 0);

constexpr int testDistributionSansFuite() {
  // 3 h de tirage à 10 L/min, débitmètre qui compte 4 % de trop ou de moins : pas de fausse alerte.
  for (int signe = -1; signe <= 1; signe += 2) {
    SurveillanceFuite s;
    double reel = 0;
    for (int m = 0; m < 180; m++) {
      surveillerFuite(s, RF, 0, reel * (1 + signe * 0.04), 2000 - reel, false, 14);
      reel += 10;
    }
    VERIFIE(s.alerte == Fuite::Aucune);
  }
  // Pompage de 15 L/min avec 5 % d'erreur : pas d'alerte non plus (fenêtre d'une heure suspendue).
  SurveillanceFuite s;
  for (int m = 0; m < 120; m++) surveillerFuite(s, RF, 15.75 * m, 0, 15.0 * m, true, 10);
  VERIFIE(s.alerte == Fuite::Aucune);
  return 0;
}
static_assert(testDistributionSansFuite() == 0);

constexpr int testDebitPermanent() {
  for (int cas = 0; cas < 2; cas++) {
    SurveillanceFuite s;
    double v = 0;
    for (int m = 0; m < 6 * 60; m++) {
      if (cas == 0 || m != 100) v += 1.2;                             // cas 1 : une minute sans débit
      surveillerFuite(s, RF, 0, v, 1000 - v, false, m / 60);
    }
    VERIFIE(s.alerte == (cas == 0 ? Fuite::Permanente : Fuite::Aucune));
    acquitterFuite(s);
    VERIFIE(s.alerte == Fuite::Aucune && s.nb == 0);
  }
  return 0;
}
static_assert(testDebitPermanent() == 0);

/** Deux journées entières dans le réservoir imaginaire, seconde par seconde. */
constexpr int testDeuxJours() {
  Simulation s;
  Pompe p;
  SurveillanceFuite f;
  int demarrages = 0;
  uint32_t dernierArret = 0;
  bool avant = false;
  float maxPct = 0;
  for (uint32_t t = 0; t < 2 * 86400; t++) {
    const float heure = (t % 86400) / 3600.0f;
    avancerSimulation(s, relaisFerme(p), heure);
    const float pct = 100 * s.litres / s.capaciteL;
    if (pct > maxPct) maxPct = pct;
    const EntreesPompe e{true, pct, s.litres < 194, s.litres < 194, true, s.tensionV, s.puissanceW, s.debitPompe, false};
    etapePompe(p, e, R);
    if (relaisFerme(p) && !avant) {
      demarrages++;
      VERIFIE(dernierArret == 0 || t - dernierArret >= 600);          // anti-cycle respecté
      VERIFIE(heure > 6 && heure < 18);
    }
    if (!relaisFerme(p) && avant) dernierArret = t;
    avant = relaisFerme(p);
    if (t % 60 == 0) surveillerFuite(f, RF, s.pompeL, s.distribueL, s.litres, relaisFerme(p), (int)heure);
  }
  VERIFIE(demarrages >= 4);
  VERIFIE(maxPct >= 90 && maxPct < 91);                               // rempli, jamais débordé
  VERIFIE(p.etat != Etat::Defaut);
  VERIFIE(f.alerte == Fuite::Aucune);
  VERIFIE(s.litres > 50);
  return 0;
}
static_assert(testDeuxJours() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
