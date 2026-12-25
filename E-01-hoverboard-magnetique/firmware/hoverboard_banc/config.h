/*
  RÉGLAGES DU HOVERBOARD. Aucun mot de passe dans ce projet : ce fichier est publié.
  Les limites de courant, de tension et de température sont dans rotors.h (avec leurs tests).
*/
#pragma once

// true = aucun capteur ni moteur : un banc imaginaire. Les ESC reçoivent TOUJOURS 1 000 µs (arrêt).
#define MODE_SIMULATION true

// false = banc : un seul rotor, commandes au clavier.
// true  = planche : deux rotors, télécommande « homme mort » OBLIGATOIRE.
#define MODE_PLANCHE false

// Vitesse de coupure (tr/min). 6 000 en service. Essai E1 : 3 000 pour vérifier la coupure.
// Essai E2 (survitesse, carter fermé, encadrant présent) : 9 500, puis REMETTRE 6 000.
#define LIMITE_TOURS_MIN 6000

// Table de l'essai E1 : vitesse (tr/min) → largeur d'impulsion (µs), vitesses croissantes. ESTIMATION à remplacer.
#define TABLE_ESC { {500, 1150}, {8800, 2000} }

// Balance : commandes t (tare) et c 500 (étalonnage avec 500 g). SHUNT : 50 A / 75 mV.
#define SHUNT_OHMS 0.0015f

// Lacet (planche) : tr/min d'écart par degré/s. À régler en E6. Si la planche tourne de plus en plus vite : changer le signe.
#define LACET_KP 4.0f
#define LACET_KI 2.0f

#define GROUPE 1          // le même numéro dans telecommande.ino ; différent si deux planches sont dans la même salle
#define SIGNE_DECIMAL ',' // ',' pour Excel en français, '.' pour Python
