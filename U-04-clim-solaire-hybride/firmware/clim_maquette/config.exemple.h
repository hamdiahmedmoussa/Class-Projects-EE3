/*
  RÉGLAGES DE LA MAQUETTE
  1. Copie ce fichier et renomme la copie « config.h » (dans le même dossier).
  2. Change les deux mots de passe (obligatoire : le programme refuse de compiler sinon).
  config.h n'est jamais envoyé sur GitHub (voir .gitignore).
  Les températures et les seuils de la clim sont dans froid.h (avec leurs tests).
*/
#pragma once

// true = aucun capteur nécessaire : une maquette imaginaire, une journée en 24 minutes.
// Les sorties (compresseur, relais, pompe) ne sont JAMAIS commandées dans ce mode.
#define MODE_SIMULATION true

// --- Wi-Fi existant. Laisse "" s'il n'y en a pas : l'ESP32 crée son propre réseau. ---
#define WIFI_NOM ""
#define WIFI_MOT_DE_PASSE ""
#define RESEAU_BOITIER_NOM "Clim-solaire"
#define RESEAU_BOITIER_MOT_DE_PASSE "change-moi-2026"   // 8 caractères minimum, à CHANGER

// --- Accès à la page : 10 caractères minimum, à CHANGER. ---
#define UTILISATEUR_TABLEAU "clim"
#define MOT_DE_PASSE_TABLEAU "change-moi"

// --- Mesures ---
#define SHUNT_OHMS 0.00375f               // 20 A / 75 mV
// Corrections de l'essai E1 (°C à AJOUTER à la mesure).
#define CORRECTION_PIECE 0.0f
#define CORRECTION_EXTERIEUR 0.0f
#define CORRECTION_SONDES {0, 0, 0, 0, 0} // bac, aller, retour, batterie, boîtier

// --- Charge simulée : résistance de 10 ohms sur son alimentation séparée. ---
#define RESISTANCE_OHMS 10.0f
#define RESISTANCE_VOLTS 12.2f            // tension de cette alimentation, au multimètre
#define CHARGE_SIMULEE_W 5.0f             // 10 pour l'essai E3, 0 pour l'arrêter

// --- Pompe et ventilateur, en % de la pleine vitesse. ---
#define VITESSE_POMPE 100
#define VITESSE_VENTILATEUR 100

// --- Moyenne des journées de référence E4 (kWh achetés par °C·h). 0 = pas encore mesurée. ---
#define REFERENCE_KWH_PAR_DH 0.0

// --- Fichiers CSV : ',' pour Excel en français, '.' pour Python. ---
#define SIGNE_DECIMAL ','
