# Fabrication : étapes, plans et réglages

**Rien n'est encore fabriqué.** Ce fichier donne l'ordre de montage prévu (étapes F1 à F10). Chaque étape
finit par une **vérification** : on ne passe à la suivante que si elle réussit. Les photos iront dans
`docs/photos/` (nom : `F3-date-description.jpg`). Valeurs de réglage = estimations à confirmer.

## Règles générales

- **PETG** (jamais PLA) pour toute pièce imprimée ; 4 parois, remplissage 40 %. Buse et lit selon la
  bobine (PETG ≈ 230-250 °C / 70-80 °C, à régler sur la machine du fablab, **à compléter**).
- Visserie **inox A4** pour tout ce qui va dehors ; vernis de tropicalisation sur les cartes des bornes.
- Étiqueter chaque carte (numéro du boîtier, rang de la borne).

## Étapes

| Étape | Travail | Vérification (preuve que c'est fini) |
|---|---|---|
| F1 | **Banc LoRa** : souder les barrettes, monter 2 cartes ESP32 + RFM95W sur plaque d'essai, antennes vissées **avant** toute émission | Les 2 cartes démarrent ; un multimètre confirme 3,3 V sur le RFM95W ; programme `sentinelle` en `ROLE_PING` (T1) |
| F2 | **Platine véhicule** : ESP32, RFM95W, ADXL375, MPU-6050, GPS sur barrettes femelles, SPI partagé (GPIO18/19/23), CS séparés | Aucun court-circuit (multimètre), lecture des identifiants des capteurs, 1 g sur l'axe vertical (T6) |
| F3 | **Alimentation véhicule** : fusible, Schottky, TVS, LM2596HV réglé à **5,3 V à vide, sans rien brancher en aval**, diodes D2/D3, 4,7 Ω, supercondensateur, convertisseur 3,3 V | 5,3 V et 3,3 V mesurés sous 12 V puis sous 24 V (alimentation de labo) ; pas d'échauffement ; sortie du fusible sans pointe anormale |
| F4 | **Boîtier véhicule** : imprimer en PETG, flèche « avant » gravée, accéléromètre **vissé** près du point de fixation, trappe du bouton annuler | Les pièces rentrent sans forcer ; le boîtier ne bouge pas quand on le secoue (fixation rigide) |
| F5 | **Chariot d'essai** : rampe réglable, butée en mousse ferme (durée d'arrêt ≈ 50 ms pour 2,5 m/s, voir `calculs.md` §9), hauteur de lâcher marquée (5 cm, 32 cm, 82 cm ≈ ΔV 1, 2,5, 4 m/s sans frottement) ; masse ≤ 5 kg | Vitesse d'impact mesurée (vidéo ou deux repères chronométrés) proche de la valeur calculée ; personne dans l'axe |
| F6 | **Carte de borne** : ESP32, RFM95W, chargeur LiFePO4 + thermistance, convertisseur 3,3 V, DS18B20, pont diviseur, fusible 2 A | Tension 3,3 V stable sur batterie seule ; **charge coupée** si la thermistance est chauffée (au doigt/sèche-cheveux doux) |
| F7 | **Boîtier de borne** : percer pour presse-étoupes et aérateur, supports intérieurs en PETG, sachet déshydratant, batterie à l'ombre | Test d'étanchéité à la pulvérisation d'eau (boîtier vide, 5 min) : intérieur sec |
| F8 | **Mât et pare-soleil** : tube galvanisé, pied lesté ou scellé, antenne verticale au sommet, panneau plein sud incliné ≈ 15°, câble coaxial ≤ 1 m, mise à la terre du mât | Mât stable au vent d'essai, dressé à deux, panneau orienté (boussole), antenne à 3 m |
| F9 | **Passerelle** : ESP32 + RFM95W + module 4G, alimentation 5 V 3 A, condensateur 1 000 µF près du module, carte SIM de test | Le module s'enregistre sur le réseau ; un SMS de test arrive sur un téléphone **de l'équipe** |
| F10 | **Installation sur le terrain** (après autorisations) : bornes, passerelle, boîtier véhicule fixé sur un véhicule | Chaîne complète en marche (T11) ; photos de chaque installation ; fiche d'installation (position, hauteur, date) sans donnée personnelle |

## Conseils pratiques (Djibouti)

- Souder et percer à l'ombre ; ne jamais laisser une batterie ou un boîtier fermé en plein soleil.
- Assembler les mâts au sol et les dresser à deux ; pas de montage par vent fort.
- Protéger les connecteurs d'antenne contre le sel et la poussière (ruban auto-amalgamant).
- Noter toute modification par rapport au rapport dans le journal (rubrique 17 du README).

## Plans et fichiers 3D

**À compléter** : fichiers STL du boîtier véhicule et des supports de borne (dossier `plans/`, non créé).
