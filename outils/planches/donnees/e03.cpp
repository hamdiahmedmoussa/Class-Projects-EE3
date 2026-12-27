// E-03 : signal musculaire inventé (bruit dont la force suit la contraction), traité par la vraie logique du brassard.
#include "../../../E-03-main-bionique/firmware/brassard_emg/emg.h"
constexpr int DUREE = 8 * FS;
struct Resultat {
  float brut[2][801] = {};                                 // mV, toutes les 10 ms
  float force[2][161] = {}, geste[161] = {};               // %, toutes les 50 ms
};
constexpr Resultat calculerTout() {
  Resultat r;
  Canal c[2];
  uint32_t h = 7;
  const auto alea = [&] { h = h * 1664525u + 1013904223u; return (float)(h >> 16) / 32768.0f - 1; };
  Calibration k;
  k.faite = true;
  for (int i = 0; i < 2; i++) { k.mavRepos[i] = 2; k.rmsRepos[i] = 3; k.mavMax[i] = 130; }
  Vote v;
  for (int n = -FS; n <= DUREE; n++) {                    // 1 s avant : le temps que les filtres se calent
    const float s = (float)n / FS;
    const float a[2] = {s > 1 && s < 3 ? 260.0f : 5.0f, s > 4.5f && s < 6.5f ? 220.0f : 5.0f};    // fermer, puis ouvrir
    float mv[2] = {};
    for (int i = 0; i < 2; i++) {
      mv[i] = 1650 + (alea() + alea()) / 2 * a[i] * 1.5f + 6 * __builtin_sinf(2 * 3.14159265f * 50 * s);              // et un peu de secteur
      ajouter(c[i], mv[i]);
      if (n >= 0 && n % 20 == 0) r.brut[i][n / 20] = mv[i] - 1650;
    }
    if (n >= 0 && n % PAS == 0) {
      Caracteristiques x[NB_CANAUX];
      for (int i = 0; i < 2; i++) {
        x[i] = calculer(c[i], seuilBruit(k, i));
        r.force[i][n / PAS] = 100 * intensite(k, i, x[i].mav);
      }
      r.geste[n / PAS] = voter(v, decider(Modele{}, k, x).geste);
    }
  }
  return r;
}
constexpr Resultat R = calculerTout();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
