// RÉGLAGES DU BANC (aucun secret ici : ce fichier est publié)
#pragma once

// true = moteur et frein jamais commandés : le volant est simulé (essai S0). false = vrai banc.
#define MODE_SIMULATION true

/*
  ⚠️ PHASE D'ESSAI : ne passer à la suivante qu'après l'essai réussi ET avec l'accord de l'encadrant. À noter dans le journal.
    1 = E1, moteur seul, SANS disque : 1 000 tr/min
    2 = E3, disque sous carter fermé : 1 500 tr/min
    3 = E4 et suivants              : 3 000 tr/min
*/
#define PHASE 1

#define SIGNE_DECIMAL ','                  // Excel en français ; '.' sinon
constexpr float J_VOLANT = 0.0247f;        // kg·m², à remplacer par la valeur mesurée en E0
constexpr float SEUIL_VIBRATION_G = 0.5f;  // valeur efficace ; à fixer après l'essai E3
constexpr bool EN_ACTIF_HAUT = true;       // ligne EN du ZS-X11H : à vérifier en E1
constexpr bool RECHARGE_AU_RETOUR = false; // réseau revenu après une coupure : true = relancer le volant, false = freiner

// Tension au multimètre ÷ tension affichée
constexpr float ETALON_ALIM = 1.000f, ETALON_BUS = 1.000f;
constexpr float SHUNT_BUS_OHM = 0.010f;    // INA226 : lire la valeur sur le module (R010 = 0,010 ; R002 = 0,002)

// Sondes DS18B20 : numéros affichés par la commande o. {0} = pas encore réglée.
const uint8_t SONDES[3][8] = {{0}, {0}, {0}};              // roulement bas, roulement haut, moteur
