// RÉGLAGES DU VÉHICULE (aucun secret ici : ce fichier est publié)
#pragma once

// true = carte seule : moteurs jamais commandés, mesures inventées. false = vrai montage.
#define MODE_SIMULATION true

constexpr bool SUPERCONDENSATEURS = true;  // false = banc avec une résistance (essais T2 à T5) : pas de tension envoyée
constexpr float RAPPORT_DIVISEUR = (100.0f + 68.0f) / 68.0f;   // 100 kΩ / 68 kΩ
constexpr float ETALON_TENSION = 1.000f;   // ← tension au multimètre ÷ tension affichée
