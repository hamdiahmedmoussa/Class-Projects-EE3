# Projet E-09 : L'énergie des vagues

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II
(exploration scientifique). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste
chez le coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples,
étape par étape.

## Ce qui a été promis (dossier de présentation)

Question : quelle énergie peut-on tirer des vagues du golfe de Tadjourah ? Défi : capter un mouvement
lent et irrégulier dans un milieu salin et agressif. Solution : **un flotteur entraîne un aimant dans une
bobine (générateur linéaire)**, testé **en bassin puis en mer calme**. Fonctions : convertir la houle en
électricité, mesurer la puissance produite, résister au milieu marin. Composants : flotteur, générateur
linéaire (aimants et bobine), électronique de redressement. Mesures : **puissance produite selon la
hauteur des vagues, tenue des matériaux au sel**. Faisabilité « ambitieuse » (bassin accessible, mer plus
exigeante). Vigilance : **corrosion, ancrage, sécurité des essais en mer**.

## Statut (19/12/2026)

Dossier de conception complet (README 18 rubriques + docs). **Programme écrit le 25/12/2026. Rien de commandé,
rien de fabriqué, aucun essai.** Tous les chiffres sont des estimations.

## Décisions prises

- **Principe** : flotteur → tige inox M8 A4 → **translateur à aimants mobiles** dans un **stator sans fer
  fixe** (bobines immobiles = pas de câble qui fatigue). Référence fixe = **cadre** (bassin, puis jetée ou
  ponton en mer) : pas d'ancrage en pleine mer pour le premier essai. Deux corps + plaque d'amortissement
  = amélioration future.
- **Translateur** : 16 aimants **annulaires N42 Ø 20 × Ø 6,5 × 10** en **opposition** + 17 entretoises
  acier doux Ø 20 × 5 sur tige **M6 A4**, serrés à l'étau avec gabarit ; τ = 15 mm ; 245 mm ; ≈ 0,6 kg ;
  enrobé époxy + gaine mince (Ø fini ≤ 21 mm). Aimants max 80 °C.
- **Stator** : 6 bobines × ≈ 450 spires fil **0,4 mm**, largeur 12 mm, Ø 25 → 45 mm, carcasse PETG sur
  tube PVC Ø 25 paroi mince, **sens alternés**, série ; R_int ≈ 42 Ω ; enrobé époxy dans tube PVC Ø 63.
  B_moy supposé 0,25 T → **K ≈ 74 V/(m/s)** (40-100), à mesurer en E1/E2.
- **Course** : pleine tension ± 75 mm ; mécanique ± 200 mm (butées élastiques).
- **Flotteur** : PVC Ø 250 × 300 mm, mousse fermée + lest, ≈ 5 kg, tirant d'eau 0,1 m, k ≈ 494 N/m,
  période propre ≈ 0,8 s.
- **Électronique à terre** (boîtier IP65), câble H07RN-F 2 × 1,5 mm² : TVS **SMBJ24CA** → pont **SS34** →
  fusible 1 A → 1 000 µF → **INA226** (36 V ; INA219 refusé, 26 V) → résistances 10-220 Ω 5 W (mesure)
  ou zener 1N5338B + 2 × 10 F (démo DEL). **ESP32 sur batterie USB**, jamais sur le générateur.
- **Capteurs** : VL53L1X (position flotteur, bassin), **JSN-SR04T** (vagues, ECHO via 1 k/2 k), DS18B20,
  DS3231, microSD, HX711 + cellule 10 kg (banc), Hall A3144 (manivelle), MPU-6050 en 0x69 (option mer).
  Broches : README rubrique 8.
- **Banc à mouvement imposé** : moteur d'essuie-glace 12 V + BTS7960, manivelle 25/35/50 mm, bielle
  250 mm, guidage LM8UU, profilés alu (pas d'acier près des aimants), arrêt coup de poing.
- **Canal à houle** : bac 3 × 0,8 × 0,7 m (5 m mieux), eau 0,5 m (1,2 t, au sol), batteur à volet
  (2ᵉ moteur d'essuie-glace), plage amortissante ; vagues 4-10 cm, T 0,8-1,2 s.
- **Sécurité mer** (README rubrique 13) : 3 personnes min. (chef de séance, surveillant à terre, opérateurs),
  gilets ≥ 100 N portés, personne dans l'eau (même pour un objet), longe, étale, séance ≤ 1 h tôt le matin,
  seuils d'annulation proposés (vent ≳ 25 km/h, Hs > 0,5 m), procédure « homme à la mer » répétée à sec.
- **Matériaux mer** : PVC, PETG verni époxy, inox **A4** ; refusés : A2, zingué, alu au contact de
  l'inox, PLA, LiPo, secteur au bord de l'eau.

## Estimations clés (à confirmer)

Banc ± 50 mm 0,7 Hz : ≈ 0,8 W sur 42 Ω (≈ 0,7 W après pont), F ≈ 14 N. Bassin H 7 cm T 1 s : vague
4,7 W/m, P ≈ 0,1-0,5 W. Mer Hs 0,3 m Te 3 s : vague 0,13 kW/m (formule irrégulière 0,49 Hs² Te), P ≈ 0,2-0,6 W (plafond 0,8 W). Ressource du golfe supposée 0,1-0,5 kW/m. Tension à vide 37 V crête à
0,5 m/s (d'où la TVS). Ressource du golfe probablement faible (mer du vent) : à établir en E0.
Budget ≈ 756 USD (≈ 870 avec imprévus ≈ 154 600 FDJ), hors port/douane.

## Programme (écrit le 25/12/2026, jamais essayé)

`firmware/houle_mesure/` : logique pure dans `vagues.h` ; détail : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026, sans la partie VL53L1X : vrai montage 424 905 octets (32 %), simulation 422 085 octets (32 %) ; tests de la logique réussis.
Modes BANC / BASSIN / MER (moteur interdit en mer) ; `appliquerMoteur()` est la seule fonction qui commande le moteur. `MODE_SIMULATION true`
par défaut. Partie VL53L1X compilée le 27/12/2026 (bibliothèque Pololu 1.3.1) : vrai montage 427 853 octets (32 %), simulation 422 137 octets (32 %) ; capteur jamais essayé. Pas de page web. Tests : `tests/test_houle.cpp`,
exécuté par le compilateur ; **le relancer après toute modification**.

## Prochaines étapes

1. Validation des calculs et de la sécurité par les encadrants ; trouver un lieu d'essai en mer
   (jetée/ponton) et l'autorisation ; vérifier si un bassin existe déjà.
2. E0 (données Copernicus/ERA5) ; commander ; E1 (une bobine), essai S0 du programme sur une carte seule (`MODE_SIMULATION true`).
3. Banc : E2 → E4 ; corrosion E8 en parallèle ; enrobage E5 ; canal E6, E7 ; mer E9.

## À compléter (informations de l'équipe)

Budget réel et qui paie, matériel du fablab (imprimante 3D, oscilloscope, multimètre ≥ 20 MΩ, sonde
Hall), bassin ou cuve disponible, lieu en mer et autorité qui autorise, gilets empruntables,
fournisseurs et prix réels à Djibouti, dates de présentation et de soutenance.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
