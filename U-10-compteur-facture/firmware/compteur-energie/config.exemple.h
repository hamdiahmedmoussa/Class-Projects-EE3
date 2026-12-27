/*
  RÉGLAGES DU COMPTEUR
  1. Copie ce fichier et renomme la copie « config.h » (dans le même dossier).
  2. Mets-y le nom et le mot de passe de ton Wi-Fi.
  config.h n'est jamais envoyé sur GitHub (voir .gitignore) : ton mot de passe reste chez toi.
*/
#pragma once

// --- Wi-Fi de la maison. Si la connexion échoue, le compteur crée son propre réseau (voir README). ---
#define WIFI_NOM "nom-de-ton-wifi"
#define WIFI_MOT_DE_PASSE "mot-de-passe-du-wifi"

// --- Simulation : true = pas besoin de pince, l'ESP32 invente une maison (clim, chauffe-eau, réfrigérateur),
//     1 minute par seconde. Rien n'est enregistré. Mets false avec la vraie pince. ---
#define MODE_SIMULATION true

// --- Mesure ---
#define BROCHE_PINCE 34          // entrée analogique (GPIO34 : entrée seule, idéale pour mesurer)
#define AMPERE_PAR_VOLT 30.0     // SCT-013-030 : 1 V en sortie = 30 A dans le câble
#define CALIBRATION 1.0          // à ajuster en comparant avec une pince multimètre (voir README)
#define SEUIL_BRUIT_A 0.08       // en dessous, on affiche 0 A
#define TENSION_SECTEUR 220.0    // V : utilisée tant que la tension n'est pas mesurée
#define FACTEUR_SUPPOSE 1.0      // facteur de puissance supposé sans mesure de tension (1.0 = surestime une clim)

// --- Tension (version 2) : adaptateur 9 V ALTERNATIF + diviseur 220 k / 10 k ---
#define AVEC_TENSION false       // true quand l'adaptateur est branché
#define BROCHE_TENSION 35
#define VOLT_PAR_VOLT 420.0      // tension de la prise (multimètre) ÷ tension lue : essai T6
#define RETARD_US 0              // essai T7 : à ajuster pour lire un facteur de 1,00 sur une bouilloire

// --- Reconnaissance des appareils et signaux ---
#define SEUIL_SAUT_W 60          // un changement plus petit est ignoré
#define BROCHE_LED 2
#define BROCHE_BUZZER 25         // en option, par un transistor

// --- Réseau créé par le compteur quand le Wi-Fi de la maison est introuvable (8 caractères minimum, à CHANGER : obligatoire). ---
#define RESEAU_BOITIER_NOM "Compteur-Energie"
#define RESEAU_BOITIER_MOT_DE_PASSE "change-moi-2026"

// --- Accès au tableau de bord : OBLIGATOIRE. Le programme REFUSE de compiler avec les valeurs
//     d'exemple ci-dessous (elles sont publiques sur GitHub). 10 caractères minimum. ---
#define UTILISATEUR_TABLEAU "utilisateur"
#define MOT_DE_PASSE_TABLEAU "change-moi"
