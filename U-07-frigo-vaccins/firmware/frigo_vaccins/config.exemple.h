/*
  RÉGLAGES DU RÉFRIGÉRATEUR
  1. Copie ce fichier et renomme la copie « config.h » (dans le même dossier).
  2. Change les deux mots de passe (obligatoire : le programme refuse de compiler sinon).
  config.h n'est jamais envoyé sur GitHub (voir .gitignore).
  Les seuils (compresseur, alarmes) sont dans froid.h, avec leurs tests.
*/
#pragma once

// true = aucun capteur nécessaire : un réfrigérateur imaginaire, une journée en 24 minutes.
// Le relais n'est jamais commandé et l'ESP32 ne dort pas.
#define MODE_SIMULATION true

// --- Wi-Fi existant. Laisse "" s'il n'y en a pas : l'ESP32 crée son propre réseau (le jour seulement). ---
#define WIFI_NOM ""
#define WIFI_MOT_DE_PASSE ""
#define RESEAU_BOITIER_NOM "Frigo-vaccins"
#define RESEAU_BOITIER_MOT_DE_PASSE "change-moi-2026"   // 8 caractères minimum, à CHANGER

// --- Accès à la page : 10 caractères minimum, à CHANGER. ---
#define UTILISATEUR_TABLEAU "frigo"
#define MOT_DE_PASSE_TABLEAU "change-moi"

// --- Corrections de l'essai E1 (°C à AJOUTER à la mesure). ---
#define CORRECTION_TMP {0.0f, 0.0f}                     // compartiment haut (0x48), bas (0x49)
#define CORRECTION_SONDES {0, 0, 0, 0, 0, 0, 0}         // produit, limite, fond, haut du bain, coffre, extérieur, boîtier

#define SHUNT_OHMS 0.015f                               // INA228, carte Adafruit
#define RELAIS_ACTIF_HAUT true                          // false si le module relais s'active à l'état BAS (à vérifier !)

// --- Fichiers CSV : ',' pour Excel en français, '.' pour Python. ---
#define SIGNE_DECIMAL ','
