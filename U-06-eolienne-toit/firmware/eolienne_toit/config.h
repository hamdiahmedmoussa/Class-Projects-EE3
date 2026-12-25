/*
  RÉGLAGES DE L'ÉOLIENNE. Pas de Wi-Fi dans ce projet, donc aucun mot de passe : ce fichier est publié.
  Les seuils du frein sont dans frein.h (avec leurs tests).
*/
#pragma once

// true = aucun capteur nécessaire : une éolienne imaginaire, une minute simulée par seconde.
// Le frein reste SERRÉ et les charges coupées ; rien n'est écrit sur la carte SD.
#define MODE_SIMULATION true

// true = station de mesure du vent seule (essais E1 et E2) : anémomètre, girouette, horloge, carte SD.
// Le frein reste serré et aucune mesure électrique n'est attendue.
#define STATION_SEULE false

// Position du site, pour l'heure du lever et du coucher du soleil (Djibouti-ville ; à préciser pour le toit choisi).
#define LATITUDE 11.6
#define LONGITUDE 43.15

// Shunts (ohms)
#define SHUNT_EOLIEN 0.015f       // INA228, carte Adafruit
#define SHUNT_20A 0.00375f        // INA226 solaire et batterie : 20 A / 75 mV

// Signe décimal dans les fichiers CSV : ',' pour Excel en français. analyse_vent.py lit les deux.
#define SIGNE_DECIMAL ','
