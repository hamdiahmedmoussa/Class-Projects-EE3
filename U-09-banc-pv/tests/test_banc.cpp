// Tests du banc complet, sur ordinateur (ou sur GitHub, à chaque envoi) :
//   g++ -std=c++17 -Wall -Wextra -o test tests/test_banc.cpp && ./test
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "../firmware/suivi-banc/analyse.h"
#include "../firmware/suivi-banc/brosse.h"
#include "../firmware/suivi-banc/decision.h"
#include "../firmware/suivi-banc/simulation.h"

static int nb = 0;
#define VERIFIER(c) do { nb++; if (!(c)) { printf("ECHEC ligne %d : %s\n", __LINE__, #c); exit(1); } } while (0)
static bool proche(double a, double b, double t) { return std::fabs(a - b) <= t; }

static void calculs() {
  VERIFIER(proche(eclairement(0.33, 0.33), 1000, 1e-9));
  VERIFIER(eclairement(-0.01, 0.33) == 0);
  VERIFIER(proche(iscNormalise(1.0, 1, 800, 25), 1.25, 1e-9));
  VERIFIER(proche(iscNormalise(1.02 * 1.25 * 1.02, 1.02, 1000, 65), 1.25, 1e-9));
  VERIFIER(std::isnan(iscNormalise(1, 1, 0, 25)));
  float v[] = {5, 1, 9, 3};
  VERIFIER(mediane(v, 4) == 4 && mediane(v, 3) == 3 && std::isnan(mediane(v, 0)));
  VERIFIER(proche(intervalleOptimal(1000, 0.003, 13.2, 50), 31.8, 0.1));         // docs/calculs.md : environ 32 jours
  VERIFIER(std::isnan(intervalleOptimal(1000, 0, 13.2, 50)));
}

static void gain() {
  GainNettoyage n;
  VERIFIER(std::isnan(n.gainPct()));
  for (int i = 0; i < 3; i++) { n.ajouterAvant(1.00, 1.00); n.ajouterApres(1.04, 1.002); }
  VERIFIER(proche(n.gainPct(), 3.79, 0.01));
  n.vider();
  for (int i = 0; i < 3; i++) { n.ajouterAvant(1.00, 1.00); n.ajouterApres(1.10, 1.02); }      // la lumière a changé de 2 %
  VERIFIER(std::isnan(n.gainPct()));
  n.vider();
  for (int i = 0; i < 3; i++) { n.ajouterAvant(NAN, 1.00); n.ajouterApres(1.04, 1.00); }
  VERIFIER(std::isnan(n.gainPct()));
}

static BilanJour jour(double i1) { BilanJour b; b.minutes = 200; b.i1 = i1; return b; }

static void regles() {
  Suivi s;
  VERIFIER(finDeMidi(s, jour(1.25), 1, 3) && proche(s.reference, 1.25, 1e-9) && s.joursAuDessus == 0);
  VERIFIER(!finDeMidi(s, jour(1.0), 1, 3) && s.joursAuDessus == 0);              // un seul bilan par jour
  finDeMidi(s, jour(1.20), 2, 3);
  VERIFIER(proche(s.pertePct, 4, 1e-9) && s.joursAuDessus == 1);
  VERIFIER(decider(s, true, 3, 660, 800, true, true) == Avis::ASSEZ_PROPRE);
  finDeMidi(s, BilanJour(), 3, 3);                                               // jour nuageux : rien ne change
  VERIFIER(s.joursAuDessus == 1);
  finDeMidi(s, jour(1.20), 4, 3);
  VERIFIER(decider(s, true, 5, 660, 800, true, true) == Avis::NETTOYER);
  VERIFIER(decider(s, false, 5, 660, 800, true, true) == Avis::ARRET_AUTO);
  VERIFIER(decider(s, true, 5, 599, 800, true, true) == Avis::PAS_L_HEURE);
  VERIFIER(decider(s, true, 5, 840, 800, true, true) == Avis::PAS_L_HEURE);
  VERIFIER(decider(s, true, 5, 660, 600, true, true) == Avis::PAS_DE_SOLEIL);
  VERIFIER(decider(s, true, 5, 660, NAN, true, true) == Avis::PAS_DE_SOLEIL);
  VERIFIER(decider(s, true, 5, 660, 800, false, true) == Avis::BATTERIE_FAIBLE);
  VERIFIER(decider(s, true, 5, 660, 800, true, false) == Avis::BROSSE_INDISPONIBLE);
  apresNettoyage(s, 5);
  VERIFIER(decider(s, true, 5, 700, 800, true, true) == Avis::DEJA_FAIT);
  VERIFIER(decider(s, true, 6, 700, 800, true, true) == Avis::ASSEZ_PROPRE);
  finDeMidi(s, jour(1.22), 5, 3);                                                // nouvelle référence, le jour même
  VERIFIER(proche(s.reference, 1.22, 1e-9) && s.pertePct == 0);

  Batterie b;
  for (int i = 0; i < 9; i++) b.minute(12.5);
  VERIFIER(!b.economie);
  b.minute(12.5);
  VERIFIER(b.economie);
  for (int i = 0; i < 60; i++) b.minute(13.0);
  VERIFIER(b.economie);
  for (int i = 0; i < 60; i++) b.minute(NAN);
  VERIFIER(b.economie);
  for (int i = 0; i < 10; i++) b.minute(13.3);
  VERIFIER(!b.economie);
}

/** Un chariot de 17 s de course, avec des pannes au choix. */
struct Chariot {
  double x = 0;
  bool bloque = false, droiteDebranchee = false, gaucheDebranchee = false;
  uint32_t ms = 4294960000u;                                                     // le compteur de l'ESP32 repasse par zéro : à vérifier aussi
  Brosse b;
  bool g() const { return x <= 0.01 || gaucheDebranchee; }
  bool d() const { return x >= 0.99 || droiteDebranchee; }
  void rouler(double secondes) {
    for (int i = 0; i < secondes * 100; i++) {
      ms += 10;
      b.avancer(g(), d(), ms);
      if (!bloque) x = fmin(1, fmax(0, x + b.moteur() * 0.01 / 17));
    }
  }
  bool lancer() { return b.lancer(g(), d(), ms); }
};

static void brosse() {
  { Chariot c; c.b.demarrage(true, false); VERIFIER(c.lancer()); c.rouler(40);
    VERIFIER(c.b.etat == EtatBrosse::RANGEE && c.b.passages == 1 && c.b.moteur() == 0); }
  { Chariot c; c.x = 0.5; c.b.demarrage(c.g(), c.d()); VERIFIER(!c.lancer() && c.b.moteur() == 0);            // au milieu : ne bouge pas seule
    c.b.ranger(c.g(), c.d(), c.ms); c.rouler(12); VERIFIER(c.b.etat == EtatBrosse::RANGEE && c.b.passages == 0); }
  { Chariot c; c.b.demarrage(true, false); c.lancer(); c.rouler(8); c.bloque = true; c.rouler(16.9);
    VERIFIER(c.b.moteur() == 1); c.rouler(0.3);
    VERIFIER(c.b.panne == PanneBrosse::BLOQUEE && c.b.moteur() == 0);
    VERIFIER(!c.lancer()); c.bloque = false; c.b.ranger(c.g(), c.d(), c.ms); c.rouler(20); VERIFIER(c.lancer()); }
  { Chariot c; c.b.demarrage(true, false); c.bloque = true; c.lancer(); c.rouler(3.1); VERIFIER(c.b.panne == PanneBrosse::NE_DEMARRE_PAS); }
  { Chariot c; c.b.demarrage(true, false); c.lancer(); c.rouler(2); c.droiteDebranchee = true; c.rouler(0.1);
    VERIFIER(c.b.panne == PanneBrosse::TRAJET_TROP_COURT && c.b.moteur() == 0); }
  { Chariot c; c.droiteDebranchee = true; c.b.demarrage(c.g(), c.d()); VERIFIER(!c.lancer());
    c.b.ranger(c.g(), c.d(), c.ms); VERIFIER(c.b.panne == PanneBrosse::DEUX_BUTEES); }
  { Chariot c; c.b.demarrage(true, false); c.lancer(); c.rouler(20); c.gaucheDebranchee = true; c.rouler(0.1);
    VERIFIER(c.b.etat == EtatBrosse::ALARME && c.b.passages == 0); }
  { Chariot c; c.b.demarrage(true, false); c.lancer(); c.rouler(6); c.b.arreter(); VERIFIER(c.b.panne == PanneBrosse::ARRET_DEMANDE && c.b.moteur() == 0); }
}

/** Le banc entier pendant 90 jours : le programme doit retrouver la poussière qu'on a mise, sans la connaître. */
static void campagne() {
  static Midi midi;
  BancSimule banc;
  banc.poussiereJour = 0.003;
  Suivi s;
  int passages = 0, joursValables = 0;
  double pire = 0, pirePerte = 0, sommeGain = 0, sommeFrais = 0;
  long dernier = -10;
  for (long j = 0; j < 90; j++) {
    midi.vider();
    for (int m = 0; m < 1440; m++) {
      banc.minute(m);
      const double g = eclairement(banc.iRef, BancSimule::ISC_REF);
      midi.ajouter(m, g, banc.voie);
      if (decider(s, true, j, m, g, true, true) == Avis::NETTOYER) {
        GainNettoyage n;
        const double avant = banc.salete[0];
        for (int i = 0; i < 3; i++) n.ajouterAvant(banc.voie[0].isc, banc.voie[1].isc);
        banc.brosser();
        banc.minute(m);
        for (int i = 0; i < 3; i++) n.ajouterApres(banc.voie[0].isc, banc.voie[1].isc);
        VERIFIER(proche(n.gainPct(), ((1 - banc.salete[0]) / (1 - avant) - 1) * 100, 0.6));
        VERIFIER(j != dernier);
        dernier = j;
        sommeGain += n.gainPct();
        passages++;
        apresNettoyage(s, j);
        midi.vider();
      }
      if (m == FIN_MIDI) {
        const BilanJour b = midi.bilan();
        finDeMidi(s, b, j, 3);
        if (b.valable()) {
          joursValables++;
          const double vraie = (1 - (1 - banc.salete[1]) / (1 - banc.salete[0])) * 100;
          pire = fmax(pire, std::fabs(pertePoussierePct(b, 1.02) - vraie));
          pirePerte = fmax(pirePerte, banc.salete[0] * 100);
          sommeFrais += gainPuissancePct(b, 2, 0.99);
        }
      }
    }
  }
  printf("90 jours simulés : %d jours clairs, %d nettoyages, gain moyen %.1f %%, P3 refroidi +%.1f %%\n", joursValables, passages, sommeGain / passages, sommeFrais / joursValables);
  printf("Erreur la plus grande sur la perte due à la poussière : %.2f point ; P1 jamais plus sale que %.1f %%\n", pire, pirePerte);
  VERIFIER(joursValables > 55 && joursValables < 85);
  VERIFIER(passages >= 4 && passages <= 8);
  VERIFIER(pire < 0.5);                                                          // exigence : résolution d'environ 0,5 %
  VERIFIER(pirePerte < 6);
}

int main() {
  calculs();
  gain();
  regles();
  brosse();
  campagne();
  printf("Tous les tests passent (%d vérifications).\n", nb);
}
