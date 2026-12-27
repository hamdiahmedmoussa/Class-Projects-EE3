// Une journée de la maison imaginaire, puis un mois avec une vague de chaleur : la vraie logique du compteur (U-10).
#include "../../../U-10-compteur-facture/firmware/compteur-energie/mesure.h"
#include "../../../U-10-compteur-facture/firmware/compteur-energie/facture.h"

struct Resultat {
  float jour[4][144] = {};      // W moyens sur 10 min : clim, chauffe-eau, réfrigérateur, reste
  float bilan[3] = {};          // changements réels, bien reconnus ; kWh du jour
  float mois[2][32] = {};       // FDJ : facture prévue, déjà consommé, chaque jour à 0 h
};
constexpr Resultat calculer() {
  Resultat r;
  Appareils l;
  ajouterAppareil(l, "Clim", CLIM_W, 700);
  ajouterAppareil(l, "Chauffe-eau", CHAUFFE_EAU_W, 0);
  ajouterAppareil(l, "Frigo", FRIGO_W, 90);
  Detecteur d;
  const int64_t minuit = joursDepuis1970(2026, 7, 1) * 86400LL;
  Maison avant = simulerMaison(minuit);
  double kwh = 0, avantK[3] = {};
  if (avant.clim) attribuer(l, {CLIM_W, 700}, true);      // déjà allumés à minuit
  if (avant.frigo) attribuer(l, {FRIGO_W, 90}, true);
  for (int s = 0; s < 86400; s++) {
    const Maison m = simulerMaison(minuit + s);
    const bool change[3] = {m.clim != avant.clim, m.chauffeEau != avant.chauffeEau, m.frigo != avant.frigo};
    r.bilan[0] += change[0] + change[1] + change[2];
    avant = m;
    Saut saut;
    if (suivre(d, m.p, m.q, 60, saut)) {
      int second = -1;
      const int n = attribuer(l, saut, true, &second);
      const bool vrai[3] = {m.clim, m.chauffeEau, m.frigo};
      if (n >= 0 && vrai[n] == l.liste[n].allume) r.bilan[1]++;
      if (second >= 0 && vrai[second] == l.liste[second].allume) r.bilan[1]++;
    }
    compterAppareils(l, m.p, 1);
    kwh += energieKWh(m.p, 1);
    r.jour[3][s / 600] += m.p / 600;
    if (s % 600 == 599) for (int i = 0; i < 3; i++) {
      r.jour[i][s / 600] = (float)((l.liste[i].kwhJour - avantK[i]) * 6000);
      r.jour[3][s / 600] -= r.jour[i][s / 600];
      avantK[i] = l.liste[i].kwhJour;
    }
  }
  r.bilan[2] = (float)kwh;

  // Un mois : la journée ci-dessus, et la clim qui consomme 60 % de plus du 14 au 18 (vague de chaleur).
  Compteurs c;
  Grille g;
  const double clim = l.liste[0].kwhJour;
  suivreDate(c, minuit, 1);
  c.complet = true;
  for (int j = 0; j < 31; j++) {
    const int64_t t = minuit + j * 86400LL;
    const Prevision p = prevoirFacture(c, t, 1, g);
    r.mois[0][j] = p.ok ? (float)p.facture : -1;
    r.mois[1][j] = (float)montant(c.cycle, g);
    ajouterEnergie(c, kwh + (j >= 13 && j < 18 ? 0.6 * clim : 0), 86400);
    if (j == 30) r.mois[0][31] = r.mois[1][31] = (float)montant(c.cycle, g);
    suivreDate(c, t + 86400, 1);
  }
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
