// P-00 : une journée de la station, puis le robot qui roule vers un obstacle.
#include <cstdint>
namespace station {
#include "../../../P-00-robot-hydrogene/firmware/station_energie/energie.h"
}
namespace robot {
#include "../../../P-00-robot-hydrogene/firmware/robot_traction/traction.h"
}
struct Resultat {
  float jour[4][97] = {};       // chaque quart d'heure : solaire W, éolien W, électrolyseur W, batterie %
  float litres = 0, solaireWh = 0;
  float course[3][121] = {};    // toutes les 0,1 s : demandé, réel (m/s), distance à l'obstacle (m)
};
constexpr Resultat calculer() {
  Resultat r;
  {
    using namespace station;
    Simulation s;
    Production p;
    for (int t = 0; t <= 86400; t++) {
      const float h = t / 3600.0f;
      avancerSimulation(s, p, h);
      etapeProduction(p, mesurerSimulation(s), t == 10 * 3600, s.electrolyseurW, true, 20);
      r.solaireWh += s.solaireW / 3600;
      if (p.litres > r.litres) r.litres = p.litres;
      if (t % 900 == 0) {
        const float v[4] = {s.solaireW, s.eolienW, s.electrolyseurW, s.soc};
        for (int i = 0; i < 4; i++) r.jour[i][t / 900] = v[i];
      }
    }
  }
  {
    using namespace robot;
    Reglages g;
    g.impulsionsParTour = 2640;
    g.vitesseMax = 0.5f;
    Robot b;
    Simulation s;
    Entrees e;
    simuler(s, b, e, g);
    e.rearmer = true;
    etape(b, e, g);
    e.rearmer = false;
    e.ageConsigneMs = 20;
    for (int k = 0; k <= 1200; k++) {
      e.v = k < 100 ? 0 : 0.5f;                            // le Raspberry Pi demande 0,5 m/s sans s'arrêter
      simuler(s, b, e, g);
      etape(b, e, g);
      if (k % 10 == 0) {
        r.course[0][k / 10] = e.v;
        r.course[1][k / 10] = (s.vg + s.vd) / 2;
        r.course[2][k / 10] = s.obstacle - s.avant;
      }
    }
  }
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
