// E-04 : Frère Jacques joué par la vraie logique de l'interrupteur ; on compte les rafales envoyées.
#include "../../../E-04-bobine-tesla/firmware/interrupteur_musical/musique.h"
struct Resultat {
  float debut[32] = {}, voulu[32] = {}, joue[32] = {};     // s, Hz demandés, Hz réellement envoyés
  float n = 0, duree = 0, tonMax = 0, cycleMax = 0;
};
constexpr Resultat calculer() {
  Resultat r;
  const Morceau& m = MORCEAUX[1];
  Orgue o;
  Garde g;
  double t = 1000000;
  const double depart = t;
  for (int i = 0; i < m.n; i++) {
    const double fin = t + m.notes[i].huitiemes * m.crocheMs * 1000.0;
    silence(o);
    noteOn(o, m.notes[i].note, 1, t);
    int rafales = 0;
    double premier = 0, dernier = 0, allume = 0;
    for (double x = prochaineRafale(o); x >= 0 && x < fin - 30000; x = prochaineRafale(o)) {    // 30 ms de silence entre deux notes
      const uint32_t ton = permettre(g, jouer(o, 150, x), (uint32_t)x);
      if (!ton) continue;
      if (!rafales++) premier = x;
      dernier = x;
      allume += ton;
      if (ton > r.tonMax) r.tonMax = ton;
    }
    r.debut[i] = (float)((t - depart) / 1e6);
    r.voulu[i] = noteVersFrequence(m.notes[i].note);
    r.joue[i] = (float)((rafales - 1) * 1e6 / (dernier - premier));
    const float cycle = (float)(100 * allume / (fin - t));
    if (cycle > r.cycleMax) r.cycleMax = cycle;
    t = fin;
  }
  r.n = m.n;
  r.duree = (float)((t - depart) / 1e6);
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
