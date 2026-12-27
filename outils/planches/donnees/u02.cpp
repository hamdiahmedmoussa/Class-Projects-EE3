// U-02 : deux jours du réservoir ; une fuite de 10 L/h commence le 2e jour à 1 h du matin.
#include "../../../U-02-reservoir-intelligent/firmware/reservoir/niveau.h"
#include "../../../U-02-reservoir-intelligent/firmware/reservoir/pompe.h"
#include "../../../U-02-reservoir-intelligent/firmware/reservoir/fuite.h"
#include "../../../U-02-reservoir-intelligent/firmware/reservoir/simulation.h"
constexpr ReglagesPompe RP{17, 12, 1, 90, 80, 15, 10, 600, 3};
constexpr ReglagesFuite RF{4, 20, 0.05f};
struct Resultat {
  float niveau[193] = {}, perdu[193] = {};                 // chaque quart d'heure : %, litres disparus
  float alerteH = -1, maxi = 0, pompe = 0, demarrages = 0;
};
constexpr Resultat calculer() {
  Resultat r;
  Simulation s;
  Pompe p;
  SurveillanceFuite f;
  const double depart = s.litres;
  bool avant = false;
  for (int t = 0; t <= 2 * 86400; t++) {
    const float heure = (t % 86400) / 3600.0f;
    if (t == 25 * 3600) s.fuiteLh = 10;
    avancerSimulation(s, relaisFerme(p), heure);
    const float pct = 100 * s.litres / s.capaciteL;
    if (pct > r.maxi) r.maxi = pct;
    const EntreesPompe e{true, pct, s.litres < 194, s.litres < 194, true, s.tensionV, s.puissanceW, s.debitPompe, false};
    etapePompe(p, e, RP);
    if (relaisFerme(p) && !avant) r.demarrages++;
    avant = relaisFerme(p);
    if (t % 60 == 0) surveillerFuite(f, RF, s.pompeL, s.distribueL, s.litres, relaisFerme(p), (int)heure);
    if (f.alerte != Fuite::Aucune && r.alerteH < 0) r.alerteH = t / 3600.0f;
    if (t % 900 == 0) {
      r.niveau[t / 900] = pct;
      r.perdu[t / 900] = (float)(s.pompeL - s.distribueL - (s.litres - depart));
    }
  }
  r.pompe = (float)s.pompeL;
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
