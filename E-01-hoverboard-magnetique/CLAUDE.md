# Projet E-01 : Le hoverboard magnétique

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II
(exploration scientifique). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste
chez le coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples,
étape par étape.

## Ce qui a été promis (dossier de présentation)

Question : faire léviter un objet par le seul effet de l'induction. Solution : **disques garnis d'aimants
permanents** tournant vite au-dessus d'une **plaque de cuivre ou d'aluminium** ; les courants de Foucault
repoussent les aimants ; **deux rotors contrarotatifs** annulent le couple. Fonctions : léviter de
quelques mm, rester stable, se déplacer par inclinaison des rotors. Mesures : **hauteur de lévitation**,
**portance selon la vitesse** (avec une simple balance), **puissance consommée**. Composants : moteurs
brushless + contrôleurs, aimants néodyme, plaque Cu/Al, LiPo + microcontrôleur. Faisabilité « bonne »,
**on commence par un seul rotor sur banc fixe**. Vigilance : **fixation des aimants, carter, batterie**.

## Statut (11/12/2026)

Dossier de conception complet (README + docs). **Programmes écrits le 25/12/2026. Rien de commandé, rien de
fabriqué, aucun essai.** Tous les chiffres sont des estimations.

## Décisions prises

- **Rotor** : disque PETG Ø 100 × 7 mm (100 % de remplissage), **8 aimants N42 20 × 10 × 5 mm nickelés**,
  pôles alternés, r moyen 40 mm (λ ≈ 63 mm, k ≈ 100 m⁻¹), fond 0,8 mm ; **frette en tube aluminium
  3 × 8 mm obligatoire** (le PETG seul n'a pas la marge) ; couvercle alu 1,5 mm (acier = fer arrière, à
  tester en E5). Halbach et 4 rotors = améliorations futures.
- **Plaque** : **aluminium 1050 3 mm** (banc 250 × 250, arène 500 × 500) ; cuivre 3 mm 250 × 250 sur le
  banc pour comparer ; arène en cuivre (≈ 150 USD) seulement si E5 montre un vrai gain. Jamais d'acier,
  ni d'alliages 5083/6061 pour la plaque.
- **Modèle** : Reitz plaque mince, `w = 2/(μ0σd)` (Cu ≈ 9,2 m/s, Al ≈ 15,2 m/s), `F_L = F_0 v²/(v²+w²)`,
  `P = F_L·w` (indépendant de la vitesse quand v ≫ w). F_0 estimé ≈ 15-30 N par rotor à 3 mm.
- **Moteurs** : brushless **2814 / 3508, 600-800 KV** (2212 trop juste) ; **ESC 40 A** BLHeli_32/AM32,
  frein désactivé. Service **≤ 6 000 tr/min** (limite logicielle) ; rotor éprouvé à la vitesse max à vide
  ≈ 8 800 tr/min (3S plein, 700 KV) : essai E2 avant tout.
- **Démarrage loin de la plaque** (h ≥ 20 mm), puis plaque remontée par un **élévateur de laboratoire** :
  au contact, la traînée au démarrage demanderait ≈ 90 A.
- **Énergie** : banc sur alimentation 12 V / 30 A ; planche sur **LiPo 3S 2 200 mAh**. Coupe-batterie,
  fusible 40 A, XT60 d'armement, masse commune.
- **Planche** ≈ 1,15 kg, 300 × 140 mm, entraxe des rotors 150 mm, **batterie en bas** (stabilité en roulis).
  Puissance estimée ≈ 240 W sur aluminium (≈ 5 min d'autonomie), ≈ 150 W sur cuivre (≈ 8 min). Hauteur d'équilibre estimée ≈ 6 à 9 mm ; Earnshaw : stabilité verticale et roulis oui, horizontale et lacet non (calculs.md).
- **Mesures** : balance 5 kg (plaque sur entretoise bois ≥ 100 mm, **fil horizontal** contre la rotation
  de la plaque), HX711, TCRT5000 + tachymètre laser, **INA226 + shunt 50 A / 75 mV** (pas l'INA219),
  VL6180X (pastille mate), DS18B20, MPU-6050 (lacet).
- **ESP32** : ESC sur GPIO 25/26 (PWM 50 Hz), I²C 21/22, tachymètres 34/35, DS18B20 GPIO 4, HX711 16/17,
  bouton d'arrêt NF GPIO 27, servos d'inclinaison 18/19. Télécommande ESP-NOW « homme mort » (2ᵉ ESP32),
  arrêt si liaison perdue > 200 ms.
- **Programme** (écrit le 25/12/2026, jamais essayé) : `firmware/hoverboard_banc/` (logique pure dans `rotors.h`) et
  `firmware/telecommande/`. Détail : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : banc 446 999 octets (34 %), planche 1 021 703 (77 %), simulation 431 131 (32 %), télécommande 962 129 (73 %) ; tests de la logique réussis. Tests : `tests/test_hoverboard.cpp`,
  exécutés par le compilateur ; **les relancer après toute modification**. `ecrireESC()` est la seule fonction qui parle aux ESC.
- **Sécurité** : essais en rotation **seulement avec un encadrant**, carter polycarbonate 4 mm, lunettes,
  personne dans le plan du rotor ; LiPo chargées en sac ignifugé, jamais au soleil.

## Budget

≈ 740 USD ≈ 131 100 FDJ (≈ 850 USD avec 15 % d'imprévus), hors port et douane. Détail : `docs/materiel.md`.

## Ce qui manque (à demander à l'équipe)

Budget disponible, matériel du fablab (imprimante 3D, tour, élévateur, balance 0,1 g), fournisseurs et
prix réels à Djibouti (tôles Cu/Al), lieu d'essai validé par les encadrants, dates de présentation.

## Prochaines étapes

1. E0 (tubes de Lenz) dès réception des aimants.
2. Essai S0 (simulation sur un ESP32 seul), puis E1 sur banc sans aimants.
3. Fabriquer les rotors, essai de survitesse E2, puis courbe portance / vitesse E3.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
