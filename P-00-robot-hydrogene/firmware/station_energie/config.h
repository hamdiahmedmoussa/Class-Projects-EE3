/*
  RÉGLAGES DE LA STATION. Pas de Wi-Fi dans ce programme, donc aucun mot de passe : ce fichier est publié.
  Les seuils de sécurité de l'hydrogène sont dans hydrogene.h (avec leurs tests).
*/
#pragma once

// true = aucun capteur nécessaire : une station imaginaire, une minute simulée par seconde.
// Aucune sortie n'est commandée et rien n'est écrit sur la carte SD.
#define MODE_SIMULATION true

/*
  ⚠️ LAISSER false tant que l'essai S0 n'est pas réussi : procédure de sécurité écrite et SIGNÉE par les
  encadrants, détecteur certifié en marche, étanchéité (H0) vérifiée, seuils du fabricant recopiés dans
  hydrogene.h. Avec false, la station mesure l'énergie (essais M1, ST1, ST2) mais l'électrolyseur et la
  vanne restent coupés quoi qu'il arrive.
*/
#define HYDROGENE_AUTORISE false

// La production s'arrête seule à cette quantité ESTIMÉE (une cartouche ≈ 20 NL). Jamais plus de 120 NL sur le site.
#define QUANTITE_MAX_NL 20.0f

// Shunts (ohms) : 75 mV pour 20 A ou 50 A
#define SHUNT_SOLAIRE 0.00375f
#define SHUNT_EOLIEN 0.00375f
#define SHUNT_BATTERIE 0.0015f
#define SHUNT_ELECTROLYSEUR 0.00375f

// Signe décimal dans les fichiers CSV : ',' pour Excel en français, '.' pour Python.
#define SIGNE_DECIMAL ','
