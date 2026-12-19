# Fabrication (E-10, batterie de sable)

Étapes dans l'ordre, avec les réglages et les contrôles. Chaque étape se termine par un **contrôle** ; on
ne passe pas à la suivante si le contrôle échoue. Les dimensions sont celles des calculs (`calculs.md`) :
**à adapter à la marmite et aux matériaux réellement achetés**, et à noter ici. Photos de chaque étape dans
`docs/photos/` (nommer : `etape-03-fil-couche1.jpg`, etc.).

**Protection pendant toute la fabrication** : lunettes ; masque FFP2 + gants + manches longues pour le
sable sec et les isolants ; découpe de l'isolant **dehors**.

## Plan d'ensemble (cotes estimées)

```
 Vue en coupe (cotes en cm)                                    Vue de dessus d'une couche de fil

        évent Ø 1 ──┐   sorties tube ─┐ ┌─ sorties fil              ┌─────── marmite Ø 28 ───────┐
  ┌─────────────────┴────────────────┴─┴──────────────┐            │    ╭───── r 8,5 ─────╮      │
  │ couvercle : tôle + laine de roche 5 + AES 5        │            │   │  ╭── r 5,5 ──╮   │      │
  ├────────────────────────────────────────────────────┤            │   │  │  ╭ r2,5╮   │   │      │
  │ LR 5 │ AES 5 │  air (≈ 8)                │ AES │ LR │            │   │  │  │ ⊕  │   │   │      │
  │      │       │  spirale cuivre r 11,5    │     │    │            │   │  │  ╰────╯   │   │      │
  │      │       │  sable, h ≈ 21            │     │    │            │   │  ╰─────────╯   │      │
  │      │       │  couches de fil h 3/8/13/18│     │    │            │    ╰───────────────╯      │
  │      │       │  (marmite inox Ø 28 × 30)  │     │    │            │  ● = tiges filetées (×4)  │
  ├──────┴───────┴────────────────────────────┴─────┴────┤            └────────────────────────────┘
  │ fond : AES 5 + laine de roche 5                       │
  └──────┬────────────────────────────────────────┬───────┘   Ø extérieur ≈ 50, hauteur ≈ 55 (sans pieds)
       pieds acier (≥ 10 cm, pas de bois)
```

Circuit A = couches 1 (h = 3 cm) et 3 (h = 13 cm). Circuit B = couches 2 (h = 8 cm) et 4 (h = 18 cm).
Les deux circuits sont **décalés** pour que chaque circuit, utilisé seul, chauffe tout le volume.

## Étape 1 : préparer le sable (essai E1)

1. Noter le lieu de récolte (plage, oued : pas de coordonnées personnelles) et prélever ≈ 30 kg.
2. **Tamiser** : retirer ce qui dépasse 1 mm (graviers, coquillages) et, si possible, la poussière
   sous 0,2 mm (la poussière fine tasse et fume). Tamiser **humide ou dehors**, masque FFP2.
3. **Laver** à l'eau douce dans une bassine, en remuant, jusqu'à ce que l'eau reste claire (3 à 5 rinçages).
   Indispensable pour un sable de plage : le sel attaque l'inox, le cuivre et le Kanthal.
4. **Sécher** au soleil sur une bâche (1 à 2 jours, en couche de 2 cm), puis au four à **120 °C** par lots
   jusqu'à masse constante (deux pesées à 30 min d'écart qui diffèrent de moins de 0,1 %).
5. Stocker dans des seaux **fermés** (le sable sec reprend l'humidité de l'air la nuit).

**Contrôle :** humidité résiduelle ≤ 0,5 % ; masse volumique mesurée (fiche E1).

## Étape 2 : préparer la marmite et la cage

1. Retirer toute poignée ou pièce en plastique ou en bakélite de la marmite. Dégraisser (eau savonneuse,
   puis rinçage, puis séchage).
2. Percer **4 trous Ø 6,5 mm** dans le fond, à r ≈ 10 cm, à 90° les uns des autres.
3. Fixer **4 tiges filetées inox M6** verticales (longueur ≈ 28 cm) : écrou + rondelle de chaque côté du
   fond. Sous la marmite, les écrous restent dans l'isolant du fond (ils forment un petit pont thermique :
   accepté).
4. À chaque hauteur de couche (3, 8, 13 et 18 cm au-dessus du fond), placer sur chaque tige un **écrou
   + rondelle** : ce sont les « étages ». Tendre entre les 4 tiges des **rayons en fil inox Ø 1 mm**
   (croix) qui supporteront les anneaux de fil chauffant sans les écraser.
5. Prévoir sur la cage des **points d'attache** (fil inox) pour les thermocouples et la spirale.

**Contrôle :** la cage ne bouge pas quand on la secoue ; aucune arête vive qui pourrait casser une perle.

## Étape 3 : fabriquer et monter le fil chauffant (essai E3, puis E5)

1. **Couper** 2 morceaux de Kanthal Ø 1,2 mm de **2,3 m + 2 × 0,45 m** (pour les queues froides
   repliées en 3 : 15 cm × 3 = 45 cm à chaque bout). Noter la longueur exacte.
2. **Queues froides** : à chaque bout, replier le fil en 3 brins sur 15 cm et les torsader serré
   (perceuse lente, bout pincé dans le mandrin). Il reste 2,3 m de fil simple entre les deux queues.
3. **Mesurer** la résistance avec le multimètre (pointes bien serrées, soustraire la résistance des
   cordons mesurée pointes en contact) : ≈ 2,95 Ω pour la partie simple, ≈ 3,1 Ω au total. Ajuster en
   raccourcissant si le panneau solaire l'impose (`calculs.md`, §3.4).
4. **Enfiler les perles** sur toute la partie chauffante et sur la partie des queues qui sera dans le
   sable. Le fil doit rester souple : ne pas serrer les perles bout à bout trop fort (laisser ≈ 1 mm de
   jeu tous les 10 cm pour la dilatation).
5. **Essai à l'air libre (E3)** avant tout montage : fil posé sur un support en briques réfractaires ou
   en céramique, dehors, 5 min sous 10 V puis 20 V (alimentation de laboratoire). Le fil rougit à peine
   (sombre) dans l'air à 20 V.
6. **Poser chaque couche** en 3 anneaux concentriques (r ≈ 2,5 ; 5,5 et 8,5 cm), reliés par une courte
   liaison radiale, sur les rayons en fil inox. Attacher les perles aux rayons par une ligature de fil
   inox **lâche** (pas de contact fil Kanthal / fil inox : la perle isole).
7. Passage d'une couche à l'autre du même circuit (1 → 3, 2 → 4) : le long d'une tige filetée, perles
   obligatoires, sans toucher la tige.
8. Les 4 queues froides montent verticalement, chacune dans un **tube de perles** (ou dans un petit tube
   de céramique), et sortent par le couvercle à ≈ 3 cm les unes des autres.

**Réglages :** écart minimal **2 cm** entre deux anneaux, entre le fil et la paroi de la marmite, et entre
le fil et le tube de cuivre (pas de point chaud, pas de contact électrique si une perle casse).

**Contrôle après pose de chaque couche :** résistance du circuit inchangée (± 2 %) ; isolement fil /
marmite **> 1 MΩ** (multimètre en position MΩ ou, mieux, mégohmmètre 500 V).

## Étape 4 : cintrer et placer la spirale de cuivre

1. Dérouler 4,2 m de tube recuit, boucher les deux bouts (ruban) pour éviter que du sable entre.
2. Enfiler le **ressort de cintrage** et cintrer autour d'un gabarit circulaire (seau ou tube Ø ≈ 23 cm)
   pour obtenir **5 spires de rayon 11,5 cm**, pas ≈ 4 cm (de h ≈ 2 à 18 cm environ, entre les couches
   de fil). Rayon de cintrage jamais inférieur à ≈ 5 × Ø (6 cm) pour ne pas écraser le tube.
3. Les deux extrémités remontent verticalement et sortent par le couvercle (l'entrée d'air en bas de la
   spirale, la sortie en haut : l'air chaud monte, le passage est plus régulier).
4. Attacher la spirale aux tiges filetées par du fil inox.
5. Souffler dans le tube (soufflante à 20 %) : l'air doit sortir librement.

**Contrôle :** spirale à ≥ 2 cm du fil chauffant et de la paroi ; pas d'écrasement (le débit à froid ne
baisse pas par rapport au tube droit, méthode du sac).

## Étape 5 : placer les thermocouples

| Sonde | Position | Fixation |
|---|---|---|
| T1 | Cœur : centre, mi-hauteur (h ≈ 10 cm) | Thermocouple de 300 mm vertical, attaché au centre de la croix de l'étage 2 |
| T2 | Mi-rayon (r ≈ 7 cm), mi-hauteur | Attaché à un rayon inox, **à 1 cm au moins de toute perle** |
| T3 | Près de la paroi (r ≈ 12,5 cm), mi-hauteur | Idem, entre deux spires du tube sans les toucher |
| T4 | Haut du sable, centre (h ≈ 19 cm) | Vertical, 2 cm sous la surface du sable |
| T5 | Sur une perle du fil, couche 2 (circuit B, ou couche 1 si seul le circuit A est utilisé) | Bout de la gaine plaqué contre la perle par une ligature inox |
| T6 | Air de sortie, dans le tube à 5 cm après la sortie du couvercle | Par un **té** ou un petit trou brasé, pointe au centre du tube |
| T7 (REX-C100) | Sur une perle de la couche 3 (circuit A) | Comme T5 |

Les thermocouples sont **à jonction isolée** (sinon le MAX31855 voit un court-circuit avec la marmite
reliée à la terre). Étiqueter chaque câble (T1 à T7) aux deux bouts.

**Contrôle :** T1 à T6 lisent la température ambiante à ± 2 °C par l'ESP32, T7 sur l'afficheur du REX-C100 (essai E0 fait avant).

## Étape 6 : remplir le sable

1. Verser le sable sec **par couches de 2-3 cm**, en le tassant légèrement à la main (sans écraser les
   perles), jusqu'à recouvrir la couche 4 de ≈ 3 cm (h ≈ 21 cm).
2. Après chaque couche de fil recouverte : refaire la mesure de résistance et d'isolement.
3. Peser le sable versé (peson) : noter la masse exacte, elle sert à calculer `C`.

**Contrôle :** masse notée ; 2 × ≈ 2,95 Ω (fil seul ; ≈ 3,1 Ω avec les queues) ; isolement > 1 MΩ ; T1 à T6 lus, T7 sur le REX-C100.

## Étape 7 : isoler

1. **Fond** : dans l'enveloppe, poser 5 cm de laine de roche (panneau découpé en disque), puis 5 cm d'AES
   (2 disques de 25 mm). Poser la marmite au centre (elle repose sur l'isolant, aucune pièce métallique ne
   relie la marmite à l'enveloppe).
2. **Tour** : 2 épaisseurs d'AES de 25 mm enroulées autour de la marmite (joints décalés), tenues par du
   fil inox ; puis la laine de roche (bandes de 5 cm) jusqu'à l'enveloppe.
3. **Couvercle** : disque d'AES 5 cm posé sur la marmite (percé pour les sorties), puis disque de laine de
   roche 5 cm, puis couvercle en tôle. Prévoir **l'évent Ø 10 mm** traversant, avec une chicane (petit
   chapeau en tôle) contre la poussière et la pluie.
4. Passages : chaque fil, sonde ou tube traverse l'isolant dans un **manchon** (tube acier ou céramique) ;
   bourrer le jeu avec de la fibre AES.

**Réglages :** pas de jour entre les panneaux ; ne pas comprimer la laine de roche (elle isole moins si
elle est écrasée) ; l'isolant ne doit jamais être mouillé.

**Contrôle :** le couvercle ferme sans forcer ; l'évent est libre ; rien ne dépasse.

## Étape 8 : enveloppe, pieds et finition

1. Enveloppe : tôle d'acier roulée et rivetée (ou fût non galvanisé coupé à ≈ 60 cm), Ø ≈ 50-57 cm.
2. Pieds en cornière d'acier (≥ 10 cm de garde au sol), poignées métalliques.
3. Peinture haute température **blanche ou aluminium** (réduit l'échauffement au soleil et la rouille).
4. Relier la marmite et l'enveloppe à la **terre** (fil vert-jaune 2,5 mm², cosse sous un écrou d'une tige
   filetée, sortie par un manchon) vers la prise de terre de l'alimentation de laboratoire.
5. Coller les panneaux « CHAUD - NE PAS TOUCHER » et la date de dernière charge (feutre, ardoise).

## Étape 9 : coffret de puissance et boîtier électronique

**Coffret de puissance** (métal, sur un support à ≥ 1 m du réservoir, à l'ombre) :
1. Ordre de la chaîne : sectionneur DC (arrêt d'urgence) → porte-fusibles gPV 15 A (un par circuit) →
   contacteur → shunt du PZEM-017 → relais statiques (sur leurs dissipateurs, pâte thermique) → câbles
   silicone vers les bornes céramique.
2. **Auto-maintien du contacteur** : bouton « marche » (NO) en parallèle avec un contact auxiliaire du
   contacteur ; en série dans la bobine : bouton « arrêt » coup-de-poing (NF) **et** le contact de sortie
   du REX-C100. Résultat : si le REX-C100 coupe (surchauffe) ou si l'on appuie sur « arrêt », le
   contacteur retombe et **ne se referme pas tout seul** quand la température redescend ; il faut
   réappuyer sur « marche ».
3. Réglage du **REX-C100** (voir sa notice : les menus varient selon les versions) : entrée thermocouple K,
   action « chauffage » (relais fermé en dessous de la consigne), consigne **650 °C**, hystérésis
   ≈ 10 °C. Le relais du REX-C100 commande **la bobine 12 V** du contacteur, jamais directement le courant
   de chauffe.
4. Bornes céramique : sur une petite plaque métallique fixée **à l'extérieur** du couvercle, protégées par
   un capot en tôle ajouré (pas de contact possible avec la main).
5. Serrer toutes les cosses ; marquer chaque vis au feutre (on voit si elle se desserre).

**Boîtier électronique** (IP54 ou PETG, à ≥ 1 m du réservoir, à l'ombre) : ESP32 sur plaque à souder,
6 modules MAX31855 (+ 1 de rechange ; un connecteur de thermocouple par module, pas de rallonge en fil de cuivre : utiliser
du câble de compensation type K si une rallonge est nécessaire), module microSD, MAX485, convertisseur
12 → 5 V, transistors de commande des relais statiques, bouton d'arrêt logiciel, LED d'alarme.
Câblage selon le tableau des broches du `README.md` (rubrique 8). Impression : PETG, buse 240 °C, plateau
80 °C, remplissage 30 %, parois 3 (réglages courants, à adapter à l'imprimante du fablab).

**Contrôle :** essai E0 (coupures) et E5 (contrôles à froid) réussis.

## Étape 10 : première chauffe (essai E6, encadrant présent au-dessus de 150 °C)

1. Dehors, zone balisée, extincteur à portée, liste de contrôle de la rubrique 13 du `README.md`.
2. **Couvercle entrouvert** (cale en acier de 1 cm), circuit A seul, consigne **120 °C** puis **150 °C**,
   maintien 1 h : l'humidité du sable sort (vapeur à l'évent), le liant de la laine de roche et les
   traces d'huile fument une seule fois. Rester **au vent**.
3. Laisser refroidir, refermer le couvercle, contrôler les serrages et l'isolement.
4. Seulement ensuite : paliers 250 °C puis 300 °C (essais E6 et E7).

## Réglages à noter (à compléter pendant la fabrication)

| Réglage | Valeur prévue | Valeur réelle |
|---|---|---|
| Longueur de fil chauffant, circuit A / B | 2,3 m / 2,3 m | à compléter |
| Résistance mesurée, circuit A / B (avec queues) | ≈ 3,1 Ω / ≈ 3,1 Ω | à compléter |
| Masse de sable | ≈ 20 kg | à compléter |
| Hauteur de sable | ≈ 21 cm | à compléter |
| Longueur du tube dans le sable | ≈ 3,6 m | à compléter |
| Épaisseurs d'isolant (côté / fond / couvercle) | 10 / 10 / 10 cm | à compléter |
| Consigne du REX-C100 | 650 °C | à compléter |
| Seuil logiciel T5 | 700 °C | à compléter |
| Diamètre extérieur et hauteur de l'enveloppe | ≈ 50 × 55 cm | à compléter |
| Masse totale du réservoir rempli | ≈ 45-50 kg | à compléter |
