// E-10 : charge le jour, attente, puis restitution le soir ; et repos de 12 h pour comparaison.
#include "../../../E-10-batterie-sable/tests/test_sable.cpp"
struct Resultat {
  float sable[241] = {}, sortie[241] = {}, stock[241] = {};   // toutes les 6 min : °C, °C, kWh
  float chargeH = 0, renduH = 0, renduWh = 0, apres12h = 0, n = 0;
};
constexpr Resultat calculer() {
  Resultat r;
  Banc b;
  SableSimule s;
  float maintien = -1, repos = -1, debut = -1;
  charger(b, lire(s), 300, 300);
  int n = 0;
  for (int i = 0; i < 8640 && n <= 240; i++) {
    const float h = i / 360.0f;
    if (b.etat == Etat::Maintien && maintien < 0) r.chargeH = maintien = h;
    if (maintien > 0 && repos < 0 && h >= maintien + 1) {
      couper(b, Etat::Refroidissement);
      repos = h;
    }
    if (repos > 0 && debut < 0 && h >= repos + 3) {
      restituer(b, lire(s), 150, 0);
      debut = h;
    }
    if (i % 36 == 0) {
      r.sable[n] = s.sable;
      r.sortie[n] = b.soufflante > 0 ? s.sortie : 0;
      r.stock[n++] = stockeeWh(s.sable, 35, C) / 1000;
    }
    avancer(s, b.chauffe, b.soufflante, 10, C);
    if (debut > 0 && b.soufflante > 0) {
      if (s.sortie >= 145) r.renduH += 10 / 3600.0f;
      r.renduWh += b.soufflante / 100 * 0.9f * (s.sable - 35) * 10 / 3600;
    }
    suivre(b, lire(s), 10);
  }
  r.n = n;
  SableSimule z;
  z.sable = 300;
  for (int i = 0; i < 4320; i++) avancer(z, 0, 0, 10, C);
  r.apres12h = z.sable;
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
