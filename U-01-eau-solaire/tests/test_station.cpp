/*
  TESTS DE LA STATION (formules, décodage, pesée, bilan, ventilateur, alarmes)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_station.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_station.cpp && ./test
*/
#include <cstdio>
#include "../firmware/station_eau/physique.h"
#include "../firmware/station_eau/bilan.h"
#include "../firmware/station_eau/surveillance.h"
#include "../firmware/station_eau/simulation.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr int testPhysique() {
  // Valeurs des tableaux de docs/calculs.md
  VERIFIE(proche(pressionSaturante(25), 3.17, 0.01));
  VERIFIE(proche(pressionSaturante(40), 7.38, 0.02));
  VERIFIE(proche(pressionSaturante(75), 38.7, 0.2));
  VERIFIE(proche(humiditeAbsolue(25, 75), 17.3, 0.1));
  VERIFIE(proche(humiditeAbsolue(30, 30), 9.1, 0.1));
  VERIFIE(proche(pointDeRosee(28, 70), 22, 0.3));
  VERIFIE(proche(pointDeRosee(25, 100), 25, 0.001));
  VERIFIE(!present(pointDeRosee(25, 0)));
  VERIFIE(salinite(0, 25, 1) == 0);
  VERIFIE(proche(salinite(1, 25, 1), 367.5, 0.1));
  VERIFIE(salinite(1, 35, 1) < salinite(1, 25, 1));                   // eau chaude : conductivité surestimée, corrigée
  return 0;
}
static_assert(testPhysique() == 0);

constexpr int testDecodage() {
  VERIFIE(crcSht31(0xBE, 0xEF) == 0x92);                              // exemple de la fiche Sensirion
  // Exemples de la fiche MAX31855
  VERIFIE(decoderThermocouple(0x0640u << 16 | 0x1900) == 100.0f);
  VERIFIE(decoderThermocouple(0xFFFCu << 16 | 0x1900) == -0.25f);
  VERIFIE(decoderThermocouple(0xF060u << 16 | 0x1900) == -250.0f);
  VERIFIE(!present(decoderThermocouple(0x0641u << 16 | 0x1901)));     // thermocouple débranché
  VERIFIE(!present(decoderThermocouple(0)) && !present(decoderThermocouple(0xFFFFFFFF)));   // module absent
  VERIFIE(decoderBalance(0x7FFFFF) == 8388607 && decoderBalance(0x800000) == -8388608 && decoderBalance(0xFFFFFF) == -1);
  int32_t v[5] = {10, 12, 900000, 11, -5};
  VERIFIE(mediane(v, 5) == 11);
  return 0;
}
static_assert(testDecodage() == 0);

constexpr int testPesee() {
  Pesee p;
  double total = peser(p, 200, 1);                                    // la bouteille contenait déjà de l'eau
  VERIFIE(total == 0);
  for (int i = 1; i <= 100; i++) total += peser(p, 200 + 6.0f * i + (i % 2 ? 1 : -1), 1);
  VERIFIE(proche(total, 600, 2));                                     // le bruit ne s'accumule pas

  // On vide la bouteille (800 g → 0) pendant que l'eau continue de couler à 6 g/min.
  total = 0;
  for (int i = 0; i < 20; i++) total += peser(p, 6.0f * i, 1);
  VERIFIE(total > 6 * 20 - 15 && total <= 6 * 20);                    // rien de négatif, ≈ 1 minute perdue

  // Quelqu'un s'appuie 1 minute sur la balance.
  Pesee q;
  peser(q, 100, 1);
  total = peser(q, 900, 1) + peser(q, 104, 1) + peser(q, 106, 1);
  VERIFIE(proche(total, 6, 0.01));

  // Coupure de courant de 2 h : 500 g de plus sont acceptés ; 500 g en 1 minute ne le sont pas.
  VERIFIE(proche(peser(q, 606, 120), 500, 0.01));
  VERIFIE(peser(q, 1106, 1) == 0);

  // Balance débranchée : pas de production inventée.
  Pesee r;
  peser(r, 50, 1);
  VERIFIE(peser(r, ABSENT, 1) == 0 && proche(peser(r, 53, 1), 3, 0.01));
  return 0;
}
static_assert(testPesee() == 0);

constexpr int testJour() {
  const long long minuit = 1767225600LL;                              // 1er janvier 2026, 0 h
  VERIFIE(numeroJour(minuit + 6 * 3600) == numeroJour(minuit + 86400 + 6 * 3600 - 1));
  VERIFIE(numeroJour(minuit + 6 * 3600) == numeroJour(minuit + 6 * 3600 - 1) + 1);
  return 0;
}
static_assert(testJour() == 0);

constexpr int testIndicateurs() {
  // Cas probable de calculs.md : 2,2 L pour 6 kWh/m² sur 0,25 m² → ≈ 98 %, ≈ 0,68 kWh/L.
  Bilan b;
  b.eauG[0] = 2200;
  b.soleilWh = 6000;
  b.electriciteWh = 15;
  b.minutesElec = 1440;
  const Indicateurs a = indicateurs(b, 0, 0.25);
  VERIFIE(proche(a.rendementPct, 97.8, 0.1) && proche(a.kwhSolaireParL, 0.68, 0.01) && proche(a.litresParM2, 8.8, 0.01));
  VERIFIE(proche(kwhElectriqueParL(b), 0.0068, 0.0001));
  // Gel de silice : 0,18 L sur 0,5 m² → ≈ 17 kWh/L.
  b.eauG[1] = 180;
  VERIFIE(proche(indicateurs(b, 1, 0.5).kwhSolaireParL, 16.7, 0.1));
  // Pas de soleil mesuré ou pas d'eau : pas de rendement inventé.
  const Bilan vide;
  VERIFIE(!present(indicateurs(vide, 0, 0.25).rendementPct) && !present(indicateurs(vide, 0, 0.25).kwhSolaireParL));
  VERIFIE(!present(kwhElectriqueParL(vide)) && !present(valeur(vide.tds)) && !complete(vide));
  return 0;
}
static_assert(testIndicateurs() == 0);

constexpr int testVentilateur() {
  const long long soir = 1767225600LL + 22 * 3600;
  VERIFIE(faitNuit(22, 0) && faitNuit(3, 0) && !faitNuit(12, 800) && !faitNuit(12, 0));
  VERIFIE(!faitNuit(6, 50));                                          // le soleil est levé
  VERIFIE(faitNuit(-1, 5) && !faitNuit(-1, ABSENT));                  // ni heure ni lumière : prudence, arrêt
  VERIFIE(ventilateurVoulu(false, VENTILATEUR_NUIT, true, 13.2f, soir));
  VERIFIE(!ventilateurVoulu(false, VENTILATEUR_NUIT, false, 13.2f, soir));
  VERIFIE(!ventilateurVoulu(false, VENTILATEUR_ARRET, true, 13.2f, soir));
  VERIFIE(!ventilateurVoulu(false, VENTILATEUR_NUIT, true, ABSENT, soir));
  VERIFIE(ventilateurVoulu(true, VENTILATEUR_NUIT, true, 12.5f, soir));     // hystérésis 12,4 / 12,8 V
  VERIFIE(!ventilateurVoulu(false, VENTILATEUR_NUIT, true, 12.5f, soir));
  VERIFIE(!ventilateurVoulu(true, VENTILATEUR_NUIT, true, 12.3f, soir));
  // Une nuit sur deux : même décision à 22 h et à 5 h, l'inverse la nuit suivante.
  const bool n1 = ventilateurVoulu(false, VENTILATEUR_UNE_NUIT_SUR_DEUX, true, 13.2f, soir);
  VERIFIE(n1 == ventilateurVoulu(false, VENTILATEUR_UNE_NUIT_SUR_DEUX, true, 13.2f, soir + 7 * 3600));
  VERIFIE(n1 != ventilateurVoulu(false, VENTILATEUR_UNE_NUIT_SUR_DEUX, true, 13.2f, soir + 86400));
  return 0;
}
static_assert(testVentilateur() == 0);

constexpr int testAlarmes() {
  uint32_t vus = 0;
  Mesures m;
  VERIFIE(chercherAlarmes(m, vus, 1800) == 0);                        // rien de branché : aucune fausse alarme
  m.tAbsorbeur = 80;
  m.masse[0] = 500;
  m.tds = 12;
  m.batterie = 13;
  m.sondes[BOITIER] = 45;
  VERIFIE(chercherAlarmes(m, vus, 1800) == 0);
  m.tAbsorbeur = 111;
  m.tds = 60;
  VERIFIE(chercherAlarmes(m, vus, 1800) == (MECHES_SECHES | DISTILLAT_SALE));
  m.tAbsorbeur = ABSENT;
  m.tds = 12;
  m.masse[0] = 1900;
  m.batterie = 12;
  VERIFIE(chercherAlarmes(m, vus, 1800) == (CAPTEUR_PERDU | BOUTEILLE_PLEINE | BATTERIE_FAIBLE));
  return 0;
}
static_assert(testAlarmes() == 0);

/** Trois journées simulées, minute par minute, comparées à l'eau « vraiment » produite. */
constexpr int testTroisJours() {
  Simulation s;
  Pesee pesees[2];
  uint32_t vus = 0;
  bool ventilateur = false;
  const long long debut = 1767225600LL + 6 * 3600;
  for (int jour = 0; jour < 3; jour++) {
    Bilan b;
    const double avant[2] = {s.vrai[0], s.vrai[1]};
    for (int k = 0; k < 1440; k++) {
      const long long t = debut + (jour * 1440 + k) * 60LL;
      const int minute = (int)(t % 86400 / 60);
      const Mesures m = avancerSimulation(s, minute, ventilateur);
      const bool nuit = faitNuit(minute / 60, m.eclairement);
      ventilateur = ventilateurVoulu(ventilateur, VENTILATEUR_UNE_NUIT_SUR_DEUX, nuit, m.batterie, t);
      VERIFIE(chercherAlarmes(m, vus, 1800) == 0);
      ajouterMesure(b, pesees, m, 1, nuit, ventilateur);
    }
    VERIFIE(complete(b));
    VERIFIE(proche(b.eauG[0], s.vrai[0] - avant[0], 25));             // ≈ 1 % malgré 2 vidanges
    VERIFIE(proche(b.eauG[1], s.vrai[1] - avant[1], 5));
    VERIFIE(proche(b.soleilWh, 6080, 30));
    const double eta = indicateurs(b, 0, 0.25).rendementPct;
    VERIFIE(eta > 90 && eta < 100);
    VERIFIE(proche(valeur(b.tds), 12, 0.01));
    VERIFIE(b.absorbeurMax > 70 && b.absorbeurMax < 85);
    // Nuit sans ventilateur : il reste au plus la fin de la nuit d'avant, entre 6 h et le lever du soleil.
    VERIFIE(b.minutesVentilateur < 60 || b.minutesVentilateur > 600);
    VERIFIE(valeur(b.hrNuit) > 70 && valeur(b.eauAirNuit) > 15);      // air de la nuit, pas celui du jour
  }
  return 0;
}
static_assert(testTroisJours() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
