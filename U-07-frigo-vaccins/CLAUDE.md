# Projet U-07 : Le réfrigérateur à vaccins sans batterie

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie I.
Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur
(dépôt public : aucun nom). Langue de travail : **français**, explications simples, étape par étape.

## Ce qui a été promis (dossier de présentation)

Le jour, un **compresseur 12/24 V DC alimenté directement par les panneaux** fabrique de la **glace** ;
la nuit, la glace garde l'enceinte au froid, **sans batterie**. Fonctions : vaccins entre **2 et 8 °C**,
enregistrement continu de la température, alerte en cas de dépassement. Composants : compresseur
12/24 V, enceinte isolée + réservoir de glace, panneaux + régulateur, capteurs + ESP32. Mesures :
**heures entre 2 et 8 °C sans soleil**, **énergie consommée par jour**. Faisabilité « bonne ».
Vigilance : **charge du fluide par un professionnel**, **précision du contrôle de température**.

## Statut (19/12/2026)

Conception : dossier complet rédigé et relu/corrigé le 19/12/2026 (README 18 rubriques + docs ; calculs refaits avec python3 : voir journal, rubrique 17). **Programme écrit le 25/12/2026.
Rien de commandé, rien de fabriqué, aucun essai sur carte.** Tous les chiffres sont des estimations.

## Décisions prises

- **Principe anti-gel : bain d'eau douce à 4 °C** (densité maximale de l'eau). Glace en anneau le long
  des parois en haut du bain ; compartiment des vaccins plongé dans la partie basse, entouré d'eau à
  ≈ 4 °C. Pas de glycol ni de sel dans le bain ; eau **peu salée** (dessalée / bouteille). Principe
  proche de Sure Chill (brevets : usage pédagogique seulement).
- **Coffre** (ouverture par le haut) : intérieur 60 × 50 × 35 cm, **XPS 3 × 50 mm**, coque contreplaqué
  blanc, UA ≈ 0,68 W/K. Le couvercle ferme aussi le compartiment (joint sur le rebord).
- **Bain** : bac PP ≈ 58 × 48 × 32 cm, ≈ 64 L d'eau (niveau 28 cm). **Compartiment** : bac inox
  **GN 1/2 200 mm** (≈ 10 L utiles), fond à 12 cm du fond du bain, **bloqué** contre la flottaison
  (≈ 135 N), manchon XPS 20 mm sur les 10 cm du haut. Cage d'écartement.
- **Glace** : anneau 6 cm × 14 cm ≈ 14,5 kg ; froid stocké ≈ 1 640 Wh (glace + eau) ; autonomie
  estimée ≈ 70 h à 35 °C, ≈ 58 h à 43 °C. **Exigence ≥ 24 h, objectif ≥ 48 h.**
- **Jauge de glace** : tube de niveau, ≈ 0,47 mm par kg de glace.
- **Froid** : compresseur **Secop BD50F** (provisoire, BD35F possible) + unité électronique Secop
  « solaire » (référence et tension max à confirmer), **R134a**, serpentin cuivre 3/8" ≈ 8 m (4 tours),
  condenseur ventilé dans un compartiment technique filtré. **Tout le circuit par un frigoriste.**
- **Énergie** : ≈ 0,42-0,57 kWh/jour ; panneau ≈ 400-450 Wc (ou 2 × 200 Wc en parallèle selon la
  tension admise par l'unité) ; sectionneur DC + fusible 15 A ; **aucune batterie pour le froid**.
- **Pilotage** : l'ESP32 n'alimente pas le compresseur ; il ouvre le contact « thermostat » de l'unité
  par un **relais NF** (bobine sur le 5 V du panneau), **en série avec un thermostat mécanique à bulbe**
  à la limite de glace (−2 / +2 °C). Sans ESP32 : thermostat mécanique seul.
- **Autorisation compresseur** : T_LIMITE > −0,5 °C (relance > +1 °C), T_FOND > 2,5 °C, T_produit >
  3 °C, 5 min d'arrêt minimum, capteurs valides.
- **Alarmes** : GEL < 2 °C pendant 5 min (critique) ; CHAUD > 8 °C pendant 30 min ; pré-alertes 3 / 7 °C ;
  défaut capteur ; couvercle > 2 min ; cellule < 3,0 V. Cumul des minutes hors plage.
- **Surveillance la nuit** : cellule **LiFePO4 26650 3 Ah** (ne sert jamais au froid), chargeur LiFePO4,
  TPS63020 3,3 V ; ESP32 en veille, réveil toutes les 5 min.
- **Capteurs** : 2 × TMP117 (compartiment haut 0x48 / bas 0x49), 7 × DS18B20 (PRODUIT en flacon
  glycolé, LIMITE, FOND, HAUT, COFFRE, EXT, BOITIER), INA228 (85 V, 0x40), DS3231, OLED.
- **Bilan thermique** (`docs/calculs.md`, 4 bis) : besoin ≈ 550 Wh/jour (35 °C), ≈ 680 Wh (43 °C) ; la nuit
  fond ≈ 4,2-5,2 kg de glace (≈ 30-36 % de l'anneau) ; glace pour 72 h ≈ 15 kg (35 °C), ≈ 19 kg (43 °C).
- **Sécurité** (README rubrique 13) : tableau des risques ; fluide R134a (≈ 15 bar abs. à 55 °C) seulement par le
  frigoriste ; fusible 2 A sur la cellule ; un fusible par panneau si 2 en parallèle ; unité « batterie »
  classique non prévue pour un panneau sans batterie : à faire confirmer ; pontage du thermostat (E7) ≤ 10 min,
  avec encadrant, flacons témoins ; propylène-glycol seulement.
- **Aucun vrai vaccin** dans le prototype. PETG pour les pièces imprimées.

## Broches prévues (ESP32 DevKit V1)

I²C 21/22 ; 1-Wire 4 ; relais NF 26 ; ventilateur intérieur (option) 27 ; buzzer 25 ; LED rouge 33 ;
LED verte 13 ; bouton 32 ; contact couvercle 14 ; tension cellule 35 ; SMS (option) 16/17.

## Programme (écrit le 25/12/2026, jamais essayé sur une carte)

`firmware/frigo_vaccins/` : logique pure dans `froid.h` (compresseur, alarmes, seuils), `bilan.h`, `simulation.h` (fonctions `constexpr`) ;
matériel dans `materiel.h` ; choix et limites : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 1 218 313 octets (92 %), simulation 1 142 938 octets (87 %) ; tests de la logique réussis.
Tests : `tests/test_frigo.cpp`, exécutés par le compilateur (`static_assert`, ≈ 1 min) ; **les relancer après toute modification** de la logique.
La nuit : sommeil de 5 min, Wi-Fi coupé ; la durée écoulée est passée aux fonctions, donc une seule mesure sous 2 °C déclenche l'alarme GEL.
SMS non écrit (option). `config.h` n'est pas publié.

## Budget

≈ 1 518 USD ≈ 269 700 FDJ (≈ 1 745 USD ≈ 310 100 FDJ avec 15 % d'imprévus). Postes incertains :
compresseur + unité (≈ 400 USD), frigoriste (≈ 150 USD). 1 USD ≈ 177,7 FDJ ; kWh ≈ 0,28 USD ≈ 49,8 FDJ.

## À compléter (informations de l'équipe)

Budget réel et qui paie ; frigoriste (et son attestation) ; matériel du fablab (panneau, imprimante 3D,
congélateur pour E3/E4) ; fournisseurs et prix à Djibouti ; dates ; référence exacte de l'unité Secop
« solaire » et sa tension max ; réseau mobile sur le site (SMS) ; besoin réel de volume d'un poste de
santé ; nombre de postes sans réseau fiable et normales climatiques (sources) ; contact avec le
Programme élargi de vaccination ; essais faits.

## Prochaines étapes

1. Faire relire le dossier par les encadrants ; trouver un frigoriste et valider avec lui compresseur,
   fluide et unité électronique.
2. Commander l'électronique, faire E0 (simulation sur un ESP32 seul), puis E1 et E12.
3. Construire le caisson (E2) et le bain, faire E3 et E4 **avec de la glace de congélateur** avant de
   commander le circuit frigorifique.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
