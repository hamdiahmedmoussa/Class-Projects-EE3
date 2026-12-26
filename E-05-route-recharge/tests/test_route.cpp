/*
  TESTS DE LA PISTE ET DU VÉHICULE (choix de la bobine, sécurités, bilan d'un passage, course)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_route.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_route.cpp && ./test
*/
#include <cstdio>
#include "../firmware/piste/route.h"
#include "../firmware/piste/simulation.h"
#include "../firmware/vehicule/course.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr Mesures bonnes() {
  Mesures m;
  m.courantA = 0.4f;
  m.temperatureMax = 35;
  m.ageRadioMs = 10;
  m.puissanceRecueW = 2;
  m.supercondV = 3.5f;
  return m;
}

/** Passage complet simulé, mesures toutes les 10 ms, comme dans piste.ino. */
struct Passe { Resultat r; Route route; int allumees; uint32_t dureeAllumeeMs; };
constexpr Passe passer(float vitesse, float depart = 3.5f, bool recepteur = true) {
  Route r;
  Bilan b;
  VehiculeSimule v;
  v.position = -0.1f;
  v.vitesse = vitesse;
  v.supercondV = depart;
  Mesures m = bonnes();
  changerMode(r, Mode::Dynamique, 0, 0);
  int allumees = 0, avant = 0;
  uint32_t duree = 0;
  for (uint32_t ms = 10; v.position < 0.9f; ms += 10) {
    const int n = avancer(v, recepteur ? r.bobine : 0, 0.01f);
    m.puissanceRecueW = v.puissanceW;
    m.supercondV = v.supercondV;
    if (n && surCapteur(r, n, ms * 1000, ms, m) && r.bobine) {
      if (!b.ouvert) ouvrirBilan(b, n, ms * 1000, v.energieJ, v.supercondV);
      else suivreBilan(b, n, ms * 1000);
    }
    if (r.bobine) b.entreeJ += entreeSimulee(v, r.bobine) * 0.01;
    surveiller(r, m, ms);
    if (r.bobine) duree += 10;
    if (r.bobine != avant && r.bobine) allumees++;
    avant = r.bobine;
  }
  return {fermerBilan(b, v.energieJ, v.supercondV, 12.5f), r, allumees, duree};
}

constexpr int testPassage() {
  const Passe p = passer(0.3f);
  VERIFIE(p.allumees == 8 && p.route.bobine == 0 && p.route.fin == Fin::BoutDePiste && p.route.finDePiste);
  VERIFIE(p.route.suspects == 0 && proche(p.r.vitesse, 0.3, 0.01));
  VERIFIE(proche(p.r.recueJ, 3.9, 0.4));                              // docs/calculs.md § 11, cas prudent
  VERIFIE(p.r.rendement > 0.4f && p.r.rendement < 0.6f);
  VERIFIE(p.r.stockeeJ < 0);                                          // le bilan reste négatif, comme prévu
  const Passe lent = passer(0.1f), vite = passer(0.5f);
  VERIFIE(lent.allumees == 8 && vite.allumees == 8);
  VERIFIE(lent.r.recueJ > 2 * p.r.recueJ && proche(vite.r.vitesse, 0.5, 0.02));
  // Aimant sans récepteur : chaque bobine s'éteint en moins de 0,5 s (X9).
  const Passe aimant = passer(0.1f, 3.5f, false);
  VERIFIE(aimant.allumees == 8 && aimant.dureeAllumeeMs <= 8 * 460);
  // Déjà plein : aucune bobine.
  VERIFIE(passer(0.3f, 5.3f).allumees <= 1);
  return 0;
}
static_assert(testPassage() == 0);

constexpr int testCapteurs() {
  Route r;
  Mesures m = bonnes();
  VERIFIE(!surCapteur(r, 1, 0, 0, m));                                // éteinte : les capteurs ne commandent rien
  changerMode(r, Mode::Dynamique, 0, 0);
  VERIFIE(surCapteur(r, 1, 0, 0, m) && r.bobine == 1);
  VERIFIE(!surCapteur(r, 1, 5000, 5, m) && r.suspects == 0);
  VERIFIE(!surCapteur(r, 2, 20000, 20, m) && r.bobine == 1 && r.suspects == 1);      // 4 m/s : parasite
  VERIFIE(!surCapteur(r, 6, 900000, 900, m) && r.bobine == 1);                       // trop loin
  VERIFIE(surCapteur(r, 3, 400000, 400, m) && r.bobine == 3 && proche(r.vitesse, 0.4, 0.001));   // capteur 2 manqué
  VERIFIE(!surCapteur(r, 2, 700000, 700, m) && r.bobine == 0 && r.fin == Fin::Recul);
  VERIFIE(surCapteur(r, 1, 0xFFFFFF00u, 5000, m) && surCapteur(r, 2, 299744u, 5300, m) && proche(r.vitesse, 0.2667, 0.001));   // micros() repasse par 0
  m.ageRadioMs = 300;
  VERIFIE(surCapteur(r, 3, 700000, 5700, m) && r.bobine == 0 && r.fin == Fin::Radio);
  VERIFIE(!surCapteur(r, 9, 0, 0, m) && !surCapteur(r, 0, 0, 0, m));
  return 0;
}
static_assert(testCapteurs() == 0);

constexpr int testSecurites() {
  const Mesures m = bonnes();
  for (int cas = 0; cas < 4; cas++) {
    Route r;
    changerMode(r, Mode::Statique, 4, 0);
    surveiller(r, m, 5);
    VERIFIE(r.bobine == 4);
    Mesures x = m;
    if (cas == 0) x.boutonFerme = false;
    if (cas == 1) x.courantA = 2.9f;
    if (cas == 2) x.temperatureMax = 61;
    if (cas == 3) x.courantA = ABSENT;
    surveiller(r, x, 10);
    VERIFIE(r.bobine == 0 && (int)r.defaut == cas + 1);
    changerMode(r, Mode::Statique, 4, 20);
    VERIFIE(r.bobine == 0 && !rearmer(r, x));                         // bloqué tant que la cause est là
    VERIFIE(rearmer(r, m) && r.bobine == 0 && r.mode == Mode::Eteint);
  }
  // Statique : 10 min avec sonde, 1 min sans ; marche même sans radio (véhicule sur résistance).
  Route s;
  Mesures n = m;
  n.ageRadioMs = 0xFFFFFFFF;
  changerMode(s, Mode::Statique, 1, 0);
  surveiller(s, n, 599999);
  VERIFIE(s.bobine == 1);
  surveiller(s, n, 600000);
  VERIFIE(s.bobine == 0 && s.fin == Fin::DureeMax);
  n.temperatureMax = ABSENT;
  changerMode(s, Mode::Statique, 1, 0);
  surveiller(s, n, 60000);
  VERIFIE(s.bobine == 0);
  // Fin de charge à l'arrêt (T6), reprise seulement sous 5,0 V.
  Mesures p = m;
  changerMode(s, Mode::Statique, 2, 0);
  p.supercondV = 5.16f;
  surveiller(s, p, 10);
  VERIFIE(s.bobine == 0 && s.fin == Fin::Plein);
  p.supercondV = 5.05f;
  surveiller(s, p, 20);
  VERIFIE(s.plein);
  p.supercondV = 4.9f;
  surveiller(s, p, 30);
  VERIFIE(!s.plein);
  // Véhicule arrêté sur une bobine qui le recharge : 1 s au plus. Radio perdue : 200 ms.
  Route d;
  changerMode(d, Mode::Dynamique, 0, 0);
  surCapteur(d, 5, 0, 0, m);
  surveiller(d, m, 990);
  VERIFIE(d.bobine == 5);
  surveiller(d, m, 1000);
  VERIFIE(d.bobine == 0 && d.fin == Fin::SansPassage);
  surCapteur(d, 5, 0, 2000, m);
  p = m;
  p.ageRadioMs = 201;
  surveiller(d, p, 2010);
  VERIFIE(d.bobine == 0 && d.fin == Fin::Radio);
  return 0;
}
static_assert(testSecurites() == 0);

constexpr int testBilan() {
  Bilan b;
  ouvrirBilan(b, 1, 0, 10, 3.5f);
  b.entreeJ = 8;
  suivreBilan(b, 8, 1866667);
  Resultat r = fermerBilan(b, 14, 3.6f, 12.5f);
  VERIFIE(proche(r.vitesse, 0.3, 0.001) && proche(r.recueJ, 4, 0.001) && proche(r.rendement, 0.5, 0.001) && proche(r.stockeeJ, 4.4375, 0.01));
  ouvrirBilan(b, 1, 0, 10, 3.5f);
  b.entreeJ = 8;
  r = fermerBilan(b, 0.2f, ABSENT, 12.5f);                            // véhicule redémarré : on ne sait pas, on n'invente pas
  VERIFIE(!mesure(r.recueJ) && !mesure(r.rendement) && !mesure(r.stockeeJ) && !mesure(r.vitesse));
  return 0;
}
static_assert(testBilan() == 0);

constexpr int testCourse() {
  Course c;
  VERIFIE(!demarrer(c, 2.3f, 10, 0, 0) && !demarrer(c, ABSENT, 10, 0, 0) && !demarrer(c, 4, 900, 0, 0) && !demarrer(c, 4, 10, 2, 0));
  VERIFIE(demarrer(c, 4, 10, 1, 0));                                  // « fin de piste » du passage d'avant : on peut repartir
  suivreCourse(c, 60, 4, 10, 1, 10, 0.01f);
  VERIFIE(c.enCours && c.pourcent > 0 && c.pourcent < 5);             // rampe
  for (uint32_t t = 20; t < 1000; t += 10) suivreCourse(c, 60, 4, 10, 0, t, 0.01f);
  VERIFIE(c.pourcent == 60);
  suivreCourse(c, 60, 4, 10, 1, 1000, 0.01f);
  VERIFIE(!c.enCours && c.pourcent == 0 && c.arret == Arret::FinDePiste);
  for (int cas = 0; cas < 5; cas++) {
    demarrer(c, 4, 10, 0, 0);
    suivreCourse(c, 60, cas == 0 ? 2.1f : cas == 4 ? ABSENT : 4, cas == 1 ? 501 : 10, cas == 2 ? 2 : 0, cas == 3 ? 15000 : 100, 0.01f);
    VERIFIE(!c.enCours && c.pourcent == 0);
  }
  return 0;
}
static_assert(testCourse() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
