/*
  RÉGLAGES DE L'ÉNERGIE À BORD DU ROBOT. Pas de Wi-Fi dans ce programme, donc aucun mot de passe : ce fichier est publié.
*/
#pragma once

// true : carte seule, rien n'est commandé, le robot et sa pile sont inventés.
#define MODE_SIMULATION true

// Reste à false tant que l'essai S0 (procédure de sécurité signée) n'est pas réussi, et sans encadrant présent.
// La vanne et le relais de la pile restent alors coupés ; les mesures et le hacheur de freinage marchent.
#define HYDROGENE_AUTORISE false

// --- La pile : à lire sur sa fiche ---
const int NB_CELLULES = 20;                    // cellules en série
const float SHUNT_FORT = 0.075f / 50;          // ohms : shunt 75 mV / 50 A (batterie, traction)
const float SHUNT_MOYEN = 0.075f / 20;         // ohms : shunt 75 mV / 20 A (pile, DC-DC, bras)
const float CAPACITE_AH = 10;                  // batterie tampon LiFePO4 12,8 V

// Adresses des 2 sondes DS18B20 : pile, cartouches. Le programme affiche au démarrage celles qu'il trouve.
const uint8_t SONDES[2][8] = {{0}, {0}};
