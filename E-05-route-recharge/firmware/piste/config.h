// RÉGLAGES DE LA PISTE (aucun secret ici : ce fichier est publié)
#pragma once

// true = aucune bobine n'est commandée : un véhicule simulé roule sur la piste (essai S0). false = vrai montage.
#define MODE_SIMULATION true

#define SIGNE_DECIMAL ','                  // Excel en français ; '.' sinon
constexpr float FREQUENCE_HZ = 100000;     // ← mettre la valeur trouvée à l'essai T2 (un peu au-dessus de la résonance)
constexpr float CAPACITE_F = 12.5f;        // supercondensateurs, valeur mesurée à l'essai T6
