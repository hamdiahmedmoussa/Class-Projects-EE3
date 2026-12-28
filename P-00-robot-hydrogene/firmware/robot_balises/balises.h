/*
  LE GANT VU PAR LE ROBOT (logique pure, testée dans tests/test_balises.cpp)
    - reconnaître les gestes « viens » et « stop » dans la flexion des 5 doigts ;
    - lire les réponses des modules UWB RYUW122 ;
    - interroger les deux balises l'une après l'autre.
*/
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// --- Vérifications de config.h, faites par le compilateur ---
constexpr bool cleValable(const char* c) {
  int n = 0;
  bool toutZero = true;
  for (; c[n]; n++) {
    if (!((c[n] >= '0' && c[n] <= '9') || (c[n] >= 'A' && c[n] <= 'F'))) return false;
    if (c[n] != '0') toutZero = false;
  }
  return n == 32 && !toutZero;
}
constexpr int longueur(const char* c) { int n = 0; while (c[n]) n++; return n; }

// Même structure que dans E-02 (firmware/gant_esp_now) : les changer ensemble.
const int NB_DOIGTS = 5;
struct __attribute__((packed)) PaquetGant {
  uint8_t magique[2];              // 'G', 'T'
  uint8_t groupe;
  uint8_t numero;
  uint8_t doigt[NB_DOIGTS];        // flexion en %, du pouce à l'auriculaire
};

// ------------------------------------------------------------------ Gestes
enum class Geste : uint8_t { Rien, Viens, Stop };
const uint8_t TENDU = 30, PLIE = 65, GRAND_OUVERT = 20;    // %
const uint32_t TENIR_VIENS_MS = 1000, TENIR_STOP_MS = 200; // appeler demande une seconde ; arrêter, presque rien

/** Pouce et auriculaire tendus, les trois autres pliés : un geste qu'on ne fait pas par hasard. */
inline Geste poseDeLaMain(const uint8_t* d) {
  if (d[0] <= TENDU && d[4] <= TENDU && d[1] >= PLIE && d[2] >= PLIE && d[3] >= PLIE) return Geste::Viens;
  for (int i = 0; i < NB_DOIGTS; i++) if (d[i] > GRAND_OUVERT) return Geste::Rien;
  return Geste::Stop;
}

struct Gestes {
  Geste geste = Geste::Rien;       // le dernier geste confirmé
  uint32_t numero = 0;             // augmente à chaque geste confirmé
  Geste pose = Geste::Rien;
  uint32_t depuis = 0;
  bool compte = false;             // il faut quitter la pose avant de recommencer
  void recevoir(const uint8_t* doigts, uint32_t ms) {
    const Geste p = poseDeLaMain(doigts);
    if (p != pose) { pose = p; depuis = ms; compte = false; }
    if (p == Geste::Rien || compte || ms - depuis < (p == Geste::Viens ? TENIR_VIENS_MS : TENIR_STOP_MS)) return;
    compte = true;
    geste = p;
    numero++;
  }
  /** Gant muet : une pose à moitié tenue ne doit pas se terminer toute seule. */
  void perdu() { pose = Geste::Rien; compte = false; }
};

// ------------------------------------------------------------------ Réponse d'une balise : +ANCHOR_RCV=GANT0001,1,G,241 cm
/** Distance en mètres, ou NAN si la ligne n'est pas une réponse du bon gant. */
inline float lireDistance(const char* ligne, const char* adresse) {
  const char* p = strstr(ligne, "+ANCHOR_RCV=");
  if (!p) return NAN;
  p += 12;
  while (*p == ' ') p++;
  if (strncmp(p, adresse, 8) != 0 || p[8] != ',') return NAN;
  char* fin;
  const long n = strtol(p + 9, &fin, 10);                  // longueur des données, 0 à 12
  if (fin == p + 9 || *fin != ',' || n < 0 || n > 12 || (long)strlen(fin + 1) < n + 2 || fin[1 + n] != ',') return NAN;
  p = fin + 1 + n + 1;
  const long cm = strtol(p, &fin, 10);
  if (fin == p || cm < 0 || cm > 5000) return NAN;
  return cm / 100.0f;
}

// ------------------------------------------------------------------ À qui le tour ?
/** Les deux balises parlent au même gant : jamais en même temps. */
struct Tour {
  int balise = 1;                  // 0 gauche, 1 droite
  bool attend = false;
  uint32_t depuis = 0;
  float distance[2] = {NAN, NAN};
  uint32_t recue[2] = {0, 0};
  static const uint32_t DELAI_MS = 80, PERIME_MS = 400;

  /** Rend la balise à interroger maintenant, ou -1. */
  int suivante(uint32_t ms) {
    if (attend && ms - depuis < DELAI_MS) return -1;       // pas de réponse après 80 ms : on passe à l'autre
    balise = 1 - balise;
    attend = true;
    depuis = ms;
    return balise;
  }
  void repondre(int b, float d, uint32_t ms) {
    if (isnan(d)) return;
    distance[b] = d;
    recue[b] = ms;
    if (b == balise) attend = false;
  }
  float lire(int b, uint32_t ms) const { return ms - recue[b] <= PERIME_MS ? distance[b] : NAN; }
};

inline uint8_t sommeTrame(const char* t) {
  uint8_t s = 0;
  for (; *t && *t != '*'; t++) s ^= (uint8_t)*t;
  return s;
}
