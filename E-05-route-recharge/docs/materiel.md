# Matériel (E-05)

**Tous les prix sont des estimations** de vente en ligne (ordre de grandeur constaté sur les grands sites
de vente de composants), en dollars US, **hors frais de port et de douane**. 1 USD ≈ 177,7 FDJ (franc
arrimé au dollar). Aucun fournisseur à Djibouti n'a été vérifié : colonne « Où » = **à compléter** quand
l'équipe aura trouvé. Aucun achat n'a été fait (19/12/2026) : tout est **« À commander »**, sauf ce que le
fablab ou l'université peut prêter (à confirmer).

Statuts possibles : À commander / Commandé / Reçu / Fablab (prêté).

## 1. Électronique de la piste

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Carte ESP32 | ESP32-DevKitC (ESP32-WROOM-32) | 2 (1 + 1 de rechange) | 3,3 V, LEDC jusqu'à plusieurs MHz, ESP-NOW, 20 GPIO utilisables | Cerveau de la piste | ≈ 14 USD | À compléter | À commander |
| Driver de demi-pont | **IR2184** (DIP-8) | 10 (8 + 2) | VCC 10-20 V (source 12 V séparée), entrées compatibles 3,3 V (à vérifier), temps mort ≈ 0,4 µs, broche SD **active au niveau haut** (SD = 1 : coupé) | Commande les 2 MOSFET d'une bobine | ≈ 15 USD | À compléter | À commander |
| MOSFET canal N | **IRFZ44N** (TO-220) | 18 (16 + 2) | 55 V, ≈ 17,5 mΩ, grille commandée en 15 V | Interrupteurs du demi-pont | ≈ 12 USD | À compléter | À commander |
| Diode rapide de bootstrap | UF4007 | 10 | 1 000 V, récupération 75 ns | Alimente le côté haut de l'IR2184 | ≈ 2 USD | À compléter | À commander |
| Condensateurs céramique | 1 µF 50 V (bootstrap), 100 nF, 10 µF 25 V | 10 de chaque | — | Bootstrap, découplage | ≈ 5 USD | À compléter | À commander |
| Résistances | 10 Ω (grilles), 10 kΩ (SD vers le 3,3 V, tirages), 1 kΩ, 4,7 kΩ | 20 de chaque | 1/4 W | Grilles, tirages, filtres | ≈ 2 USD | À compléter | Fablab ? |
| Capteur à effet Hall | **DRV5023** (TO-92) ; à défaut A3144 (alimenté en 5 V) | 10 (8 + 2) | Unipolaire, sortie à collecteur ouvert, 2,5-38 V | Détecte l'aimant du véhicule au-dessus de chaque bobine | ≈ 12 USD | À compléter | À commander |
| Mesure de puissance | Module **INA219** | 1 | Bus ≤ 26 V, shunt 0,1 Ω → 3,2 A max, I²C | Puissance d'entrée de la piste | ≈ 3 USD | À compléter | À commander |
| Sonde de température | **DS18B20** (boîtier TO-92 ou étanche) | 4 | −55 à +125 °C, ± 0,5 °C, 1-Wire | Bobine, `C1`, `Lf`, ambiance | ≈ 8 USD | À compléter | À commander |
| Régulateurs 5 V et 12 V | Module abaisseur **MP1584** | 3 (5 V, 12 V, 1 de rechange) | Entrée ≤ 28 V, ≈ 2 A ; le module 12 V demande une entrée ≥ 15 V (à 6 V : 2ᵉ sortie de l'alimentation de labo) | 5 V : ESP32 et capteurs Hall ; 12 V : alimentation des drivers IR2184 | ≈ 3 USD | À compléter | À commander |
| Fusible | Porte-fusible + fusibles 5 × 20 mm 3 A | 1 + 5 | — | Protection du bus | ≈ 3 USD | À compléter | À commander |
| Diode de protection | Schottky 5 A (SB560 ou équivalent) | 1 | — | Inversion de polarité du bus | ≈ 1 USD | À compléter | À commander |
| Arrêt d'urgence | Bouton à coup de poing, contact NF 10 A | 1 | — | Coupe le + du bus 15 V | ≈ 6 USD | À compléter | À commander |
| Bouton d'arrêt logiciel | Poussoir NF | 1 | — | Arrêt par le programme | ≈ 1 USD | À compléter | Fablab ? |
| Plaques à souder, borniers, connecteurs, fils | — | lot | Fils de 1 mm² pour le bus | Câblage des 8 étages | ≈ 15 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 102 USD** | | |

## 2. Bobines et résonance

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Fil de Litz | **0,1 mm × 60 brins**, isolé soie ou émail (Ø extérieur ≈ 1,0-1,1 mm) | 50 m | Section ≈ 0,47 mm² ; ≈ 3 m par bobine | 11 bobines + essais | ≈ 30 USD | À compléter | À commander |
| Condensateurs film | Polypropylène **MKP / FKP**, ≥ 250 V DC, pas de 10-15 mm (WIMA, Kemet R76, Vishay MKP1837 ou équivalent) | voir détail | Faibles pertes, stables, courant admissible à 100 kHz (fiche) | `C1` 220 nF (2 × 100 nF + 22 nF), `Cf` 470 nF (2 × 220 nF + 33 nF), `C2` 150 nF (100 + 47 nF) et assortiment 10 / 22 / 33 / 47 nF pour l'accord | ≈ 20 USD | À compléter | À commander |
| Tore à poudre de fer | **T106-2** (Micrometals, rouge) | 10 | AL ≈ 13,5 nH/spire², bon jusqu'à plusieurs MHz | Inductance `Lf` ≈ 5,6 µH (≈ 20 spires de Litz) | ≈ 15 USD | À compléter | À commander |
| Feuille de ferrite souple (option) | Feuille ferrite pour Qi / NFC, 100 × 100 mm, ≈ 0,3-0,5 mm | 4 | Perméabilité élevée à 100 kHz | Essai T10 : meilleur couplage, moins de champ vers le bas | ≈ 15 USD | À compléter | À commander (option) |
| Colle / vernis | Époxy 2 composants ou vernis d'imprégnation | 1 | Tenue > 100 °C | Fixer les spires | ≈ 5 USD | À compléter | Fablab ? |
| Gaine thermorétractable, scotch Kapton | — | lot | — | Isolation des sorties de bobine | ≈ 5 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 90 USD** (≈ 75 USD sans la ferrite) | | |

Solution de repli si le Litz n'est pas trouvé : fil émaillé 0,4 mm (Q plus faible, ≈ 30 estimé) ou
bobines Qi du commerce (type A11, ≈ 6 µH, Ø ≈ 43-53 mm) ; dans ce cas, refaire les calculs de
`calculs.md` (valeurs de `C1`, `Cf`, `C2`, `Lf`).

## 3. Véhicule

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Carte ESP32-C3 | ESP32-C3 Super Mini | 2 (1 + 1) | 22 × 18 mm, ESP-NOW, ADC, ≈ 50-80 mA en émission | Cerveau du véhicule | ≈ 8 USD | À compléter | À commander |
| Mesure de puissance | Module **INA219** | 1 | Bus ≤ 26 V | Puissance reçue à la sortie du pont de diodes | ≈ 3 USD | À compléter | À commander |
| Diodes Schottky | **SS34** (3 A, 40 V) | 8 (4 + 4) | Chute ≈ 0,4-0,5 V | Pont redresseur | ≈ 2 USD | À compléter | À commander |
| Condensateur de filtrage | 470 µF 35 V faible ESR | 4 | — | Lissage après le pont | ≈ 2 USD | À compléter | À commander |
| Diode TVS | **SMBJ20A** | 4 | Claquage ≈ 22 V | Protège contre la surtension à vide | ≈ 2 USD | À compléter | À commander |
| Module abaisseur à courant limité | Module **CC/CV** à LM2596 ou XL4015 (réglages tension et courant) | 2 (1 + 1) | Entrée 7-35 V (36-40 V max selon le modèle), courant réglable | Recharge des supercondensateurs à 5,2 V / 1 A | ≈ 6 USD | À compléter | À commander |
| Supercondensateurs | **2,7 V 25 F** cylindriques (Ø ≈ 16-18 mm) | 4 (2 + 2) | ESR quelques dizaines de mΩ, **65 °C max** en général (vérifier la fiche) | Stockage d'énergie (2 en série = 12,5 F, 5,4 V) | ≈ 10 USD | À compléter | À commander |
| Carte d'équilibrage 2S pour supercondensateurs | Module « 2S 2,7 V balance » | 2 | Limite chaque élément à ≈ 2,7 V | Évite qu'un élément dépasse 2,7 V | ≈ 3 USD | À compléter | À commander |
| Convertisseur élévateur | **MT3608** | 2 | Entrée 2-24 V, réglé à 5 V | Alimente l'ESP32-C3 et les moteurs depuis les supercondensateurs | ≈ 2 USD | À compléter | À commander |
| Driver de moteurs | **DRV8833** | 2 | 2,7-10,8 V, 2 × 1,5 A | Commande des moteurs | ≈ 3 USD | À compléter | À commander |
| Motoréducteurs | **N20 6 V 300 tr/min** + roues Ø 34 mm | 3 moteurs + 4 roues | ≈ 0,1 A en charge légère (à mesurer) | Propulsion (2 + 1 de rechange) | ≈ 14 USD | À compléter | À commander |
| Roulements | 623ZZ (3 × 10 × 4 mm) | 6 | — | Galets de guidage contre les rails | ≈ 4 USD | À compléter | À commander |
| Aimants néodyme | Disque **8 × 3 mm** N35-N42 | 10 | — | Déclenchent les capteurs Hall | ≈ 4 USD | À compléter | À commander |
| Petit matériel véhicule | Interrupteur, porte-fusible + fusibles 2 A, connecteurs JST, résistance de décharge 10 Ω 5 W, résistances 100 kΩ / 68 kΩ | lot | — | Sécurité, câblage | ≈ 5 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 68 USD** | | |

## 4. Piste et mécanique

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Contreplaqué | 1 200 × 250 × 12 mm | 1 | — | Base de la piste | ≈ 15 USD | À compléter (Djibouti) | À commander |
| Acrylique (PMMA) ou polycarbonate | 2 mm, 1 200 × 200 mm (ou 2 × 600 mm) | 1 | Isolant, transparent, non magnétique | Couvercle de la piste | ≈ 20 USD | À compléter | À commander |
| Tasseaux | 10 × 15 mm, 1,2 m | 2 | — | Rails de guidage | ≈ 5 USD | À compléter | À commander |
| Filament **PETG** | 1,75 mm | 1 kg | Tenue ≈ 70 °C | Supports de bobines, gabarits, châssis | ≈ 25 USD | À compléter | À commander |
| Visserie **laiton ou nylon** | M3 et vis à bois laiton | lot | **Non magnétique** | Fixations près des bobines | ≈ 8 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 73 USD** | | |

## 5. Charges et mesure

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Résistances de puissance | Boîtier aluminium 25 W : 4,7 / 10 / 15 / 22 / 33 Ω | 5 | À visser sur un dissipateur | Charges du banc (T2 à T4) | ≈ 12 USD | À compléter | À commander |
| Thermomètre infrarouge | Pistolet IR, −50 à 380 °C | 1 | — | Températures (T5) | ≈ 15 USD | À compléter | Fablab ? |
| **Sous-total** | | | | | **≈ 27 USD** | | |

## Total

| Groupe | Prix estimé |
|---|---|
| 1. Électronique de la piste | ≈ 102 USD |
| 2. Bobines et résonance | ≈ 90 USD |
| 3. Véhicule | ≈ 68 USD |
| 4. Piste et mécanique | ≈ 73 USD |
| 5. Charges et mesure | ≈ 27 USD |
| **Total** (somme : ≈ 360 USD) | **≈ 360 USD ≈ 64 000 FDJ** |
| **Avec 15 % d'imprévus** | **≈ 415 USD ≈ 73 700 FDJ** |

**Non compris** : frais de port et de douane (à compléter), et le matériel supposé prêté.

## Outillage et matériel supposés prêtés (à confirmer)

| Outil | Pourquoi | Si non disponible |
|---|---|---|
| **Alimentation de laboratoire** 0-30 V / 3 A, limitation de courant | Bus de la piste, premiers essais à 6 V, protection | ≈ 50 USD à ajouter au budget |
| **Oscilloscope** (2 voies, ≥ 20 MHz) | Régler la résonance, voir le temps mort, la phase courant / tension | Indispensable : demander à l'université |
| Pont de mesure **LCR** (ou multimètre avec mesure d'inductance) | Mesurer L et Q des bobines | Méthode par résonance (`fabrication.md`), avec l'oscilloscope |
| Générateur de fonctions | Mesure par résonance | L'ESP32 peut générer le signal |
| Multimètre (×2) | Tensions, étalonnage de l'ADC | — |
| Fer à souder, pince à dénuder, vernis | Câblage | — |
| Imprimante 3D | Supports, gabarits, châssis | Faire imprimer à l'extérieur (à compléter) |
| Défonceuse ou scie cloche Ø 74 mm, scie | Lamages de la base | Coller les supports sur la base au lieu de les encastrer (+ 4 mm de distance) |

## Matériel à éviter, et pourquoi

| Matériel | Pourquoi on le refuse |
|---|---|
| **PLA** | Ramollit vers 55-60 °C : chaleur de Djibouti + bobines tièdes. PETG partout |
| **Condensateurs céramique X7R / Y5V** pour la résonance | Leur valeur varie avec la tension et la température (jusqu'à −50 %) : la résonance se dérègle. Seuls le film polypropylène ou la céramique C0G conviennent |
| **Condensateurs électrolytiques** pour la résonance | Polarisés, pertes énormes à 100 kHz : ils chauffent et peuvent éclater |
| **Vis, rondelles, équerres en acier** près des bobines | Courants de Foucault : ils chauffent et décalent la fréquence de résonance |
| **Modules « chargeur sans fil 5 V » / XKT-412** | Boîtes noires à fréquence fixe : on ne peut ni commuter les bobines ni mesurer proprement. Seulement pour une vidéo de démonstration |
| **Circuit Royer « ZVS » de chauffage par induction** | Aucune commande, courants de plusieurs dizaines d'ampères, chauffe tout objet métallique |
| **Batterie LiPo** sur le véhicule | Risque d'incendie, vieillit vite à la chaleur, demande un circuit de charge dédié. Les supercondensateurs suffisent |
| **IR2104** à la place de l'IR2184 | Entrée haute garantie à partir de 3 V seulement : marge trop faible avec les 3,3 V de l'ESP32 |
| **A3144 alimenté en 3,3 V** | Ne fonctionne pas sous 4,5 V. L'alimenter en 5 V avec la sortie tirée à 3,3 V, ou prendre un DRV5023 |
| **Fil émaillé épais** (≥ 0,8 mm) | Effet de peau (δ ≈ 0,21 mm à 100 kHz) : résistance en alternatif élevée, Q bas |
| **INA219 au-delà de 3,2 A** | Shunt de 0,1 Ω : saturé. Suffisant ici (courant moyen du bus ≈ 1,2 A estimé à 5 mm ; 2,6 A eff. seulement en alternatif dans Lf et les MOSFET) |
| **Supercondensateur branché directement** sur la sortie redressée | Vide, c'est un court-circuit : courant non limité. Toujours le module CC/CV |
