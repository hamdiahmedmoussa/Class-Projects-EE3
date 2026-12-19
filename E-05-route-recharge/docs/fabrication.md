# Fabrication (E-05)

Étapes dans l'ordre du plan de réalisation (README, rubrique 11). **Rien n'a encore été fabriqué**
(19/12/2026). Ajouter une photo de chaque étape dans `docs/photos/` (nom : `AAAA-MM-JJ_etape_description.jpg`).

Règles générales :

- Impression 3D en **PETG** (jamais de PLA : chaleur de Djibouti).
- **Aucune pièce en acier à moins de 5 cm des bobines** : vis en laiton ou en nylon, pas d'équerre métallique.
- Le matériel prêté (imprimante, défonceuse, oscilloscope) est à confirmer avec le fablab.

## Réglages d'impression (PETG)

| Réglage | Valeur conseillée | Remarque |
|---|---|---|
| Buse / plateau | 235-245 °C / 75-85 °C | Selon la marque du filament |
| Hauteur de couche | 0,2 mm | 0,16 mm pour le gabarit d'enroulement (rainure précise) |
| Parois | 4 | Solidité des supports |
| Remplissage | 30 % (supports de bobine), 40 % (châssis), 100 % (cales de mesure) | Cales pleines : épaisseur exacte |
| Ventilateur | 30-50 % | Le PETG colle mal entre couches si trop refroidi |
| Vitesse | 40-50 mm/s | — |
| Vérification | Mesurer chaque cale au pied à coulisse ; noter l'écart | La précision de la distance en dépend |

## Étape 0 : bobines

### 0.1 Gabarit d'enroulement

Imprimer un disque de Ø 80 mm avec un moyeu de Ø 40 mm et deux flasques espacées de 1,2 mm (épaisseur
d'une spire de Litz), ou un disque à rainure spirale de pas ≈ 1,05 mm. Prévoir une fente au centre pour
sortir le début du fil.

### 0.2 Enroulement (pour chaque bobine)

1. Couper ≈ 3,2 m de fil de Litz. Laisser 20 cm libres au centre (sortie intérieure).
2. Enrouler **15 spires jointives** à plat, du centre vers l'extérieur, en gardant le fil tendu et bien
   à plat (pas de chevauchement).
3. Sortie extérieure : 20 cm. Repérer le **début** (intérieur) par un point de vernis : toutes les
   bobines doivent être enroulées **dans le même sens**.
4. Fixer les spires avec quelques gouttes d'époxy ou de vernis, laisser sécher 24 h, démouler.
5. Mesurer : Ø intérieur, Ø extérieur, nombre de spires. Noter dans la fiche T0.

### 0.3 Dénuder le fil de Litz (point délicat)

Chaque brin est isolé : il faut que **tous** les brins soient mis à nu, sinon la résistance augmente.

1. Retirer la gaine soie éventuelle sur 1 cm.
2. Tremper l'extrémité dans un bain de soudure (fer à 400-450 °C avec beaucoup d'étain, ou petit creuset)
   jusqu'à ce que l'émail brûle et que l'étain mouille tous les brins.
3. Vérifier à l'ohmmètre : la résistance en continu doit être proche de 0,1 Ω (≈ 0,095 Ω calculés). Une
   valeur nettement plus forte indique des brins non soudés.
4. Ventiler : les fumées d'émail brûlé sont irritantes.

### 0.4 Mesurer L et Q

- **Avec un pont LCR** à 100 kHz : lire L et Q (ou R série).
- **Sans pont LCR (méthode par résonance)** : mettre la bobine en série avec un condensateur film connu
  (par exemple 150 nF) et une résistance de 10 Ω ; alimenter avec un signal sinusoïdal ou carré
  (générateur, ou ESP32 à travers le demi-pont à 6 V) ; chercher la fréquence où la tension sur la
  résistance est maximale (f0). Alors :

```
L = 1 / ((2π f0)² · C)
Q ≈ f0 / (f2 − f1)      (f1, f2 : fréquences où le courant vaut 0,707 fois le maximum)
```

  (corriger Q de l'effet de la résistance de 10 Ω si besoin).

### 0.5 Inductances Lf

1. Bobiner 22 spires de Litz régulièrement réparties sur un tore T106-2.
2. Mesurer L ; retirer une spire à la fois jusqu'à ≈ 5,6 µH.
3. Fixer avec une goutte de colle ; étiqueter.

### 0.6 Accord des condensateurs

Pour chaque bobine de la piste, à partir de L mesuré :

```
C1 = 1 / (ω · (ωL1 − ωLf))        Cf = 1 / (ω² · Lf)
```

Composer chaque valeur avec 2 ou 3 condensateurs film en parallèle (assortiment 10 / 22 / 33 / 47 /
100 / 220 nF). Noter la composition retenue pour chaque bobine dans la fiche T0.

## Étape 1 : un étage de puissance (demi-pont)

1. Sur une plaque à souder, monter un étage : IR2184, 2 IRFZ44N, diode UF4007, condensateur de bootstrap
   1 µF, résistances de grille 10 Ω, résistance de 10 kΩ de SD vers le **3,3 V** (SD = 1 coupe le driver), alimentation du driver par la source **12 V** séparée, découplage 10 µF + 100 nF.
2. **Boucle de puissance la plus courte possible** : condensateur de découplage, MOSFET haut, MOSFET bas
   très proches les uns des autres ; fils de 1 mm² pour le bus.
3. Masse en étoile : la masse de l'ESP32 et des capteurs rejoint la masse de puissance en **un seul point**.
4. Premier essai **sans bobine** : point milieu sur une résistance de 10 Ω en série avec un condensateur
   de 1 µF (essai T1), bus à 6 V (drivers sur la source 12 V), alimentation limitée à 0,5 A.
5. Oscilloscope sur le point milieu : signal carré propre de 0 à 6 V à 100 kHz, temps mort visible
   (≈ 0,4 µs), pas d'oscillation forte sur les fronts. Si oscillations : rapprocher le découplage,
   raccourcir les fils de grille.
6. Vérifier que SD au niveau **haut** (1) arrête tout, que SD au niveau bas (0) laisse passer le signal, et qu'à la mise sous tension de l'ESP32 la sortie reste à zéro.

Puis, une fois l'étape 3 (banc) validée, fabriquer les 8 étages identiques (2 étages par plaque à souder,
4 plaques), avec un connecteur par étage : +U_bus, +12 V (driver), masse, IN, SD, sortie point milieu.

## Étape 2 : banc de mesure (une paire de bobines)

1. Imprimer le **gabarit de mesure** : un plateau inférieur qui tient la bobine émettrice, un chariot
   supérieur qui tient la bobine réceptrice, posé sur des **cales** (2, 5, 10, 15, 20, 30 mm) et coulissant
   sur une **glissière graduée** (décalage de 0 à 50 mm, repères tous les 5 mm).
2. La distance se mesure **de surface de bobine à surface de bobine** (noter l'épaisseur des supports).
3. Monter le réseau LCC (Lf, Cf, C1) sur un petit bornier près de la bobine émettrice ; côté récepteur,
   C2 puis le pont de diodes SS34, le condensateur de 470 µF, la TVS, l'INA219 et une **résistance de
   puissance** vissée sur un dissipateur.
4. Fixer une sonde DS18B20 avec du ruban Kapton sur la bobine émettrice, une sur C1, une sur Lf.

## Étape 3 : électronique du véhicule (sur le banc d'abord)

1. Régler le module CC/CV **avant** de brancher les supercondensateurs : à vide, tension de sortie à
   **5,20 V** (multimètre) ; sortie en court-circuit à travers l'ampèremètre, courant à **1,0 A**.
2. Monter les 2 supercondensateurs en série avec la carte d'équilibrage ; vérifier la polarité deux fois.
3. Fusible de 2 A au plus près du + des supercondensateurs, puis interrupteur.
4. Diviseur 100 kΩ / 68 kΩ vers l'ADC de l'ESP32-C3 ; étalonner au multimètre (3 points : 2, 3,5 et 5 V).
5. Régler le MT3608 à 5,0 V **à vide** avant de brancher l'ESP32-C3 et le DRV8833.
6. Résistance de décharge 10 Ω 5 W avec deux pinces, rangée avec le véhicule.

## Étape 4 : la piste

### 4.1 Base

1. Contreplaqué 1 200 × 250 × 12 mm ; tracer l'axe central.
2. Repérer 8 centres de bobine au pas de **80 mm**, le premier à **320 mm** du bord de départ (les 8 bobines
   équipent de 280 à 920 mm : zone d'élan de 280 mm, zone de sortie de 280 mm ; dernier centre : 880 mm).
   *(Corrigé le 19/12/2026 : « 280 mm » était le début de la zone équipée, pas le centre de la première bobine.)*
3. Lamages Ø 74 mm × 4 mm de profondeur (défonceuse ou scie cloche + ciseau) ; trou de Ø 10 mm au centre
   de chaque lamage pour les fils et le capteur Hall.
4. Rainure sous la planche pour passer les fils vers les cartes, placées en bout de piste (côté départ).
5. Si pas de défonceuse : coller les supports imprimés sur la base et ajouter une cale de 4 mm sous le
   couvercle partout (la distance nominale augmente de 4 mm : à noter).

### 4.2 Supports de bobine (imprimés)

- Coupelle de Ø 73 mm, fond de 0,8 mm, avec au centre un logement pour le capteur Hall (TO-92) dont la
  face sensible affleure le dessus de la bobine.
- Encoche pour les deux sorties de la bobine.
- La bobine est collée dans sa coupelle (même sens d'enroulement pour toutes, début au centre).

### 4.3 Câblage

- Chaque bobine est reliée à son réseau LCC (sur la carte de l'étage) par une **paire torsadée** de Litz
  ou de fil souple de 1 mm² ; longueur la plus courte possible et identique pour toutes (≤ 60 cm). Le
  câble ajoute de l'inductance : **refaire l'accord avec le câble définitif**.
- Les fils des capteurs Hall (5 V, masse, signal) passent **à l'écart** des fils de puissance, en câble
  séparé ; filtre 1 kΩ + 10 nF au pied de l'ESP32.

### 4.4 Couvercle et rails

1. Acrylique de 2 mm vissé en laiton tous les 15 cm, **en dehors** des zones des bobines.
2. Deux tasseaux de 10 × 15 mm collés de part et d'autre de l'axe, écartement intérieur **104 mm**.
3. Butées en mousse aux deux bouts.
4. Marquer sur le couvercle le centre de chaque bobine (repères pour les essais).

## Étape 5 : le véhicule

1. Imprimer le châssis (160 × 100 mm) : logements pour les 2 moteurs N20 (axe arrière), un essieu avant
   libre, 4 axes verticaux pour les **galets 623ZZ** qui roulent contre les rails (jeu latéral ≈ 1 mm de
   chaque côté).
2. **Support de bobine réceptrice coulissant** : une glissière transversale sous le châssis, graduée de
   −40 à +40 mm, bloquée par une vis en nylon ; cales de hauteur imprimées pour régler la distance à la
   piste (6 à 30 mm). Le centre du support doit tomber **au milieu** de l'axe du véhicule à la position 0.
3. Aimant de 8 × 3 mm collé sous le châssis, sur l'axe, **40 mm devant le centre de la bobine
   réceptrice**, à ≈ 3 mm au-dessus du couvercle, pôle **sud** vers le bas (vérifier avec un capteur :
   le DRV5023 réagit au pôle sud).
4. Placer les supercondensateurs et le module CC/CV **au-dessus** du châssis, le plus loin possible de la
   bobine (ils contiennent du métal) ; ESP32-C3 sur le dessus.
5. Peser le véhicule ; noter la masse dans la fiche T8.

## Étape 6 : finitions

- Vernis de protection sur toutes les cartes (air salin) après les essais T7.
- Étiquettes : numéro de chaque bobine et de chaque étage, sens d'enroulement, valeurs de C1 / Cf.
- Housse ou boîte de rangement contre la poussière ; sachet déshydratant.

## Plans et fichiers 3D

À compléter : schéma électrique (KiCad), fichiers STL / STEP des supports, du gabarit et du châssis, à
placer dans `plans/` quand ils existent.
