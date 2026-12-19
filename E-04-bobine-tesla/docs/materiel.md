# Matériel (E-04)

**Tous les prix sont des estimations** de vente en ligne (ordre de grandeur constaté sur les grands sites
de vente de composants), en dollars US, **hors frais de port et de douane**. 1 USD ≈ 177,7 FDJ (franc
arrimé au dollar). Aucun fournisseur à Djibouti n'a été vérifié : colonne « Où » = **À compléter**
quand l'équipe aura trouvé. Aucun achat n'a été fait (décembre 2026) : tout est **« À commander »**,
sauf ce que le fablab ou l'université peut prêter (à confirmer).

Statuts possibles : À commander / Commandé / Reçu / Fablab ou labo (prêté).

Les caractéristiques viennent du dimensionnement (`calculs.md`).

## 1. Bobines et mécanique

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Fil de cuivre émaillé | 0,25 mm (≈ AWG 30), bobine de 250 g | 1 | ≈ 560 m par 250 g (0,44 g/m, estimation) ; il en faut ≈ 253 m | Secondaire | ≈ 12 USD | À compléter | À commander |
| Tube PVC | Ø 75 mm extérieur, 1 m | 1 | PVC sec, sans charge métallique (tester : pas d'échauffement au four micro-ondes 30 s avec un verre d'eau) | Support du secondaire | ≈ 5 USD | À compléter | À commander |
| Tube PVC | Ø 110 mm, 0,5 m | 1 | | Support du primaire | ≈ 5 USD | À compléter | À commander |
| Câble souple silicone | 2,5 mm², 5 m | 1 | Isolant silicone (tient la chaleur et la HF) | Primaire (8 spires + liaisons) | ≈ 8 USD | À compléter | À commander |
| Gaine aluminium flexible + ruban aluminium | Ø 50 mm, 1 m ; ruban adhésif alu | 1 | Formée en tore Ø 150 mm (ou ruban alu sur un anneau en PETG/polystyrène) | Topload (chapeau) | ≈ 8 USD | À compléter | À commander |
| Vernis | polyuréthane ou résine époxy (2 à 4 couches) | 1 | Isolant, tient l'humidité saline | Protection du secondaire | ≈ 10 USD | À compléter | À commander |
| Filament PETG | 0,5 kg | 1 | Tient ≈ 75-80 °C (le PLA ramollit vers 55-60 °C) | Supports, bouchons du tube, boîtiers | ≈ 12 USD | À compléter | À commander |
| Socle et visserie | contreplaqué 15 mm, vis et entretoises **en nylon** | — | Aucune pièce métallique près du secondaire | Socle | ≈ 10 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 70 USD** | | |

## 2. Étage de puissance (côté secteur)

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| MOSFET | **IRFP460** (TO-247) | 4 (2 + 2 de rechange) | 500 V, 20 A, R_DS(on) 0,27 Ω | Demi-pont | ≈ 12 USD | À compléter (éviter les contrefaçons : marques connues) | À commander |
| Pont redresseur | KBPC3510 | 1 | 35 A, 1 000 V | Bus continu | ≈ 4 USD | À compléter | À commander |
| Condensateur de bus | 470 µF / 450 V électrochimique, 105 °C | 1 | Énergie ≈ 23 J à 311 V | Bus continu | ≈ 8 USD | À compléter | À commander |
| Condensateurs film | MKP 1 µF / 630 V (×2) + 0,47 µF / 630 V (×1) | 3 | Polypropylène, faible perte en HF | Point milieu + découplage | ≈ 8 USD | À compléter | À commander |
| Résistance de décharge | 47 kΩ / 5 W céramique | 2 (1 + 1) | Bus < 50 V en ≈ 40 s | Sécurité | ≈ 2 USD | À compléter | À commander |
| Thermistance CTN | 10D-20 | 2 | 10 Ω à froid | Limite le courant d'appel | ≈ 2 USD | À compléter | À commander |
| Porte-fusible + fusibles | 5 × 20 mm, **T4A** (temporisé) | 1 + 5 | | Protection secteur | ≈ 4 USD | À compléter | À commander |
| Coupure | interrupteur bipolaire + **bouton coup-de-poing d'arrêt d'urgence** à accrochage | 1 + 1 | Coupe phase et neutre | Arrêt d'urgence | ≈ 12 USD | À compléter | À commander |
| Refroidissement | radiateur ≈ 2 °C/W + ventilateur 12 V 80 mm + isolants silicone TO-247 | 1 | | Refroidir les MOSFET à 45 °C ambiants | ≈ 12 USD | À compléter | À commander |
| Câblage secteur | câble 3 × 1,5 mm² + fiche avec terre, borniers à vis | 1 | | Arrivée secteur | ≈ 8 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 72 USD** | | |

## 3. Commande côté bobine (driver)

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Driver de grille | **UCC27425P** (DIP-8) | 3 (1 + 2) | 4 A, une sortie inverseuse + une non inverseuse, 4-15 V | Attaque le TCG | ≈ 9 USD | À compléter | À commander |
| Logique | 74HC14 (×3), 74HC08 (×2), 74HC123 (×2) | 7 | 5 V | Mise en forme, ET logique, limiteur matériel 200 µs | ≈ 5 USD | À compléter | À commander |
| Tores ferrite | TX25/15/10, matériau N30 / 3E25 (ou Fair-Rite 77) | 4 | A_e ≈ 49 mm² | TCG, transformateur de courant, rechange | ≈ 10 USD | À compléter | À commander |
| Diodes | zeners 1N4745A 16 V (×8), Schottky 1N5819 (×10), UF4007 (×4) | 22 | | Protection des grilles, écrêtage de la rétroaction | ≈ 3 USD | À compléter | À commander |
| Petits composants | résistances, condensateurs céramique et film, plaque à pastilles, supports de CI | — | | | ≈ 10 USD | À compléter | À commander |
| Alimentation 12 V | bloc 12 V / 2 A + régulateur 5 V (7805 ou module) | 1 | | Driver, logique, ventilateur | ≈ 8 USD | À compléter | À commander |
| Récepteur fibre | module TOSLINK récepteur (type PLR135 / DLR1150) | 2 (1 + 1) | Sortie logique, sans lumière = 0 | Reçoit l'interrupteur | ≈ 4 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 49 USD** | | |

## 4. Interrupteur musical (côté opérateur, sur batterie)

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Microcontrôleur | **ESP32-S3-DevKitC-1** | 1 | USB natif (MIDI par USB possible), ADC1 sur GPIO 1-10 | Génère les rafales | ≈ 15 USD | À compléter | À commander |
| Émetteur fibre + câble | module TOSLINK émetteur (type PLT133 / DLT1150) ×2 + câble optique **5 m** | 1 | Isolation galvanique totale entre l'opérateur et la bobine | Liaison sûre | ≈ 10 USD | À compléter | À commander |
| Entrée audio et réglages | comparateur LM393, prise jack 3,5 mm, 2 potentiomètres 10 kΩ, interrupteur à clé (armement), bouton d'arrêt, LED | 1 lot | | Mode audio, réglage T_on et volume | ≈ 8 USD | À compléter | À commander |
| Écran (option) | OLED SSD1306 0,96" I²C | 1 | | Afficher mode, T_on, rapport cyclique | ≈ 5 USD | À compléter | À commander |
| Batterie | batterie USB 5 V (10 000 mAh) | 1 | Aucune liaison au secteur pendant les essais | Alimente l'interrupteur | ≈ 12 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 50 USD** | | |

## 5. Étape 1 : slayer exciter

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Lot slayer | BD139 (×3), potentiomètre 47 kΩ, résistance 4,7 kΩ, LED, fil émaillé 0,2 mm (100 g), tube PVC Ø 32 mm, coupleur de piles 9 V | 1 | Voir `calculs.md` § 7 | Démonstration basse tension de la résonance | ≈ 10 USD | À compléter | À commander |

## 6. Sécurité et mesure

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Wattmètre de prise | prise wattmètre 230 V / 16 A | 1 | Puissance, énergie, facteur de puissance | **Mesure de la puissance absorbée** | ≈ 15 USD | À compléter | À commander |
| Terre HF | piquet de terre cuivré + tresse de cuivre 3 m | 1 | Liaison courte et large | Terre du bas du secondaire | ≈ 20 USD | À compléter (à valider avec les encadrants) | À commander |
| Démonstration | tubes néon / tube fluorescent | 2 | | S'allument à distance (champ HF) | ≈ 5 USD | À compléter | À commander |
| Balisage | ruban de balisage, 2 panneaux « Danger haute tension » | 1 lot | | Zone de sécurité de 3 m | ≈ 10 USD | À compléter | À commander |
| Perche de décharge | tige isolante + fil relié à la terre | 1 | Fabrication maison | Décharger le topload et le bus avant de toucher | ≈ 5 USD | Fablab | À fabriquer |
| **Sous-total** | | | | | **≈ 55 USD** | | |

## 7. Matériel de laboratoire (à emprunter si possible)

| Pièce | Caractéristiques utiles | Rôle | Prix si achat (estimation) | Statut |
|---|---|---|---|---|
| Autotransformateur variable (variac) | 0-250 V, ≥ 1 kVA | Monter la tension progressivement (étape secteur) | ≈ 100 USD | À compléter (labo de l'université ?) |
| Transformateur d'isolement | 230/230 V, ≥ 500 VA | Isole la bobine du réseau | ≈ 90 USD | À compléter |
| Oscilloscope + sondes ×10 | ≥ 20 MHz, 2 voies | Mesure de f₀, des grilles, du courant primaire | — | À compléter (labo) |
| Générateur de fonctions (GBF) | jusqu'à 1 MHz au moins | Mesure de f₀ à basse puissance (E2) | — | À compléter (labo) |
| Pont LCR | mesure jusqu'à 100 mH | Inductance du secondaire (E1) | — | À compléter (labo) |
| Alimentation de laboratoire | 0-30 V (ou 0-60 V), limitation de courant | Étape basse tension | — | À compléter (fablab) |
| Extincteur CO₂ | | Feu d'origine électrique | — | À compléter (salle d'essai) |
| Thermomètre infrarouge | | Température des radiateurs sans contact | ≈ 15 USD | À compléter |

## Outillage

Fer à souder, multimètre (catégorie CAT III 600 V au minimum pour le bus), imprimante 3D (PETG), perceuse,
pince à dénuder. Un **tour ou une bobineuse** simple (moteur lent + compte-tours) aide beaucoup pour le
secondaire : voir `fabrication.md`. Disponibilité au fablab : **À compléter**.

## Budget

| Poste | Estimation |
|---|---|
| 1. Bobines et mécanique | ≈ 70 USD |
| 2. Puissance | ≈ 72 USD |
| 3. Driver | ≈ 49 USD |
| 4. Interrupteur musical | ≈ 50 USD |
| 5. Slayer exciter | ≈ 10 USD |
| 6. Sécurité et mesure | ≈ 55 USD |
| **Total (labo prêté)** | **≈ 306 USD ≈ 54 400 FDJ** |
| Avec 15 % d'imprévus | ≈ 352 USD ≈ 62 500 FDJ |
| Si variac **et** transformateur d'isolement doivent être achetés | + ≈ 190 USD → **≈ 542 USD ≈ 96 300 FDJ** |

Frais de port et de douane **non compris**. **Budget réel : À compléter** (factures).

## Matériel à éviter, et pourquoi

| Matériel | Pourquoi on ne le prend pas |
|---|---|
| Transformateur de four micro-ondes (MOT), transformateur de néon, bobine à éclateur | Courant de court-circuit mortel au secondaire, aucune limitation ; ce n'est pas la solution « à semi-conducteurs » promise |
| Driver « ZVS » + transformateur de télévision (flyback) | Haute tension continue dangereuse, pas de résonance d'un circuit LC à montrer : hors sujet |
| Kit commercial « bobine Tesla musicale 15-24 V » tout fait | Ne montre pas la conception (objectif pédagogique) ; peut servir de **comparaison** seulement si le budget le permet |
| Condensateurs électrochimiques au point milieu du demi-pont | Ne supportent pas le courant haute fréquence : chauffent et peuvent exploser → MKP polypropylène |
| Condensateurs céramique ordinaires sur le bus 311 V | Tension et courant HF insuffisants |
| 1N4007 pour les protections rapides | Trop lente à 300 kHz → Schottky (1N5819) ou ultra-rapide (UF4007) |
| Module INA219 / INA226 pour mesurer la puissance | Limité à 26 V / 36 V : **inutilisable sur un bus de 311 V** → wattmètre de prise côté secteur |
| PC **branché au secteur** relié en USB à l'interrupteur pendant le fonctionnement | Boucle de masse, perturbations HF, risque pour le PC → morceaux enregistrés dans l'ESP32 ; en option, PC portable **sur batterie**, hors de la zone |
| Liaison électrique (fil) entre l'interrupteur et la bobine | L'opérateur serait relié à l'électronique de puissance → **fibre optique obligatoire** |
| Pièces en PLA, vis métalliques près du secondaire | PLA mou à la chaleur de Djibouti ; le métal attire les arcs et chauffe par induction |
| Masse d'oscilloscope reliée au bus non isolé | Court-circuit franc via la terre de l'oscilloscope → transformateur d'isolement **sur la bobine** (jamais sur l'oscilloscope) ou sonde différentielle |
