/*
  RÉGLAGES DU RÉSERVOIR
  1. Copie ce fichier et renomme la copie « config.h » (dans le même dossier).
  2. Change les deux mots de passe (obligatoire : le programme refuse de compiler sinon).
  config.h n'est jamais envoyé sur GitHub (voir .gitignore).
*/
#pragma once

// --- Simulation : true = aucun capteur nécessaire, un réservoir imaginaire tourne dans l'ESP32
//     (1 journée = 24 minutes). Le relais n'est JAMAIS commandé dans ce mode. Mets false avec le vrai montage. ---
#define MODE_SIMULATION true

// --- Wi-Fi existant sur le site. Laisse "" s'il n'y en a pas : l'ESP32 crée son propre réseau. ---
#define WIFI_NOM ""
#define WIFI_MOT_DE_PASSE ""
#define RESEAU_BOITIER_NOM "Reservoir"
#define RESEAU_BOITIER_MOT_DE_PASSE "change-moi-2026"   // 8 caractères minimum, à CHANGER

// --- Accès à la page : 10 caractères minimum, à CHANGER. ---
#define UTILISATEUR_TABLEAU "reservoir"
#define MOT_DE_PASSE_TABLEAU "change-moi"

// --- Réservoir (à mesurer : essai E10). Hauteur d'eau (cm) → litres, hauteurs croissantes. ---
#define CAPACITE_L 200.0f
#define HAUTEUR_CAPTEUR_CM 101.0f        // du fond du réservoir à la sonde (≥ 25 cm au-dessus du niveau maximal)
#define TABLE_ETALONNAGE { {0, 0}, {75.7f, 200} }   // cylindre Ø 0,58 m : ESTIMATION, à remplacer après E10

// --- Débitmètres (essai E2) : impulsions par litre. ---
#define IMPULSIONS_PAR_LITRE_1 450.0
#define IMPULSIONS_PAR_LITRE_2 450.0

// --- Mesure électrique : shunt externe 10 A / 75 mV = 0,0075 ohm. ---
#define SHUNT_OHMS 0.0075f

// --- Pompe : ESTIMATIONS à régler pendant E4. ---
#define TENSION_DEMARRAGE_V 17.0f        // panneau à vide : au-dessus, on essaie de démarrer
#define PUISSANCE_MIN_W 12.0f
#define DEBIT_MIN_LMIN 1.0f
#define NIVEAU_ARRET_PCT 90.0f
#define NIVEAU_REPRISE_PCT 80.0f

// --- Fuites : à régler pendant E6 (calculs.md §10). ---
#define SEUIL_FUITE_L 4.0f
#define SEUIL_RUPTURE_L 20.0f

// --- Fichiers CSV : ',' pour Excel en français, '.' pour Python. ---
#define SIGNE_DECIMAL ','

#define BATTERIE_BASSE_V 12.4f           // LiFePO4 : presque vide (à vérifier sur la fiche de la batterie)
