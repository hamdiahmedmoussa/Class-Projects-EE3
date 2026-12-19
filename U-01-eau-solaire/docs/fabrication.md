# Fabrication (U-01)

> **Statut :** la fabrication n'a pas commencé (conception en cours). Les dimensions ci-dessous sont celles
> du premier prototype ; elles seront corrigées après les essais. Photos de chaque étape : `docs/photos/`
> (nommer les fichiers `AAAA-MM-JJ_etape.jpg`, sans visage ni nom).

Ordre conseillé (le même que le plan de réalisation du README) :

1. Station de mesure (sert à tous les essais).
2. Distillateur simple de référence.
3. Module multi-étages (1 étage, puis 4).
4. Caisson à dessiccant et condenseur.
5. Chaîne de traitement de l'eau.

Règles générales :

- Tout ce qui touche l'eau produite est en **matériau alimentaire** : inox 316L, verre, silicone neutre
  alimentaire, PEHD, PP. Jamais de récipient de récupération.
- Les pièces imprimées en **PETG** ne vont que là où la température reste sous ≈ 70 °C (boîtiers de capteurs,
  supports à l'ombre, gouttières des étages froids).
- Couper et percer l'inox avec gants anti-coupure et lunettes ; ébavurer tous les bords.
- Nettoyer chaque pièce à l'eau douce et au savon, puis rincer à l'eau distillée avant le montage.

## 1. Station de mesure

1. Souder l'ESP32 sur une plaque à souder avec des borniers à vis pour chaque capteur (pas de fils Dupont
   dehors : ils se desserrent et s'oxydent avec le sel).
2. Câbler selon le tableau des broches du README (rubrique 8). Résistance de 4,7 kΩ entre la ligne 1-Wire
   (GPIO 4) et 3,3 V.
3. Ponter A0 sur le 2ᵉ INA219 pour lui donner l'adresse 0x41 ; régler le 2ᵉ SHT31 en 0x45 (broche ADDR au 3,3 V).
4. Monter la carte dans le boîtier IP65, à l'ombre, presse-étoupes vers le bas (l'eau ne rentre pas).
5. Protéger les SHT31 dans un **abri ventilé** à l'ombre (petit abri à coupelles imprimé en PETG blanc),
   sinon le soleil fausse la mesure de plusieurs degrés.
6. Fixer la cellule solaire de référence **dans le même plan** que les absorbeurs (même inclinaison).
   La brancher en court-circuit à travers le shunt de l'INA219 n° 1.
7. Cellules de charge : fixer chaque cellule entre une planchette de base et un plateau (vis M4/M5 sur
   les bons trous, flèche dans le sens de la charge), à l'abri du vent. Mettre la bouteille de recueil dessus,
   bouchon percé juste du diamètre du tuyau (l'eau recueillie ne doit pas s'évaporer).
8. Étalonner (essai M0) : cellules avec des masses connues, sondes de température dans un bain d'eau avec le
   thermomètre de référence, capteur TDS avec le testeur de poche.

## 2. Distillateur simple de référence (0,25 m²)

1. Bac de 0,5 × 0,5 m, profondeur 5 cm, au **fond noir** sans peinture au contact de l'eau : bac inox garni
   d'une membrane noire de qualité alimentaire (EPDM) ou bac en plastique noir alimentaire qui tient 90 °C
   (choix **À compléter** selon ce qu'on trouve à Djibouti).
2. Isoler le fond et les côtés avec 40 mm de PIR.
3. Vitre trempée inclinée de 12 à 15° (côté haut au nord, côté bas au sud), posée sur un joint de silicone neutre.
4. Gouttière inox ou PETG sous le bord bas de la vitre : l'eau qui ruisselle sous la vitre y tombe, puis
   sort par un tuyau vers la bouteille pesée.
5. Alimentation : 2 cm d'eau de mer dans le bac, complétés chaque matin (noter le volume ajouté).
6. Test d'étanchéité **avant** la première mesure (essai A1).

## 3. Module multi-étages à chaleur localisée (0,25 m² de surface utile)

### 3.1 Découpe et préparation des plaques

1. Couper 5 tôles inox 316L de 0,55 × 0,55 m (0,5 × 0,5 m utiles + 25 mm de bord).
2. Plier le bord bas de chaque plaque (sauf l'absorbeur) en **gouttière** de 10 mm vers le haut : c'est là
   que coule l'eau condensée sur la face supérieure.
3. Plaque n° 1 (absorbeur) : peindre **uniquement la face supérieure** en noir mat haute température.
   Laisser sécher 24 h, puis chauffer au soleil 1 jour à vide pour faire dégazer la peinture.

### 3.2 Mèches (évaporateurs)

1. Couper les mèches en tissu microfibre ou feutre de 0,5 × 0,55 m (5 cm de plus en haut pour tremper dans
   la goulotte d'alimentation).
2. Les coller sous chaque plaque (n° 1 à 4) avec quelques points de silicone neutre, ou les tenir par des
   pinces inox sur les bords. La mèche doit être **plaquée** contre la tôle (bon contact thermique).
3. Le bas de chaque mèche déborde dans une goulotte **séparée** qui recueille la saumure. La saumure ne
   doit jamais pouvoir tomber dans la gouttière du distillat.

### 3.3 Empilement

1. Lame d'air de **4 mm mesurée entre la face de la mèche et la plaque du dessous** (valeur des calculs) : l'écarteur entre deux plaques mesure donc 4 mm **plus l'épaisseur de la mèche** (≈ 1 à 2 mm pour du feutre : mesurer la mèche mouillée et plaquée). Écarteurs : rondelles et entretoises inox, ou cordon de silicone haute
   température (pas de PETG près des plaques chaudes).
2. Ordre de haut en bas : vitre trempée → lame d'air ≈ 15-20 mm → plaque 1 (noire dessus, mèche dessous) →
   4 mm → plaque 2 (condense dessus, mèche dessous) → 4 mm → plaque 3 → 4 mm → plaque 4 → 4 mm →
   plaque 5 (condenseur final, sans mèche) posée sur le dissipateur ou sur le réservoir d'eau de mer.
3. Vérifier à la cale que **chaque mèche ne touche nulle part la plaque du dessous** (c'est la cause
   n° 1 d'eau salée dans le distillat).
4. Fermer les côtés par un cadre isolé (PIR 40 mm) avec des passages pour les tuyaux et les sondes.
5. Incliner l'ensemble de 12 à 15° vers le sud.

### 3.4 Alimentation en eau de mer, par gravité

1. Réservoir d'eau de mer de 20 L placé **au-dessus** du module ; il alimente une petite cuve à niveau constant
   (robinet à flotteur) : la hauteur d'eau, donc le débit, reste la même toute la journée.
2. Depuis la cuve, un goutteur réglable par mèche, qui goutte dans une goulotte en haut de chaque étage.
3. Régler le débit à environ **2 fois la production prévue** de l'étage (≈ 0,12 L/h par mèche au départ,
   voir `calculs.md` § 2.4). Mesurer avec éprouvette et chronomètre.
4. Recueillir la saumure dans le 2ᵉ réservoir.
5. Préfiltrer l'eau de mer (tissu fin ou filtre 50 µm) pour enlever le sable et les algues.

### 3.5 Recueil et instrumentation

- Les gouttières des plaques 2 à 5 sont reliées par des tuyaux silicone vers **une seule** bouteille pesée
  (ou une par étage pour mesurer la production étage par étage, si l'on a assez de cellules de charge).
- Sondes DS18B20 : une sur chaque plaque (collée au silicone haute température dans un coin, côté sec si
  possible), une dans le réservoir d'eau de mer. Thermocouple K sur l'absorbeur.

### 3.6 Entretien quotidien pendant les essais

- Le soir : rincer les mèches à l'eau de mer propre (ou à l'eau douce une fois par semaine) pour éviter
  les dépôts de sel ; vider la saumure.
- Le matin : nettoyer la vitre (poussière) avec un chiffon humide, noter l'heure du nettoyage.

## 4. Caisson à dessiccant (0,5 m²)

1. Caisson isolé de ≈ 0,75 × 0,7 m, hauteur 15 cm, intérieur peint en noir, vitre trempée sur le dessus.
2. Deux à trois bacs en **grillage inox** (cadre inox ou alu peint) qui portent le dessiccant en couche de
   5 à 10 mm. L'air doit pouvoir passer dessus et dessous.
3. Volets d'aération en bas et en haut des côtés (ouverts la nuit, fermés le jour) : d'abord **manuels**,
   motorisés seulement plus tard si l'essai B2 est concluant.
4. Condenseur : un conduit sort du haut du caisson et passe dans un dissipateur à ailettes en aluminium
   **placé à l'ombre** (sous le caisson ou derrière). L'eau condensée descend vers une bouteille pesée.
   Pente continue vers la bouteille, sans point bas où l'eau stagne.
5. Ventilateur 12 V au bas du caisson (essai B3), câble par presse-étoupe.
6. Composite CaCl₂ / vermiculite (essai B4, **sous encadrement, gants nitrile et lunettes**) :
   - dissoudre le CaCl₂ dans l'eau distillée **petit à petit** (la dissolution chauffe fortement) ;
   - verser la solution sur la vermiculite jusqu'à ≈ 50 % de sel en masse sèche ;
   - sécher au four ou au soleil dans un bac inox ;
   - utiliser un **bac de rétention** sous le lit : si le composite prend trop d'eau, la saumure coule.

## 5. Chaîne de traitement

Ordre : bouteille de distillat → filtre à sédiments 5 µm → charbon actif → calcite → module UV-C → bouteille
propre fermée.

1. Monter les cartouches verticalement sur une planchette, flèches dans le sens de l'écoulement.
2. Rincer chaque cartouche neuve avec ≈ 1 L d'eau (jeter cette eau : poussière de charbon).
3. Débit imposé par une petite vanne et la hauteur d'eau ; il doit rester **sous le débit maximal du
   module UV-C** (mesuré à l'essai T1).
4. Le module UV-C ne s'allume qu'**avec le couvercle fermé** ; ne jamais regarder la lumière.

## 6. Pièces imprimées en 3D (PETG)

| Pièce | Remarque |
|---|---|
| Abri ventilé des capteurs SHT31 | Blanc, coupelles empilées |
| Supports de cellules de charge et plateaux | À l'ombre |
| Support de la cellule de référence | Même inclinaison que les absorbeurs |
| Gouttières des étages 4 et 5 (si pas en inox) | Seulement si leur température reste < 70 °C (vérifier à l'essai A4) |
| Passe-câbles, serre-câbles, clips | |

**Réglages PETG conseillés** (à ajuster selon l'imprimante du fablab) :

| Réglage | Valeur |
|---|---|
| Buse | 235-245 °C |
| Plateau | 75-85 °C |
| Ventilation | 30-50 % |
| Hauteur de couche | 0,2 mm |
| Périmètres | 4 (étanchéité et solidité) |
| Remplissage | 30-40 % (gyroïde) |
| Vitesse | 40-50 mm/s |

Le PETG résiste moins aux UV que l'ASA : peindre en blanc les pièces exposées au soleil, et les vérifier
tous les mois.
