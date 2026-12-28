# Projet U-09 : Le solaire à l'épreuve du climat (banc d'essai photovoltaïque)

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie I.
Encadrants : Dr Fathi Farah Fadoul, **Mme** Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur
(jamais de noms dans ce dépôt public).
Langue de travail : **français**, explications simples, étape par étape.

## Ce qui a été promis (dossier de présentation)
Banc comparant plusieurs panneaux en conditions réelles (propres / encrassés, refroidis ou non,
technologies différentes) ; nettoyage automatique quand la perte le justifie ; mesure continue ; base de
données ouverte. Mesures : perte due à la poussière et à la chaleur (%), gain de chaque nettoyage.
Faisabilité élevée. Vigilance : campagne d'**au moins un an**. Question posée aux enseignants : le banc
peut-il rester sur un toit de l'université pendant un an ?

## Décisions prises (conception du 19/12/2026, rien n'est encore acheté)
- **4 panneaux « 12 V » 20 W** (Voc ≤ 22,5 V à cause des 26 V de l'INA219) : P1 mono référence nettoyée
  par la brosse, P2 mono jamais nettoyé, P3 mono refroidi (dissipateur passif collé au dos, posé après
  l'intercalibration), P4 poly. P1, P3, P4 en rangée sous la brosse ; P2 hors de la brosse.
- **Cellule de référence** : mini-panneau 2 W court-circuité en permanence dans un INA219 → éclairement.
- **Poussière mesurée par Isc** (court-circuit 200 ms par MOSFET IRLZ44N, une fois par minute), méthode
  IEC 61724-1. La puissance sur résistance fixe fausse la perte (P ∝ I² à faible lumière, ∝ V² à chaud).
- **Gain d'un nettoyage** = (r après ÷ r avant − 1), r = Isc1 ÷ Isc2 (P2 sert de référence pendant la minute du passage).
- Charges : résistances 15 Ω 50 W sur **un** dissipateur à ailettes ≈ 0,3 K/W (≈ 70 °C estimés), sous grille.
- **Nettoyage à sec** : brosse souple sur chariot, 2 rails V-slot 2040 de 1,8 m, courroie GT2, motoréducteur
  12 V ≈ 150 tr/min, DRV8871, fins de course IP67, arrêt sur délai de 25 s, arrêt d'urgence sur le 12 V moteur.
  Déclenchement : perte de P1 > `SEUIL_NETTOYAGE_PCT` (3 % au départ) sur 2 jours clairs, 10 h-14 h, max 1/jour.
- Enregistrement : carte microSD (CSV, 1 ligne/minute, ≈ 79 Mo/an), horloge DS3231, BME280 (air, pas BMP280).
- Alimentation autonome : panneau 20 W + régulateur PWM LiFePO4 + LiFePO4 12,8 V 6 Ah + abaisseur 5 V ;
  masse prise sur le − batterie. Boîtier IP65 blanc à l'ombre. PETG, visserie inox A4.
- Broches prévues : I2C0 21/22 (INA219 0x40/41/44/45, BME280 0x76, DS3231 0x68), I2C1 32/33 (INA219 réf 0x40,
  batterie 0x41), 1-Wire 4, SD 5/18/19/23, MOSFET 13/14/16/17, DRV8871 25/26, fins de course 34/35 (rappel externe),
  bouton 27, LED 2.
- Structure : lest ≈ 100 kg (estimation, vent 345 N, calculs § 11) ou fixation approuvée.
- Budget estimé ≈ 510 $ ≈ 90 600 FDJ (≈ 590 $ avec 15 % de marge). Réel : à compléter.

## Code
- `firmware/suivi-solaire/` : repris de `hamdiahmedmoussa/Engineering-Project`, branche
  `claude/projets-ingenierie`, dossier `suivi-solaire/` (+ `commun/securite.h`). **Un seul panneau.**
  `config.h` non publié (copier `config.exemple.h`, changer les 2 mots de passe sinon refus de compiler).
  Identifiant d'exemple remplacé par `banc-pv`. Chemin d'include de `tests/test_securite.cpp` adapté.
- Compilation le 19/12/2026 (esp32:esp32 4.0.0) : voir `docs/essais.md`, E0. Tests C++ sur PC : pas de g++ sur le
  poste ; compilés avec le compilateur croisé xtensa (`-fsyntax-only`) : `test_securite` réussi (static_assert),
  `test_solaire` compile mais ses `assert` n'ont pas été exécutés en C++ (refaits en Python : OK, voir E1).
- `firmware/suivi-banc/` : **banc complet, écrit le 28/12/2026, jamais essayé sur une carte.** Calculs sans ESP32 (`analyse.h`, `decision.h`,
  `brosse.h`, `simulation.h`) testés par `tests/test_banc.cpp`. Toujours `PartitionScheme=min_spiffs`. Compilation ESP32 (carte 4.0.0, Minimal SPIFFS) réussie sur les serveurs de GitHub : vrai banc 1 142 778 octets (58 %), simulation 1 143 470 octets (58 %).
- Brosse : tâche à part (100 Hz), fins de course **normalement fermés**, ne bouge jamais seule au démarrage. Garder `NETTOYAGE_AUTOMATIQUE false`
  et `MODE_SIMULATION true` dans `config.exemple.h` (E11 et E12 d'abord).
- Référence de P1 : premier jour clair après un nettoyage ; un jour nuageux ne compte pas et n'efface rien.
- Compilation et tests : GitHub (`.github/workflows/compiler.yml`), pas sur le PC.

## Reste à demander à l'équipe / au coordinateur
Budget réel, matériel du fablab (imprimante 3D, multimètre, pyranomètre ?), autorisation et accès au toit,
prise secteur sur le toit, délais, licence du dépôt d'origine, licence des données (CC BY 4.0 proposée).

## Prochaines étapes
1. Essai E2 (mode simulation des deux programmes sur une vraie carte).
2. Commander le matériel de l'étape 1 (un panneau, INA219, DS18B20, résistance, dissipateur).
3. Avec le matériel : E3 à E9, puis la brosse (E11, E12) avant tout nettoyage automatique.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
