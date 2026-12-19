# Fabrication du réfrigérateur à vaccins (U-07)

Ordre de fabrication : du plus simple au plus complet, chaque partie étant essayée seule avant d'être
reliée aux autres (voir le plan de réalisation, rubrique 11 du README). Prendre une **photo à chaque
étape** et la ranger dans `docs/photos/` (nom : `AAAA-MM-JJ_etape.jpg`).

> **Statut :** rien n'est fabriqué (19/12/2026).

> **Règle n°1 :** l'équipe ne brase pas, ne tire pas au vide et ne charge pas le circuit
> frigorifique. Tout ce qui touche au fluide frigorigène est fait par un **frigoriste qualifié**
> (rubrique 13 du README). L'équipe prépare le caisson pour qu'il puisse travailler facilement.

> **Sécurité pendant la fabrication** (détail : rubrique 13 du README) : lunettes et masque pour couper
> l'XPS ; mousse PU et colle MS/PU avec gants, lunettes et local aéré (la mousse non durcie irrite la
> peau et les yeux) ; **aucune flamme, soudure chaude ni décapeur près de l'XPS** (il brûle et dégage
> des fumées toxiques) ; extincteur à portée ; remplir ou vider le bain à plusieurs, en tuyau, sans
> soulever un bac plein ; garder le sol sec autour du coffre.

Les cotes ci-dessous sont celles du dimensionnement (`calculs.md`). **Adapter** les cotes du caisson au
bac en polypropylène réellement trouvé (mesurer d'abord le bac, puis découper l'isolant).

## 1. Banc de surveillance (avant tout le reste)

1. Câbler sur une plaque d'essai : ESP32, 2 × TMP117 (adresse 0x48 et 0x49 : broche ADD0 à GND ou
   à V+ selon la notice du module), INA228, DS3231, OLED, bus 1-Wire (résistance 4,7 kΩ vers 3,3 V)
   avec les 7 DS18B20.
2. Vérifier les adresses I²C avec un programme « scanner I²C ».
3. Noter l'adresse 1-Wire unique de chaque DS18B20 et la coller sur une étiquette à côté de la sonde :
   `PRODUIT`, `LIMITE`, `FOND`, `HAUT`, `COFFRE`, `EXT`, `BOITIER`.
4. Préparer la **sonde « produit »** : DS18B20 plongée dans un flacon de 10-20 mL rempli d'eau
   glycolée (≈ 30 % de **propylène-glycol alimentaire**, jamais d'éthylène-glycol qui est toxique ; pour
   que le flacon lui-même ne gèle pas), bouchon percé et collé.
5. Câbler l'alimentation de la surveillance (abaisseur 5 V → chargeur LiFePO4 → cellule →
   élévateur-abaisseur 3,3 V). **Régler la tension de sortie de l'abaisseur à 5,0 V au multimètre
   avant** de brancher le reste. Vérifier que le chargeur est bien un chargeur **LiFePO4** (fin de
   charge 3,6 V).
6. Faire l'essai **E1** (étalonnage) puis **E12** (autonomie de la cellule).

## 2. Caisson isolé

Dimensions intérieures visées : 60 × 50 × 35 cm ; isolant 3 × 50 mm d'XPS.

1. **Découpe de l'XPS** : cutter à lame longue, règle métallique, plusieurs passes ; mesurer chaque
   couche à partir de l'intérieur (chaque couche est plus grande que la précédente de 2 × 50 mm).
2. **Fond** : 3 couches collées avec une colle **sans solvant**, joints **décalés** d'une couche à
   l'autre (jamais deux joints l'un sur l'autre).
3. **Parois** : même principe ; les angles sont croisés (une paroi recouvre le chant de l'autre).
   Combler les petits jours à la mousse PU, araser au cutter.
4. **Réservation pour les tubes** : sur la paroi côté compartiment technique, prévoir un passage
   Ø ≈ 30 mm à ≈ 25 cm de hauteur (tubes aller et retour du serpentin), **marqué au feutre** pour que
   personne ne perce ailleurs. Il sera rebouché à la mousse PU après le travail du frigoriste.
5. **Passage des câbles des sondes** : un tube PVC Ø 16 mm à travers la paroi, rebouché à la pâte
   d'étanchéité après passage des câbles (pas de jour : l'air humide condenserait dedans).
6. **Ruban aluminium** sur tous les joints intérieurs (étanchéité à l'air et à la vapeur d'eau).
7. **Coque** en contreplaqué 12 mm, vissée (vis inox), peinte en **blanc** (2 couches de peinture
   extérieure) ; prévoir 4 pieds ou un socle pour isoler du sol.
8. **Couvercle** : 3 couches de 50 mm (la couche intérieure dépasse légèrement pour entrer dans
   l'ouverture comme un bouchon), coque en contreplaqué, **joint de congélateur** sur tout le tour,
   2 charnières inox, 1 fermeture à levier qui serre le joint. Sur la face intérieure, un joint
   mousse à l'endroit exact du rebord du compartiment (le couvercle ferme aussi le compartiment).
9. Faire l'essai **E2** (mesure de l'UA) **avant** d'installer le bain.

## 3. Bain d'eau et compartiment

1. Poser le bac PP dans le caisson, sur une plaque d'XPS de protection. Vérifier qu'il est de niveau
   (niveau à bulle : la jauge de glace en dépend).
2. **Vidange** : passe-paroi en bas d'un petit côté, bouchon accessible (ou siphonnage par le haut si
   on ne veut pas percer le bac : décider avant de remplir).
3. **Jauge de glace** : tube transparent relié au bas du bac par le passe-paroi (principe des vases
   communicants), remontant le long de la paroi **à l'intérieur du caisson** (pour ne pas créer de
   pont thermique), lisible en ouvrant le couvercle ; règle graduée au millimètre collée à côté.
   Alternative sans percer : tube plongé fixé à la paroi + flotteur.
4. **Compartiment** : bac inox GN 1/2 de 200 mm.
   - Coller un **manchon d'XPS 20 mm** sur l'extérieur des parois, sur les **10 cm du haut** (côté
     rebord). Le bas des parois (≈ 6 cm) et le fond restent nus, au contact de l'eau à 4 °C.
   - Suspendre le bac par son rebord sur **deux traverses** (tube PVC épais ou plat inox) posées sur
     le bord du bac PP ; le fond doit être à **≈ 12 cm** du fond du bain.
   - **Bloquer contre la flottaison** : l'eau pousse le bac vers le haut avec ≈ 135 N (≈ 14 kg). Visser
     les traverses au bord du bac PP (vis inox + rondelles) et brider le rebord du GN aux traverses.
     Vérifier en remplissant : le bac ne doit pas bouger.
   - Jamais d'aluminium au contact de l'eau (corrosion avec le cuivre du serpentin).
5. **Cage d'écartement** : grille PP ou cadre en tube PVC à ≈ 5 cm du compartiment, sur toute la
   hauteur de la zone de glace (14 à 28 cm) : elle marque la limite que la glace ne doit pas dépasser
   et empêche de poser des objets contre le compartiment.
6. Remplir d'**eau peu salée** jusqu'à ≈ 28 cm (4 cm sous le bord). Noter le niveau sur la jauge :
   c'est le **zéro** (pas de glace).
7. Faire l'essai **E3** avec de la glace faite dans un congélateur (bouteilles ou sachets congelés
   placés dans la zone de glace), puis **E4** (autonomie passive).

## 4. Circuit frigorifique (frigoriste)

Ce que l'équipe prépare **avant** la venue du frigoriste :

- caisson et bain terminés, passage des tubes réservé ;
- **compartiment technique** construit sur un côté du coffre (≈ 30 × 80 × 40 cm, contreplaqué),
  avec une grille d'entrée d'air basse munie d'un **filtre à poussière amovible** et une sortie d'air
  haute ; le condenseur doit pouvoir rejeter ≈ 250 W sans recycler son air chaud ;
- supports anti-vibrations (silentblocs fournis avec le compresseur) ;
- **clips en PETG** pour tenir le serpentin le long des parois du bain : 4 tours, pas ≈ 3,5 cm, entre
  14 et 28 cm de hauteur, à ≈ 3 cm de la paroi.

Ce que fait le frigoriste (à noter dans la fiche E5) :

1. Former le serpentin (≈ 8 m de cuivre 3/8", rayon de cintrage respecté), **hors du caisson** ;
   braser les raccords **loin de l'XPS** (inflammable).
2. Monter compresseur, condenseur, filtre déshydrateur, capillaire, vanne de charge.
3. Essai d'étanchéité sous pression (azote), tirage au vide, charge en R134a (masse notée), mise en
   service.
4. Installer le serpentin dans le bain, reboucher le passage des tubes à la mousse PU.
5. Câbler l'unité électronique « solaire » selon sa notice ; **l'équipe** relie ensuite les bornes
   « thermostat » à la chaîne de sécurité (section 5).

## 5. Câblage de puissance et sécurités

Tout se fait **panneau couvert ou sectionneur ouvert**.

1. Panneau → câble 4 mm² + MC4 → **sectionneur DC** → **fusible 15 A** → shunt de l'INA228 → bornes
   d'entrée de l'unité électronique. Vérifier la **polarité au multimètre** avant le premier branchement.
2. Boucle « thermostat » de l'unité : contact **NF** du relais en série avec le **thermostat mécanique**.
   - Bulbe du thermostat fixé (support PETG) à la **limite de glace** : à 7 cm de la paroi du bain,
     à 21 cm de hauteur, à côté de la sonde DS18B20 `LIMITE`.
   - Réglage de départ : coupure ≈ −2 °C, réenclenchement ≈ +2 °C (à affiner en E7).
3. Dérivation surveillance : fusible 1 A → abaisseur 5 V → chargeur → cellule ; bobine du relais
   alimentée par le 5 V **du panneau**.
4. Masse commune en un seul point (barrette dans le boîtier).
5. Boîtier IP65 **à l'ombre**, presse-étoupes **en bas**, cartes **vernies** (sauf connecteurs).

## 6. Mise en place des sondes

| Sonde | Emplacement | Fixation |
|---|---|---|
| TMP117 compartiment haut | 3 cm sous le couvercle, au centre | Support PETG collé à la paroi inox |
| TMP117 compartiment bas | 3 cm au-dessus du fond, au centre | Support PETG |
| DS18B20 `PRODUIT` (flacon) | Au milieu du panier, parmi les flacons | Posé dans le panier |
| DS18B20 `LIMITE` | 7 cm de la paroi du bain, 21 cm de haut (avec le bulbe du thermostat) | Support PETG sur la cage |
| DS18B20 `FOND` | 2 cm au-dessus du fond du bain, sous le compartiment | Support PETG lesté |
| DS18B20 `HAUT` | Juste sous la surface, entre la glace et le compartiment | Support PETG |
| DS18B20 `COFFRE` | Air au-dessus du bain, sous le couvercle | Collée à la paroi |
| DS18B20 `EXT` | Air ambiant, à l'ombre, à 1 m du coffre | Abri ventilé imprimé en PETG blanc |
| DS18B20 `BOITIER` | Dans le boîtier électronique | Collée au fond du boîtier |

Les câbles des sondes du compartiment passent sous le joint du couvercle **dans une gaine plate** ou
par le tube PVC de la paroi (jamais en écrasant le joint, sinon fuite d'air chaud).

## 7. Panneau solaire

1. Support en cornières, inclinaison 10 à 15° vers le **sud**, visserie inox, lesté ou fixé (vent).
2. Emplacement sans ombre de 8 h à 16 h, accessible pour le nettoyage.
3. Câbles fixés, boucle d'égouttement avant l'entrée dans le coffre.
4. Mesurer Voc et Isc au multimètre par grand soleil et les noter (fiche E6).

## 8. Réglages d'impression 3D (PETG)

| Réglage | Valeur de départ |
|---|---|
| Buse | 230-245 °C |
| Plateau | 70-85 °C |
| Ventilation | 30-50 % |
| Remplissage | 30-40 % (supports de sondes), 50 % (clips du serpentin) |
| Parois | 3 périmètres |

Pièces : supports de sondes, clips du serpentin, abri ventilé de la sonde extérieure (blanc), passe-
câbles, cales du compartiment. Le PETG reste rigide au froid du bain et à la chaleur du compartiment
technique ; vérifier qu'aucune pièce ne gêne la formation de la glace.

## 9. Contrôles avant la première mise en route

- [ ] Compartiment bloqué (ne flotte pas), cage en place, niveau d'eau noté (zéro de la jauge).
- [ ] Sondes à leur place, lues correctement par l'ESP32.
- [ ] Fiche du frigoriste remplie (essai d'étanchéité, masse de fluide).
- [ ] Polarité du panneau vérifiée, fusibles en place, sectionneur ouvert.
- [ ] Relais NF : contact fermé au repos (vérifié au multimètre).
- [ ] Thermostat mécanique : contact qui s'ouvre quand on refroidit le bulbe (verre d'eau + glace + sel).
- [ ] Grille et filtre du condenseur dégagés.
- [ ] Fusible de 2 A sur la sortie de la cellule LiFePO4 ; chargeur réglé LiFePO4 (3,6 V) ; cellule à
      l'ombre, boîtier < 45 °C (valeur de la fiche de la cellule : à vérifier).
- [ ] Relais : polarité du module vérifiée (certains modules s'activent à l'état BAS) ; contact NF fermé
      ESP32 éteint **et** pendant son démarrage.
- [ ] Étiquettes « ZONE TUBES », « COUVRIR LE PANNEAU », « AUCUN VACCIN » posées.
- [ ] Un encadrant présent pour la première mise en route.
