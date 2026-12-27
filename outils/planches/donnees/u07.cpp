// U-07 : trois jours de soleil, puis le panneau est couvert jusqu'à 8 °C.
#include "../../../U-07-frigo-vaccins/firmware/frigo_vaccins/froid.h"
#include "../../../U-07-frigo-vaccins/firmware/frigo_vaccins/bilan.h"
#include "../../../U-07-frigo-vaccins/firmware/frigo_vaccins/simulation.h"
struct Resultat {
  float produit[193] = {}, glace[193] = {};                // toutes les heures : °C, kg
  float n = 0, autonomieH = 0, mini = 99, maxiSoleil = 0, alerteAvantH = 0;
};
constexpr Resultat calculer() {
  Resultat r;
  Simulation s;
  Compresseur c;
  Alarmes a;
  Glace g;
  g.kg = 8;
  Regime e;
  SansSoleil sans;
  double t = 0, alerte = 0;
  int k = 0;
  while (t < 8 * 86400.0) {
    const float pas = e.jour ? 10 : 300;
    if (t >= 3 * 86400.0 + 16 * 3600) s.sansSoleil = true;
    const double jourS = t - 86400.0 * (long)(t / 86400);
    avancerSimulation(s, c.autorise, (float)(jourS / 3600), pas);
    const Temperatures m = mesurerSimulation(s);
    etapeCompresseur(c, m, pas);
    suivreRegime(e, s.panneauV, pas);
    estimerGlace(g, m, s.compresseurW, pas);
    etapeAlarmes(a, m, false, 3.3f, partGlace(g), true, pas);
    suivreSansSoleil(sans, s.compresseurW > MARCHE_W, m.produit, pas);
    if (s.sansSoleil && !alerte && (a.actives & (PEU_DE_GLACE | PRE_ALERTE))) alerte = t;
    if (m.produit < r.mini) r.mini = m.produit;
    if (!s.sansSoleil && m.produit > r.maxiSoleil) r.maxiSoleil = m.produit;
    if (t >= k * 3600.0 && k < 193) {
      r.produit[k] = m.produit;
      r.glace[k++] = (float)s.glaceKg;
    }
    t += pas;
    if (sans.finie) break;
  }
  r.n = k;
  r.autonomieH = sans.dureeS / 3600.0f;
  r.alerteAvantH = (float)((t - alerte) / 3600);
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
