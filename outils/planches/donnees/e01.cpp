// E-01 : portance d'un banc à deux rotors selon la vitesse, puis arrêt au bouton.
#include "../../../E-01-hoverboard-magnetique/tests/test_hoverboard.cpp"
struct Resultat {
  float force[61] = {}, watts[61] = {};                    // de 0 à 6000 tr/min, par pas de 100 (un rotor)
  float tours[151] = {}, commande[151] = {};               // toutes les 0,2 s : tr/min réels, tr/min demandés
  float raison = 0;
};
constexpr Resultat calculer() {
  Resultat r;
  for (int i = 0; i <= 60; i++) {
    Simulation s;
    const int us = i == 0 ? 1000 : 1100 + (int)(i * 100 * 900 / 8800.0f + 0.5f);
    const int u[2] = {us, 1000};
    for (int k = 0; k < 500; k++) avancerSimulation(s, u, 0.02f);
    r.force[i] = s.force;
    r.watts[i] = s.watts;
  }
  Simulation s;
  Rotors m;
  uint32_t t = 0;
  armer(m, mesurerSimulation(s), BANC, t);
  for (; t <= 30000; t += 5) {
    if (t == 3500) demanderVitesse(m, 4000, BANC);
    if (t == 26000) s.boutonAppuye = true;
    const int us[2] = {impulsion(m, 0, BANC, TABLE, 2), impulsion(m, 1, BANC, TABLE, 2)};
    avancerSimulation(s, us, 0.005f);
    etapeRotors(m, mesurerSimulation(s), BANC, t, 5);
    if (t % 200 == 0) {
      r.tours[t / 200] = s.tours[0];
      r.commande[t / 200] = m.etat == Etat::Marche ? m.consigne : 0;
    }
  }
  r.raison = m.etat == Etat::Arret;
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
