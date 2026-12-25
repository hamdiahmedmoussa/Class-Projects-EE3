/*
  TESTS DU RÉFRIGÉRATEUR (compresseur, alarmes, glace, jour / nuit, cinq jours simulés)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 tests/test_frigo.cpp

  Avec un g++ pour ordinateur :
    g++ -std=c++17 -fconstexpr-ops-limit=4000000000 -o test tests/test_frigo.cpp && ./test
*/
#include <cstdio>
#include "../firmware/frigo_vaccins/froid.h"
#include "../firmware/frigo_vaccins/bilan.h"
#include "../firmware/frigo_vaccins/simulation.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)
constexpr bool proche(double a, double b, double tol) { return a - b < tol && b - a < tol; }

constexpr Temperatures normales() {
  Temperatures t;
  t.produit = 5;
  t.haut = 5.5f;
  t.bas = 4.7f;
  t.limite = 2;
  t.fond = 4;
  t.hautBain = 0.5f;
  t.exterieur = 35;
  t.boitier = 41;
  return t;
}

constexpr int testCompresseur() {
  Compresseur c;
  etapeCompresseur(c, normales(), 290);
  VERIFIE(!c.autorise && c.raison == Raison::AntiCycle);
  etapeCompresseur(c, normales(), 10);
  VERIFIE(c.autorise);

  Temperatures t = normales();
  t.limite = -1;                                                      // la glace atteint la limite
  etapeCompresseur(c, t, 10);
  VERIFIE(!c.autorise && c.raison == Raison::LimiteGlace);
  t.limite = 0.9f;
  etapeCompresseur(c, t, 10000);
  VERIFIE(!c.autorise);                                               // relance seulement au-dessus de +1 °C
  t.limite = 1.1f;
  etapeCompresseur(c, t, 10);
  VERIFIE(c.autorise);

  t = normales();
  t.fond = 2;
  etapeCompresseur(c, t, 10);
  VERIFIE(!c.autorise && c.raison == Raison::FondFroid);
  etapeCompresseur(c, normales(), 290);
  VERIFIE(!c.autorise);                                               // jamais deux démarrages à moins de 5 min
  etapeCompresseur(c, normales(), 10);
  VERIFIE(c.autorise);

  t = normales();
  t.produit = 2.8f;
  etapeCompresseur(c, t, 10);
  VERIFIE(!c.autorise && c.raison == Raison::ProduitFroid);

  // Chaque sonde vitale absente interdit le compresseur.
  for (int i = 0; i < 4; i++) {
    c = Compresseur{};
    t = normales();
    if (i == 0) t.produit = ABSENT;
    if (i == 1) t.limite = ABSENT;
    if (i == 2) t.fond = ABSENT;
    if (i == 3) t.haut = t.bas = ABSENT;
    etapeCompresseur(c, t, 1000);
    VERIFIE(!c.autorise && c.raison == Raison::Capteur);
  }
  c = Compresseur{};
  t = normales();
  t.haut = ABSENT;                                                    // un seul des deux TMP117 suffit
  etapeCompresseur(c, t, 1000);
  VERIFIE(c.autorise);
  return 0;
}
static_assert(testCompresseur() == 0);

constexpr void alarmer(Alarmes& a, const Temperatures& t, float s, int n) { for (int i = 0; i < n; i++) etapeAlarmes(a, t, false, 3.3f, 0.8f, true, s); }

constexpr int testAlarmes() {
  Alarmes a;
  alarmer(a, normales(), 10, 100);
  VERIFIE(a.actives == 0 && !doitSonner(a));

  Temperatures t = normales();
  t.produit = 1.5f;
  alarmer(a, t, 10, 29);
  VERIFIE(!(a.actives & GEL) && (a.actives & PRE_ALERTE));
  alarmer(a, t, 10, 1);
  VERIFIE((a.actives & GEL) && doitSonner(a));                        // 5 min le jour
  Alarmes nuit;
  alarmer(nuit, t, 300, 1);
  VERIFIE(nuit.actives & GEL);                                        // la nuit : dès la première mesure (X8 : ≤ 5 min)

  acquitter(a);
  VERIFIE(!doitSonner(a) && (a.actives & GEL));                       // le son est coupé, l'alarme reste affichée
  alarmer(a, normales(), 10, 1);
  VERIFIE(a.actives == 0);
  alarmer(a, t, 300, 1);
  VERIFIE(doitSonner(a));                                             // elle revient : elle sonne de nouveau

  a = Alarmes{};
  t = normales();
  t.produit = 8.5f;
  alarmer(a, t, 300, 5);
  VERIFIE(!(a.actives & CHAUD));
  alarmer(a, t, 300, 1);
  VERIFIE(a.actives & CHAUD);                                         // 30 min

  a = Alarmes{};
  t = normales();
  t.bas = 0.9f;
  alarmer(a, t, 10, 1);
  VERIFIE(a.actives & GEL);                                           // air du compartiment sous 1 °C : tout de suite
  t = normales();
  t.limite = ABSENT;
  t.fond = 2;
  alarmer(a, t, 10, 1);
  VERIFIE((a.actives & CAPTEUR) && (a.actives & FOND_FROID));

  a = Alarmes{};
  for (int i = 0; i < 12; i++) etapeAlarmes(a, normales(), true, 2.9f, 0.2f, false, 10);
  VERIFIE(a.actives == (COUVERCLE | CELLULE | PEU_DE_GLACE | HORLOGE));
  return 0;
}
static_assert(testAlarmes() == 0);

constexpr int testGlace() {
  // calculs.md § 4 : anneau plein, 35 °C → ≈ 70 h ; 43 °C → ≈ 58 h.
  Glace g;
  g.kg = GLACE_MAX_KG;
  VERIFIE(proche(autonomieH(g, 35), 72, 2) && proche(autonomieH(g, 43), 58.5, 2));
  estimerGlace(g, normales(), 0, 3600);
  VERIFIE(proche(GLACE_MAX_KG - g.kg, 22.84 / 92.8, 0.01));
  Temperatures t = normales();
  t.limite = -0.6f;
  estimerGlace(g, t, 0, 10);
  VERIFIE(g.kg == GLACE_MAX_KG);
  t = normales();
  t.hautBain = 5;
  estimerGlace(g, t, 0, 10);
  VERIFIE(g.kg == 0);
  VERIFIE(decoderTmp117(0x0280) == 5.0f && decoderTmp117(0xFF80) == -1.0f && !present(decoderTmp117(0x8000)));
  return 0;
}
static_assert(testGlace() == 0);

constexpr int testRegimeEtAutonomie() {
  Regime r;
  suivreRegime(r, 10, 300);
  VERIFIE(!r.jour);                                                   // l'aube : pas encore assez de tension
  suivreRegime(r, 30, 300);
  VERIFIE(r.jour);
  suivreRegime(r, 5, 50);
  VERIFIE(r.jour);
  suivreRegime(r, ABSENT, 10);
  VERIFIE(!r.jour);

  SansSoleil s;
  suivreSansSoleil(s, false, 5, 3600);
  suivreSansSoleil(s, true, 5, 60);                                   // démarrage raté d'une minute : on continue
  suivreSansSoleil(s, false, 5, 3600);
  VERIFIE(s.dureeS == 7200);
  suivreSansSoleil(s, false, 8.1f, 300);
  suivreSansSoleil(s, false, 7.9f, 300);
  VERIFIE(s.dureeS == 7200);                                          // sorti de la plage : le chiffre est figé
  suivreSansSoleil(s, true, 5, 600);
  VERIFIE(s.dureeS == 0 && !s.finie);
  return 0;
}
static_assert(testRegimeEtAutonomie() == 0);

/** Trois jours de soleil, puis le panneau est couvert jusqu'à 8 °C. Pas de 10 s le jour, 5 min la nuit. */
constexpr int testCinqJours() {
  Simulation sim;
  Compresseur c;
  Alarmes a;
  Glace g;
  g.kg = 8;
  Regime r;
  SansSoleil sans;
  Bilan b;
  double t = 0, dernierArret = -1e9;
  float glace3 = 0;
  while (t < 8 * 86400.0) {
    const float pas = r.jour ? 10 : 300;
    if (t >= 3 * 86400.0 + 16 * 3600) {
      if (!sim.sansSoleil) glace3 = (float)sim.glaceKg;
      sim.sansSoleil = true;
    }
    const double jourS = t - 86400.0 * (long)(t / 86400);
    avancerSimulation(sim, c.autorise, (float)(jourS / 3600), pas);
    const Temperatures m = mesurerSimulation(sim);
    const bool avant = c.autorise;
    etapeCompresseur(c, m, pas);
    if (avant && !c.autorise) dernierArret = t;
    if (!avant && c.autorise) VERIFIE(t - dernierArret >= 300);
    suivreRegime(r, sim.panneauV, pas);
    estimerGlace(g, m, sim.compresseurW, pas);
    etapeAlarmes(a, m, false, 3.3f, partGlace(g), true, pas);
    suivreSansSoleil(sans, sim.compresseurW > MARCHE_W, m.produit, pas);
    ajouterMesure(b, m, sans, pas);
    if (!sim.sansSoleil) VERIFIE(!(a.actives & GRAVES));
    VERIFIE(!(a.actives & GEL));
    VERIFIE(sim.glaceKg < GLACE_MAX_KG + 0.2);                        // l'ESP32 arrête la glace avant le thermostat
    t += pas;
    if (sans.finie) break;
  }
  VERIFIE(glace3 > 10);
  VERIFIE(sans.finie && sans.dureeS > 48 * 3600 && sans.dureeS < 90 * 3600);   // ordre de grandeur de calculs.md
  VERIFIE(a.actives & (PEU_DE_GLACE | PRE_ALERTE));                   // prévenu avant la fin
  VERIFIE(b.froidS == 0 && b.trouMaxS == 300);
  return 0;
}
static_assert(testCinqJours() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
