// RÉGLAGES (aucun secret ici : ce fichier est publié)
#pragma once

// true = températures inventées, relais et soufflante jamais commandés (essai S0). false = vrai montage.
#define MODE_SIMULATION true

/*
  ⚠️ CONSIGNE MAXIMALE ACCEPTÉE (°C). Au-dessus de 150 : encadrant présent, obligatoirement.
  Monter par paliers, après chaque essai réussi : 150 (E4, E6) → 250 (E6) → 300 (E7) → 400 (E11).
*/
#define CONSIGNE_MAX 150

#define SIGNE_DECIMAL ','                  // Excel en français ; '.' sinon

// Thermocouples branchés : T1 cœur, T2 mi-rayon, T3 paroi, T4 haut, T5 fil, T6 air de sortie. Petite maquette (E4) : T1 et T5 seulement.
const bool UTILE[6] = {true, true, true, true, true, true};
// Étalonnage (essai E0) : vraie température = lue × gain + décalage
const float GAIN[6] = {1, 1, 1, 1, 1, 1}, DECALAGE[6] = {0, 0, 0, 0, 0, 0};
// Sondes DS18B20 : numéros affichés par la commande o. {0} = pas encore réglée.
const uint8_t SONDES[3][8] = {{0}, {0}, {0}};              // air ambiant, air d'entrée, paroi extérieure

constexpr float CAPACITE_J_K = 18350;      // sable et marmite (docs/calculs.md), à remplacer par E2 et E7
// Débit d'air mesuré avec le sac (essai E9), en L/s à 25, 50, 75 et 100 % ; 0 = pas encore étalonné
constexpr float DEBIT_LS[4] = {0, 0, 0, 0};
