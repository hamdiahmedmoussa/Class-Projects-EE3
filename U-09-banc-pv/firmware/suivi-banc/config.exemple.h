/*
  RÉGLAGES DU BANC SOLAIRE COMPLET (4 panneaux, cellule de référence, brosse, carte SD)
  1. Copie ce fichier et renomme la copie « config.h » (dans le même dossier).
  2. Change les deux mots de passe : sinon le programme refuse de compiler.
  config.h n'est jamais envoyé sur GitHub.
*/
#pragma once

// true = ESP32 seul, sans aucun branchement : une journée passe en 72 secondes. false = le vrai banc.
#define MODE_SIMULATION true

// --- Wi-Fi ---
#define WIFI_NOM "nom-de-ton-wifi"
#define WIFI_MOT_DE_PASSE "mot-de-passe-du-wifi"
#define RESEAU_BOITIER_NOM "Banc-Solaire"
#define RESEAU_BOITIER_MOT_DE_PASSE "change-moi-2026"

// --- Étalonnage : à remplir après les essais E6 et E8 (docs/essais.md) ---
#define ISC_REF_STC 0.33                 // courant de la cellule de référence à 1000 W/m² (A), lu sur son étiquette
#define FACTEURS_ISC {1.0, 1.0, 1.0, 1.0}         // k de P1, P2, P3, P4 (Isc de Pi ÷ Isc de P1, panneaux propres)
#define FACTEURS_PUISSANCE {1.0, 1.0, 1.0, 1.0}   // kP de P1, P2, P3, P4 (même chose avec la puissance)
#define PUISSANCES_NOMINALES {20.0, 20.0, 20.0, 20.0}   // étiquettes (W)
#define SHUNT_OHMS 0.1                   // résistance de mesure des modules INA219

// Adresses des 4 sondes DS18B20, dans l'ordre P1 à P4. Le programme affiche au démarrage celles qu'il trouve :
// chauffer une sonde avec la main pour savoir laquelle est laquelle, puis recopier.
#define SONDES {{0}, {0}, {0}, {0}}      // exemple d'une sonde : {0x28, 0xFF, 0x64, 0x1E, 0x15, 0x16, 0x03, 0x2A}

// --- La brosse ---
// À laisser sur false tant que les essais E11 et E12 ne sont pas réussis. Le bouton et la page marchent quand même.
#define NETTOYAGE_AUTOMATIQUE false      // (toujours actif en simulation)
#define SEUIL_NETTOYAGE_PCT 3.0          // perte de P1 qui déclenche le nettoyage, deux jours clairs de suite

// --- Branchements (README, section 8) ---
#define BROCHE_SONDES 4
#define BROCHES_ISC {13, 14, 16, 17}     // grilles des MOSFET de P1 à P4
#define BROCHE_MOTEUR_1 25               // DRV8871 IN1 : vers la droite
#define BROCHE_MOTEUR_2 26               // DRV8871 IN2 : vers la gauche
#define BROCHE_BUTEE_GAUCHE 34           // contact normalement fermé vers la masse, rappel externe 10 kΩ
#define BROCHE_BUTEE_DROITE 35
#define BROCHE_BOUTON 27                 // appui : nettoyer, ou ranger la brosse, ou l'arrêter
#define BROCHE_LED 2
#define BROCHE_SD 5

// --- Accès au tableau de bord : OBLIGATOIRE. 10 caractères minimum. ---
#define UTILISATEUR_TABLEAU "banc-pv"
#define MOT_DE_PASSE_TABLEAU "change-moi"
