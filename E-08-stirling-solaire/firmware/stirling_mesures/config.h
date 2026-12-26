// RÉGLAGES DE L'ENREGISTREUR (aucun secret ici : ce fichier est publié)
#pragma once

// true = capteurs inventés (essai S0 sur une carte seule). false = vrais capteurs.
#define MODE_SIMULATION true

#define SIGNE_DECIMAL ','                  // Excel en français ; '.' sinon
constexpr float BIELLE_M = 0.075f;         // entraxe de la bielle du piston, à mesurer sur la pièce finie
constexpr float COEF_DNI = 0;              // W/m² par mA de la mini-cellule, étalonné en E0 ; 0 = pas encore étalonné

// Sondes DS18B20 : numéros affichés par la commande o. {0} = pas encore réglée.
const uint8_t SONDES[5][8] = {{0}, {0}, {0}, {0}, {0}};    // eau entrée, eau sortie, culasse froide, air ambiant, bidon
