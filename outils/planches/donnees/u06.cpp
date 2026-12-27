// U-06 : une journée de vent moyen (6 m/s), puis une tempête de 30 min.
#include "../../../U-06-eolienne-toit/firmware/eolienne_toit/vent.h"
#include "../../../U-06-eolienne-toit/firmware/eolienne_toit/frein.h"
#include "../../../U-06-eolienne-toit/firmware/eolienne_toit/energie.h"
#include "../../../U-06-eolienne-toit/firmware/eolienne_toit/simulation.h"
struct Resultat {
  float jour[2][97] = {};                                  // W, moyenne du quart d'heure : soleil, vent
  float nuitWh = 0, jourWh = 0, solaireWh = 0;
  float tempete[2][181] = {};                              // moyenne sur 30 s : vent (m/s), tours/min
  float arretMin = -1, repriseMin = -1, toursMax = 0;
};
constexpr void entrees(MesuresFrein& m, const Simulation& s, const StatVent& v) {
  m.vent = s.vent;
  m.ventMinute = s.ventMoyen;
  m.moyenne10 = moyenne10(v);
  m.rafale = v.rafale;
  m.tours = s.tours;
  m.electriqueOk = true;
  m.busV = s.busV;
  m.batterieV = 13.3f;
  m.eolienW = s.eolienW;
}
constexpr Resultat calculer() {
  Resultat r;
  {
    Simulation s;
    for (int t = 0; t < 86400; t++) {
      const float h = t / 3600.0f;
      avancerSimulation(s, true, h);
      r.jour[0][t / 900] += s.solaireW / 900;
      r.jour[1][t / 900] += s.eolienW / 900;
      (h >= 6 && h < 18 ? r.jourWh : r.nuitWh) += s.eolienW / 3600;
      r.solaireWh += s.solaireW / 3600;
    }
    r.jour[0][96] = r.jour[0][95];
    r.jour[1][96] = r.jour[1][95];
  }
  Simulation s;
  StatVent v;
  Frein f;
  for (int t = 0; t < 5430; t++) {
    s.ventMoyen = t < 1800 || t >= 3600 ? 7 : 18;
    const bool avant = desserre(f);
    avancerSimulation(s, desserre(f), 20);
    ajouterVent(v, s.vent, 90);
    MesuresFrein m;
    entrees(m, s, v);
    etapeFrein(f, m);
    if (avant && !desserre(f) && t > 1800 && r.arretMin < 0) r.arretMin = t / 60.0f;
    if (!avant && desserre(f) && r.arretMin > 0 && r.repriseMin < 0) r.repriseMin = t / 60.0f;
    if (s.tours > r.toursMax) r.toursMax = s.tours;
    r.tempete[0][t / 30] += s.vent / 30;
    r.tempete[1][t / 30] += s.tours / 30;
  }
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
