/*
  RÉGLAGES DU GANT ET DES BALISES DU ROBOT
  1. Copier ce fichier en « config.h » dans firmware/robot_balises ET dans firmware/gant_robot : le MÊME contenu.
  2. Changer CLE_UWB : 32 caractères parmi 0-9 et A-F, au hasard. Sinon le programme refuse de compiler.
  config.h n'est jamais publié : celui qui connaît la clé peut se faire passer pour le gant.
*/
#pragma once
#define MODE_SIMULATION true                             // true : carte seule, gestes au clavier, distances inventées

#define CLE_UWB "00000000000000000000000000000000"       // à CHANGER
#define RESEAU_UWB "ROBOTP00"                            // 8 caractères exactement
#define ADRESSE_GANT "GANT0001"                          // 8 caractères exactement
#define GROUPE 1                                         // le même dans le gant et dans le robot
