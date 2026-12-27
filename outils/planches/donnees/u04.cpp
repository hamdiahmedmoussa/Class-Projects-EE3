// U-04 : la maquette de 7 h à 21 h, un jour de soleil puis un jour gris.
#include "../../../U-04-clim-solaire-hybride/firmware/clim_maquette/energie.h"
#include "../../../U-04-clim-solaire-hybride/firmware/clim_maquette/froid.h"
#include "../../../U-04-clim-solaire-hybride/firmware/clim_maquette/indicateurs.h"
#include "../../../U-04-clim-solaire-hybride/firmware/clim_maquette/simulation.h"
struct Resultat {
  float temp[2][85] = {}, watts[3][85] = {};               // toutes les 10 min : dehors, pièce ; soleil, consommé, réseau (moyennes)
  float glace = 0, soirH = 0, reseau[2] = {}, consomme[2] = {}, confort = 0;
};
constexpr void journee(Resultat& r, bool gris) {
  Simulation s;
  s.nuage = gris;
  Froid f;
  double solaire = 0, charges = 0, reseau = 0;
  int bon = 0, possible = 0;
  for (int t = 7 * 3600; t <= 21 * 3600; t++) {
    const float heure = t / 3600.0f;
    etapeFroid(f, mesurerSimulation(s, heure, Choix::Automatique));
    avancerSimulation(s, f, heure, 1);
    r.reseau[gris] += s.pReseau / 3600;
    r.consomme[gris] += s.pCharges / 3600;
    if (gris) continue;
    solaire += s.pSolaire / 600;
    charges += s.pCharges / 600;
    reseau += s.pReseau / 600;
    const int k = (t - 7 * 3600) / 600;
    if (t % 600 == 0) {
      r.temp[0][k] = (float)s.tExt;
      r.temp[1][k] = (float)s.tPiece;
    }
    if (t % 600 == 599) {
      r.watts[0][k] = (float)solaire;
      r.watts[1][k] = (float)charges;
      r.watts[2][k] = (float)reseau;
      solaire = charges = reseau = 0;
    }
    if (s.glaceKg > r.glace) r.glace = (float)s.glaceKg;
    if (heure >= 18 && s.tPiece <= 27 && !f.compresseur) r.soirH += 1 / 3600.0f;
    if (heure >= 10) {
      possible++;
      bon += s.tPiece <= 27;
    }
  }
  if (!gris) r.confort = 100.0f * bon / possible;
}
constexpr Resultat calculer() {
  Resultat r;
  journee(r, false);
  journee(r, true);
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
