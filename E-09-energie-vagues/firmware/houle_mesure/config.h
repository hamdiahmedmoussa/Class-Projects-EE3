// RÉGLAGES (aucun secret ici : ce fichier est publié)
#pragma once

// true = capteurs et moteur inventés (essai S0 sur une carte seule). false = vrai montage.
#define MODE_SIMULATION true

// true = capteur laser VL53L1X de position du flotteur : installer d'abord la bibliothèque « VL53L1X » de Pololu.
#define AVEC_VL53L1X false

#define SIGNE_DECIMAL ','                  // Excel en français ; '.' sinon
constexpr float SHUNT_OHM = 0.1f;          // INA226 : lire la valeur sur le module (R100 = 0,1)
constexpr float TEMPERATURE_AIR = 30;      // pour la vitesse du son : 1 °C d'erreur = 0,2 %
constexpr float FREQUENCE_PLEINE = 1.1f;   // tours par seconde de la manivelle à 100 % : à mesurer en E2
constexpr float HX711_PAR_N = 21000;       // points par newton : étalonner avec une masse connue (commande e)
