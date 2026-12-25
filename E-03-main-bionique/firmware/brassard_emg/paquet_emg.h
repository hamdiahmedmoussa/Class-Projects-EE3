/*
  MESSAGES RADIO (ESP-NOW) entre le brassard et la main.
  ⚠️ Copie IDENTIQUE dans brassard_emg/ et main_bionique/ : changer les deux en même temps.
*/
#pragma once
#include <stdint.h>

#define GROUPE 1                           // le même des deux côtés ; différent si deux équipes travaillent dans la même salle

struct __attribute__((packed)) PaquetEMG {              // toutes les 50 ms
  char marque[3];                          // « EMG »
  uint8_t groupe;
  uint16_t numero;                         // pour compter les paquets perdus
  uint8_t geste;                           // 0 repos, 1 ouvrir, 2 fermer, 3 pince, 4 pointer
  uint8_t intensite;                       // 0 à 100 %
  uint8_t qualite;                         // bits 0 à 2 : contact douteux ; bit 3 : saturation ; bit 4 : pas calibré
  uint16_t delaiMs;                        // début de contraction → décision (essai E11), 0 = rien de nouveau
};
struct __attribute__((packed)) PaquetApprentissage {    // en plus, en mode apprentissage
  char marque[3];                          // « APP »
  uint8_t groupe;
  uint16_t numero;
  uint8_t qualite;
  float v[12];                             // MAV, WL, ZC, SSC de chaque canal
  float rms[3];
};
