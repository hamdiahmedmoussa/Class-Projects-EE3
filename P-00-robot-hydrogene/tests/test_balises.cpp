// Gant et balises du robot :  g++ -std=c++17 -Wall -Wextra -o test tests/test_balises.cpp && ./test   (lancé par GitHub à chaque envoi)
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <random>
#include "../firmware/robot_balises/balises.h"

static int nb = 0;
#define VERIFIER(c) do { nb++; if (!(c)) { printf("ECHEC ligne %d : %s\n", __LINE__, #c); exit(1); } } while (0)

static_assert(!cleValable("00000000000000000000000000000000") && !cleValable("1234") && !cleValable("G0000000000000000000000000000001"));
static_assert(cleValable("FABC0002EEDCAA90FABC0002EEDCAA90"));

static const uint8_t VIENS[5] = {10, 90, 95, 90, 15}, OUVERTE[5] = {5, 5, 10, 5, 5}, REPOS[5] = {35, 40, 40, 45, 40}, POING[5] = {80, 95, 95, 95, 95}, INDEX[5] = {80, 5, 90, 90, 90};

static void tenir(Gestes& g, const uint8_t* d, uint32_t& t, int duree) { for (int i = 0; i < duree; i += 20) g.recevoir(d, t += 20); }

int main() {
  // Exemple du guide REYAX, avec son espace après le signe égal.
  VERIFIER(fabsf(lireDistance("+ANCHOR_RCV= DAVID123,5,HELLO,40 cm", "DAVID123") - 0.40f) < 1e-6f);
  VERIFIER(fabsf(lireDistance("+ANCHOR_RCV=GANT0001,1,G,241 cm", "GANT0001") - 2.41f) < 1e-6f);
  VERIFIER(lireDistance("+ANCHOR_RCV=GANT0001,0,,0 cm", "GANT0001") == 0);
  for (const char* m : {"", "+OK", "+ERR=3", "+ANCHOR_RCV=", "+ANCHOR_RCV=GANT", "+ANCHOR_RCV=AUTRE001,1,G,241 cm", "+ANCHOR_RCV=GANT0001,1,G", "+ANCHOR_RCV=GANT0001,1,G,",
                        "+ANCHOR_RCV=GANT0001,9,G,241 cm", "+ANCHOR_RCV=GANT0001,99,G,241 cm", "+ANCHOR_RCV=GANT0001,1,G,-5 cm", "+ANCHOR_RCV=GANT0001,1,G,99999 cm", "+ANCHOR_RCV=GANT0001,x,G,241 cm"})
    VERIFIER(isnan(lireDistance(m, "GANT0001")));

  VERIFIER(poseDeLaMain(VIENS) == Geste::Viens && poseDeLaMain(OUVERTE) == Geste::Stop);
  for (const uint8_t* d : {REPOS, POING, INDEX}) VERIFIER(poseDeLaMain(d) == Geste::Rien);
  { Gestes g; uint32_t t = 4294966000u;                                  // le compteur repasse par zéro pendant l'essai
    tenir(g, VIENS, t, 900); VERIFIER(g.numero == 0);                    // pas assez longtemps
    tenir(g, VIENS, t, 200); VERIFIER(g.numero == 1 && g.geste == Geste::Viens);
    tenir(g, VIENS, t, 5000); VERIFIER(g.numero == 1);                   // tenu longtemps : un seul appel
    tenir(g, REPOS, t, 100); tenir(g, OUVERTE, t, 260); VERIFIER(g.numero == 2 && g.geste == Geste::Stop);
    tenir(g, VIENS, t, 600); g.perdu(); tenir(g, VIENS, t, 600); VERIFIER(g.numero == 2); }   // gant perdu au milieu du geste
  { Gestes g; uint32_t t = 0; std::mt19937 h(1); uint8_t d[5];           // une heure de main qui bouge au hasard : aucun appel
    for (int i = 0; i < 180000; i++) { if (i % 10 == 0) for (uint8_t& x : d) x = h() % 101; g.recevoir(d, t += 20); }
    VERIFIER(g.geste != Geste::Viens); }

  Tour r;
  VERIFIER(r.suivante(1000) == 0 && r.suivante(1010) == -1);
  r.repondre(0, 3.2f, 1030);
  VERIFIER(r.suivante(1031) == 1 && r.lire(0, 1031) == 3.2f && isnan(r.lire(1, 1031)));
  VERIFIER(r.suivante(1100) == -1 && r.suivante(1111) == 0);             // la droite ne répond pas : on continue sans elle
  r.repondre(0, NAN, 1120);
  VERIFIER(r.suivante(1121) == -1 && isnan(r.lire(0, 1431)));            // mesure trop vieille : inconnue
  printf("Gant et balises : tous les tests passent (%d vérifications).\n", nb);
}
