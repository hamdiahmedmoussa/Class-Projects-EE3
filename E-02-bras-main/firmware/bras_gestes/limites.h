/*
  LES LIMITES DES 9 SERVOS · à garder IDENTIQUES à src/bras/reglages.ts (côté page web)
  Ordre : base, épaule, coude, poignet, pouce, index, majeur, annulaire, auriculaire.
  Doigts : min = ouvert (tendu), max = fermé (plié).
  Ajuste-les pendant la calibration (README, étape C).
*/
#pragma once

const int NB_SERVOS = 9;
// Sorties de la carte PCA9685 (0 à 15) où chaque servo est branché.
// Table COMMUNE à tout le bras (README 10.5), la même que main_robotique_pca9685 :
//   0-4 doigts (pouce → auriculaire), 5 poignet, 6 coude, 7 épaule, 8 base (9 et 10 libres).
// L'ordre des angles dans le message USB, lui, ne change pas (base, épaule, coude, poignet, doigts).
//                             base épaule coude poignet pouce index majeur annul. auric.
const int CANAUX[NB_SERVOS] = {8,   7,     6,    5,      0,    1,    2,     3,     4};

// Loi d'impulsion COMMUNE (servos diymore 15 kg) : 0° = 500 µs, 180° = 2500 µs.
// Mêmes valeurs que US_MIN / US_MAX de main_robotique_pca9685 : les changer aux deux endroits.
const int US_MIN = 500;
const int US_MAX = 2500;
const int LIMITE_MIN[NB_SERVOS] = {10, 40, 40, 30, 20, 20, 20, 20, 20};
const int LIMITE_MAX[NB_SERVOS] = {170, 150, 150, 150, 150, 160, 160, 160, 160};
const int REPOS[NB_SERVOS] = {90, 90, 90, 90, 20, 20, 20, 20, 20};
