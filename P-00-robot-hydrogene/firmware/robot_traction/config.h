/*
  RÉGLAGES DES ROUES DU ROBOT. Pas de Wi-Fi dans ce programme, donc aucun mot de passe : ce fichier est publié.
  Les limites de sécurité (0,5 m/s, arrêts, distances) sont dans traction.h, avec leurs tests.
*/
#pragma once
#include "traction.h"

// true = robot imaginaire sur une carte ESP32 seule : les moteurs ne sont JAMAIS commandés.
#define MODE_SIMULATION true

// Mettre true après avoir mesuré IMPULSIONS_PAR_TOUR (commande c, roue tournée à la main). Avec false, le robot refuse d'armer.
#define ETALONNAGE_FAIT false

// false = capteur pas encore monté : le robot roule quand même, mais à 0,2 m/s au maximum.
#define AVEC_LASERS true
#define AVEC_BNO085 true

constexpr float IMPULSIONS_PAR_TOUR = 2640;   // EXEMPLE, à mesurer : impulsions comptées pour un tour de ROUE
constexpr float DIAMETRE_ROUE = 0.150f;       // m : à corriger avec une ligne droite de 5 m mesurée au mètre
constexpr float VOIE = 0.45f;                 // m : écart entre les deux roues motrices
constexpr float VITESSE_PLEINE = 0.785f;      // m/s à 100 %, roues en l'air (100 tr/min avec des roues de 150 mm)

// ⚠️ Garder 0.2f jusqu'à ce que l'essai AU (arrêt d'urgence) soit réussi. Ensuite 0.5f au maximum.
constexpr float VITESSE_MAX = 0.2f;

// Si une roue tourne à l'envers ou compte à l'envers : mettre true (essai roues en l'air).
constexpr bool MOTEUR_G_INVERSE = false, MOTEUR_D_INVERSE = false;
constexpr bool CODEUR_G_INVERSE = false, CODEUR_D_INVERSE = false;
constexpr float SIGNE_LACET = 1;              // -1 si le cap diminue quand on tourne le robot vers la gauche

constexpr Reglages REGLAGES = {IMPULSIONS_PAR_TOUR, DIAMETRE_ROUE, VOIE, VITESSE_PLEINE,
                               AVEC_LASERS && AVEC_BNO085 ? VITESSE_MAX : plusPetit(VITESSE_MAX, VITESSE_PRUDENTE)};
static_assert(reglagesValides(REGLAGES), "Un réglage de config.h est impossible (VITESSE_MAX : 0.5f au plus).");
