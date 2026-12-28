# Projet E-03 : La main bionique

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II
(exploration scientifique). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste
chez le coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples,
étape par étape.

## Ce qui a été promis (dossier de présentation)

Question : commander une main artificielle avec l'activité électrique des muscles. Défi : capter et
interpréter des signaux de quelques mV à travers la peau. Solution : électrodes sur l'avant-bras (EMG),
signal **amplifié, filtré**, reconnu par un **microcontrôleur** qui commande une **main imprimée en 3D à
servos**. Fonctions : **ouvrir / fermer** selon la contraction, **reconnaître plusieurs gestes**, **doser la
force**. Mesures : **taux de gestes reconnus, délai de réaction, force de serrage**. Faisabilité « bonne »
(la reconnaissance multi-gestes est l'étape la plus exigeante). Vigilance : **contact des électrodes,
isolation électrique de l'utilisateur**. Intérêt : fraction du prix d'une prothèse importée, pièces
réparables sur place.

## Statut (19/12/2026)

Dossier de conception complet (README 18 rubriques + docs). **Programmes écrits le 25/12/2026.
Rien de commandé, rien de fabriqué, aucun essai.** Tous les chiffres sont des estimations.

## Décisions prises

- **Deux îlots séparés, reliés seulement par ESP-NOW** : brassard (ESP32 + capteurs, **batterie USB
  10 000 mAh uniquement**, jamais en charge pendant le port) et main (ESP32 + PCA9685, bloc 6 V / 6 A, sur
  support de table). Aucune masse commune entre les deux. Le PC se branche sur la main, jamais sur le brassard.
- **3 canaux** : 2 capteurs du commerce **MyoWare 2.0** (ou OYMotion Gravity) sur fléchisseurs (GPIO 36) et
  extenseurs (GPIO 39), + **1 canal fait maison** (GPIO 32), position choisie en E3. Référence sur le coude.
  Électrodes Ag/AgCl à usage unique, à 20 mm, **toutes sur le même avant-bras** (SENIAM).
- **Canal fait maison** (3,3 V d'un MCP1700 séparé) : 220 kΩ en série sur les 3 entrées (≈ 7,5 µA max en
  panne) → **AD623, G = 5** (R_G 24,9 kΩ, tolère ≈ ± 220 mV de continu) → passe-haut Sallen-Key 20 Hz
  (100 nF ×2, 56 k / 110 k) → gain ×201 (1 k / 10 k + ajustable 200 k) → passe-bas Sallen-Key 447 Hz
  (24 k ×2, 22 nF / 10 nF) ; V_ref 1,32 V (pont 15 k / 10 k + suiveur), MCP6004. Gain total ≈ 1 000.
  Essayé d'abord sur **fantôme** (générateur + diviseur 1 000:1), E0.
- **Traitement** : fs = **2 000 Hz** par canal (ADC1 en mode continu, pas `analogRead()` en interruption) ;
  biquads passe-haut 20 Hz + coupe-bande 50 Hz (Q 30) ; fenêtres **200 ms**, pas **50 ms** ; caractéristiques
  **MAV, WL, ZC, SSC** (12 valeurs) ; **LDA** entraînée en Python (écrite sans scikit-learn), exportée dans
  `modele_lda.h` ; seuil de repos + vote 2 sur 3 ; intensité = MAV / MAV_max. Caractéristiques calculées
  par le **même code** du brassard en entraînement et en usage.
- **Qualité du contact** : saturation, part du 50 Hz (Goertzel), bruit au repos → LED + bit « contact
  douteux » → la main **garde sa position**. Liaison perdue 300 ms → garde aussi sa position.
- **Gestes** : repos, ouvrir, fermer, pince, pointer. Progression : seuil 1 canal → **deux sites
  proportionnel** (vitesse ∝ canal 1 − canal 2) + dosage de force → LDA 5 gestes.
- **Main** : InMoov (CC BY-NC) comme E-02, **PETG** + embouts **TPU**, 5 servos « 15 kg·cm » 180°
  500-2 500 µs (même modèle que E-02), poulies 10 mm (course ≈ 28 mm → ≈ 161°), fil tressé 30 kg. Canaux
  PCA9685 0-4 pouce → auriculaire, 5 réservé (comme E-02). Code de la main : reprendre l'architecture de
  `E-02-bras-main/firmware/main_robotique_pca9685/` (pourcentages, `ecrireServo()`) : fait.
- **Force** : estimée pince ≈ 2,7 N, globale ≈ 23 N (40 % du blocage, frottements e^(−μθ)) ; objectifs
  ≥ 3 N et ≥ 15 N. Mesure : cylindre Ø 50 mm + cellule 5 kg + HX711 ; régulation par **FSR 402** (pouce
  GPIO 34, index GPIO 35) et courant **INA219 shunt 0,01 Ω, adresse 0x41** (PCA9685 en 0x40), limite 4 A.
- **Protections main** : fusible 5 A temporisé, arrêt d'urgence NF sur le + 6 V, 1 000 µF.
- **Délai** estimé ≈ 170-280 ms (≈ 220 ms en moyenne) (objectif ≤ 300 ms), mesuré par LED « début de contraction » (GPIO 26) +
  vidéo 240 images/s.
- **Essais** : S0, E0 à E12 (`docs/essais.md`). Aucun essai sur une personne avant **E1** (sécurité).
  Volontaires codés V01…, pas de nom ni de visage dans le dépôt. Pas d'essai sur personne amputée sans
  cadre médical.

## Programmes (écrits le 25/12/2026, jamais essayés)

`firmware/brassard_emg/` (logique pure dans `emg.h`), `firmware/main_bionique/` (logique pure dans `doigts.h`), `logiciel/enregistrer.py` et
`entrainer.py`. Détail et limites : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : brassard 979 873 octets (74 %), main 1 008 081 octets (76 %), simulations 991 268 et 1 004 865 octets ; tests de la logique réussis. `paquet_emg.h` : deux copies identiques. Tests dans `tests/`, ceux en C++ sont
exécutés par le compilateur ; **les relancer après toute modification**. `donnees/` (signaux des volontaires) n'est JAMAIS publié.

## Budget

≈ 378 USD ≈ 67 200 FDJ (≈ 435 USD ≈ 77 300 FDJ avec 15 % d'imprévus), hors port et douane. Détail :
`docs/materiel.md`.

## Ce qui manque (à demander à l'équipe)

Budget disponible, matériel du fablab (imprimante PETG/TPU, oscilloscope, générateur), fournisseurs et prix
réels à Djibouti (électrodes : pharmacie ?), prêt possible de matériel E-02, dates de présentation, chiffres
sur l'appareillage à Djibouti, accord des encadrants pour les essais sur volontaires.

## Prochaines étapes

1. Commander ; essai S0 (simulation sur deux ESP32 seuls).
2. Canal fait maison sur fantôme (E0), liste de sécurité (E1), premier EMG (E2).
3. Un doigt imprimé, puis la main (E4, E5), puis ouvrir / fermer par les muscles (E6).

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
