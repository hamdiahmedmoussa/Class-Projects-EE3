# Fabrication (E-08)

Étapes dans l'ordre, avec les réglages. Rien n'est encore fabriqué (19/12/2026). Les dimensions viennent de
[`calculs.md`](calculs.md) ; elles seront reportées sur des plans cotés dans `plans/` (à compléter) avant
l'usinage. **Photographier chaque étape** et ranger les photos dans `docs/photos/` (nom :
`AAAA-MM-JJ_etape_description.jpg`).

Règles générales :

- Pièces chaudes et pièces chargées en **métal** ; **PETG** seulement pour le boîtier de mesure, les
  supports de capteurs et de câbles, à plus de 15 cm de la tête chaude et hors de la zone de débordement de
  la tache.
- Visserie **inox** partout (air salin).
- Aucune huile dans les cylindres ; une goutte d'huile légère sur les roulements seulement.
- Parabole **toujours couverte** (housse) quand elle est dehors et qu'on ne mesure pas, même pendant le
  collage des miroirs.

---

## A. Antenne parabolique

1. **Choisir l'antenne** : surface sans bosse ni rouille profonde (une bosse de 2 mm suffit à envoyer des
   rayons à côté du foyer). Garder le bras et le support de LNB : ils indiquent le foyer.
2. **Nettoyer** : dégraisser (eau savonneuse puis alcool), poncer légèrement la peinture (grain 240) pour
   l'accroche du silicone, sans creuser.
3. **Mesurer** (fiche E1) : largeur, hauteur, profondeur maximale, position du centre de la LNB par
   rapport au bord inférieur et supérieur. Noter si le fabricant est connu (la focale est parfois donnée).
4. **Tracer une grille** au crayon : lignes tous les 10 cm, pour coller les bandes de miroirs droites.

## B. Miroirs

1. **Découper** les feuilles de mosaïque (sur trame) en bandes de 1 à 3 carreaux de large avec un cutter :
   des bandes étroites suivent mieux la courbure. Ne pas casser les carreaux.
2. **Coller** au silicone **neutre** « spécial miroir » : un cordon fin en zigzag sous chaque bande, appuyer
   doucement pour que chaque carreau touche la tôle (épaisseur de silicone régulière ≈ 1 mm : une
   épaisseur irrégulière incline les carreaux). Commencer **au centre**, finir aux bords.
3. **Joints** : 1 à 2 mm entre bandes. Ne pas laisser de silicone sur la face des miroirs (alcool avant
   séchage).
4. **Séchage** : 24 h à l'ombre (48 h si l'air est humide).
5. **Étancher les bords** de la surface collée avec un cordon de silicone neutre (protège l'argenture de
   l'air salin).
6. **Contrôle rapide de la tache** (avec encadrant, lunettes ou masque teinte 10, essai E2) : parabole couverte,
   puis découvrir **une bande à la fois** avec une cible en acier au foyer : les carreaux mal inclinés se
   voient comme des taches à côté ; les recoller tant que le silicone est frais, ou les masquer.

## C. Monture altazimutale

1. **Pied** : cadre carré 0,8 × 0,8 m en tube 30 × 30 × 2 mm, soudé ; 4 patins ; points d'accroche pour
   le lest.
2. **Azimut** : plateau tournant 300 mm boulonné sur le pied ; fourche en tube 30 × 30 dessus ; vis de
   blocage.
3. **Élévation** : axe horizontal sur 2 paliers à semelle en haut de la fourche (≈ 1 m du sol), placé le
   plus près possible du **centre de gravité** antenne + bras + moteur (sinon contrepoids à l'arrière de
   l'antenne). Réglage fin par tige filetée M10 inox entre la fourche et l'arrière de l'antenne ; plage
   20° à 90°.
4. **Bras porte-moteur** : tube 20 × 20 × 1,5 mm fixé sur le support d'origine du bras LNB (renforcé par
   une jambe de force si la flèche mesurée dépasse 2 mm). Au bout : **glissière** permettant d'avancer ou
   de reculer le moteur de ± 30 mm le long de l'axe du faisceau (mise au point).
5. **Poignée ou manivelle de défocalisation**, **côté arrière** de l'antenne (hors du cône de lumière), qui
   fait tourner la parabole hors du soleil en moins de 10 s (rubrique 13 du README) : à essayer parabole
   couverte avant le premier essai au soleil.
6. **Pointeur solaire** : petit tube (ou tige verticale et cible) fixé parallèlement à l'axe du faisceau :
   quand l'ombre du tube est un point centré, la parabole est pointée. Il sert à recaler toutes les 2-3 min.
7. Peinture antirouille sur tout l'acier ; visserie inox.

## D. Moteur Stirling

Ordre conseillé : tête chaude et cylindre moteur d'abord (pièces longues à obtenir), carter ensuite.

### D1. Tête chaude

1. Couper le tube inox Ø 60 × 1 mm à 160 mm ; dresser les deux bouts au tour.
2. Faire souder en **TIG** le disque inox 1,5 mm au bout (soudure continue, étanche, sans étain ni brasure
   tendre) ; dresser le fond au tour si la soudure a déformé.
3. **Essai d'étanchéité** (E7) : boucher l'autre bout, ≈ 0,3 bar d'air (pompe à vélo avec manomètre),
   tremper dans l'eau savonneuse : aucune bulle.
4. Peindre le **fond seulement** (et 5 mm du bord) en noir haute température, en couches fines ; cuisson
   progressive selon la notice de la bombe (souvent ≈ 120 °C, puis 250 °C, puis 400 °C, dehors).

### D2. Bride et culasse froide

1. Bride en aluminium 10 mm : alésage au diamètre extérieur du tube + gorge de **joint torique Viton**
   (la bride est dans la zone froide, < 150 °C), 4 trous de fixation sur le carter.
2. Culasse froide : bague en aluminium autour de la partie froide du tube (50 mm), contre laquelle on
   serre le serpentin.
3. Perçage et taraudage **M5** pour la prise de pression dans le volume froid ; perçage pour le tube de
   liaison Ø 6 mm vers le cylindre moteur (le plus court possible).
4. Logement de la **bague de guidage** de la tige du déplaceur (bronze ou graphite, alésage 4 mm, longueur
   ≥ 20 mm) : ajustage glissant serré, la tige doit coulisser sans jeu perceptible.

### D3. Déplaceur

1. Tube inox mince Ø 55 mm, longueur 90 mm. Fond côté chaud : disque inox mince soudé TIG (ou serti). Fond
   côté froid : disque aluminium avec le moyeu de la tige Ø 4 mm (vissé + frein-filet haute température).
2. **Trou d'équilibrage Ø 0,5 mm** côté froid (sinon l'air enfermé gonfle le déplaceur à chaud : ≈ 2,4 fois
   la pression à 450 °C).
3. Masse visée **≤ 60 g** (peser) ; vérifier qu'il est bien droit et centré (jeu radial de 1,5 mm tout
   autour, sans frottement sur toute la course).

### D4. Cylindre et piston moteur (le point dur)

1. Cylindre : tube de vérin rodé Ø 40 mm intérieur, coupé à 80 mm, bouts dressés ; **mesurer l'alésage à
   l'alésomètre** en haut, au milieu et en bas (noter les valeurs : il doit être cylindrique à 0,01 mm près).
2. Piston : barre de graphite (ou fonte) tournée à **+ 0,05 mm** au-dessus de l'alésage, longueur 30 mm,
   vitesse de coupe modérée, outil bien affûté ; le graphite fait de la poussière : **aspirer**, masque
   anti-poussière, protéger les glissières du tour.
3. Finir au tour en passes de 0,01 mm jusqu'à entrer **à peine** dans le cylindre.
4. **Rodage** : pâte fine (grain 600 puis 1 000) entre piston et cylindre, mouvements de va-et-vient et
   rotation, nettoyer souvent. Arrêter **dès** que le piston glisse sur toute la course. Nettoyer
   parfaitement (pétrole puis alcool) : aucun grain ne doit rester.
5. Perçage de l'axe de piston (Ø 4 mm, acier argent), perpendiculaire à l'axe, au milieu de la longueur.
6. **Essai de chute E6** : bouché ≥ 60 s pour 20 mm ; ouvert, glisse librement. Sinon : trop de jeu →
   refaire un piston (le graphite coûte peu) ; point dur → reprendre le rodage localement.
7. Le cylindre moteur doit rester **froid** (fixé sur le carter, loin de la tête chaude) : son jeu change
   s'il chauffe (calculs § 5).

### D5. Carter, vilebrequin, bielles, volant

1. Carter en plaques d'aluminium 8-10 mm assemblées par vis : supporte la bride (déplaceur vertical ou
   horizontal selon le dessin) et le cylindre moteur à 90° ; reniflard muni d'un feutre (poussière).
2. Vilebrequin Ø 8 mm sur 2 roulements 608ZZ ; deux manetons à **15 mm** de l'axe, calés à **90°** (le
   maneton du déplaceur en avance dans le sens de rotation). Bloquer les disques de manivelle par vis
   pointeau sur méplat, pour pouvoir régler le calage.
3. Bielles en aluminium 6 mm, entraxe ≈ 75 mm (à fixer au dessin), roulements 624ZZ côté maneton.
4. Volant acier Ø 150 × 10 mm : alésage 8 mm au tour, vis de blocage ; **équilibrer** (posé sur deux
   lames, il ne doit pas revenir toujours dans la même position). Repère blanc et **aimant d'index** collé
   au point mort haut du piston moteur.
5. Aimant diamétral de l'AS5600 collé au bout du vilebrequin, capteur à 1-2 mm en face.
6. **Assemblage et réglages** : courses libres, aucun point dur ; jeu de 2 mm du déplaceur à chaque fond
   (régler par la longueur de tige) ; piston moteur à 2 mm du fond au point mort haut. Essai **E8**.

### D6. Refroidissement, isolation, bouclier

1. Serpentin : tube cuivre Ø 6 mm enroulé sur un mandrin Ø 58 mm (6 spires), serré sur la culasse froide
   avec de la pâte thermique et des colliers inox. Raccords silicone vers la pompe et le bidon. **Aucun
   passage d'eau à l'intérieur du moteur.**
2. Laine céramique (gants, masque, manches longues : fibres irritantes) autour des flancs de la partie
   chaude, maintenue par une tôle inox fine ou du fil inox.
3. **Bouclier anti-débordement** : tôle inox 1 mm 200 × 200 mm percée au diamètre de la tête chaude,
   posée juste derrière le fond, face côté miroirs doublée de laine céramique : la lumière qui manque le
   fond ne touche ni le carter, ni les câbles, ni le bras.

## E. Génératrice et charge

1. Poulie GT2 60 dents sur le vilebrequin (côté opposé au volant ou intégrée au volant) ; poulie 20 dents
   sur l'arbre de la génératrice.
2. Support de la génératrice avec trous oblongs pour tendre la courroie : aluminium (ou PETG si la
   température mesurée à cet endroit reste < 60 °C).
3. Tension de courroie : la courroie se tord d'un quart de tour sous le doigt, pas plus (trop tendue =
   frottement).
4. Platine de charge : fusible 1 A → diode 1N5819 → INA219 n°1 → bornier vers rhéostat / résistances /
   LED. Masse commune avec l'ESP32.
5. **Carter grillagé** sur le volant et la courroie.

## F. Instrumentation

1. **Thermocouple tête chaude** (K Inconel) : serré par un collier inox contre la paroi à 5-10 mm du fond,
   côté non éclairé, sous la laine céramique ; câble ramené vers l'arrière, fixé loin du faisceau.
2. **Cible du foyer** (essai E2) : plaque d'acier 3 mm 100 × 100 mm peinte en noir, thermocouple Inconel
   serré dans un trou de Ø 2 mm à mi-épaisseur, au centre.
3. **Calorimètre** (E3) : bloc aluminium 60 × 60 × 50 mm, face avant noire, trou Ø 2 mm jusqu'au centre
   pour le thermocouple (pâte thermique), flancs et arrière dans la laine céramique.
4. **Pression** : raccord M5 → tube rigide court (≤ 50 mm, Ø intérieur ≤ 2 mm) → MPX4250AP fixé sur le
   carter froid.
5. **DS18B20** : une dans le tuyau d'entrée et une dans le tuyau de sortie du serpentin (au contact de
   l'eau, raccord en T), une sur la culasse froide, une à l'ombre pour l'air, une dans le bidon.
6. **Tube collimateur** de la mini-cellule : tube noir mat, longueur = 10 × ouverture, fixé parallèle au
   pointeur solaire.
7. **Boîtier de mesure** (PETG, ou boîtier IP65 du commerce) à l'ombre, posé au sol derrière la parabole.

## Réglages d'impression 3D (PETG)

| Réglage | Valeur |
|---|---|
| Buse / plateau | 240 °C / 80 °C |
| Couche | 0,2 mm |
| Périmètres | 4 |
| Remplissage | 40 % (100 % pour les supports qui portent un effort) |
| Ventilation | 30 à 50 % |
| Pièces | Boîtier de mesure, supports de capteurs et de câbles, support du tube collimateur |

## Ce qui reste à décider (à compléter avec l'équipe)

- Antenne réellement disponible (dimensions, offset ou foyer central).
- Accès au tour, au poste TIG et à la soudure de la monture (fablab, atelier de l'université ou extérieur).
- Disposition du moteur (déplaceur vertical ou horizontal) selon la place au bout du bras : dessin à faire
  (Onshape, FreeCAD ou Fusion) et à ranger dans `plans/`.
- Longueur exacte des bielles.
