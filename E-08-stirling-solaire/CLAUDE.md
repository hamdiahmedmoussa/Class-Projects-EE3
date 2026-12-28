# Projet E-08 : Le moteur Stirling solaire

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II
(exploration scientifique). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste
chez le coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples,
étape par étape.

## Ce qui a été promis (dossier de présentation)

Question : produire de l'électricité solaire **sans panneau photovoltaïque**. Solution : une **parabole
recouverte de miroirs** concentre le soleil sur un **moteur Stirling réalisé en atelier** qui entraîne un
**générateur**. Permet : électricité à partir d'une **antenne parabolique récupérée** et mesure du
**rendement réel d'un cycle de Stirling**. Mesures : **température au point focal, vitesse du moteur,
puissance électrique**. Faisabilité **ambitieuse** (usinage précis du piston et de son étanchéité) :
**première version de démonstration à faible puissance**. Vigilance : **étanchéité du moteur, protection
des yeux près du point focal**.

## Statut (19/12/2026)

Dossier de conception complet (README 18 rubriques + `docs/`). **Rien de commandé, rien de fabriqué,
aucun essai.** Programme de l'enregistreur écrit le 25/12/2026. Tous les
chiffres sont des estimations. Relu et corrigé le 19/12/2026.

## Décisions prises

- **Concentrateur** : antenne **offset ≈ 80-90 cm** (foyer hors faisceau = pas d'ombre ; le bras LNB
  donne le foyer), ouverture ≈ 0,45 m² ; **mosaïque de miroirs en verre 20 × 20 mm** au **silicone
  neutre** (jamais acétique). Rendement optique estimé 0,58 → ≈ 210 W au foyer à 800 W/m² ; tache
  ≈ 30-40 mm ; cible noire jusqu'à ≈ 1 000 °C ou plus.
- **Monture altazimutale** en tube acier (plateau tournant + paliers, élévation 20-90°), lestée ≥ 45 kg,
  bras 20 × 20 avec glissière de mise au point ± 30 mm, **visée manuelle** toutes les 2-3 min (dérive
  ≈ 2,6 mm/min) avec pointeur solaire. Suivi automatique = bonus.
- **Moteur gamma à air** non pressurisé : tête chaude **inox Ø 60 × 1 mm**, fond soudé TIG, peint noir HT,
  **≤ 500 °C** en service (450 °C visé) ; déplaceur inox Ø 55 × 90 mm, course 30, ≤ 60 g, trou
  d'équilibrage Ø 0,5 ; **piston graphite (ou fonte) rodé dans tube de vérin rodé Ø 40**, course 30, jeu
  diamétral 0,01-0,03 mm, sans joint ni huile ; calage **90°** (déplaceur en avance) ; volant acier
  Ø 150 × 10 (≈ 1,4 kg) ; volumes morts ≈ 40 cm³, taux de compression ≈ 1,34.
- **Estimations** : chaleur dans le gaz ≈ 100-110 W ; Schmidt ≈ 0,94-1,05 J/cycle (≈ 7,6-8,4 W, limite
  haute) ; pression ≈ 78-131 kPa ; arbre **0,3-2,3 W** (valeur de calcul 1,2 W à 480 tr/min, plus probable
  0,3-1,2 W) ; électrique **≈ 0,65 W** (0,15-1,3 W ; X8 ≥ 0,3 W non garanti) ; global ≈ 0,2 % ; Carnot
  ≈ 47 % (le moteur en réalise ≈ 2,5 %). Calculs refaits par `logiciel/calculs_e08.py` (19/12/2026).
- **Refroidissement** : serpentin cuivre extérieur + mini-pompe 12 V (≈ 3 W, alimentée à part, comptée
  dans le bilan net → puissance nette négative assumée) + bidon 10 L à l'ombre.
- **Génératrice** : moteur CC 12-24 V par courroie GT2 60/20 (rapport 3) ; fusible 1 A, diode 1N5819,
  INA219, rhéostat ; charge optimale trouvée par l'essai (E13). Pas de moteur pas à pas (couple de détente).
- **Mesure (ESP32)** : 3 × MAX31855 (K Inconel au foyer et sur la tête chaude), 5 × DS18B20 (eau
  entrée/sortie → chaleur rejetée), **MPX4250AP** (pas le MPX5100AP, qui saturerait) + **AS5600** →
  diagramme p-V, Hall pour l'index, 2 × INA219 (génératrice 0x40, mini-cellule DNI 0x41), microSD, OLED.
  Calorimètre aluminium 0,486 kg pour la puissance au foyer ; frein de Prony pour l'arbre.
- **Broches prévues** : SPI 18/19/23, CS 5/16/17 (thermocouples) et 13 (SD), 1-Wire 4, I²C 21/22,
  pression GPIO 34, angle GPIO 35, index GPIO 27, buzzer 25, bouton 26.
- **Programme** (écrit le 25/12/2026, jamais essayé ; détail : README, rubrique 10) : `firmware/stirling_mesures/`, enregistreur sans
  actionneur, logique pure dans `mesures.h`. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026 : vrais capteurs 437 423 octets (33 %), simulation 425 139 octets (32 %) ; tests de la logique réussis. `MODE_SIMULATION true` par défaut. p-V à 2 kHz, retards des capteurs compensés.
  AS5600 relié **aussi à l'I²C** (sortie 10-90 %, filtre rapide). `logiciel/trace_pv.py` : dessin de la boucle. Tests : `tests/`, ceux
  en C++ exécutés par le compilateur ; **les relancer après toute modification**.
- **Plan B** : kit Stirling du commerce (référence de mesure, démonstration de secours ; pas au plein foyer).
- **Sécurité** : essais au soleil **seulement avec un encadrant**, lunettes de soudage **teinte 10 minimum** (la teinte 5 ne suffit pas : un
  miroir renvoie le soleil à ≈ 85 % de sa brillance), jamais regarder l'antenne, zone interdite (rayon ≥ 3 m
  autour du foyer + cône côté soleil), **défocaliser en tournant la parabole** (poignée côté arrière) en
  < 10 s, housse en secours, bouclier inox anti-débordement, extincteur ; PETG loin de la chaleur ; essais
  le matin ; ≥ 2 personnes + encadrant (README § 13, `docs/calculs.md` § 12).

## Budget

≈ 965 USD ≈ 171 500 FDJ (≈ 1 110 USD ≈ 197 200 FDJ avec 15 % d'imprévus), hors port, douane et usinage
extérieur. Détail : `docs/materiel.md`.

## Ce qui manque (à demander à l'équipe)

Antenne disponible (dimensions, type), **accès à un tour et à un poste TIG**, budget disponible, matériel
du fablab et instruments prêtables (tachymètre, oscilloscope, pyranomètre), fournisseurs et prix réels à
Djibouti (inox, tube rodé, graphite, miroirs), lieu d'essai au soleil validé, dates de présentation.

## Prochaines étapes

1. Commander les capteurs, étalonner (E0) ; essai S0 du programme sur une carte seule (`MODE_SIMULATION true`).
2. Récupérer l'antenne (E1), coller les miroirs, mesurer la température et la puissance au foyer (E2, E3).
3. En parallèle : plans cotés du moteur dans `plans/`, usinage du piston et essai de chute (E6).

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
