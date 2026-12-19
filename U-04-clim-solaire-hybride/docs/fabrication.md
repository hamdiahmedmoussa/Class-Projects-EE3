# Fabrication de la maquette (U-04)

Ordre de fabrication : du plus simple au plus complet, chaque partie étant essayée seule avant d'être
reliée aux autres (voir le plan de réalisation, rubrique 11 du README). Prendre une **photo à chaque
étape** et la ranger dans `docs/photos/` (nom : `AAAA-MM-JJ_etape.jpg`).

> **Statut :** rien n'est fabriqué (19/12/2026).

> **Règle n°1 :** on n'ouvre, ne perce et ne modifie **jamais** la glacière à compresseur ni un
> climatiseur. Le fluide frigorigène est l'affaire d'un frigoriste qualifié (rubrique 13 du README).

## 1. Banc de mesure (avant tout le reste)

1. Souder les borniers sur les 3 modules INA226. Sur chaque module, **dessouder la résistance de shunt
   de 0,1 Ω** (marquée R100) et relier les entrées IN+ / IN− aux bornes de mesure du shunt externe
   20 A / 75 mV par deux fils torsadés courts (les fils de puissance vont sur les grosses bornes du
   shunt, les fils de mesure sur les petites vis).
2. Régler les adresses I²C : n°1 solaire 0x40 (A0 = GND, A1 = GND), n°2 réseau 0x41 (A0 = VS), n°3
   charges 0x42 (A0 = SDA). Vérifier avec un programme « scanner I²C ».
3. Câbler sur une plaque : ESP32, INA226, SHT31 (0x44 et 0x45 : broche ADDR à VDD pour le second),
   DS3231, OLED, bus 1-Wire (résistance 4,7 kΩ vers 3,3 V) avec les 5 DS18B20 étiquetés.
4. Noter l'adresse 1-Wire unique de chaque DS18B20 et l'écrire sur une étiquette à côté de la sonde
   (bac, aller, retour, batterie, boîtier).
5. Faire l'essai **E1** (étalonnage) avant d'aller plus loin.

## 2. Chaîne d'énergie

Tout se fait **hors tension** : panneaux couverts, coupe-batterie ouvert, prise 230 V débranchée.

1. Fixer dans le boîtier IP65 (fond en contreplaqué ou rail DIN) : MPPT, barrette de masse, répartiteur
   à fusibles, diode Schottky sur son dissipateur (pâte thermique, vis isolée si le boîtier de la diode
   n'est pas isolé), convertisseur 5 V, modules MOSFET, carte ESP32.
2. **Compartiment 230 V séparé** (cloison ou petite boîte fermée à l'intérieur) : PZEM-004T, relais
   (contact NF), fusible 2 A, alimentation Mean Well. Câble 230 V avec presse-étoupe, terre reliée au
   boîtier métallique de l'alimentation. **Vérification par un encadrant avant la première mise sous
   tension.**
3. Batterie : fusible 30 A au plus près de la borne +, puis coupe-batterie, puis shunt n°3 côté bus.
4. MPPT : brancher **d'abord la batterie**, régler le profil LiFePO4 (absorption ≈ 14,2 V, floating
   ≈ 13,5 V, pas d'égalisation ; valeurs à prendre sur la fiche de la batterie), **ensuite** les
   panneaux par le disjoncteur DC.
5. Alimentation Mean Well : la régler **à vide** à ≈ 13,3 V (potentiomètre « V.ADJ » ; réglage final en E7) avant de la relier
   à la diode.
6. Câbles : 6 mm² batterie/bus, 4 mm² solaire, 2,5 mm² glacière, 1,5 mm² pompe et ventilateur. Cosses
   serties (pas de fil nu dans un bornier à vis pour les forts courants), gaine thermorétractable.
7. Vérifier au multimètre, avant chaque première connexion : polarité, absence de court-circuit entre
   + et −, tension de la batterie.
8. Vernir les cartes (sauf connecteurs et potentiomètres), presse-étoupes **en bas** du boîtier, boucle
   d'égouttement sur chaque câble.
9. Faire l'essai **E7** avec une charge résistive (par ex. une lampe 12 V 21 W) avant de brancher la
   glacière.

## 3. Panneaux

1. Support incliné de 10 à 15° vers le **sud** (latitude ≈ 11,6° N), lesté ou vissé (vent fort).
2. Les 2 panneaux en **parallèle** (connecteurs MC4 en Y), câble solaire 4 mm² (6 mm² au-delà de 5 m)
   jusqu'au disjoncteur DC.
3. Mesurer la tension à vide et le courant de court-circuit de chaque panneau au soleil (noter dans E7).

## 4. Pièce maquette

1. Découper les panneaux XPS 50 mm au cutter à lame longue, contre une règle métallique, en plusieurs
   passes. Pièces (dimensions extérieures 70 × 50 × 50 cm) :
   - fond et couvercle : 70 × 50 cm (2 pièces) ;
   - grandes faces : 70 × 40 cm (2 pièces, entre le fond et le couvercle) ;
   - petites faces : 40 × 40 cm (2 pièces, entre les grandes faces).
2. Coller avec une colle **sans solvant** (mastic MS polymère ou colle PU pour polystyrène), maintenir
   avec du ruban adhésif pendant le séchage (24 h).
3. Recouvrir toutes les arêtes extérieures de **ruban aluminium** (étanchéité à l'air, protection UV).
4. Couvercle posé sur un **joint mousse** collé, maintenu par 2 sangles ou des loquets imprimés.
5. Passages : 2 trous de 12 mm pour les tuyaux et 1 pour les câbles, sur une petite face, en bas ;
   étanchés au mastic après passage.
6. Intérieur : radiateur + ventilateur sur leur support imprimé, au milieu d'une petite face, bac de
   condensats dessous ; résistance de charge sur son dissipateur, côté opposé, avec le fusible thermique
   72 °C plaqué contre le dissipateur ; 3 L d'eau en bouteilles au fond ; SHT31 au centre, à mi-hauteur,
   **à l'abri du flux direct du radiateur et de la résistance**.
7. La pièce maquette est placée **à l'ombre**, dehors (ou dans un local non climatisé), pour avoir un
   air extérieur chaud et réaliste.
8. Faire l'essai **E3** (mesure de l'UA) avant d'y installer la boucle d'eau.

## 5. Réservoir de froid et boucle d'eau

1. Préparer le liquide : ≈ 3,75 L d'eau + ≈ 1,25 L de monopropylène glycol alimentaire (≈ 25 %),
   bien mélanger, étiqueter le bidon. Vérifier sur la fiche du produit le point de congélation obtenu.
2. Remplir 4 bouteilles PET de 0,5 L à **75 %** d'eau du robinet, bien fermées (la glace gonfle).
3. Dans le bac étanche : support imprimé qui tient les bouteilles **debout et écartées** (le liquide doit
   circuler autour), pompe posée au centre (aspiration loin des parois les plus froides), sonde DS18B20
   « bac » à mi-hauteur entre deux bouteilles.
4. Le bac va dans la glacière. Les tuyaux et les câbles passent **sous le joint du couvercle** ou par un
   passe-câble existant ; **ne jamais percer les parois de la glacière** (tubes du circuit noyés dans
   l'isolant).
5. Boucle : pompe → tuyau isolé (aller, sonde DS18B20 « aller » collée sur le tuyau sous l'isolant) →
   radiateur → tuyau isolé (retour, sonde « retour ») → bac. Longueur totale la plus courte possible
   (pièce maquette collée à la glacière).
6. Colliers sur chaque raccord, point haut près du radiateur pour faire sortir l'air.
7. **Essai d'étanchéité** : faire tourner la pompe 1 h sur une alimentation de laboratoire, **électronique
   débranchée**, papier absorbant sous chaque raccord. Aucune goutte.
8. Réglages de la glacière : thermostat au plus froid (le programme décide de la marche), protection
   basse tension au niveau moyen (à ajuster en E2), mode « éco » désactivé si la glacière en a un.
   Vérifier que la glacière **redémarre seule** après une coupure (E2).
9. Glacière posée à l'ombre, **grilles du condenseur dégagées** (au moins 10 cm), à côté de la pièce
   maquette.

## 6. Pièces imprimées en 3D

Matériau : **PETG** (le PLA ramollit vers 55-60 °C, une température atteinte dans un boîtier ou une
voiture au soleil à Djibouti). Pièces au soleil : **ASA** blanc si possible.

| Pièce | Matériau | Remarque |
|---|---|---|
| Support radiateur + ventilateur 120 mm | PETG | Avec rebord pour le bac de condensats |
| Support des 4 bouteilles dans le bac | PETG | Ajouré pour laisser circuler le liquide |
| Supports des sondes (SHT31 pièce, DS18B20 sur tuyau) | PETG | |
| Abri ventilé du capteur extérieur (« abri météo » à coupelles) | ASA blanc (ou PETG blanc) | À l'ombre, à 1,5 m du sol si possible, loin des murs chauds |
| Passe-câbles et presse-tuyaux du couvercle | PETG | |
| Loquets du couvercle de la pièce maquette | PETG | |

Réglages de départ pour le PETG (à ajuster selon l'imprimante du fablab) : buse 230-245 °C, plateau
70-85 °C, ventilateur de pièce 30-50 %, vitesse ≈ 40-50 mm/s, 3 parois, remplissage 25-30 %,
rétraction modérée (le PETG file). Plateau propre, sans graisse ; laque ou colle si le PETG accroche
trop fort sur un plateau en verre.

## 7. Mise en route

1. Panneaux couverts, prise débranchée, coupe-batterie ouvert : relire tout le câblage avec la liste des
   broches (README, rubrique 8).
2. Fermer le coupe-batterie → l'ESP32 démarre, toutes les charges restent arrêtées (vérifier).
3. Découvrir les panneaux / fermer le disjoncteur DC → le MPPT charge (vérifier le courant sur l'INA226
   n°1).
4. Brancher la prise 230 V (encadrant présent la première fois) → l'alimentation ne fournit rien tant que
   la batterie est chargée (INA226 n°2 ≈ 0 A).
5. Commander chaque sortie une par une depuis le moniteur série : pompe, ventilateur, résistance,
   glacière, relais réseau.
6. Seulement ensuite, lancer le programme en mode automatique.

## 8. Phase 3 (pièce réelle) : ce que fait l'équipe, ce qu'elle ne fait pas

| Tâche | Qui |
|---|---|
| Choix de la pièce, accord du partenaire, mesures de référence (R1) | Équipe + encadrants |
| Pose du climatiseur split, mise en service, tout ce qui touche au fluide frigorigène | **Frigoriste qualifié** |
| Pose des panneaux, de l'onduleur, de la batterie, des protections et de l'inverseur réseau/onduleur | **Électricien qualifié** |
| Boîtier de mesure (ESP32, PZEM sur tores, SHT31), pose des tores **hors tension** | Équipe, avec un encadrant, après validation de l'électricien |
| Lecture des codes de la télécommande (récepteur IR) et pilotage par l'ESP32 | Équipe |

Photos à prendre : pièce avant travaux, plaque signalétique de la clim (puissance, fluide), fiche de
l'onduleur, tableau électrique après installation.
