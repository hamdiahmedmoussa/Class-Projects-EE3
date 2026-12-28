# Projet U-08 : La sentinelle des routes isolées

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie I (projets
utiles pour Djibouti). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste chez le
coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples, étape par étape.

## Ce qui a été promis (dossier de présentation)

Un boîtier dans le véhicule détecte un choc violent (et le distingue d'un nid-de-poule), envoie la position
GPS par radio longue portée **LoRa**, de borne en borne (bornes **solaires**) jusqu'à une **passerelle** en zone
couverte, qui envoie un **SMS** aux secours. Faisabilité « bonne » ; vigilance : **fausses alertes** et
**portée réelle des relais** sur le terrain.

## Statut (19/12/2026)

Dossier de conception complet (README 18 rubriques + docs). **Programme écrit le 25/12/2026.
Rien de commandé, rien de fabriqué, aucun essai sur carte ni par radio.** Tous les chiffres sont des estimations.

## Décisions prises

- **LoRa brut** (RadioLib, module RFM95W / SX1276, 863-870 MHz **hypothèse à confirmer** auprès du
  régulateur) + protocole de relais maison (anti-doublon, rang, délai aléatoire, accusé implicite). Pas de
  LoRaWAN. Message de 32 octets signé (HMAC tronqué, sauts/rang hors signature).
- **ESP32** partout. Boîtier véhicule : **ADXL375 (± 200 g)** + MPU-6050 (orientation), GPS NEO-6M,
  supercondensateur 5,5 V 10 F (pas de Li-ion/LiPo à la chaleur), LM2596HV (12 V et 24 V), PETG.
- **Détection** : acc. horizontale seulement ; choc si ΔV horizontale ≥ 2,5 m/s sur 150 ms **et** pic ≥ 4 g ;
  contexte GPS ; compte à rebours **15 s** avec annulation ; répétition toutes les 60 s. Logique écrite sans
  dépendance matérielle, testée sur PC (T0).
- **Bornes** : panneau 3 W + **LiFePO4** 3,2 V 6 Ah, boîtier IP65 blanc + pare-soleil, mât 3 m, espacement
  prévu **5 km** (portée estimée ≈ 8,0 km à 3 m ; à confirmer par T3). Consommation de conception 2 Wh/jour.
- **Passerelle** : ESP32 + RFM95W + module 4G (SIM7600 ou A7670, pas de SIM800L). Pendant tout le projet :
  **SMS uniquement vers des téléphones de test de l'équipe**.
- **Sécurité** : essais sur route autorisés, encadrant informé, gilets, jamais sur la chaussée ; **aucun crash
  réel** (chariot d'essai ≤ 5 kg, ≤ 4 m/s, + rejeu de données publiques).
- Numéros de téléphone et clé de signature : dans `config.h`, **jamais publié**.

## Programme (écrit le 25/12/2026, jamais essayé sur une carte)

`firmware/sentinelle/` : un seul programme, rôle choisi dans `config.h` (véhicule, borne, passerelle, ping). Logique pure dans `detection.h`,
`protocole.h`, `signature.h` (fonctions `constexpr`) ; choix et limites : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 dans les quatre rôles : véhicule 440 653 octets (33 %), borne 368 165 (28 %), passerelle 375 987 (28 %), test de portée 354 350 (27 %) ; tests de la logique réussis.
Tests : `tests/test_sentinelle.cpp`, exécutés par le compilateur (`static_assert`) ; **les relancer après toute modification** de la logique.
Outils : `logiciel/rejouer_crash.cpp` (T0), `logiciel/analyse_portee.py` (T1-T4). Par défaut : mode observation, SMS simulés.
`config.h` (clé, numéros de téléphone) n'est JAMAIS publié.

## Budget

≈ 455 $ (95 + 2 × 115 + 110 + 20), ≈ 500 $ avec 10 % de rechange ; fourchette annoncée 450-520 $ ≈
80 000-92 000 FDJ (1 USD ≈ 177,7 FDJ), hors port, douane et SIM. Détail : `docs/materiel.md`.

## Ce qui manque (à demander à l'équipe)

Dates, budget disponible, matériel du fablab, fournisseurs et prix réels à Djibouti, réglementation radio de
Djibouti, autorisation pour les essais sur route, SIM et crédit SMS, statistiques d'accidents du corridor,
relevé des zones sans réseau.

## Prochaines étapes

1. Demandes d'autorisation (étape 0) ; commander ; `ROLE_PING` (T1) puis portée sur route (T3).
2. `detection.h` sur PC (T0), puis boîtier véhicule (T7, T8), roulages en mode observation (T9).
3. Relais et passerelle (T10, T11), bornes solaires (T12, T13), démonstration terrain.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
