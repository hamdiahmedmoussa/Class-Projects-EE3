# Fabrication de l'éolienne de toit (U-06)

Ordre des étapes = ordre du plan de réalisation (README, rubrique 11). Chaque étape se termine par un
essai (`essais.md`). Photographier chaque étape et ranger les photos dans `docs/photos/` (nom :
`AAAA-MM-JJ_etape_description.jpg`). **Rien n'a encore été fabriqué** (19/12/2026).

Règles générales :

- Impression 3D : **PETG** au minimum ; **ASA** pour les pièces exposées au soleil (le PLA est refusé).
- Visserie **inox A4**, rivets **aluminium** (jamais de rivets acier dans l'aluminium : corrosion
  galvanique) ; écrous freinés ou frein-filet moyen sur tout ce qui tourne ; **repère de peinture** sur
  chaque écrou serré pour voir s'il a bougé.
- Toutes les cotes ci-dessous découlent des calculs (`calculs.md`) : ce sont des **valeurs de départ**,
  à ajuster après la maquette (E3) et le banc du générateur (E4).

## Réglages d'impression

| Réglage | PETG | ASA |
|---|---|---|
| Buse | 235-245 °C | 245-260 °C |
| Plateau | 75-85 °C | 95-110 °C |
| Enceinte fermée | Conseillée | **Obligatoire** (retrait, fumées : pièce ventilée) |
| Ventilateur de pièce | 30-50 % | 0-20 % |
| Hauteur de couche | 0,2 mm | 0,2 mm |
| Parois / dessus-dessous | 3 parois, 5 couches | 4 parois, 5 couches |
| Remplissage | 25 % (gyroïde) ; 50 % pour les pièces porteuses | 40-50 % |

## Étape 1 : station de mesure du vent

1. Assembler l'anémomètre et la girouette sur le bras du kit (la girouette **orientée au nord** : repère
   à la boussole du téléphone, noter la déclinaison).
2. Câbler : anémomètre → GPIO 27 (rappel 10 kΩ, filtre 1 kΩ / 100 nF) ; girouette → GPIO 35 (pont
   10 kΩ sur 3,3 V) ; DS3231 et OLED en I²C (21/22) ; microSD en SPI (18/19/23/5).
3. Boîtier IP65 **à l'ombre** (sous le mât ou sur la face nord d'un édicule), presse-étoupes vers le bas,
   sachet dessiccant ; vernis sur les cartes après les premiers essais.
4. Placer le mât de la station à l'**emplacement prévu pour l'éolienne**, l'anémomètre à la hauteur du
   futur centre du rotor (≈ 1,75 m au-dessus du toit). Si l'option est prise, 2ᵉ anémomètre à ≈ 1 m.
5. Fixer le mât de station **sans percer l'étanchéité du toit** (lest de parpaings ou collier sur un
   garde-corps, avec l'accord des services techniques).
6. Contrôle : **E1** (étalonnage), puis lancement de **E2**.

Plus tard, quand l'éolienne sera posée, la station reste à **2 à 4 diamètres (2 à 4 m)** de l'éolienne,
**du côté du vent dominant** (mesuré en E2), pour mesurer un vent non perturbé par le rotor.

## Étape 2 : maquette à l'échelle 1/5

| Cote | Taille réelle | Maquette |
|---|---|---|
| Diamètre du rotor D | 1 000 mm | 200 mm |
| Hauteur H (2 étages) | 1 000 mm | 200 mm (2 × 100) |
| Diamètre d'un godet d | 540 mm | 108 mm |
| Recouvrement e (0,15 d) | 81 mm | 16 mm (variantes 0 et 0,25 d = 27 mm) |
| Diamètre des flasques (1,1 D) | 1 100 mm | 220 mm |
| Épaisseur des godets | 1 mm (alu) | 1,6 mm (PETG) |

1. Dessiner (Onshape, FreeCAD ou Tinkercad) **un étage** : flasque Ø 220 × 2 mm avec rainures, godets
   emboîtés dans les rainures, alésage central Ø 8 mm. Faire **3 jeux de godets** (e = 0 ; 16 ; 27 mm).
2. Imprimer en PETG ; 2 étages décalés de 90°, serrés sur un axe Ø 8 mm entre 2 roulements 608 dans un
   cadre en bois.
3. Poulie de Ø 30 mm sur l'axe pour le **frein de Prony** : une ficelle fait un demi-tour sur la poulie,
   un dynamomètre à chaque bout ; couple T = (F₁ − F₂) × r.
4. Ruban réfléchissant sur une flasque pour le tachymètre.
5. Contrôle : **E3**.

## Étape 3 : banc du générateur

1. Fixer le générateur sur une plaque qui peut **pivoter** autour de l'axe du générateur (palier ou
   charnière coaxiale) ; un **bras de réaction** de 100 mm appuie sur le capteur de force (HX711) :
   couple du générateur = force × 0,1 m.
2. Entraîner l'arbre du générateur par la perceuse à colonne (ou le tour) avec un accouplement souple.
   **Carter** autour de l'accouplement.
3. Sorties : pont triphasé (sur radiateur) → résistances de charge, ou → batterie par le régulateur.
4. Contrôle : **E4** (puis **E5** pour le frein sur ce même banc).

## Étape 4 : électronique de puissance et boîtier

1. Boîtier IP65 principal, posé **à l'ombre** (local technique ou abri) ; organisation :
   - en bas : pont triphasé et MOSFET de frein sur un **radiateur commun isolé** (pads isolants pour le
     MOSFET), diode anti-retour, TVS ;
   - au milieu : régulateur hybride, porte-fusibles, shunts ;
   - en haut : ESP32, INA228 / INA226, DS3231, borniers des capteurs, convertisseur 5 V.
2. La résistance de délestage du régulateur est montée **hors du boîtier**, sur un support métallique,
   ventilée, à l'ombre, à ≥ 30 cm de tout matériau combustible.
3. Câblage de puissance en 4 et 6 mm², cosses serties (pas d'étain sur les brins serrés sous vis).
4. Arrêt d'urgence en façade, en série avec la LED de l'optocoupleur (README, rubrique 8).
5. Vernis sur les cartes après les essais de fonctionnement (masquer les connecteurs).
6. Contrôle : **E5** et **E7**.

## Étape 5 : rotor taille réelle

### Flasques (3)

1. Tracer un disque Ø 1 100 mm sur la tôle de 1,5 mm (compas à pointe, centre poinçonné).
2. Découper (grignoteuse, scie sauteuse lame métal à petite vitesse, ou découpe extérieure), ébavurer.
3. Percer le centre Ø 41 mm (passage de l'arbre) et les trous des moyeux.
4. Tracer la position des godets. Repère : axe x passant par le centre ; centre des demi-cercles des
   godets à x = ± (d − e) / 2 = ± 229,5 mm ; rayon intérieur des godets 270 mm. Les bords intérieurs
   des godets sont alors à ± 40,5 mm de l'axe (l'arbre Ø 40 laisse ≈ 20 mm de chaque côté), le bord
   extérieur à 499,5 mm.
5. Riveter 4 raidisseurs radiaux (cornières alu 20 × 20 × 2) sur chaque flasque.
6. La flasque du milieu porte les godets des **deux** étages : le tracé de l'étage 2 est **tourné de
   90°**.

### Godets (4)

1. Découper 4 rectangles de tôle 1 mm : **850 × 500 mm** (longueur de l'arc π · 540 / 2 ≈ 848 mm),
   + 2 bords de 15 mm à plier à 90° si l'on fixe par bords pliés (sinon équerres rivetées).
2. Cintrer chaque rectangle sur un **gabarit de rayon 270 mm** (demi-cercles en contreplaqué espacés de
   20 cm, reliés par des liteaux) ou à la rouleuse. Vérifier le rayon avec un calibre en carton.
3. Ébavurer les arêtes (risque de coupure).

### Assemblage

1. Monter l'arbre verticalement dans un support provisoire. Enfiler la flasque du bas sur son moyeu.
2. Poser les 2 godets de l'étage 1 sur leur tracé, les fixer par **12 rivets par côté et par godet**
   (pas ≈ 70 mm), puis la flasque du milieu, puis l'étage 2 (tourné de 90°), puis la flasque du haut.
3. Contrôler l'**équerrage** (flasques perpendiculaires à l'arbre : faux-rond ≤ 3 mm au bord, mesuré
   avec une pointe fixe en tournant à la main).
4. Serrer les moyeux au couple indiqué par leur fabricant ; repère de peinture.

### Équilibrage statique

1. Arbre horizontal sur ses deux paliers, rotor libre.
2. Laisser le rotor s'arrêter seul plusieurs fois : s'il s'arrête toujours dans la même position, le côté
   bas est trop lourd.
3. Ajouter de petites plaques d'aluminium rivetées sur la flasque du côté **haut**, à la plus grande
   distance possible du centre, jusqu'à ce que le rotor reste arrêté dans n'importe quelle position
   (« équilibre indifférent »). Noter les masses ajoutées.
4. Contrôle : **E6**.

## Étape 6 : tête de mât

1. Platine de tête : deux plaques horizontales acier 8 mm, espacées de **300 mm**, reliées par 4
   entretoises (ou un tube carré) ; chaque plaque porte un palier à bride **UCF208**.
2. Une **bague d'arrêt** (ou épaulement) sous le palier haut reprend le poids du rotor (≈ 34 kg).
3. Sous le palier bas : poulie 90 dents (clavetée ou à moyeu amovible), puis disque de frein de vélo.
4. Générateur sur une plaque à **trous oblongs** avec tige de tension ; aligner les poulies à la règle
   (défaut ≤ 1 mm). **Tension de la courroie** : flèche ≈ 3-4 mm sous ≈ 10 N au milieu du brin (valeur
   courante, à confirmer avec la fiche du fabricant).
5. Étrier de frein à câble fixé sur la platine, levier accessible depuis le pied du mât.
6. Capteur Hall face à un aimant collé (époxy) dans une petite pièce PETG serrée sur l'arbre ; entrefer
   ≈ 3 mm.
7. **Capot** en ASA (ou tôle alu) sur la transmission, ouvert vers le bas pour la ventilation.
8. Trou Ø 10 mm à travers une flasque et une patte de la platine pour la **goupille de blocage**.

## Étape 7 : essai au sol

1. Bâti provisoire au sol en acier, qui porte la tête de mât avec le rotor **vertical** (jamais de
   rotation avec le mât couché), bas du rotor à ≈ 1 m du sol, base ≥ 1,5 m de côté, **ancrée au sol** ou lestée d'au moins
   ≈ 350 kg (estimation : poussée ≈ 1 100 N pour une rafale de 35 m/s, très au-dessus des 20 m/s où l'essai est
   interdit, centre du rotor à ≈ 1,5 m, bras de 0,75 m, coefficient 1,5 contre le basculement : ≈ 340 kg,
   arrondi à 350 kg). Pas d'essai si des rafales de plus de 20 m/s sont annoncées.
2. Zone balisée de **5 m** de rayon, arrêt d'urgence et levier de frein à l'extérieur de la zone.
3. Station de vent à ≈ 3 m, à la même hauteur que le centre du rotor.
4. Contrôle : **E8**.

## Étape 8 : mât, ancrages et levage sur le toit

**Uniquement après :** décision positive après E2, essai au sol E8 réussi, accord écrit des services
techniques, validation des ancrages par une personne qualifiée.

1. **Implantation** : au centre du toit si possible, loin du bord face au vent dominant, loin des
   obstacles ; distance au bord du toit ≥ hauteur totale (≈ 2,5 m) pour que rien ne tombe dans la rue
   en cas de rupture.
2. **Pied** : platine articulée (charnière à axe Ø 20 mm) fixée par ancrages chimiques sur une dalle
   saine, ou sur un **socle béton** posé sur l'étanchéité avec interposition d'une plaque de protection
   (solution choisie par les services techniques : **À compléter**). Étanchéité refaite autour de chaque
   ancrage.
3. **3 points d'ancrage des haubans** à 120°, à 1,5 m du pied, du côté opposé à l'axe de basculement pour
   deux d'entre eux.
4. **Mât soudé** par un soudeur qualifié : tube 88,9 × 4, oreilles d'attache des haubans à 1,2 m,
   platine de tête ; galvanisation ou peinture riche en zinc **avant** montage.
5. **Levage par basculement** (3 personnes au minimum + un encadrant, vent < 8 m/s) :
   - assembler mât + tête + rotor au sol, mât couché dans l'axe de basculement, **goupille de blocage
     en place, frein à disque serré** ;
   - fixer la **perche de levage** (tube ≈ 1,5 m) à angle droit au pied du mât ; le câble du treuil ou du
     palan part du bout de la perche vers un ancrage au sol ;
   - fixer les 2 haubans latéraux **avant** le levage (ils guident le mât) ;
   - lever lentement ; personne sous le mât ni dans son axe de chute ;
   - mât vertical : fixer le 3ᵉ hauban, régler les 3 tendeurs (**tension ≈ 10 % de la charge de
     rupture, soit ≈ 1,3 kN**, à vérifier avec un tensiomètre ou par la méthode de la flèche), poser les
     serre-câbles (3 par extrémité, étrier côté brin mort), freiner les tendeurs avec du fil inox.
6. Vérifier la **verticalité** du mât au niveau (≤ 1°).
7. Raccorder le câble du générateur (gaine UV, attaché au mât tous les 30 cm, boucle d'égouttement avant
   le boîtier), le câble des capteurs, la **liaison à la terre** du mât (électricien).
8. Contrôle : **E9**, puis mise en service (E10, E12).

### Couples de serrage indicatifs (visserie inox A4-70, à vérifier dans le tableau du fournisseur)

| Diamètre | Couple indicatif |
|---|---|
| M6 | ≈ 7 N·m |
| M8 | ≈ 17 N·m |
| M10 | ≈ 33 N·m |
| M12 (ancrages chimiques : **suivre la notice de la résine**) | ≈ 56 N·m |

Graisser les filetages inox (pâte anti-grippage) : sans graisse, l'inox se « soude » à froid.

### Dépose ou mise à l'abri avant une tempête

Frein électrique serré (bouton), frein à disque serré, goupille en place ; détendre le hauban du côté
du basculement en gardant les 2 autres ; descendre le mât au treuil ; attacher le rotor au sol.
