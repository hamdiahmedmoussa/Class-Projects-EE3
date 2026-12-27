// E-09 : une houle de bassin vue par le sonar (avec des échos perdus ou faux), et la puissance contenue dans les vagues.
#include "../../../E-09-energie-vagues/tests/test_houle.cpp"
struct Resultat {
  float n = 0, hauteur = 0, periode = 0;
  float vagues[4] = {};                                    // W par mètre de vague
};
constexpr Resultat calculer() {
  Resultat r;
  const ResumeVagues b = resumer(houle(0.07, 1.03, 90, 0.005f, 20, true));
  r.n = b.n;
  r.hauteur = 100 * b.moyenne;
  r.periode = b.periode;
  r.vagues[0] = vagueReguliere(0.04f, 0.8f);
  r.vagues[1] = vagueReguliere(0.07f, 1.0f);
  r.vagues[2] = vagueReguliere(0.10f, 1.2f);
  r.vagues[3] = vagueMer(0.3f, 3);
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
