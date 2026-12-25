/*
  TESTS DE L'ÉOLIENNE (vent, soleil, frein, charges, bilan, tempête simulée)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_eolienne.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_eolienne.cpp && ./test
*/
#include <cstdio>
#include "../firmware/eolienne_toit/vent.h"
#include "../firmware/eolienne_toit/frein.h"
#include "../firmware/eolienne_toit/energie.h"
#include "../firmware/eolienne_toit/simulation.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr int testFrequence() {
  Tachymetre t;
  suivreFrequence(t, 1, 100000, 1000000);
  VERIFIE(t.hz == 0);                                                 // une seule impulsion : pas encore de vitesse
  suivreFrequence(t, 7, 1850000, 2000000);                            // 7 impulsions en 1,75 s
  VERIFIE(proche(t.hz, 4, 0.001));
  suivreFrequence(t, 0, 1850000, 3850000);                            // 2 s de silence : au plus 0,5 Hz
  VERIFIE(proche(t.hz, 0.5, 0.001));
  suivreFrequence(t, 0, 1850000, 4900000);
  VERIFIE(t.hz == 0);
  // Le compteur de microsecondes repasse par zéro toutes les 71 min.
  Tachymetre d;
  suivreFrequence(d, 1, 4294900000u, 4294950000u);
  suivreFrequence(d, 4, 932704u, 940000u);
  VERIFIE(proche(d.hz, 4, 0.01));
  VERIFIE(vitesseVent(0, 0.667f, 0.3f) == 0 && proche(vitesseVent(15, 0.667f, 0), 10, 0.01));
  VERIFIE(proche(lambda(153, 10), 0.8, 0.01) && !present(lambda(50, 1)));   // calculs.md § 2
  return 0;
}
static_assert(testFrequence() == 0);

constexpr int testGirouette() {
  for (int i = 0; i < 16; i++) {
    const float mv = 3300 * OHMS_GIROUETTE[i] / (OHMS_GIROUETTE[i] + 10000);
    VERIFIE(directionVent(mv) == i * 22.5f);
    VERIFIE(directionVent(mv + 10) == i * 22.5f && directionVent(mv - 10) == i * 22.5f);
  }
  VERIFIE(!present(directionVent(3290)) && !present(directionVent(5)));
  return 0;
}
static_assert(testGirouette() == 0);

constexpr int testStatistiques() {
  StatVent s;
  for (int i = 0; i < 60; i++) ajouterVent(s, i % 2 ? 6 : 4, i % 2 ? 350 : 10);
  VERIFIE(proche(moyenne10(s), 5, 0.001));
  VERIFIE(!present(turbulence10(s)));                                 // fenêtre pas encore pleine
  const MinuteVent m = finirMinute(s);
  VERIFIE(m.secondes == 60 && proche(m.moyenne, 5, 0.001) && proche(m.ecart, 1, 0.001));
  VERIFIE(m.direction > 350 && m.direction < 360);                    // près du nord, pas 180°
  VERIFIE(proche(m.rafale, 16 / 3.0, 0.4));
  for (int i = 0; i < 600; i++) ajouterVent(s, i % 2 ? 6 : 4, ABSENT);
  VERIFIE(proche(turbulence10(s), 0.2, 0.001));
  VERIFIE(!present(finirMinute(s).direction));
  for (int i = 0; i < 600; i++) ajouterVent(s, 8, 90);                // l'ancien vent est bien oublié
  VERIFIE(moyenne10(s) == 8 && turbulence10(s) == 0);
  VERIFIE(proche(finirMinute(s).direction, 90, 0.01));
  ajouterVent(s, 20, 90);
  ajouterVent(s, 20, 90);
  VERIFIE(s.rafale < 17);
  ajouterVent(s, 20, 90);
  VERIFIE(s.rafale == 20);
  return 0;
}
static_assert(testStatistiques() == 0);

constexpr int testSoleil() {
  // Djibouti : 11,6° N, 43,15° E, UTC+3.
  const Soleil juin = leverCoucher(172, 11.6, 43.15, 3), decembre = leverCoucher(355, 11.6, 43.15, 3), mars = leverCoucher(80, 11.6, 43.15, 3);
  VERIFIE(proche(juin.coucher - juin.lever, 12.8, 0.1));              // la nuit dure 11 à 13 h
  VERIFIE(proche(decembre.coucher - decembre.lever, 11.47, 0.1));
  VERIFIE(proche(mars.coucher - mars.lever, 12.1, 0.1));
  VERIFIE(proche(juin.lever, 5.75, 0.1) && proche(decembre.lever, 6.36, 0.1));
  // Équateur, équinoxe, méridien de Greenwich : midi solaire proche de 12 h UTC.
  const Soleil e = leverCoucher(80, 0, 0, 0);
  VERIFIE(proche((e.lever + e.coucher) / 2, 12.12, 0.03));            // équation du temps ≈ 7 min
  VERIFIE(faitNuit(20, decembre, 0) && !faitNuit(12, decembre, 0));   // panneau couvert à midi : pas la nuit
  VERIFIE(!faitNuit(18, decembre, 0.2f));
  const long long minuit = 1767225600LL;
  VERIFIE(numeroJour(minuit + 5 * 3600, decembre) + 1 == numeroJour(minuit + 7 * 3600, decembre));
  return 0;
}
static_assert(testSoleil() == 0);

constexpr MesuresFrein normal() {
  MesuresFrein m;
  m.vent = m.ventMinute = m.moyenne10 = m.rafale = 8;
  m.tours = 122;
  m.electriqueOk = true;
  m.busV = 15;
  m.batterieV = 13.3f;
  m.eolienW = 25;
  m.batterieC = 35;
  return m;
}
constexpr void repeter(Frein& f, const MesuresFrein& m, int n) { for (int i = 0; i < n; i++) etapeFrein(f, m); }
constexpr Frein enMarche() {
  Frein f;
  repeter(f, normal(), 30);
  return f;
}

/** Les scénarios de la fiche E0, dans l'ordre. */
constexpr int testFrein() {
  Frein f;
  VERIFIE(!desserre(f));
  repeter(f, normal(), 29);
  VERIFIE(f.etat == Etat::Demarrage);
  repeter(f, normal(), 1);
  VERIFIE(f.etat == Etat::Marche && desserre(f));

  MesuresFrein m = normal();
  m.moyenne10 = 16;
  repeter(f, m, 1);
  VERIFIE(f.etat == Etat::FreinVentFort && f.cause == Cause::VentMoyen && !desserre(f));
  m = normal();
  m.moyenne10 = 11;
  m.rafale = 16;
  repeter(f, m, 500);
  m.rafale = 18;                                                      // une rafale remet le compteur à zéro
  repeter(f, m, 1);
  m.rafale = 16;
  repeter(f, m, 599);
  VERIFIE(f.etat == Etat::FreinVentFort);
  repeter(f, m, 1);
  VERIFIE(f.etat == Etat::Marche);

  m = normal();
  m.rafale = 21;
  m.moyenne10 = 10;
  repeter(f, m, 1);
  VERIFIE(f.etat == Etat::FreinVentFort && f.cause == Cause::Rafale);

  // Survitesse : 30 min au moins, et le 3e déclenchement de la journée met en défaut.
  f = enMarche();
  for (int k = 1; k <= 3; k++) {
    m = normal();
    m.tours = 260;
    repeter(f, m, 1);
    if (k == 3) break;
    VERIFIE(f.etat == Etat::FreinSurvitesse);
    repeter(f, normal(), 1799);
    VERIFIE(f.etat == Etat::FreinSurvitesse);
    repeter(f, normal(), 1);
    VERIFIE(f.etat == Etat::Marche);
  }
  VERIFIE(f.etat == Etat::Defaut && f.cause == Cause::TroisSurvitesses);
  repeter(f, normal(), 10000);
  VERIFIE(f.etat == Etat::Defaut);                                    // réarmement manuel seulement
  rearmer(f);
  repeter(f, normal(), 30);
  VERIFIE(f.etat == Etat::Marche);

  m = normal();
  m.busV = 42;
  repeter(f, m, 1);
  VERIFIE(f.etat == Etat::FreinTension);
  repeter(f, normal(), 299);
  VERIFIE(f.etat == Etat::FreinTension);
  repeter(f, normal(), 1);
  VERIFIE(f.etat == Etat::Marche);
  return 0;
}
static_assert(testFrein() == 0);

constexpr int testCapteursEtEmballement() {
  Frein f = enMarche();
  MesuresFrein m = normal();
  m.vent = m.ventMinute = m.moyenne10 = m.rafale = 0;
  m.tours = 100;
  repeter(f, m, 30);
  VERIFIE(f.etat == Etat::Defaut && f.cause == Cause::AnemometreMuet);

  f = enMarche();
  m = normal();
  m.tours = 0;
  repeter(f, m, 10);
  VERIFIE(f.etat == Etat::Defaut && f.cause == Cause::HallMuet);

  f = enMarche();
  m = normal();
  m.electriqueOk = false;
  repeter(f, m, 9);
  VERIFIE(f.etat == Etat::Marche);
  repeter(f, m, 1);
  VERIFIE(f.etat == Etat::Defaut && f.cause == Cause::MesureElectrique);

  // Emballement : λ = 2 pendant 10 s. Une accalmie de quelques secondes ne déclenche rien.
  f = enMarche();
  m = normal();
  m.ventMinute = 5;
  m.tours = 191;
  repeter(f, m, 9);
  VERIFIE(f.etat == Etat::Marche);
  repeter(f, m, 1);
  VERIFIE(f.etat == Etat::FreinSurvitesse && f.cause == Cause::Emballement);
  f = enMarche();
  m = normal();
  m.vent = m.rafale = 2;
  repeter(f, m, 100);
  VERIFIE(f.etat == Etat::Marche);

  // Pendant un frein par tension, un vent fort empêche de desserrer.
  f = enMarche();
  m = normal();
  m.batterieV = 14.7f;
  repeter(f, m, 1);
  m = normal();
  m.moyenne10 = 16;
  for (int i = 0; i < 1000; i++) {
    repeter(f, m, 1);
    VERIFIE(!desserre(f));                                            // pas même une seconde
  }

  demanderMaintenance(f);
  repeter(f, normal(), 5000);
  VERIFIE(f.etat == Etat::Maintenance && !desserre(f));
  VERIFIE(vitesseFreineeTropHaute(f, 70) && !vitesseFreineeTropHaute(f, 30));
  return 0;
}
static_assert(testCapteursEtEmballement() == 0);

constexpr int testChargesEtBatterie() {
  Charges c;
  deciderCharges(c, 60);
  VERIFIE(c.prioritaire && c.secondaire);
  deciderCharges(c, 52);
  VERIFIE(c.secondaire);
  deciderCharges(c, 45);
  VERIFIE(c.prioritaire && !c.secondaire);
  deciderCharges(c, 14);
  VERIFIE(!c.prioritaire && !c.secondaire);
  deciderCharges(c, 19);
  VERIFIE(!c.prioritaire);
  deciderCharges(c, 20);
  VERIFIE(c.prioritaire && !c.secondaire);
  deciderCharges(c, 55);
  VERIFIE(c.secondaire);

  Batterie b;
  for (int i = 0; i < 3600; i++) compterCharge(b, -5, 13.1f, 1);      // 5 Ah sur 50 = 10 %
  VERIFIE(proche(b.soc, 40, 0.1));
  for (int i = 0; i < 60; i++) compterCharge(b, 1, 14.2f, 1);
  VERIFIE(b.soc == 100);
  for (int i = 0; i < 30; i++) compterCharge(b, -1, 12.0f, 1);
  VERIFIE(b.soc == 10);

  VERIFIE(decoderIna228(0x00, 0x01, 0x00) == 16 && decoderIna228(0xFF, 0xFF, 0xF0) == -1);
  VERIFIE(proche(decoderIna228(0x0C, 0x00, 0x00) * 195.3125e-6, 9.6, 0.001));   // tension du bus
  return 0;
}
static_assert(testChargesEtBatterie() == 0);

/** Deux heures simulées : vent de 7 m/s, puis tempête de 18 m/s, puis retour au calme. */
constexpr int testTempete() {
  Simulation s;
  StatVent v;
  Frein f;
  Bilan b;
  int freinages = 0;
  float toursFreine = 0;
  for (int t = 0; t < 7200; t++) {
    s.ventMoyen = t < 1800 || t >= 3600 ? 7 : 18;
    avancerSimulation(s, desserre(f), 20);
    ajouterVent(v, s.vent, 90);
    MesuresFrein m;
    m.vent = s.vent;
    m.ventMinute = s.ventMoyen;
    m.moyenne10 = moyenne10(v);
    m.rafale = v.rafale;
    m.tours = s.tours;
    m.electriqueOk = true;
    m.busV = s.busV;
    m.batterieV = 13.3f;
    m.eolienW = s.eolienW;
    const Etat avant = f.etat;
    etapeFrein(f, m);
    if (f.etat != avant && f.etat != Etat::Marche) freinages++;
    if (t == 1700) VERIFIE(f.etat == Etat::Marche);
    if (t == 3500) VERIFIE(f.etat == Etat::FreinVentFort || f.etat == Etat::FreinSurvitesse);
    if (t > 2700 && t < 3600 && s.tours > toursFreine) toursFreine = s.tours;
    Instant i;
    i.nuit = true;
    i.marche = desserre(f);
    i.vent = s.vent;
    i.rafale = v.rafale;
    i.tours = s.tours;
    i.eolienW = s.eolienW;
    ajouterInstant(b, i, 1);
  }
  VERIFIE(f.etat == Etat::Marche);                                    // redémarré tout seul
  VERIFIE(freinages == 1);                                            // pas de battement
  VERIFIE(b.toursMax < 300 && toursFreine < 60);
  VERIFIE(b.eolienNuitWh > 10 && b.eolienJourWh == 0);
  return 0;
}
static_assert(testTempete() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
