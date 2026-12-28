# Projet E-05 : La route qui recharge

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II
(exploration scientifique). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste
chez le coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples,
étape par étape.

## Ce qui a été promis (dossier de présentation)

Question : un véhicule peut-il se recharger en roulant, sans se brancher ? Solution : **bobines sous une
piste, activées au passage** d'un véhicule miniature qui capte l'énergie par une **bobine réceptrice sous
son châssis**. Fonctions : recharger en mouvement, **n'activer que la bobine sous le véhicule**, mesurer
le rendement. Mesure promise : **rendement selon la distance et le décalage** entre bobines. Composants :
bobines émettrices et réceptrice, électronique de commutation, détection de position, véhicule
miniature. Faisabilité « bonne ». Vigilance : **alignement, échauffement**.

## Statut (19/12/2026)

Dossier de conception complet (README + docs). **Programmes écrits le 25/12/2026. Rien de commandé, rien
de fabriqué, aucun essai.** Tous les chiffres sont des estimations.

## Décisions prises

- **Fréquence ≈ 100 kHz** (LEDC de l'ESP32 sur GPIO 25, réglée à la résonance mesurée, un peu au-dessus
  pour la commutation douce).
- **Bobines** : spirales plates de 15 spires, Litz 0,1 mm × 60 brins, Ø 40 → 70 mm, L ≈ 17 µH (Wheeler),
  Q ≈ 50 supposé. Même bobine pour la piste (8) et le véhicule (1), + 2 de rechange. Pas 80 mm.
- **Compensation LCC côté piste, série côté véhicule** : `Lf` ≈ 5,6 µH (≈ 20 spires sur tore T106-2),
  `Cf` ≈ 450 nF, `C1` ≈ 215 nF, `C2` = 150 nF ; condensateurs **film polypropylène ≥ 250 V**, 2-3 en
  parallèle. Raison : courant de bobine **constant ≈ 1,9 A** avec ou sans véhicule. La série-série
  donnerait ≈ 25 A sans récepteur à 12 V : **refusée** pour la piste, gardée pour une comparaison à ≤ 6 V.
- **Onduleur** : un demi-pont par bobine, **IR2184** + 2 **IRFZ44N**, bus **15 V** (6 V pour les premiers
  essais), même signal 100 kHz pour tous, chaque bobine activée par sa broche **SD** (**active au niveau haut** :
  10 kΩ vers le 3,3 V → tout éteint au démarrage ; SD = 0 allume ; *corrigé le 19/12/2026*). Drivers
  alimentés par une **source 12 V séparée** (l'IR2184 demande ≥ 10 V ; le bus peut valoir 6 V). SD sur GPIO 4, 13, 14, 16, 17, 18, 19, 23.
- **Détection** : capteur Hall (DRV5023, ou A3144 alimenté en 5 V) au centre de chaque bobine, sortie
  tirée à 3,3 V ; GPIO 34, 35, 36, 39, 32, 33, 26, 27. **Aimant 40 mm devant le centre** du récepteur :
  capteur `i` → allumer `i`, éteindre `i − 1`. Une seule bobine à la fois ; extinction après 0,5 s sans passage.
- **Mesures** : INA219 sur le bus (I²C 21/22), DS18B20 sur GPIO 5, bouton d'arrêt NF GPIO 15 ; côté
  véhicule INA219 après le pont de diodes, tension des supercondensateurs par ADC, télémétrie **ESP-NOW**
  toutes les 20 ms vers la piste, qui écrit un seul CSV.
- **Véhicule** : ESP32-C3 Super Mini, pont de 4 Schottky SS34, TVS SMBJ20A, module abaisseur **CC/CV
  5,2 V / 1 A**, **2 supercondensateurs 2,7 V 25 F en série** + équilibrage (≈ 144 J utiles entre 5,2 et
  2,0 V), MT3608 5 V, DRV8833, 2 moteurs N20 6 V 300 tr/min. Guidé par 2 rails et 4 galets ; support de
  bobine coulissant gradué (décalage) et cales (distance). **Pas de LiPo.**
- **Piste** : contreplaqué 1 200 × 250 mm, 8 bobines encastrées, couvercle acrylique 2 mm, distance
  nominale **10 mm** entre bobines. Aucun métal ferreux à moins de 5 cm. PETG partout.
- **Estimations clés** : k ≈ 0,46 à 10 mm (modèle filaire, surestimé de 10-20 %) ; ≈ 4,5 à 6,5 W reçus ;
  η DC-DC ≈ 72 % en théorie, **50-65 % attendus** ; recharge arrêtée au-delà de ≈ ± 15 mm de décalage
  (± 10 mm si k − 15 %) ; ≈ 3,9 à 5,8 J reçus contre ≈ 7,6 J consommés par passage à 0,3 m/s →
  **bilan négatif** : ≈ 70 % de piste équipée (modèle filaire) ou plus que 100 % (k − 15 %), donc il faut
  mieux coupler (à vérifier, T9). Courant moyen du bus ≈ 1,2 A à 5 mm (2,6 A eff. seulement en alternatif).
- **Programme** (écrit le 25/12/2026, jamais essayé ; détail : README, rubrique 10) : `firmware/piste/` et `firmware/vehicule/`. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026 : piste 1 020 511 octets (77 %), véhicule 1 056 393 octets (80 %), simulations 418 657 et 1 047 197 octets ; tests de la logique réussis.
  `activerBobine()` est la seule fonction qui touche aux SD, `ecrireMoteurs()` la seule qui touche aux moteurs. `MODE_SIMULATION true` par
  défaut. `paquet_route.h` identique dans les deux dossiers. Tests : `tests/test_route.cpp`, exécuté par le compilateur ; **le relancer
  après toute modification**. Extinction : 0,45 s sans puissance reçue, 1 s sans nouveau capteur (0,5 s seul empêchait de rouler à 0,1 m/s).
- **Sécurité** : arrêt d'urgence matériel sur le + du bus, alimentation limitée à 3 A, fusibles 3 A
  (piste) et 2 A (supercondensateurs), arrêt à 60 °C, **rien de métallique sur la piste**, pas de porteur
  de stimulateur cardiaque près des essais, encadrant présent pour T2-T5 et T9.

## Budget

≈ 360 USD ≈ 64 000 FDJ (≈ 415 USD avec 15 % d'imprévus), hors port et douane, hors alimentation de
laboratoire et oscilloscope (prêt à confirmer). Détail : `docs/materiel.md`.

## Ce qui manque (à demander à l'équipe)

Budget disponible, matériel prêté (alimentation de labo, oscilloscope, LCR, imprimante 3D, défonceuse),
fournisseurs et prix réels à Djibouti (contreplaqué, acrylique), dates de présentation, choix déjà faits
par l'équipe.

## Prochaines étapes

1. Commander le Litz, les condensateurs film, les IR2184 / MOSFET, l'ESP32.
2. Enrouler 3 bobines et les caractériser (T0) ; faire l'essai S0 sur une carte seule (`MODE_SIMULATION true`).
3. Banc à une paire de bobines : T1, T2 à 6 V, puis courbes T3 / T4 à 15 V.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
