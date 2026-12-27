// E-07 : charge du volant, maintien, coupure du réseau (5 W puis 10 W).
#include "../../../E-07-volant-inertie/tests/test_volant.cpp"
struct Resultat {
  float tours[301] = {}, sortie[301] = {};                 // chaque seconde : tr/min, V
  float chargeS = 0, coupureS = 0, tenue5 = 0, tenue10 = 0, fin = 0;
};
constexpr Resultat calculer() {
  Resultat r;
  for (int cas = 0; cas < 2; cas++) {
    Banc b;
    VolantSimule v;
    v.chargeW = cas ? 10 : 5;
    armer(b, Entrees{}, 0.5f);
    demarrer(b, 3000);
    float coupure = -1, tenue = 0;
    int n = 0;
    bool charge = true;
    for (int i = 0; i <= 30000; i++) {
      const float t = i * 0.01f;
      if (b.etat == Etat::Maintien && charge) {
        charge = false;
        if (!cas) r.chargeS = t;
        coupure = t + 20;
      }
      if (coupure > 0 && t >= coupure) v.reseau = false;
      avancer(v, moteurPermis(b) ? b.consigne : 0, freinSerre(b), 0.01f, J);
      if (!v.reseau && v.sortieV > 11.4f) tenue += 0.01f;
      Entrees e;
      e.trMin = v.w / 0.1047198f;
      e.alimV = v.reseau ? 24 : 0;
      e.busV = v.busV;
      e.busA = v.busA;
      e.sortieV = v.sortieV;
      suivre(b, e, 3000, 0.5f, false, 10);
      if (!cas && i % 100 == 0 && n <= 300) {
        r.tours[n] = e.trMin;
        r.sortie[n++] = v.sortieV;
      }
    }
    if (cas) r.tenue10 = tenue;
    else {
      r.tenue5 = tenue;
      r.coupureS = coupure;
    }
  }
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
