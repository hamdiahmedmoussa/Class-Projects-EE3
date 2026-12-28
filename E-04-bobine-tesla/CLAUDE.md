# Projet E-04 : La bobine Tesla musicale

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II
(exploration scientifique). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste
chez le coordinateur (dépôt public : aucun nom). Langue de travail : **français**, explications simples,
étape par étape.

## Ce qui a été promis (dossier de présentation)

Question : moduler des arcs électriques au rythme d'une musique. Solution : **bobine Tesla à
semi-conducteurs, accordée en résonance**, décharges modulées par un signal musical. Fonctions : arcs
visibles, modulés par la musique, démonstration de la résonance et de la haute fréquence. Lien au cours :
**résonance d'un circuit LC**, démonstration mesurée devant un public. Composants : bobines primaire et
secondaire, électronique de commutation, modulateur audio. Mesures : **fréquence de résonance, longueur
des arcs, puissance absorbée**. Faisabilité « ambitieuse ». Vigilance : **haute tension, encadrement par un
enseignant et zone de sécurité obligatoires**.

## Statut (19/12/2026)

Dossier de conception complet (README 18 rubriques + docs). **Programme de l'interrupteur écrit le 25/12/2026.
Rien de commandé, rien de fabriqué, aucun essai.** Tous les chiffres sont des estimations.

## Décisions prises

- **Type** : **SSTC demi-pont** (pas d'éclateur, pas de ZVS/flyback, DRSSTC = suite éventuelle).
- **Secondaire** : PVC Ø 75 mm, 300 mm bobinés, fil émaillé 0,25 mm, ≈ 1 070 spires, ≈ 253 m, ≈ 89 Ω,
  **L ≈ 19 mH** (Wheeler), C propre ≈ 5 pF (Medhurst). Vernis 2-4 couches (air salin).
- **Topload** : tore gaine alu Ø 50 mm, diamètre 150 mm, ≈ 12 pF isolé / ≈ 9 pF effectifs ; C totale
  ≈ 14 pF → **f₀ ≈ 310 kHz** (270-330), ≈ 515 kHz sans topload. Q ≈ 190, τ ≈ 190 µs.
- **Primaire** : 8 spires câble silicone 2,5 mm² sur Ø 110 mm, prises à 5-6-7, ≈ 8 µH, k ≈ 0,25.
- **Puissance** : 2 × **IRFP460** (500 V, 20 A), point milieu 2 × 1 µF MKP 630 V, découplage 0,47 µF MKP,
  bus 470 µF / 450 V (≈ 23 J) + **décharge 47 kΩ / 5 W** (< 50 V en ≈ 40 s), CTN 10 Ω, fusible T4A,
  pont KBPC3510, arrêt d'urgence bipolaire. Courant primaire estimé 10-20 A crête à 311 V.
- **Commande côté bobine (logique câblée, pas de programme)** : récepteur TOSLINK → **74HC123 limiteur
  200 µs** → 74HC08 (ET) ← 74HC14 ← **TC de rétroaction** (50 spires, 100 Ω, 2 × 1N5819) sur le fil de
  terre du secondaire → **UCC27425** (12 V) → 1 µF → **TCG** TX25 10 spires trifilaires (B ≈ 0,045 T) →
  5,6 Ω, 10 kΩ, zeners 16 V tête-bêche. Sans lumière dans la fibre = arrêt.
- **Interrupteur musical** : **ESP32-S3-DevKitC-1 sur batterie**, fibre TOSLINK 5 m. Limites
  **T_on ≤ 150 µs, rapport cyclique ≤ 10 %**, notes 36-84 (65-1 047 Hz), 2 voix max. Modes : audio
  (LM393 → GPIO 5), mélodies en mémoire, MIDI USB en option (PC sur batterie uniquement), test (100, 300,
  600 Hz). Broches : sortie fibre GPIO 4, pots GPIO 1/2, clé d'armement GPIO 6, arrêt NF GPIO 7, OLED
  GPIO 8/9, bouton mode GPIO 10, LED GPIO 15.
- **Progression** : slayer exciter 9-12 V (≈ 1,6 MHz) → f₀ au GBF → interrupteur → commande sans
  puissance → SSTC 24/48 V (labo, **avec encadrant**) → secteur via **transformateur d'isolement + variac**, avec encadrant.
- **Mesures** : f₀ au GBF à basse puissance (E2) et en fonctionnement (E6) ; arcs vers une cible à la
  terre sur rail, critère « 1 fois sur 2 » (E8, objectif ≥ 10 cm) ; puissance au **wattmètre de prise**
  (E9, estimé 30-120 W à D = 5-10 %). Pas d'INA219/INA226 (limités à 26-36 V).
- **Sécurité** : essais de la SSTC E6 (24-48 V) et E7-E11 (secteur) **seulement avec un encadrant**, zone de 3 m, deux personnes
  (une à l'arrêt d'urgence), bus mesuré < 30 V avant de toucher, perche de décharge, porteurs
  d'implants interdits, jamais de masse d'oscilloscope sur le bus.

## Programme (écrit le 25/12/2026, jamais essayé)

`firmware/interrupteur_musical/` : limites et armement dans `limites.h`, notes dans `musique.h` (logique pure) ; détail : README, rubrique 10. Compilation ESP32-S3 (carte 4.0.0) réussie le 26/12/2026 : vraie utilisation 353 681 octets (26 %), essai sur table 341 529 (26 %), MIDI USB 430 301 (32 %) ; tests de la logique réussis.
`emettreRafale()` est la seule fonction qui allume la fibre ; elle passe toujours par `permettre()`. Durée faite par le RMT.
`ESSAI_SUR_TABLE true` par défaut : la fibre reste éteinte. Tests : `tests/`, ceux en C++ exécutés par le compilateur ; **les relancer
après toute modification**. `logiciel/resonance.py` : f0 et Q (S0, E2).

## Budget

≈ 306 USD ≈ 54 400 FDJ (≈ 352 USD avec 15 % d'imprévus) si le labo prête variac, transformateur
d'isolement et appareils ; ≈ 542 USD s'il faut acheter variac et transformateur. Hors port et douane.
Détail : `docs/materiel.md`.

## Ce qui manque (à demander à l'équipe)

Budget disponible, matériel du labo / fablab (variac, transformateur d'isolement, oscilloscope, GBF, pont
LCR, alimentation de labo, imprimante 3D), salle d'essai et terre validées par les encadrants,
disponibilité des encadrants pour les essais secteur, fournisseurs et prix réels à Djibouti, dates de
présentation.

## Prochaines étapes

1. Essai S0 sur une carte ESP32-S3 seule (`ESSAI_SUR_TABLE true`).
2. À réception du matériel : bobiner le secondaire, E1 et E2 ; slayer exciter (E3).
3. Interrupteur (E4), carte de commande (E5), puis SSTC 24-48 V (E6).

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
