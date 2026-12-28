/*
  TESTS D'UN AUTOMATE DE LA VILLE (protection, verrouillages, Modbus)
  Exécutés PAR LE COMPILATEUR (static_assert) : un test raté empêche la compilation.

    xtensa-esp32-elf-g++ -std=c++17 -fsyntax-only -fconstexpr-ops-limit=4000000000 firmware/tests/test_poste_ville.cpp
*/
#include <cstdio>
#include "../automate-poste/poste_ville.h"

#define VERIFIE(c) do { if (!(c)) return __LINE__; } while (0)

/** Poste A : K1, Q1, K2, Q2. defaut : 0 aucun, 1 en Q1, 2 en Q2. */
constexpr void vivre(Poste& p, int defaut, int ms) {
  for (int t = 0; t < ms; t++) {
    const bool q1 = p.fermes[0], q2 = q1 && p.fermes[1];
    p.courants[0] = q1 * (200 + 200 * q2 + (defaut == 1 || (defaut == 2 && q2) ? 2300 : 0));
    p.courants[1] = q2 * (200 + (defaut == 2 ? 2300 : 0));
    p.tensions[0] = q1 * 11850;
    p.tensions[1] = q2 * 11700;
    etape(p);
  }
}

constexpr int testProtection() {
  Poste p;
  vivre(p, 0, 5000);
  VERIFIE(p.fermes[0] && p.fermes[1] && !p.vus[0] && p.declenchements == 0);
  vivre(p, 1, 2);
  VERIFIE(p.fermes[0]);                                               // 2 ms : peut-être un pic
  vivre(p, 1, 1);
  VERIFIE(!p.fermes[0] && p.vus[0] && !p.vus[1] && p.declenchements == 1 && !p.verrouille);
  vivre(p, 1, 499);
  VERIFIE(!p.fermes[0]);
  vivre(p, 1, 1);
  VERIFIE(p.fermes[0]);                                               // réenclenchement à 500 ms
  vivre(p, 1, 3);
  VERIFIE(!p.fermes[0] && p.verrouille && p.declenchements == 2);
  vivre(p, 0, 10000);
  VERIFIE(!p.fermes[0] && p.verrouille);                              // verrouillé : ne se referme jamais seul

  // Défaut fugitif de 200 ms : tout revient, indicateurs effacés après 2 s.
  Poste f;
  vivre(f, 2, 200);
  VERIFIE(f.vus[0] && f.vus[1]);
  vivre(f, 0, 400);
  VERIFIE(f.fermes[0] && !f.verrouille && f.vus[0]);
  vivre(f, 0, 2000);
  VERIFIE(!f.vus[0] && !f.vus[1]);
  vivre(f, 1, 3);
  VERIFIE(!f.verrouille && f.attenteMs > 0);                          // un défaut plus tard : de nouveau une seconde chance
  // C n'a pas de protection : il signale seulement.
  Poste c = posteC();
  c.fermes[0] = true;
  c.courants[0] = -2500;
  for (int i = 0; i < 1000; i++) etape(c);
  VERIFIE(c.fermes[0] && c.vus[0] && c.declenchements == 0);
  return 0;
}
static_assert(testProtection() == 0);

constexpr int testManoeuvres() {
  Poste p;
  vivre(p, 2, 1);
  VERIFIE(manoeuvrer(p, 1, false) == Refus::CourantDeDefaut);
  vivre(p, 2, 600);
  VERIFIE(p.verrouille && manoeuvrer(p, 0, true) == Refus::Verrouille);   // refermer sur le défaut (A5)
  VERIFIE(manoeuvrer(p, 1, false) == Refus::Aucun && manoeuvrer(p, 0, true) == Refus::Aucun && !p.verrouille);
  vivre(p, 2, 3000);
  VERIFIE(p.fermes[0] && !p.fermes[1]);                               // Q1 est réalimenté, Q2 reste isolé
  p.fermes[0] = false;
  p.tensions[0] = 11800;
  VERIFIE(manoeuvrer(p, 0, true) == Refus::DejaAlimente);
  // Refermer sur un défaut permanent : un seul essai, puis verrouillé.
  Poste q;
  vivre(q, 1, 600);
  manoeuvrer(q, 1, false);
  VERIFIE(manoeuvrer(q, 0, true) == Refus::Aucun);
  vivre(q, 1, 5000);
  VERIFIE(!q.fermes[0] && q.verrouille && q.declenchements == 3);
  // Ouvrir pendant l'attente annule le réenclenchement.
  Poste o;
  vivre(o, 1, 10);
  VERIFIE(o.attenteMs > 0 && manoeuvrer(o, 0, false) == Refus::Aucun);
  vivre(o, 0, 3000);
  VERIFIE(!o.fermes[0]);
  Poste c = posteC();
  c.tensions[0] = c.tensions[1] = 11700;
  VERIFIE(manoeuvrer(c, 0, true) == Refus::DeuxCotes && !c.fermes[0]);    // A4
  c.tensions[0] = 0;
  VERIFIE(manoeuvrer(c, 0, true) == Refus::Aucun && c.fermes[0]);
  return 0;
}
static_assert(testManoeuvres() == 0);

struct Echange { size_t n; uint8_t r[32]; };
constexpr Echange demander(Poste& p, uint8_t f, uint16_t a, uint16_t v, int taille = 12, uint16_t longueur = 6) {
  const uint8_t t[16] = {0x12, 0x34, 0, 0, (uint8_t)(longueur >> 8), (uint8_t)longueur, 1, f, (uint8_t)(a >> 8), (uint8_t)a, (uint8_t)(v >> 8), (uint8_t)v};
  Echange e{};
  e.n = traiterTrame(p, t, taille, e.r);
  return e;
}
constexpr bool refuse(const Echange& e, uint8_t f, uint8_t code) { return e.n == 9 && e.r[5] == 3 && e.r[7] == (f | 0x80) && e.r[8] == code && e.r[0] == 0x12; }

constexpr int testModbus() {
  Poste p;
  p.courants[0] = -350;
  p.tensions[1] = 11700;
  p.vus[1] = p.verrouille = true;
  p.declenchements = 7;
  Echange e = demander(p, 4, 0, 6);
  VERIFIE(e.n == 21 && e.r[5] == 15 && e.r[8] == 12 && (int16_t)lire16(e.r + 9) == -350 && lire16(e.r + 15) == 11700 && lire16(e.r + 17) == 0x12 && lire16(e.r + 19) == 7);
  e = demander(p, 1, 0, 2);
  VERIFIE(e.n == 10 && e.r[5] == 4 && e.r[9] == 3);
  e = demander(p, 3, 0, 2);
  VERIFIE(lire16(e.r + 9) == 1200 && lire16(e.r + 11) == 500);
  VERIFIE(refuse(demander(p, 4, 0, 7), 4, 2) && refuse(demander(p, 4, 6, 1), 4, 2) && refuse(demander(p, 4, 0, 0), 4, 3) && refuse(demander(p, 1, 0xFFFF, 1), 1, 2));
  // Réglages dangereux, écritures multiples, fonctions inconnues, organe inexistant.
  VERIFIE(refuse(demander(p, 6, 0, 10), 6, 3) && refuse(demander(p, 6, 0, 5000), 6, 3) && refuse(demander(p, 6, 1, 0), 6, 3) && refuse(demander(p, 6, 2, 1), 6, 2) && p.seuil == 1200);
  VERIFIE(refuse(demander(p, 15, 0, 2), 15, 1) && refuse(demander(p, 16, 0, 2), 16, 1) && refuse(demander(p, 8, 0, 0), 8, 1));
  VERIFIE(refuse(demander(p, 5, 3, 0xFF00), 5, 2) && refuse(demander(p, 5, 0, 1), 5, 3));
  Poste c = posteC();
  VERIFIE(refuse(demander(c, 5, 1, 0xFF00), 5, 2));
  VERIFIE(demander(p, 6, 0, 1300).n == 12 && p.seuil == 1300);
  VERIFIE(demander(p, 5, 2, 0xFF00).n == 12 && !p.vus[1]);
  VERIFIE(demander(p, 5, 1, 0).n == 12 && !p.fermes[1]);
  // Trames illisibles.
  VERIFIE(demander(p, 4, 0, 1, 12, 7).n == 0 && demander(p, 4, 0, 1, 7, 1).n == 0);
  VERIFIE(courantIna219(0x5140) == 2080 && courantIna219((uint16_t)-20000) == -2000 && tensionIna219(0x5DC0) == 12000);
  return 0;
}
static_assert(testModbus() == 0);

int main() {
  std::puts("Tous les tests passent (ils ont été exécutés pendant la compilation).");
  return 0;
}
