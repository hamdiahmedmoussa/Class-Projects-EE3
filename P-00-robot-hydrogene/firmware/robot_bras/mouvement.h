/*
  LE MOUVEMENT DU BRAS (logique pure, testée dans tests/test_bras.cpp)
  Ajouts par rapport à E-02 : vitesse réglable (lente près d'une cartouche), « arrivé » vérifiable par le Raspberry Pi, arrêt sur place.
*/
#pragma once
#include "protocole.h"

const float VITESSE_NORMALE = 90, VITESSE_LENTE = 20;      // degrés par seconde

struct Bras {
  float actuels[NB_SERVOS] = {};
  int cibles[NB_SERVOS] = {};
  float vitesse = VITESSE_LENTE;                           // toujours lent au démarrage
  bool relache = true;                                     // servos sans signal : ils ne forcent pas

  void demarrer() { for (int i = 0; i < NB_SERVOS; i++) { cibles[i] = REPOS[i]; actuels[i] = REPOS[i]; } }

  void viser(const Commande& c) {
    if (c.type == TypeCommande::Refusee) return;           // un ordre abîmé ne fait rien bouger
    for (int i = 0; i < NB_SERVOS; i++) cibles[i] = c.type == TypeCommande::Angles ? c.angles[i] : REPOS[i];
    relache = false;
  }
  /** Reste exactement où il est : la main ne lâche pas ce qu'elle tient. */
  void figer() { for (int i = 0; i < NB_SERVOS; i++) cibles[i] = (int)(actuels[i] + 0.5f); }

  void avancer(float dt) {
    if (relache) return;
    const float pas = vitesse * dt;
    for (int i = 0; i < NB_SERVOS; i++) {
      const float e = cibles[i] - actuels[i];
      actuels[i] += e > pas ? pas : e < -pas ? -pas : e;
    }
  }
  bool arrive() const {
    for (int i = 0; i < NB_SERVOS; i++) if (actuels[i] != cibles[i]) return false;
    return !relache;
  }
};

// Trames avec le Raspberry Pi : $...*HH, HH = OU exclusif, comme les roues et l'énergie.
inline unsigned char sommeTrame(const char* t) {
  unsigned char s = 0;
  for (; *t && *t != '*'; t++) s ^= (unsigned char)*t;
  return s;
}
/** Vérifie $contenu*HH et enlève l'enveloppe. Rend le contenu, ou nullptr. Modifie la ligne. */
inline const char* ouvrirTrame(char* ligne) {
  if (*ligne != '$') return nullptr;
  char* e = ligne + 1;
  while (*e && *e != '*') e++;
  if (*e != '*' || !isxdigit((unsigned char)e[1]) || !isxdigit((unsigned char)e[2]) || e[3]) return nullptr;
  if (strtol(e + 1, nullptr, 16) != sommeTrame(ligne + 1)) return nullptr;
  *e = '\0';
  return ligne + 1;
}
