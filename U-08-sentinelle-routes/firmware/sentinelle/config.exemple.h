/*
  RÉGLAGES DE LA SENTINELLE
  1. Copie ce fichier et renomme la copie « config.h » (dans le même dossier).
  2. Choisis le RÔLE de la carte, son numéro, et change la CLÉ (la même sur toutes les cartes).
  config.h n'est JAMAIS envoyé sur GitHub (voir .gitignore) : il contient la clé et les numéros de téléphone.
  Les seuils de détection du choc sont dans detection.h (avec leurs tests).
*/
#pragma once

#define ROLE_VEHICULE 1
#define ROLE_BORNE 2
#define ROLE_PASSERELLE 3
#define ROLE_PING 4                       // essais de portée T1 à T4
#define ROLE ROLE_VEHICULE

#define NUMERO_BOITIER 7                  // différent pour chaque carte (jamais la plaque du véhicule)
#define RANG_BORNE 1                      // bornes : nombre de sauts jusqu'à la passerelle (1, 2, 3…)

// Clé de signature : 16 à 64 caractères, à CHANGER (le programme refuse de compiler sinon).
#define CLE_SIGNATURE "change-moi-cle-de-signature"

// --- Radio. HYPOTHÈSE à confirmer auprès du régulateur de Djibouti AVANT tout essai dehors. ---
#define FREQUENCE_KHZ 868300
#define PUISSANCE_DBM 12                  // avec une antenne de 5 dBi : ≈ 16 dBm rayonnés
#define FACTEUR_ETALEMENT 10              // SF10

// --- Véhicule ---
#define MODE_OBSERVATION true             // true = détecte et note, sans JAMAIS émettre (roulages T9)

// --- Borne ---
#define DORMIR true                       // sommeil léger entre deux messages (false pour lire le Moniteur série)

// --- Passerelle ---
#define SMS_REELS false                   // false = le SMS est seulement écrit dans le Moniteur série
#define MENTION_ESSAI "ESSAI - "          // au début de chaque SMS pendant tout le projet
// UNIQUEMENT des téléphones de test de l'équipe, jamais les vrais secours. Format international.
#define DESTINATAIRES {"+25300000000"}

// --- Essais de portée ---
#define PING_EMETTEUR false               // true sur la carte qui émet, false sur celle qui écoute
