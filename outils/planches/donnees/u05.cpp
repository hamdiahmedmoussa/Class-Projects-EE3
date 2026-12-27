// U-05 : une journée de cours, minute par minute, avec les vraies règles du boîtier.
#include <math.h>
#define inline constexpr
#include "../../../U-05-coupure-clim/firmware/coupure-clim/regles.h"
#undef inline
constexpr float KW = 0.96f;                                // clim de 1,2 kW, compresseur en marche 80 % du temps
constexpr bool cours(int m) { return (m >= 480 && m < 600) || (m >= 615 && m < 720) || (m >= 900 && m < 1020); }
struct Resultat {
  float presence[145] = {}, sans[145] = {}, avec[145] = {}, kwhSans[145] = {}, kwhAvec[145] = {};   // de 7 h à 19 h, toutes les 5 min
  float heures[2] = {}, coupures = 0, coupeesAvecEtudiants = 0;
};
constexpr Resultat calculer() {
  Resultat r;
  const Reglages g{15, 1380, 300, 24, 30, 45};
  bool clim = false, avant = false;
  int vide = 0, depuis = 0;
  float a = 0, b = 0;
  for (int m = 420; m <= 1140; m++) {
    const bool present = cours(m), habitude = m >= 470 && m < 1080;    // sans boîtier : allumée le matin, éteinte à 18 h
    if (present && !avant) clim = true;                                // les étudiants arrivent et l'allument
    avant = present;
    vide = present ? 0 : vide + 1;
    depuis = clim ? depuis + 1 : 0;
    const Decision d = decider({clim, 25, present, vide, depuis, m, 25.0f, true}, g);
    if (d.action == Action::Eteindre) {
      clim = false;
      r.coupures++;
      r.coupeesAvecEtudiants += present;
    }
    a += habitude * KW / 60;
    b += clim * KW / 60;
    r.heures[0] += habitude / 60.0f;
    r.heures[1] += clim / 60.0f;
    if (m % 5 == 0) {
      const int k = (m - 420) / 5;
      r.presence[k] = present;
      r.sans[k] = habitude;
      r.avec[k] = clim;
      r.kwhSans[k] = a;
      r.kwhAvec[k] = b;
    }
  }
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
