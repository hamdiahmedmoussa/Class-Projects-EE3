// U-01 : une journée de production d'eau (6 h à 6 h), minute par minute.
#include "../../../U-01-eau-solaire/firmware/station_eau/bilan.h"
#include "../../../U-01-eau-solaire/firmware/station_eau/simulation.h"
#include "../../../U-01-eau-solaire/firmware/station_eau/surveillance.h"
struct Resultat {
  float eau[2][145] = {}, temp[3][145] = {};               // toutes les 10 min : mL ; absorbeur, condenseur, air
  float litres[2] = {}, soleil = 0, rendement = 0;
};
constexpr Resultat calculer() {
  Resultat r;
  Simulation s;
  Bilan b;
  Pesee pesees[2];
  const long long debut = 1767225600LL + 6 * 3600;
  for (int k = 0; k < 1440; k++) {
    const long long t = debut + k * 60LL;
    const int minute = (int)(t % 86400 / 60);
    const Mesures m = avancerSimulation(s, minute, false);
    ajouterMesure(b, pesees, m, 1, faitNuit(minute / 60, m.eclairement), false);
    if (k % 10 == 0 || k == 1439) {
      const int i = k == 1439 ? 144 : k / 10;
      r.eau[0][i] = (float)s.vrai[0];
      r.eau[1][i] = (float)s.vrai[1];
      r.temp[0][i] = m.tAbsorbeur;
      r.temp[1][i] = m.sondes[CONDENSEUR_B];
      r.temp[2][i] = m.tAir;
    }
  }
  for (int i = 0; i < 2; i++) r.litres[i] = (float)(b.eauG[i] / 1000);
  r.soleil = (float)(b.soleilWh / 1000);
  r.rendement = (float)indicateurs(b, 0, 0.25).rendementPct;
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
