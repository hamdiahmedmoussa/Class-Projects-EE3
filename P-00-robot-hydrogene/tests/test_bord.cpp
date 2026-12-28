// Énergie à bord du robot :  g++ -std=c++17 -Wall -Wextra -o test tests/test_bord.cpp && ./test   (lancé par GitHub à chaque envoi)
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <random>
#include "../firmware/robot_energie/bord.h"

static long nb = 0;
#define VERIFIER(c) do { nb++; if (!(c)) { printf("ECHEC ligne %d : %s\n", __LINE__, #c); exit(1); } } while (0)
const int N = 20;

static Mesures normales() {
  Mesures m;
  m.arretUrgenceRelache = true;
  m.mq8 = 0.5f; m.pression = 0.4f; m.pileC = 40; m.cartoucheC = 30; m.pileV = 18; m.pileA = 2;
  return m;
}
static void secondes(Bord& b, const Mesures& m, int s, bool autorise = true) { while (s--) etapeBord(b, m, autorise, N); }

static Bord enMarche() {
  Bord b;
  const Mesures m = normales();
  VERIFIER(nouveauxLitres(b, 80));
  secondes(b, m, 300);
  bouton(b, m);
  secondes(b, m, 1 + VENTILATION_S);
  VERIFIER(b.etat == Etat::Demarrage && vanneOuverte(b) && !relaisFerme(b));
  secondes(b, m, 1);
  VERIFIER(b.etat == Etat::Pile && relaisFerme(b));
  return b;
}

static void anomalies() {
  Mesures cas[11];
  for (Mesures& m : cas) m = normales();
  cas[0].arretUrgenceRelache = false; cas[1].mq8 = ABSENT; cas[2].mq8 = 0.95f; cas[3].pression = ABSENT; cas[4].pression = 1.0f; cas[5].pileC = 66;
  cas[6].pileC = ABSENT; cas[7].cartoucheC = 46; cas[8].cartoucheC = ABSENT; cas[9].pileV = ABSENT; cas[10].pileA = ABSENT;
  for (const Mesures& mauvais : cas) {
    Bord b = enMarche();
    secondes(b, mauvais, 1);                                             // une seule seconde
    VERIFIER(b.etat == Etat::Alarme && !vanneOuverte(b) && !relaisFerme(b) && ventiler(b) && !b.arme);
    bouton(b, mauvais);
    VERIFIER(b.etat == Etat::Alarme);                                    // la cause est encore là
    secondes(b, normales(), 60);
    VERIFIER(b.etat == Etat::Alarme);                                    // jamais levée toute seule
    demanderPi(b, true);
    bouton(b, normales());
    secondes(b, normales(), 60);
    VERIFIER(b.etat == Etat::Arret);                                     // lever l'alarme ne relance rien
  }
}

static void demarrages() {
  const Mesures m = normales();
  { Bord b; b.litres = 20; bouton(b, m); secondes(b, m, 1000, false); VERIFIER(b.etat == Etat::Arret && b.refus == Refus::Interdit); }
  { Bord b; b.litres = 20; secondes(b, m, 400); demanderPi(b, true); secondes(b, m, 60); VERIFIER(b.etat == Etat::Arret && !b.demande); }
  { Bord b; b.litres = 20; bouton(b, m); secondes(b, m, 1000); VERIFIER(b.etat == Etat::Arret && b.refus == Refus::Chauffe && !b.arme); }
  { Bord b; secondes(b, m, 400); bouton(b, m); secondes(b, m, 60); VERIFIER(b.etat == Etat::Arret && b.refus == Refus::CartouchesVides); }
  { Bord b; b.litres = 20; secondes(b, m, 400); bouton(b, m); Mesures vide = m; vide.pileV = 2; secondes(b, vide, 60); VERIFIER(b.cause == Cause::PasDeDemarrage); }
}

static void marche() {
  const Mesures m = normales();
  { Bord b = enMarche(); demanderPi(b, false); secondes(b, m, 1); VERIFIER(b.etat == Etat::Fermeture && !vanneOuverte(b));       // échange de cartouche
    VERIFIER(!nouveauxLitres(b, 80)); secondes(b, m, 40); VERIFIER(b.etat == Etat::Arret && b.arme && nouveauxLitres(b, 60));
    demanderPi(b, true); for (int i = 0; i < 5; i++) { demanderPi(b, true); secondes(b, m, 4); } VERIFIER(b.etat == Etat::Pile);
    secondes(b, m, SILENCE_PI_S + 2); VERIFIER(b.etat == Etat::Fermeture); }                                                    // Raspberry Pi muet
  { Bord b = enMarche(); bouton(b, m); secondes(b, m, 1); VERIFIER(b.etat == Etat::Fermeture && !b.arme); }
  { Bord b = enMarche(); Mesures f = m; f.pileV = 8; secondes(b, f, 2); VERIFIER(b.etat == Etat::Pile); secondes(b, f, 1); VERIFIER(b.etat == Etat::Fermeture && b.refus == Refus::PileFatiguee); }
  { Bord b = enMarche(); b.litres = 0.001f; secondes(b, m, 3); VERIFIER(b.etat == Etat::Fermeture && b.litres == 0); }
  { Bord b = enMarche(); b.litres = 1e6; secondes(b, m, SESSION_MAX_S + 1); VERIFIER(!vanneOuverte(b)); }
  { Bord b; VERIFIER(!nouveauxLitres(b, 81) && !nouveauxLitres(b, -1) && !nouveauxLitres(b, ABSENT)); }
}

/** Un million de secondes au hasard : capteurs, boutons et demandes n'importe comment. La vanne ne s'ouvre jamais quand il ne faut pas. */
static void hasard() {
  std::mt19937 g(1);
  auto une = [&](int sur) { return g() % sur == 0; };
  Bord b;
  long ouvert = 0;
  for (long t = 0; t < 1000000; t++) {
    Mesures m = normales();
    if (une(900)) m.arretUrgenceRelache = false;
    if (une(900)) m.mq8 = une(2) ? ABSENT : 3;
    if (une(900)) m.pression = une(2) ? ABSENT : 5;
    if (une(900)) m.pileC = une(2) ? ABSENT : 90;
    if (une(900)) m.pileV = une(2) ? ABSENT : 1;
    if (une(60)) bouton(b, m);
    if (une(8)) demanderPi(b, !une(6));
    if (une(50)) nouveauxLitres(b, (float)(g() % 90));
    if (une(20000)) b = Bord();                                          // coupure de courant
    const bool arme = b.arme;
    etapeBord(b, m, true, N);
    if (vanneOuverte(b)) {
      ouvert++;
      VERIFIER(arme && chercherCause(b, m) == Cause::Aucune && b.allumageS > CHAUFFE_MQ8_S && ventiler(b));
    }
    if (relaisFerme(b)) VERIFIER(vanneOuverte(b));
  }
  VERIFIER(ouvert > 10000);                                              // le test a bien visité la marche normale
}

static void energie() {
  // docs/calculs.md : 27,8 W dans la pile à 0,65 V par cellule = 20 NL/h environ, purges comprises.
  const float a = 27.8f / (N * 0.65f);
  VERIFIER(std::fabs(nlParSeconde(a, N) * 3600 - 19.7f) < 0.3f && nlParSeconde(-1, N) == 0);
  VERIFIER(std::fabs(energieRestante(20, 0, 10) - 25) < 0.01f && std::fabs(energieRestante(0, 20, 10) - 25.6f) < 0.01f);
  Tampon t;
  for (int s = 0; s < 3600; s++) t.etape(12.8f, -1, 10);
  VERIFIER(std::fabs(t.soc - 40) < 0.05f && !t.sur);
  for (int s = 0; s < 600; s++) t.etape(13.55f, 0.1f, 10);
  VERIFIER(t.soc == 90 && t.sur);
  t.etape(ABSENT, 1, 10);
  VERIFIER(t.soc == 90);

  Hacheur h;
  VERIFIER(!h.etape(14.7f, 10) && h.etape(14.8f, 10) && h.etape(14.5f, 10) && !h.etape(14.4f, 10) && !h.etape(ABSENT, 10));
  h = Hacheur();
  int ms = 0;
  while (h.etape(15, 10)) ms += 10;
  VERIFIER(ms > 19000 && ms <= 20000 && !h.etape(15, 10));               // repos forcé
  for (int i = 0; i < 2100; i++) h.etape(14, 10);
  VERIFIER(h.etape(15, 10));
}

static void trames() {
  char t[40];
  snprintf(t, sizeof(t), "$P,1*%02X", sommeTrame("P,1"));
  VERIFIER(trameJuste(t));
  t[3] = '0';
  VERIFIER(!trameJuste(t));
  for (const char* m : {"", "$", "$P,1", "$P,1*", "$P,1*4", "P,1*4D", "$P,1*ZZ"}) VERIFIER(!trameJuste(m));
}

int main() {
  anomalies();
  demarrages();
  marche();
  hasard();
  energie();
  trames();
  printf("Énergie à bord : tous les tests passent (%ld vérifications).\n", nb);
}
