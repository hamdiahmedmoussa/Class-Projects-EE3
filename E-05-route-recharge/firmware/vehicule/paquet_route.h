/*
  MESSAGES RADIO (ESP-NOW) entre la piste et le véhicule.
  ⚠️ Copie IDENTIQUE dans piste/ et vehicule/ : changer les deux en même temps.
*/
#pragma once
#include <stdint.h>

#define GROUPE 1                           // le même des deux côtés ; différent si deux montages marchent dans la même salle

struct __attribute__((packed)) PaquetVehicule {         // toutes les 20 ms
  char marque[3];                          // « VEH »
  uint8_t groupe;
  uint16_t numero;                         // pour compter les paquets perdus
  float puissanceW;                        // à la sortie du pont de diodes ; NaN = capteur absent
  float energieJ;                          // reçue depuis l'allumage du véhicule
  float supercondV;                        // NaN = pas de supercondensateurs (banc avec une résistance)
  uint8_t enCourse;
};
struct __attribute__((packed)) PaquetPiste {            // toutes les 50 ms
  char marque[3];                          // « PIS »
  uint8_t groupe;
  uint8_t ordre;                           // 0 rien, 1 fin de piste, 2 arrêt d'urgence
  uint8_t consigne;                        // vitesse demandée, 0 à 100 %
};
