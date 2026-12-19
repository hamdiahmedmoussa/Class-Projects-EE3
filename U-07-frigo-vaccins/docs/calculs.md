# Calculs et dimensionnement (U-07)

Tous les résultats ci-dessous sont des **estimations**. Ils servent à choisir le matériel et à savoir
quoi mesurer. Chaque hypothèse importante est vérifiée par un essai (indiqué entre parenthèses). Les
valeurs mesurées remplaceront les estimations dans le rapport. Rappel : 1 Wh = 3,6 kJ.

## 1. Hypothèses générales

| Grandeur | Valeur retenue | Remarque |
|---|---|---|
| Plage de conservation des vaccins | **+2 à +8 °C** | Règle de la chaîne du froid (OMS) ; plusieurs vaccins sont détruits par le **gel** |
| Air ambiant moyen, saison chaude, dans un local | 35 °C | Ordre de grandeur ; mesuré par la sonde extérieure |
| Air ambiant « pire cas » | 43 °C | Température de la zone chaude utilisée pour les essais de l'OMS (à vérifier dans la norme) |
| Air ambiant saison fraîche | 25 °C | Décembre à février, ordre de grandeur |
| Irradiation journalière | 5,5 kWh/m²/jour (≈ 5,5 h équivalentes de plein soleil) | Ordre de grandeur pour Djibouti, à vérifier sur Global Solar Atlas ou PVGIS pour le site |
| Heures où le compresseur peut tourner (soleil suffisant) | ≈ 7 h par jour (≈ 9 h-16 h) | Dépend du seuil de démarrage du compresseur (E6) |
| Durée « sans soleil » d'une journée normale | ≈ 17 h (16 h → 9 h le lendemain) | La glace doit couvrir au moins cette durée chaque jour |
| Chaleur latente de fusion de la glace | 334 kJ/kg = **92,8 Wh/kg** | Valeur de cours |
| Chaleur massique de l'eau | 4,18 kJ/(kg·K) | |
| Masse volumique de la glace | 917 kg/m³ | La glace prend ≈ 9 % de volume en plus que l'eau |
| Température de densité maximale de l'eau douce | **≈ 4 °C** (3,98 °C) | Baisse d'environ 0,2 °C par gramme de sel par litre : utiliser une eau **peu salée** |
| Conductivité du polystyrène extrudé (XPS) | 0,034 W/(m·K) | Fiche du fabricant à vérifier |
| Conductivité de la glace | 2,2 W/(m·K) | Valeur de cours |
| Prix du kWh | 0,28 USD ≈ 49,8 FDJ | Africa Energy Portal, 2022 ; 1 USD ≈ 177,7 FDJ |

## 2. Le principe physique : l'eau à 4 °C protège du gel

L'eau douce est **la plus lourde à 4 °C**. Dans un bac d'eau refroidi par le haut et par les côtés :

- l'eau entre 0 et 4 °C est plus légère que l'eau à 4 °C : elle **reste en haut**, avec la glace (qui
  flotte aussi) ;
- l'eau à plus de 4 °C (réchauffée par les parois) est aussi plus légère : elle **monte** vers la
  glace, s'y refroidit, puis redescend quand elle atteint 4 °C ;
- le **fond du bac reste donc vers 4 °C** tant qu'il reste de la glace, sans pompe, sans ventilateur
  et sans électricité. C'est la physique qui empêche les lacs de geler jusqu'au fond.

Le compartiment des vaccins est plongé dans la **partie basse** du bac, entouré d'eau à ≈ 4 °C. Il ne
peut pas geler tant que la glace ne descend pas jusqu'à lui : c'est ce que surveillent la sonde
« limite de glace » et le thermostat de sécurité (rubrique 8 du README).

Ce principe est celui des réfrigérateurs à vaccins « à doublure d'eau » du commerce (par exemple la
technologie Sure Chill, protégée par des brevets : notre prototype est **pédagogique** ; une
fabrication ou une diffusion demanderait de vérifier les brevets).

## 3. Le caisson isolé

### Dimensions retenues

- Intérieur du caisson : 60 × 50 × 35 cm (≈ 105 L).
- Isolant : **XPS 3 × 50 mm = 150 mm** (joints décalés d'une couche à l'autre) sur les 6 faces,
  couvercle compris.
- Extérieur de l'isolant : 90 × 80 × 65 cm.

### Surfaces

```
A_int = 2 × (0,60 × 0,50 + 0,60 × 0,35 + 0,50 × 0,35) = 2 × (0,300 + 0,210 + 0,175) = 1,37 m²
A_ext = 2 × (0,90 × 0,80 + 0,90 × 0,65 + 0,80 × 0,65) = 2 × (0,720 + 0,585 + 0,520) = 3,65 m²
A_moy = √(A_int × A_ext) = √(1,37 × 3,65) ≈ 2,24 m²      (moyenne géométrique : paroi épaisse)
```

### Coefficient de déperdition

```
U = 1 / (R_si + e/λ + R_se) = 1 / (0,13 + 0,15/0,034 + 0,04) = 1 / (0,13 + 4,41 + 0,04) ≈ 0,218 W/(m²·K)
UA_parois = 0,218 × 2,24 ≈ 0,49 W/K
```

On ajoute **40 %** pour les ponts thermiques : joint du couvercle, charnières, passage du tube de
l'évaporateur, câbles des sondes, angles. **UA ≈ 0,68 W/K** (estimation, mesuré en **E2**).

### Fuite de chaleur (ce que la glace doit compenser)

On prend une température intérieure moyenne de ≈ 2 °C (eau entre 0 et 4 °C).

| Air ambiant | ΔT | Fuite = UA × ΔT | Par jour (24 h) |
|---|---|---|---|
| 25 °C | 23 K | ≈ 15,6 W | ≈ 375 Wh |
| 35 °C | 33 K | ≈ 22,5 W | ≈ 540 Wh |
| 43 °C | 41 K | ≈ 27,9 W | ≈ 670 Wh |

### Charges dues à l'utilisation

- **Ouverture du couvercle** (30 s) : ≈ 50 L d'air remplacé par de l'air à 35 °C et 60 % d'humidité.
  Chaleur sensible : 0,05 m³ × 1,2 kg/m³ × 1,0 kJ/(kg·K) × 33 K ≈ 2,0 kJ ; vapeur d'eau condensée
  ≈ 1 g × 2,5 kJ/g ≈ 2,5 kJ. Total ≈ 4,5 kJ ≈ **1,3 Wh par ouverture**, soit ≈ 5 Wh/jour pour
  4 ouvertures.
- **Produits chargés chauds** : 1 kg de flacons et d'emballages à 25 °C refroidis à 5 °C ≈ 1 kg ×
  ≈ 3 kJ/(kg·K) × 20 K ≈ 60 kJ ≈ 17 Wh par kg. Avec ≈ 1 kg par semaine : ≈ 2,5 Wh/jour.
- On arrondit les charges d'utilisation à **≈ 10 Wh/jour** (≈ 0,4 W en moyenne).

**Besoin de froid par jour (estimation) :** ≈ **550 Wh** à 35 °C, ≈ **680 Wh** à 43 °C.

### Sensibilité à l'épaisseur d'isolant

| Isolant | U (W/(m²·K)) | UA avec ponts (+40 %) | Fuite à 35 °C |
|---|---|---|---|
| XPS 100 mm | ≈ 0,32 | ≈ 0,9 W/K (surfaces un peu plus petites) | ≈ 30 W |
| **XPS 150 mm (retenu)** | **≈ 0,22** | **≈ 0,68 W/K** | **≈ 22,5 W** |
| XPS 200 mm | ≈ 0,16 | ≈ 0,58 W/K (surfaces plus grandes) | ≈ 19 W |

Au-delà de 150 mm, le gain diminue (la surface extérieure grandit) et les **ponts thermiques** (joint
du couvercle surtout) deviennent la principale fuite : c'est là qu'il faut travailler (E2).

## 4. Le bain d'eau et la réserve de glace

### Dimensions

- Bac du bain : polypropylène alimentaire, intérieur ≈ 58 × 48 × 32 cm.
- Compartiment des vaccins : bac gastronorme inox **GN 1/2**, 325 × 265 mm, profondeur 200 mm,
  ≈ 12,5 L brut, ≈ **10 L utiles**. Suspendu par son rebord au niveau du haut du bain ; fond à
  ≈ 12 cm du fond du bain ; immergé sur ≈ 16 cm.
- Niveau d'eau : ≈ 28 cm (4 cm de marge sous le rebord, pour la dilatation de la glace).

```
Eau = 0,58 × 0,48 × 0,28 − 0,325 × 0,265 × 0,16 = 0,0780 − 0,0138 ≈ 0,064 m³ ≈ 64 L ≈ 64 kg
```

### Anneau de glace

La glace se forme autour du serpentin de l'évaporateur, le long des 4 parois du bac, dans la partie
haute (de 14 à 28 cm de hauteur). Épaisseur visée : **6 cm** depuis la paroi.

```
Périmètre moyen de l'anneau = 2 × ((0,58 − 0,06) + (0,48 − 0,06)) = 2 × (0,52 + 0,42) = 1,88 m
Volume de glace = 1,88 × 0,06 × 0,14 ≈ 0,0158 m³
Masse de glace = 0,0158 × 917 ≈ 14,5 kg
```

Distance entre l'anneau de glace et le compartiment : ≈ **4,75 cm** côté largeur
((48 − 26,5) / 2 − 6) et ≈ **6,75 cm** côté longueur ((58 − 32,5) / 2 − 6). Une **cage d'écartement**
matérialise cette zone, et la sonde « limite de glace » est placée à 7 cm de la paroi (1 cm au-delà
de l'anneau prévu).

### Froid stocké

```
Latent  : 14,5 kg × 92,8 Wh/kg ≈ 1 345 Wh
Sensible : quand la glace a fondu, l'eau (64 kg) peut encore se réchauffer d'environ 2 à 6 °C
           avant que le compartiment dépasse 8 °C : 64 × 4,18 × 4 / 3,6 ≈ 300 Wh
Total utilisable ≈ 1 640 Wh (estimation)
```

### Autonomie sans soleil (exigence principale)

```
Autonomie (h) = froid stocké (Wh) / (fuite + charges d'utilisation) (W)
```

| Air ambiant | Fuite + utilisation | Autonomie, glace seule | Autonomie, glace + eau |
|---|---|---|---|
| 25 °C | ≈ 16 W | ≈ 84 h | ≈ 100 h |
| 35 °C | ≈ 22,9 W | ≈ 59 h | **≈ 70 h** |
| 43 °C | ≈ 28,3 W | ≈ 47 h | **≈ 58 h** |

Exigence retenue : **≥ 24 h** (une nuit + une matinée sans soleil) ; objectif : **≥ 48 h** à 35 °C.
L'estimation (≈ 58 à 70 h) laisse une marge pour les erreurs : si l'UA réel est 50 % plus grand que
prévu, l'autonomie à 35 °C tombe à ≈ 48 h. Trois jours (72 h), ordre de grandeur des réfrigérateurs
solaires préqualifiés par l'OMS (valeur exacte à vérifier dans la norme), demanderaient
≈ (72 × 22,9 − 300) / 92,8 ≈ 15 kg de glace à 35 °C, mais ≈ 19 kg à 43 °C (ou un meilleur isolant) :
l'anneau prévu (14,5 kg) est donc juste à la limite des 72 h à 35 °C.

### La jauge de glace (mesure de la masse de glace sans ouvrir)

Quand 1 kg d'eau gèle, son volume augmente de 1/0,917 − 1 ≈ 0,0905 L. Le niveau du bain monte donc :

```
Surface libre du bain = 0,58 × 0,48 − 0,325 × 0,265 ≈ 0,278 − 0,086 = 0,192 m²
Montée du niveau ≈ 0,0905 L / 0,192 m² ≈ 0,47 mm par kg de glace
Anneau complet (14,5 kg) : ≈ 6,8 mm
```

Un tube de niveau transparent avec une règle graduée au millimètre donne la masse de glace à
± 2 kg environ (lecture ± 1 mm). La dilatation de l'eau liquide entre 4 et 20 °C (≈ 0,2 %) fait
varier le niveau d'environ 0,6 mm : lire la jauge à température de bain stable.

## 4 bis. Bilan thermique sur 24 h (résumé, estimations)

Chaleur à évacuer et froid disponible pour une journée type (UA ≈ 0,68 W/K, intérieur ≈ 2 °C) :

| Poste | 35 °C dehors | 43 °C dehors | Calcul |
|---|---|---|---|
| Fuite par les parois (avec ponts thermiques) | ≈ 541 Wh | ≈ 672 Wh | 0,683 × ΔT × 24 h |
| 4 ouvertures du couvercle | ≈ 5 Wh | ≈ 5 Wh | 4 × 1,3 Wh |
| Produits chargés chauds (≈ 1 kg/semaine) | ≈ 2,5 Wh | ≈ 2,5 Wh | 17 Wh/kg ÷ 7 |
| **Besoin de froid par jour** | **≈ 550 Wh** | **≈ 680 Wh** | somme (arrondie) |
| Fuite pendant les ≈ 7 h de marche du compresseur | ≈ 160 Wh | ≈ 200 Wh | 22,9 W (28,4 W) × 7 h |
| **Glace fondue la nuit (≈ 17 h) puis refaite le jour** | **≈ 390 Wh ≈ 4,2 kg** | **≈ 480 Wh ≈ 5,2 kg** | 22,9 W (28,4 W) × 17 h ÷ 92,8 Wh/kg |
| Part de l'anneau de glace (14,5 kg) utilisée par jour | ≈ 29 % | ≈ 36 % | |
| Variation de la jauge de glace sur la journée | ≈ 2,0 mm | ≈ 2,4 mm | kg × 0,47 mm/kg |
| Électricité du compresseur | ≈ 390 Wh | ≈ 545 Wh | froid ÷ COP (1,4 / 1,25) |
| Électricité totale (+ ventilateur + surveillance) | ≈ 0,42 kWh | ≈ 0,57 kWh | |

Lecture : un jour de soleil normal ne fait **fondre que le tiers environ de la glace** ; le reste est la
réserve pour les jours sans soleil (≈ 58 à 70 h). Si la jauge descend d'un jour à l'autre, la
production de glace est inférieure à la fuite : à chercher (nettoyage du panneau et du condenseur,
joint du couvercle). Ces valeurs seront comparées aux mesures de E6 (glace formée) et E8 (jauge à 17 h).

**Marges par rapport aux limites des vaccins** (estimations) : compartiment ≈ 4,4 à 5,3 °C en régime
normal, soit ≈ 2,4 K au-dessus de la limite basse (2 °C, gel) et ≈ 2,7 K sous la limite haute (8 °C) ;
c'est pourquoi les alarmes sont réglées à 3 / 7 °C (pré-alerte) et 2 / 8 °C (alarme) et pourquoi E3
mesure les températures **haut et bas** du compartiment.

## 5. Température du compartiment des vaccins

Le compartiment échange de la chaleur avec plusieurs « sources » à des températures différentes. À
l'équilibre, sa température est la **moyenne pondérée** par les coefficients d'échange :

```
T_comp = Σ (UA_i × T_i) / Σ UA_i
```

| Échange | Surface | U estimé | UA_i | Température de la source |
|---|---|---|---|---|
| Couvercle du coffre au-dessus du compartiment (150 mm d'XPS + joint) | 0,086 m² | ≈ 0,22 + joint | ≈ 0,03 W/K | Air ambiant |
| Fond (inox, eau à 4 °C dessous) | 0,086 m² | ≈ 2,8 W/(m²·K) (convection naturelle de l'air à l'intérieur) | ≈ 0,24 W/K | ≈ 4 °C |
| Bas des parois, non isolé (6 cm) | 0,071 m² | ≈ 2,8 W/(m²·K) | ≈ 0,20 W/K | ≈ 4 °C |
| Haut des parois, avec manchon XPS 20 mm (10 cm) | 0,118 m² | ≈ 1,06 W/(m²·K) | ≈ 0,125 W/K | ≈ 1 °C (couche froide près de la glace) |

```
À 43 °C : T_comp = (0,03 × 43 + 0,24 × 4 + 0,20 × 4 + 0,125 × 1) / 0,595 ≈ 5,3 °C
À 35 °C : T_comp ≈ 4,9 °C
À 25 °C : T_comp ≈ 4,4 °C
```

Estimation : **≈ 4,4 à 5,3 °C**, au milieu de la plage 2-8 °C. Mais le résultat est **sensible** :

- si le joint du couvercle fuit deux fois plus (UA couvercle = 0,06 W/K), on monte à ≈ 7 °C à 43 °C ;
- sans manchon isolant en haut des parois (UA de cette zone ≈ 0,33 W/K au lieu de 0,125), le
  compartiment descendrait vers ≈ 3,5 °C (25 °C dehors) à ≈ 4,2 °C (43 °C dehors) : moins de marge
  avant 2 °C quand le bain est très froid ; le manchon sert surtout à **ne pas laisser le haut des
  parois à la température de la couche de glace**.

**Boutons de réglage** si l'essai E3 montre un écart : hauteur du manchon isolant, épaisseur du
couvercle au-dessus du compartiment, petit ventilateur intérieur (option) pour homogénéiser l'air.
L'air du compartiment est aussi **stratifié** (plus froid en bas) : l'essai E3 mesure le haut et le bas.

## 6. Le compresseur et l'évaporateur

### Froid à produire

En régime établi, le compresseur doit produire chaque jour le froid perdu en 24 h, pendant les
≈ 7 h de soleil :

```
Puissance froide moyenne nécessaire = besoin par jour / heures de marche
35 °C : 550 Wh / 7 h ≈ 80 W      43 °C : 680 Wh / 7 h ≈ 97 W
```

Après des jours sans soleil, il faut **en plus** reconstituer la glace (≈ 1 345 Wh pour un anneau
complet). Avec ≈ 140 W de froid pendant 7 h (≈ 980 Wh/jour), dont ≈ 550 Wh pour la fuite du jour,
il reste ≈ 430 Wh/jour pour la recharge : **≈ 3 jours de soleil** pour recharger un anneau vide.

### Choix du compresseur (à confirmer avec le frigoriste)

- Évaporation vers **−10 °C** (pour fabriquer de la glace autour d'un tube), condensation vers
  **55 °C** (43 °C dehors + ≈ 12 K avec un condenseur ventilé).
- Dans ces conditions, un compresseur Secop **BD35F** fournit de l'ordre de 80 à 110 W de froid et un
  **BD50F** de l'ordre de 120 à 160 W (ordres de grandeur **à vérifier sur les courbes du fabricant**).
- Retenu provisoirement : **BD50F**, pour la marge de recharge. Le BD35F suffirait peut-être pour
  l'entretien quotidien ; décision finale avec le frigoriste à partir des courbes Secop.

### Coefficient de performance et énergie électrique

```
COP = froid produit / électricité consommée ≈ 1,25 (43 °C) à 1,5 (35 °C)   (estimation, mesuré en E6)
Électricité du compresseur : 550 / 1,4 ≈ 390 Wh/jour (35 °C) ; 680 / 1,25 ≈ 545 Wh/jour (43 °C)
Ventilateur du condenseur : ≈ 3 W × 7 h ≈ 20 Wh/jour
Électronique de surveillance le jour : ≈ 0,5 W × 10 h ≈ 5 Wh/jour (+ recharge de la cellule)
Total : ≈ 0,42 kWh/jour (35 °C) à ≈ 0,57 kWh/jour (43 °C)
```

### Longueur du serpentin (évaporateur noyé dans l'eau)

La chaleur doit traverser la couche de glace déjà formée autour du tube (conduction dans un cylindre) :

```
q (W par mètre de tube) = 2π × λ_glace × ΔT / ln(r_glace / r_tube)
Tube 3/8" : r_tube ≈ 4,8 mm ; ΔT = 0 − (−10) = 10 K
Glace de 2,5 cm autour du tube (r = 30 mm) : q = 2π × 2,2 × 10 / ln(30/4,8) ≈ 138 / 1,83 ≈ 75 W/m
Glace de 3 cm (r = 35 mm) : q ≈ 138 / 1,99 ≈ 69 W/m
```

Pour 140 W en fin de charge, 2 à 3 m suffiraient en théorie ; on prévoit **≈ 8 m** (4 tours du bac,
pas de 3,5 cm), pour répartir la glace en un anneau régulier et garder un débit de froid élevé quand
la glace est épaisse. Les cylindres de glace voisins se rejoignent et forment une paroi continue. La
longueur exacte, le diamètre et le détendeur (capillaire) sont **définis par le frigoriste**.

### Chaleur rejetée par le condenseur

```
Q_condenseur = Q_froid + P_électrique ≈ 140 + 100 ≈ 240 W (au maximum)
```

Le condenseur doit être **à l'ombre, bien ventilé, hors du caisson** ; chaque 10 °C de plus à la
condensation fait baisser le COP de façon nette (ordre de grandeur courant : − 15 à − 25 %).

## 7. Le panneau solaire

### Puissance nécessaire

Le compresseur tourne **directement** sur le panneau (pas de batterie) : il ne démarre que si le
panneau fournit assez de puissance. On vise ≈ 100 W électriques dès que l'éclairement dépasse
≈ 300 W/m².

```
Puissance du panneau à éclairement G : P ≈ P_crête × G / 1000 × 0,80   (cellules chaudes ≈ 65 °C,
                                                                         − 0,35 %/°C, et poussière)
P_crête nécessaire ≈ 100 W / (0,3 × 0,80) ≈ 420 Wc
```

Retenu : **un panneau ≈ 400 à 450 Wc**, avec une tension à vide **Voc** compatible avec l'entrée de
l'unité électronique du compresseur (à vérifier sur sa notice, avec une marge pour les matins frais
où la Voc est plus élevée). Si la tension maximale de l'unité est trop basse pour un grand panneau,
prendre **2 panneaux « 12 V » ≈ 200 Wc en parallèle** (Voc ≈ 22-24 V).

### Production

```
Production possible ≈ 430 Wc × 5,5 h × 0,75 ≈ 1,8 kWh/jour de soleil
Besoin ≈ 0,42 à 0,57 kWh/jour
```

Le panneau produit plus que le besoin, mais **en entraînement direct**, on n'utilise que la puissance
disponible au moment où le compresseur tourne : le matin et le soir, le panneau ne suffit pas, et à
midi le compresseur ne prend que ce dont il a besoin. La marge sert aux jours poussiéreux, aux matins
nuageux et à la recharge de la glace.

### Câbles et protections

```
Courant de fonctionnement ≈ 100 à 120 W / ≈ 30 V ≈ 4 A (≈ 6-7 A avec 2 panneaux « 12 V » à ≈ 18 V)
Chute de tension, câble 4 mm², 2 × 10 m : R = 2 × 10 × 0,0172 / 4 ≈ 0,086 Ω
ΔU ≈ 0,086 × 4 ≈ 0,34 V ≈ 1,1 % (≈ 0,6 V ≈ 3 % avec 7 A à 18 V : acceptable)
Fusible : 15 A (au-dessus du courant de court-circuit d'un panneau de ≈ 10-11 A, en dessous de ce que tient le câble 4 mm²)
```

Avec **2 panneaux « 12 V » ≈ 200 Wc en parallèle**, le courant de court-circuit cumulé (≈ 2 × 11 A =
22 A) dépasse 15 A : mettre **un fusible par panneau** (valeur d'après la fiche : environ
1,25 à 1,5 × Isc du panneau, **À compléter**) et vérifier la tenue du câble. Isc réel : à mesurer (E6).
Si l'unité du compresseur est une unité « batterie » classique, elle n'est pas faite pour un panneau
sans batterie (sa protection de tension peut couper dès que le panneau « s'effondre » au démarrage) :
**à faire confirmer par le fabricant ou le frigoriste** avant tout achat.

## 8. Surveillance : énergie de la cellule de secours

Le **froid** ne dépend d'aucune batterie. Mais la **surveillance** (enregistrement et alarme) doit
continuer la nuit et pendant les jours sans soleil. Elle est alimentée par une **petite cellule
LiFePO4 26650 (3,2 V, 3 Ah ≈ 9,6 Wh)**, rechargée le jour par le panneau.

```
Nuit : ESP32 en veille, réveil toutes les 5 min pour mesurer et enregistrer
Consommation moyenne avec une carte DevKit (régulateur et LED de la carte compris) ≈ 20 mA (estimation)
72 h sans soleil : 72 × 20 mA ≈ 1,44 Ah → la cellule de 3 Ah tient avec une marge ≈ 2
Avec une carte basse consommation (veille ≈ 0,01-0,1 mA), la marge devient très grande
```

À mesurer en **E12** (courant moyen réel, durée réelle).

## 8 bis. Fluide frigorigène (ordres de grandeur pour la sécurité)

```
Charge R134a ≈ 0,2 à 0,3 kg (fixée par le frigoriste)
Pression de saturation du R134a ≈ 6,6 bar abs. à 25 °C ; ≈ 10 bar abs. à 40 °C ; ≈ 15 bar abs. à 55 °C
   (≈ 14 bar relatifs côté condenseur à 55 °C ; circuit à l'arrêt à 43 °C : ≈ 10 bar abs.)  (à vérifier sur un diagramme)
Effet de serre (GWP) ≈ 1 300 à 1 430 selon la source : 0,3 kg relâché ≈ 400 kg de CO₂ équivalent
Volume d'air d'une petite pièce de 20 m³ : 0,3 kg de R134a ≈ 0,07 m³ de gaz → ≈ 0,4 % en volume si la pièce
   est fermée (non toxique à cette dose, mais le gaz est plus lourd que l'air et reste au sol)
```

C'est pour ces pressions que **le circuit n'est ouvert, brasé, tiré au vide et chargé que par un
frigoriste** ; l'équipe ne manipule jamais le fluide (rubrique 13 du README).

## 9. Coût d'utilisation (comparaison)

```
Si le même réfrigérateur était branché au réseau :
0,5 kWh/jour × 365 ≈ 183 kWh/an × 0,28 USD ≈ 51 USD/an ≈ 9 100 FDJ/an
Avec le solaire direct : 0 FDJ d'électricité ; pas de batterie de stockage à remplacer
```

Un réfrigérateur solaire **à batterie** demande de remplacer la batterie tous les quelques ans (plus
souvent au chaud) : c'est le coût que le stockage de glace supprime (rubrique 14 du README).

## 10. Récapitulatif

| Grandeur | Valeur estimée | Essai qui la vérifie |
|---|---|---|
| UA du caisson | ≈ 0,68 W/K | E2 |
| Besoin de froid | ≈ 550 Wh/jour (35 °C), ≈ 680 Wh/jour (43 °C) | E2, E8 |
| Masse de glace | ≈ 14,5 kg (anneau de 6 cm) | E4, E6 (jauge) |
| Froid stocké | ≈ 1 640 Wh (glace + eau) | E4, E9 |
| Autonomie sans soleil | ≈ 70 h (35 °C), ≈ 58 h (43 °C) ; exigence ≥ 24 h | E4, E9 |
| Température du compartiment | ≈ 4,4 à 5,3 °C | E3, E8 |
| Fond du bain | ≈ 4 °C tant qu'il reste de la glace | E3 |
| Puissance froide nécessaire | ≈ 80 à 100 W pendant ≈ 7 h | E6 |
| COP du compresseur | ≈ 1,25 à 1,5 | E6 |
| Électricité consommée | ≈ 0,42 à 0,57 kWh/jour | E6, E8 |
| Panneau | ≈ 400-450 Wc (ou 2 × 200 Wc) | E6 |
| Cellule de surveillance | 3 Ah, ≈ 72 h sans soleil avec une marge ≈ 2 | E12 |
| Poussée d'Archimède sur le compartiment | ≈ 1 000 × 9,81 × 0,0138 ≈ 135 N : il doit être **bloqué** | Fabrication |
