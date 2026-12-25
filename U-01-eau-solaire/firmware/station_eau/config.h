/*
  RÉGLAGES DE LA STATION. Pas de Wi-Fi dans ce projet, donc aucun mot de passe : ce fichier est publié.
  Les étalonnages (balances, TDS, soleil, sondes) se font au clavier et restent dans la mémoire de l'ESP32.
*/
#pragma once

// true = aucun capteur nécessaire : une journée inventée défile en 24 minutes dans le Moniteur série.
// Rien n'est écrit sur la carte SD. Mets false avec les vrais capteurs.
#define MODE_SIMULATION true

// Surface au soleil (m²) de l'appareil qui remplit chaque bouteille.
// Essai A4 (multi-étages à côté du distillateur simple) : le simple sur la balance 2, SURFACE_2_M2 = 0.25.
#define SURFACE_1_M2 0.25     // balance 1 : volet A, distillateur
#define SURFACE_2_M2 0.50     // balance 2 : volet B, caisson dessiccant

#define BOUTEILLE_PLEINE_G 1800.0f   // alarme : vider la bouteille (bouteille de 2 L)

// Signe décimal dans les fichiers CSV : ',' pour Excel en français, '.' pour Python.
#define SIGNE_DECIMAL ','
