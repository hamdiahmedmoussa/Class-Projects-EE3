/*
  RÉGLAGES D'UN AUTOMATE DE LA VILLE
  1. Copie ce fichier en « config.h » (même dossier). config.h n'est jamais publié.
  2. Choisis le rôle et le mot de passe. Téléverse le programme trois fois, une fois par rôle.
*/
#pragma once

#define ROLE 'A'                         // 'A' : K1 et K2 ; 'B' : K5 et K4 ; 'C' : K3

// true = ESP32 seul : aucun relais commandé, courants inventés. Pour essayer la liaison avec ville.py.
#define MODE_SIMULATION true

// Point d'accès DÉDIÉ au laboratoire, sans internet. Adresses fixes : A = .11, B = .12, C = .13.
#define RESEAU_LABO_NOM "Labo-OT"
#define RESEAU_LABO_MOT_DE_PASSE "change-moi-2026"   // 8 caractères minimum, à CHANGER (obligatoire)
#define RESEAU_DEBUT 192, 168, 4         // les trois premiers nombres des adresses du point d'accès

// Modules relais. Beaucoup s'activent au niveau BAS : le vérifier à l'essai T3, relais débranché du 12 V.
#define RELAIS_ACTIF_BAS false
