// Bras du robot :  g++ -std=c++17 -Wall -Wextra -o test tests/test_bras.cpp && ./test   (lancé par GitHub à chaque envoi)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include "../firmware/robot_bras/mouvement.h"

static int nb = 0;
#define VERIFIER(c) do { nb++; if (!(c)) { printf("ECHEC ligne %d : %s\n", __LINE__, #c); exit(1); } } while (0)

int main() {
  VERIFIER(lireLigne("A 90 90 90 90 20 20 20 20 20").type == TypeCommande::Angles);
  for (const char* m : {"", "A", "A 90", "A 90 90 90 90 20 20 20 20 200", "A 90 90 90 90 20 20 20 20 -5", "A 90 90 90 90 20 20 20 20 20 20", "R5", "Z"})
    VERIFIER(lireLigne(m).type == TypeCommande::Refusee);

  Bras b;
  b.demarrer();
  b.avancer(1);
  VERIFIER(b.relache && !b.arrive() && b.actuels[0] == REPOS[0]);        // rien ne bouge avant le premier ordre
  b.viser(lireLigne("A 130 90 90 90 160 20 20 20 20"));                  // pouce au-delà de sa butée : tout l'ordre est refusé
  VERIFIER(b.relache);
  b.viser(lireLigne("A 130 90 90 90 150 20 20 20 20"));
  VERIFIER(!b.arrive());
  for (int i = 0; i < 100; i++) {
    const float avant = b.actuels[0];
    b.avancer(0.01f);
    VERIFIER(b.actuels[0] - avant <= VITESSE_LENTE * 0.01f + 1e-3f);     // jamais plus vite que demandé
  }
  VERIFIER(b.actuels[0] > 109 && b.actuels[0] < 111);
  b.figer();
  for (int i = 0; i < 100; i++) b.avancer(0.01f);
  VERIFIER(b.arrive() && b.actuels[0] > 109 && b.actuels[0] < 111);
  b.vitesse = VITESSE_NORMALE;
  b.viser(lireLigne("R"));
  for (int i = 0; i < 300; i++) b.avancer(0.01f);
  VERIFIER(b.arrive() && b.actuels[0] == REPOS[0] && b.actuels[4] == REPOS[4]);

  char t[64];
  snprintf(t, sizeof(t), "$R*%02X", sommeTrame("R"));
  VERIFIER(strcmp(ouvrirTrame(t), "R") == 0);
  for (const char* m : {"", "R", "$R", "$R*", "$R*00", "$R*5", "$R*52x"}) {
    strcpy(t, m);
    VERIFIER(ouvrirTrame(t) == nullptr);
  }
  printf("Bras : tous les tests passent (%d vérifications).\n", nb);
}
