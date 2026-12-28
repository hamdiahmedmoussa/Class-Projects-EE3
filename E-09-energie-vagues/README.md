# E-09 · L'énergie des vagues

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py e09`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (projets d'exploration scientifique).

> **Question posée :** quelle énergie peut-on tirer des vagues du golfe de Tadjourah ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important :** une partie des essais a lieu **en mer**. **Aucun essai en mer sans encadrant présent,
> sans autorisation écrite pour le lieu, sans gilets de sauvetage et sans mer calme** (rubrique 13).
> L'électronique reste **à terre** : seuls le flotteur, les aimants et la bobine (enrobés) vont dans l'eau.

## Par où commencer ?

| Vous êtes… | Lisez |
|---|---|
| Nouveau dans le projet, ou membre du jury | [Présentation en clair](docs/presentation.md) (5 minutes) |
| Curieux de savoir comment ça marche | [Fonctionnement détaillé](docs/fonctionnement.md) |
| Prêt à construire | [Matériel](docs/materiel.md), [fabrication](docs/fabrication.md), [planning et temps](docs/planning.md) |
| Chargé des mesures | [Essais](docs/essais.md) et [calculs](docs/calculs.md) |

Le rapport complet suit.

## Sommaire

1. [Fiche d'identité](#1-fiche-didentité)
2. [Problème et contexte](#2-problème-et-contexte)
3. [Objectif et cahier des charges](#3-objectif-et-cahier-des-charges)
4. [Principe de fonctionnement](#4-principe-de-fonctionnement) (détail : [`docs/fonctionnement.md`](docs/fonctionnement.md))
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
8. [Alimentation et câblage](#8-alimentation-et-câblage)
9. [Fabrication et mécanique](#9-fabrication-et-mécanique) (détail : [`docs/fabrication.md`](docs/fabrication.md))
10. [Programme](#10-programme)
11. [Plan de réalisation](#11-plan-de-réalisation) (temps détaillés : [`docs/planning.md`](docs/planning.md))
12. [Essais](#12-essais) (fiches : [`docs/essais.md`](docs/essais.md))
13. [Sécurité](#13-sécurité)
14. [Coût, énergie et impact](#14-coût-énergie-et-impact)
15. [Entretien et durabilité](#15-entretien-et-durabilité)
16. [Résultats et conclusion](#16-résultats-et-conclusion)
17. [Journal d'avancement](#17-journal-davancement)
18. [Références et licences](#18-références-et-licences)

## 1. Fiche d'identité

| | |
|---|---|
| Code | **E-09** |
| Titre | L'énergie des vagues |
| Catégorie | II : projets d'exploration scientifique |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Ambitieuse** : les essais en bassin sont accessibles ; le passage en mer est plus exigeant |
| Points de vigilance (dossier) | **Corrosion**, **ancrage** et **sécurité des essais en mer** |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 760 USD ≈ 135 000 FDJ ; ≈ 870 USD ≈ 154 600 FDJ avec 15 % d'imprévus, **frais de port et de douane non compris** (rubrique 7) |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure, étude de la ressource (données de vagues) | **En cours** (ce dossier) |
| 1 | Générateur linéaire sur table : bobine + aimants, puis **banc à mouvement imposé** (moteur + bielle) | À faire |
| 2 | Redressement, mesure de la puissance, recherche de la charge optimale | À faire |
| 3 | Étanchéité + **canal à houle** (bassin) : flotteur + générateur, puissance selon la hauteur des vagues | À faire |
| 4 | **Tenue au sel** des matériaux (8 semaines d'immersion et d'aspersion) | À faire (en parallèle des phases 1 à 3) |
| 5 | **Essai en mer calme** depuis un point fixe, rapport chiffré, démonstration | À faire |

## 2. Problème et contexte

### Ce que le projet cherche à montrer

Les vagues sont du vent « mis en réserve » par la mer : elles transportent de l'énergie mécanique.
Djibouti a plusieurs centaines de kilomètres de côtes, mais **personne n'a encore mesuré, à notre connaissance, ce que les
vagues du golfe de Tadjourah peuvent donner**. Ce projet construit un petit capteur à flotteur et
générateur linéaire, le caractérise en bassin, puis le met à l'eau en mer calme pour répondre par une
**mesure** à la question posée.

Le défi décrit dans le dossier : **capter un mouvement lent (une vague toutes les 2 à 6 s) et irrégulier,
dans un milieu salin et agressif**. Un générateur ordinaire veut tourner vite et régulièrement ; une vague
monte et descend lentement, jamais deux fois pareil, et l'eau de mer attaque l'acier et les aimants.

### Pourquoi à Djibouti

- L'électricité coûte cher : **≈ 0,28 USD le kWh en 2022** (Africa Energy Portal), contre ≈ 0,05 USD en
  Éthiopie voisine, et le pays importe une grande partie de son électricité (Trésor français, fiche
  Djibouti). Toute ressource locale mérite d'être évaluée.
- Le premier parc éolien (Ghoubet, 60 MW) n'a été inauguré qu'en 2023. Le solaire et l'éolien sont les
  pistes principales ; **la mer est une ressource presque inexploitée**, et on ne sait pas chiffrer son
  intérêt sans mesure.
- **Ce qu'on attend honnêtement :** le golfe de Tadjourah est un golfe abrité. Ses vagues sont surtout de
  la **mer du vent** (vagues courtes, levées par le vent local), beaucoup moins énergétiques que la houle
  de l'Atlantique (souvent plusieurs dizaines de kW par mètre de front de vague). La ressource locale est
  **probablement faible** : hypothèse de travail Hs ≈ 0,3 à 0,5 m et Te ≈ 3 à 4 s, soit **≈ 0,1 à 0,5 kW/m**
  en moyenne (contre 30 à 70 kW/m sur la côte atlantique européenne), plus un clapot de quelques
  centimètres près d'une jetée abritée ; sa valeur moyenne doit être établie avec des données (essai E0). Un résultat
  « faible mais mesuré » est un vrai résultat scientifique.
- Contraintes locales : **air salin et eau de mer chaude** (corrosion rapide, encrassement), **chaleur**
  (PETG plutôt que PLA, électronique à l'ombre), **soleil** (UV sur les plastiques).

### Ce qui existe déjà

| Système | Principe | Ce qu'on en retient |
|---|---|---|
| **Seabased** (Suède) et projet de l'université d'Uppsala à Lysekil | Bouée en surface reliée par un câble à un **générateur linéaire posé au fond** | Exactement notre principe (flotteur + aimants + bobines), à grande échelle |
| **CorPower Ocean** (Suède) | Bouée « point absorber » accordée sur la houle | La bouée doit résonner avec les vagues pour capter beaucoup |
| **Eco Wave Power** (Israël, Gibraltar…) | Flotteurs fixés sur des **digues et jetées** existantes | Fixer le capteur sur une jetée évite l'ancrage en pleine mer : idée reprise pour notre essai en mer |
| **Pelamis** (Écosse, arrêté en 2014) | Long serpent articulé, vérins hydrauliques | La survie en mer et la corrosion ont coûté très cher : on en tire les leçons de durabilité |
| Projets étudiants (générateurs linéaires « à aimants et bobine ») | Aimants qui coulissent dans une bobine | Ordres de grandeur : de quelques dixièmes de watt à quelques watts pour un prototype de table |

**Ce que le projet apporte :** une première **mesure locale** (puissance produite selon la hauteur des
vagues dans le golfe), une **étude de tenue au sel** des matériaux qu'on trouve à Djibouti, et un banc
pédagogique qui illustre la loi de Faraday et l'adaptation d'impédance.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** construire un capteur houlomoteur à flotteur et générateur linéaire, mesurer
sa puissance électrique selon la hauteur et la période des vagues en bassin puis en mer calme, et
estimer la ressource du golfe de Tadjourah.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Conversion | Le mouvement du flotteur produit une tension alternative mesurable | E1, E2 |
| Constante du générateur | `K` mesurée (V par m/s), écart ≤ 30 % avec l'estimation (≈ 74 V/(m/s)) ou explication trouvée | E2 |
| Puissance au banc | ≥ 0,3 W sur la charge optimale à ± 50 mm et 0,7 Hz (estimation ≈ 0,7 W) | E3 |
| Charge optimale | Courbe P(R) tracée avec au moins 5 résistances, maximum identifié | E3 |
| Rendement du générateur | Mesuré (puissance électrique / puissance mécanique) au banc | E4 |
| Étanchéité | Résistance d'isolement bobine ↔ eau ≥ 20 MΩ après 7 jours dans l'eau salée | E5 |
| Vagues de bassin | Vagues régulières de 4 à 10 cm, périodes 0,8 à 1,2 s, mesurées à ± 1 cm | E6 |
| Puissance en bassin | Tableau P selon H et T (9 combinaisons au minimum) ; ordre de grandeur attendu 0,1 à 0,5 W | E7 |
| Tenue au sel | 8 semaines : masse, aspect et photos de chaque échantillon, classement des matériaux | E8 |
| Mer calme | Au moins 3 séances de 30 min avec puissance moyenne, hauteur et période des vagues relevées | E9 |
| Mesure | Puissance enregistrée à ≥ 20 mesures/s, fichier CSV horodaté | E2 à E9 |
| Sécurité électrique | Tension toujours en très basse tension (< 50 V alternatif) : écrêteur 24 V | E2 |
| Climat | Pièces imprimées en **PETG** (PLA refusé), visserie **inox A4**, électronique dans un boîtier IP65 à l'ombre | Contrôle visuel |

**Contraintes :** budget (rubrique 7) ; prototype transportable par 2 personnes (flotteur + cadre
≤ 15 kg chacun) ; **mer calme seulement** (essais annulés si vent fort ou houle) ; aucune pièce
abandonnée en mer ; délais à compléter.

## 4. Principe de fonctionnement

### En une image

```
        vague ↑↓
   ┌──────────────┐   cadre fixe (bassin, jetée)
   │  STATOR      │◄── 6 bobines de cuivre, enrobées dans la résine, fixées au cadre
   │  ║║║║║║      │
   │  ║ aimants ║ │◄── TRANSLATEUR : pile d'aimants qui monte et descend
   └──────┬───────┘
          │ tige inox
     ┌────┴────┐
     │ FLOTTEUR│ ~~~~~~~~~~ surface de l'eau ~~~~~~~~~~
     └─────────┘
```

### Étape par étape

1. La vague soulève le **flotteur**, puis le laisse redescendre.
2. Le flotteur entraîne par une tige une **pile d'aimants** (le translateur) qui coulisse dans un tube.
3. Autour du tube, des **bobines** fixes voient le champ magnétique changer : une tension apparaît
   (loi de Faraday). Plus les aimants vont vite, plus la tension est grande.
4. La tension est **alternative** et irrégulière (elle s'annule en haut et en bas de chaque vague). Un
   **pont de diodes** la transforme en tension continue.
5. Le courant traverse une **charge** (résistance de mesure, ou supercondensateur pour la démonstration).
   Un capteur **INA226** mesure tension et courant ; l'ESP32 calcule la puissance et l'enregistre.
6. En même temps, on mesure la **hauteur des vagues** (capteur ultrasonique et mire graduée) et la
   **position du flotteur**, pour relier la puissance produite à la vague qui l'a produite.

### Les formules utiles

- **Puissance d'une vague** par mètre de front (eau profonde) :
  houle régulière `P = ρ g² H² T / (32 π)` ≈ **0,98 · H² · T kW/m** (H en m, T en s, eau de mer) ;
  mer irrégulière `P ≈ 0,49 · Hs² · Te kW/m` (Hs = hauteur significative, Te = période d'énergie).
  Exemples : bassin H = 7 cm, T = 1 s → ≈ 4,7 W/m ; mer Hs = 0,3 m, Te = 3 s → ≈ 0,13 kW/m ; Hs = 1 m, Te = 5 s →
  ≈ 2,5 kW/m. La puissance augmente comme le **carré** de la hauteur : une vague deux fois plus haute porte quatre
  fois plus d'énergie.
- **Tension induite** dans une bobine de N spires de longueur moyenne `l` qui voit un champ radial `B` à
  la vitesse `v` : `e = N · B · l · v`. Pour tout le stator : `e = K · v`, avec `K` en V/(m/s).
- **Vitesse du flotteur** pour une vague d'amplitude `A = H/2` et de période `T` :
  `v_max = 2πA/T`, `v_eff = v_max/√2`.
- **Puissance électrique** dans une charge `R_L` : `P = (K v)² · R_L / (R_int + R_L)²`, maximale quand
  `R_L = R_int` (adaptation d'impédance) : `P_max = K² v² / (4 R_int)`.
- **Force de freinage** du générateur : `F = K² v / (R_int + R_L)`. Si cette force est trop grande, le
  flotteur ne suit plus la vague ; trop petite, on récupère peu. Tout le réglage est là.
- **Flottabilité** : `F = ρ g V_immergé` ; raideur hydrostatique `k = ρ g S` (S = section du flotteur).

### Schéma bloc

```
 Vague ──► Flotteur ──► Translateur (aimants) ──► Stator (bobines) ──► tension alternative
                                                                          │
                                                          écrêteur TVS 24 V (sécurité)
                                                                          │
                                                          pont de diodes Schottky
                                                                          │
                                                     condensateur ──► INA226 ──► charge R
                                                                          │       ou supercondensateur + DEL
 Capteur de vagues (JSN-SR04T) ──┐                                        │
 Position flotteur (VL53L1X) ────┼──► ESP32 ──► carte microSD (CSV) + Wi-Fi (téléphone)
 Température bobine (DS18B20) ───┘    (alimenté par une batterie USB, indépendante du générateur)
```

## 5. Choix de conception

| Question | Options étudiées | Critères | Retenu | Pourquoi |
|---|---|---|---|---|
| Type de capteur | Flotteur + générateur linéaire ; flotteur + crémaillère + générateur tournant ; colonne d'eau oscillante (air + turbine) ; volet oscillant | Promis par le dossier, simplicité, étanchéité, pédagogie | **Flotteur + générateur linéaire** | C'est la solution promise. Pas d'engrenage ni de joint tournant qui rouille ; le mouvement de la vague attaque directement les aimants |
| Disposition des aimants | Aimants empilés dans le même sens ; **aimants en opposition avec entretoises d'acier** ; aimants radiaux | Champ radial, prix, fabrication | **Aimants annulaires en opposition (N face à N, S face à S) séparés par des rondelles d'acier doux** | Le flux est chassé radialement à chaque entretoise : champ alterné fort dans les bobines, sans culasse de fer. Les aimants annulaires s'enfilent sur une tige M6 et se serrent à l'écrou (empilage en opposition maîtrisé) |
| Partie mobile | Aimants mobiles (stator = bobines fixes) ; bobines mobiles | Câbles qui bougent, masse | **Aimants mobiles, bobines fixes** | Les fils restent immobiles (pas de câble qui fatigue à chaque vague) |
| Stator | Avec culasse en fer ; **sans fer (bobines dans l'air)** | Couple de détente, poids, simplicité | **Sans fer** | Pas d'effort de « collage » des aimants, pas de rouille d'un fer feuilleté ; on perd du champ (acceptable pour un prototype) |
| Référence fixe | Cadre sur le bord du bassin / d'une jetée ; ancre au fond (type Seabased) ; système à deux corps avec plaque d'amortissement | Ancrage, marée, risques en mer | **Cadre fixe** en bassin et sur **jetée ou ponton** en mer | Évite de concevoir un ancrage en pleine mer (point de vigilance) ; tout est récupérable depuis la terre. Le système à deux corps est noté comme amélioration |
| Lieu de l'électronique | Dans le flotteur ; **à terre dans un boîtier IP65** | Étanchéité, sécurité, accès | **À terre**, câble souple vers le stator | Rien d'électronique dans l'eau ; on peut lire les mesures pendant l'essai |
| Utilisation de l'énergie | Batterie ; supercondensateur ; **résistances de mesure** | But scientifique, chaleur, sécurité | **Résistances** pour les mesures, **supercondensateur + DEL** pour la démonstration | La résistance donne la puissance exacte ; pas de batterie au lithium au bord de l'eau ni au soleil |
| Matériaux en contact avec l'eau | Acier galvanisé, inox A2 (304), **inox A4 (316)**, aluminium, PVC, PETG, époxy | Corrosion, prix, disponibilité | **PVC, PETG enrobé d'époxy, inox A4** | L'inox A2 se pique en eau de mer, l'aluminium s'attaque au contact de l'inox (couple galvanique) ; l'essai E8 vérifiera ce classement |
| Microcontrôleur | Arduino Uno ; **ESP32** | Wi-Fi, mémoire, prix | **ESP32** | Wi-Fi pour lire les mesures au téléphone depuis la jetée, même carte que les autres projets |
| Mesure de puissance | Multimètre ; ADC + diviseur ; **INA226** | Précision, tension jusqu'à 36 V | **INA226** | Mesure V et I en même temps à haute cadence ; supporte 36 V (l'INA219 s'arrête à 26 V) |
| Hauteur de vague | Mire + vidéo ; sonde capacitive ; **ultrasons étanche JSN-SR04T** | Prix, précision, robustesse | **JSN-SR04T** + **mire graduée filmée** en contrôle | Le capteur étanche mesure la surface de l'eau sans contact ; la vidéo vérifie |

**Écarté (pour ne pas reposer la question) :** générateur à crémaillère (engrenages qui rouillent et
s'usent), colonne d'eau oscillante (ouvrage en béton, turbine à air bruyante), batterie LiPo embarquée
(risque d'incendie au soleil, interdite dans l'eau), aimants non enrobés (le néodyme rouille en quelques
jours dans l'eau de mer), PLA (ramollit vers 55-60 °C), essai en pleine mer avec ancre (trop risqué
pour une première fois).

## 6. Dimensionnement et calculs

Résumé (détail, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md)). **Toutes ces valeurs
sont des estimations** à confirmer par les essais.

| Grandeur | Valeur estimée |
|---|---|
| Translateur | 16 aimants annulaires N42 Ø 20 × Ø 6,5 × 10 mm + 17 entretoises acier Ø 20 × 5 mm, longueur ≈ 245 mm, masse ≈ 0,6 kg |
| Pas polaire τ | 15 mm (période du champ 30 mm) |
| Stator | 6 bobines de ≈ 450 spires de fil émaillé 0,4 mm, largeur 12 mm, Ø 25 → 45 mm, en série (sens alternés) |
| Résistance interne `R_int` | ≈ 42 Ω (≈ 7 Ω par bobine, à 25 °C) |
| Constante `K` | ≈ 74 V/(m/s) (fourchette 40 à 100 selon le champ réel, mesurée en E2) |
| Course | ≈ ± 75 mm à pleine tension (aimants face à toutes les bobines) ; course mécanique ± 200 mm (butées élastiques), la tension baisse au-delà de ± 75 mm |
| Flotteur | Tube PVC Ø 250 × 300 mm, ≈ 5 kg avec translateur et lest, tirant d'eau ≈ 0,1 m, période propre ≈ 0,8 s |
| Banc : ± 50 mm à 0,7 Hz | v_eff ≈ 0,16 m/s → P ≈ 0,8 W sur 42 Ω (maximum théorique), force ≈ 15 N |
| Bassin : H = 7 cm, T = 1 s | Vague ≈ 4,7 W/m (eau douce) ; P attendue ≈ 0,1 à 0,5 W |
| Mer calme : Hs = 0,3 m, Te = 3 s (irrégulière, formule `0,49 · Hs² · Te`) | Vague ≈ 0,13 kW/m (0,26 pour une houle régulière de 0,3 m) ; générateur limité par la course et le freinage : P ≈ 0,2 à 0,6 W (plafond 0,8 W) |
| Mer « normale » du golfe (hypothèse) : Hs 0,3 à 0,5 m, Te 3 à 4 s | Vague ≈ 0,13 à 0,43 kW/m ; moyenne annuelle supposée ≈ 0,1 à 0,5 kW/m (E0 le dira) |
| Tension à vide maximale | ≈ 37 V crête à 0,5 m/s → écrêteur TVS 24 V obligatoire (très basse tension) |
| Pertes du pont Schottky | ≈ 0,7 V, soit 5 à 15 % aux tensions attendues |
| Supercondensateur 5 F (2 × 10 F en série) à 5,1 V | ≈ 65 J ; plein en ≈ 4 min à 0,3 W |

**Bilan de puissance du prototype :** il produira **de l'ordre du watt** au mieux. C'est voulu : le but
est de mesurer, comparer et extrapoler, pas d'alimenter un bâtiment. L'extrapolation à un vrai capteur
se fait avec la **largeur de capture** (rubrique 14).

## 7. Matériel (nomenclature)

Résumé par groupe ; la nomenclature complète (références, caractéristiques, rôle, prix, statut) et le
matériel refusé sont dans [`docs/materiel.md`](docs/materiel.md). **Prix = estimations** de vente en
ligne, hors port et douane. Aucun achat fait : tout est **« À commander »** sauf prêt du fablab (à compléter).

| Groupe | Contenu principal | Prix estimé |
|---|---|---|
| A. Générateur linéaire | 20 aimants annulaires N42, entretoises acier, tige M6 A4, fil émaillé 0,4 mm, tubes PVC, résine époxy | ≈ 105 USD |
| B. Flotteur et mécanique | Tube PVC Ø 250, mousse, lest, tige M8 A4, cadre, butées, PETG | ≈ 95 USD |
| C. Électronique et mesure | ESP32, INA226, VL53L1X, JSN-SR04T, DS18B20, microSD, DS3231, diodes, TVS, résistances, supercondensateurs, boîtier IP65, câble | ≈ 127 USD |
| D. Banc à mouvement imposé | Moteur d'essuie-glace 12 V, BTS7960, alimentation 12 V, guidage linéaire, capteur de force HX711 | ≈ 91 USD |
| E. Canal à houle | Bac en bois 3 × 0,8 × 0,7 m, bâche, batteur à volet motorisé, plage amortissante | ≈ 168 USD |
| F. Mer, sécurité, corrosion | Cadre de jetée, cordes, bouée de signalisation, 3 gilets de sauvetage, trousse de secours, échantillons | ≈ 170 USD |
| **Total** | | **≈ 756 USD ≈ 134 300 FDJ** |
| **Total + 15 % d'imprévus** | | **≈ 870 USD ≈ 154 600 FDJ** |

Les gilets (≈ 75 USD) et le bac (≈ 120 USD) peuvent peut-être être empruntés ou remplacés (piscine,
cuve existante) : à compléter. **Budget réel : à compléter.**

**Outillage nécessaire** (disponibilité au fablab à compléter) : imprimante 3D (PETG), fer à souder,
multimètre (avec calibre 20 MΩ ou plus), **oscilloscope**, perceuse à colonne, étau, scie à métaux,
balance de cuisine (± 1 g), pied à coulisse, bobineuse (fabriquée : voir `docs/fabrication.md`).

**Matériel refusé (résumé)** : aimants disques empilés en opposition sans tige (dangereux à monter),
visserie A2 ou acier zingué dans l'eau, aluminium au contact de l'inox, PLA, batterie LiPo, INA219
(limité à 26 V), capteur ultrasonique HC-SR04 non étanche au bord de l'eau.

## 8. Alimentation et câblage

### Sources d'énergie

| Source | Tension | Alimente |
|---|---|---|
| **Générateur linéaire** (la mesure) | 0 à ≈ 24 V alternatif (écrêté) | La charge de mesure ou le supercondensateur, **jamais l'ESP32** |
| Batterie USB 10 000 mAh | 5 V | ESP32 et capteurs (indépendant du générateur : la mesure ne perturbe pas ce qu'on mesure) |
| Alimentation 12 V / 10 A (secteur, à l'intérieur seulement) | 12 V | Moteurs d'essuie-glace du banc et du batteur, via BTS7960 |

**Aucune tension secteur au bord de l'eau** ni près du canal à houle : l'alimentation 12 V reste à
l'abri, sur une prise protégée par un **disjoncteur différentiel 30 mA** (à vérifier sur place).

### Chaîne de mesure (dans l'ordre)

```
 Stator (2 fils, câble H07RN-F 2 × 1,5 mm², 20 m max)
   │
   ├── TVS SMBJ24CA (bidirectionnelle) entre les 2 fils : écrête au-delà de ≈ 27 V
   │
   ├── Pont de 4 diodes Schottky SS34 (40 V, 3 A)
   │
   ├── + ─► fusible 1 A ─► condensateur 1000 µF 50 V ─► INA226 (IN+ → IN−, shunt 0,1 Ω du module)
   │                                                     │
   │                                     commutateur ─► R = 10 / 22 / 47 / 100 / 220 Ω (5 W)
   │                                                 └─► (démo) zener 1N5338B 5,1 V 5 W // 2 × 10 F en série + DEL
   └── − ─────────────────────────────────────────────── GND commun avec l'ESP32
```

Le module INA226 a souvent un shunt de **0,1 Ω** : mesure jusqu'à ≈ 0,8 A, résolution suffisante pour
nos ≈ 0,1 à 0,3 A. Vérifier la valeur du shunt sur le module reçu (inscription R100).

### Protections

- **Écrêteur TVS 24 V** : garde la tension sous ≈ 27-30 V même si une grosse vague secoue le flotteur ;
  protège l'INA226 (36 V max) et maintient le montage en **très basse tension**.
- **Fusible 1 A** sur le + continu.
- **Zener 5,1 V 5 W** en parallèle du supercondensateur (démonstration) : il ne peut pas dépasser 5,1 V.
  Résistances d'équilibrage 1 kΩ sur chaque élément de 2,7 V.
- **Arrêt d'urgence (coup de poing)** sur l'alimentation 12 V des moteurs du banc et du batteur.
- **Butées élastiques** sur le translateur (fin de course mécanique à ± 200 mm).
- Le stator est **isolé de l'eau** (enrobage époxy) : isolement vérifié avant chaque essai (E5).

### Tableau des broches de l'ESP32 (prévu, à valider pendant E2)

| Broche | Fonction | Remarque |
|---|---|---|
| GPIO 21 / 22 | I²C SDA / SCL | INA226 (0x40), VL53L1X (0x29), DS3231 (0x68), MPU-6050 (0x69, AD0 relié au 3,3 V) |
| GPIO 5, 18, 19, 23 | Carte microSD (CS, SCK, MISO, MOSI) | SPI |
| GPIO 26 | JSN-SR04T TRIG | |
| GPIO 27 | JSN-SR04T ECHO | **Pont diviseur** 1 kΩ / 2 kΩ (le capteur sort du 5 V) |
| GPIO 4 | DS18B20 (1-Wire) | Résistance de tirage 4,7 kΩ vers 3,3 V |
| GPIO 32 / 33 | HX711 DOUT / SCK | Banc seulement |
| GPIO 25 | BTS7960 RPWM (vitesse moteur) | PWM LEDC 20 kHz |
| GPIO 14 | BTS7960 LPWM | Maintenu à 0 (un seul sens) |
| GPIO 13 | BTS7960 R_EN + L_EN | 0 = moteur désactivé ; **10 kΩ vers la masse** |
| GPIO 34 | Capteur Hall A3144 (tour de manivelle) | Entrée seule : tirage externe 10 kΩ vers 3,3 V |
| GPIO 35 | Bouton « marquer » (repère dans le fichier) | Entrée seule : tirage externe 10 kΩ |
| GPIO 2 | DEL d'état | |

Les GPIO 0, 2, 12 et 15 sont des broches de démarrage : ne rien y brancher qui force un niveau au
démarrage (GPIO 2 ne porte qu'une DEL).

## 9. Fabrication et mécanique

Procédure complète, plans et réglages : [`docs/fabrication.md`](docs/fabrication.md). Résumé :

1. **Bobineuse** : support imprimé en PETG monté sur une perceuse à vitesse lente ou une manivelle,
   compteur de tours (aimant + capteur Hall sur l'ESP32, ou compteur mécanique).
2. **Carcasse des bobines** : tube PETG imprimé, Ø intérieur 25,5 mm, 6 gorges de 12 mm séparées par des
   joues de 3 mm (pas de 15 mm). Glissée sur le tube PVC Ø 25.
3. **Bobinage** : 6 × 450 spires de fil 0,4 mm, **sens alternés** (ou même sens et connexions inversées
   une bobine sur deux). Mesure de la résistance de chaque bobine.
4. **Enrobage du stator** : l'ensemble dans un tube PVC Ø 63 mm, rempli de résine époxy coulée sous
   vide si possible (sinon coulée lente), sortie de câble par presse-étoupe, joint de silicone.
5. **Translateur** : aimants annulaires et entretoises enfilés sur une tige M6 inox A4, **en opposition**,
   serrés à l'étau avec un gabarit, écrous freinés. Enrobé (gaine thermorétractable + vernis époxy).
   Fermé aux deux bouts.
6. **Flotteur** : tube PVC Ø 250 × 300 mm, deux plaques PVC collées, mousse à cellules fermées dedans,
   lest au fond, œillet inox A4 au centre du dessus pour la tige M8.
7. **Banc à mouvement imposé** (intérieur) : cadre en profilés aluminium 2020, 2 tiges Ø 8 + 4 LM8UU,
   moteur d'essuie-glace + manivelle à 3 rayons (25, 35, 50 mm) + bielle, capteur de force entre bielle
   et translateur. **Éloigner tout acier des aimants** (ils l'attirent fortement).
8. **Canal à houle** : bac en bois 3 × 0,8 × 0,7 m doublé d'une bâche, batteur à volet articulé en bas
   entraîné par le 2ᵉ moteur, plage amortissante en pente à l'autre bout, eau ≈ 0,5 m (≈ 1,2 t : bac
   **posé au sol**, à l'extérieur ou au rez-de-chaussée).
9. **Cadre de jetée** : potence démontable (inox A4 ou acier galvanisé peint), réglable en hauteur
   (marée), serrée sur la jetée sans perçage si possible (accord du gestionnaire).

## 10. Programme

Le programme de mesure est **écrit** (25/12/2026) dans [`firmware/houle_mesure/`](firmware/houle_mesure/). Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026, sans la partie VL53L1X : vrai montage 424 905 octets (32 %), simulation 422 085 octets (32 %) ; tests de la logique réussis. Partie VL53L1X compilée le 27/12/2026 (bibliothèque Pololu 1.3.1) : vrai montage 427 853 octets (32 %), simulation 422 137 octets (32 %). Il n'a **jamais tourné sur une vraie carte**.

| Fichier | Contenu |
|---|---|
| `vagues.h` | Analyse des vagues, puissance par classe de hauteur, moteur et ses arrêts (logique pure, testée) |
| `config.h` | Réglages : shunt, étalonnage de la force, vitesse du moteur |
| `houle_mesure.ino` | Capteurs, carte microSD, moteur, clavier |

### Trois modes

| Mode | Touche | Mesures | Moteur |
|---|---|---|---|
| `BANC` | `b` | Électricité, force, tours de manivelle | Moteur du banc, 0,2 à 1,0 Hz |
| `BASSIN` | `s` | Électricité, hauteur d'eau, position du flotteur (option) | Batteur, 0,2 à 1,0 Hz |
| `MER` | `m` | Électricité, hauteur d'eau | **Interdit** |

### Ce que fait le programme

- **Électricité à 100 Hz** (INA226). Si le capteur se tait, ces instants **ne comptent pas** dans la moyenne : ils ne sont jamais comptés comme 0 W.
- **Vagues à 10 Hz** (JSN-SR04T) : faux échos écartés, hauteur et période de chaque vague par passages par zéro montants, crêtes retrouvées entre deux mesures.
- **La mesure promise :** `i` ou `n` affiche la puissance moyenne **par classe de hauteur de vague** (1 cm en bassin, 5 cm en mer), avec H moyenne, H1/3 et la
  puissance transportée par la vague (formule).
- **Fichier `houleNNN.csv`** : 20 lignes par seconde, écrites par une tâche à part pour ne pas perturber la mesure. `r 47` (résistance de charge) commence un
  nouveau fichier : une résistance = une séance.
- **Arrêt du moteur :** `x`, manivelle bloquée ou capteur Hall muet, force > 80 N, trop rapide, 30 min de marche. Il repart seulement avec `f`.

**⚠️ Résistance à ajouter :** 10 kΩ entre GPIO 13 (EN du BTS7960) et la masse, pour que le moteur reste coupé tant que le programme ne tourne pas.

### Mise en route

1. **S0, sans matériel :** `MODE_SIMULATION true` (valeur publiée). `s`, attendre 60 s, `i` : ≈ 7 cm et 1 s. `b`, `f 0.7`, `i`, `x`.
2. **Vrai montage :** `MODE_SIMULATION false`. `i` montre les capteurs absents. Régler l'horloge (`h 2027-02-14 07:30`), une seule fois.
3. **Force (E2) :** `t` à vide, accrocher une masse connue, `e 2.0` (kg). L'étalonnage est gardé en mémoire.
4. **Chaque séance :** mode, `r` et la résistance, `n` à la fin pour le bilan. Le bouton repère met un `X` dans le fichier.

Carte « ESP32 Dev Module ». Bibliothèques : OneWire, DallasTemperature. Pas de Wi-Fi, pas de mot de passe.

### Limites connues

- **VL53L1X (position du flotteur) :** partie **compilée** (27/12/2026) mais **jamais essayée avec le capteur** ; elle demande la bibliothèque « VL53L1X » de Pololu (1.3.1), puis `AVEC_VL53L1X true`. Après 0,5 s sans mesure (capteur débranché), la position est notée absente.
- Les vagues de moins de ≈ 1 cm en bassin (6 cm en mer) sont ignorées : c'est le bruit du capteur. Le JSN-SR04T ne voit rien à moins de 22 cm : le placer assez haut.
- Pas de page web ni de MPU-6050 (options du dossier) : en mer, il faut un portable à terre pour voir les mesures, ou lire la carte après.

### Tests

`tests/test_houle.cpp`, exécuté **par le compilateur** (`static_assert`) : houles simulées de hauteur et période connues, échos perdus et aberrants, H1/3, puissance avec capteur muet,
moteur 20 % plus lent que prévu, chaque arrêt. **Le relancer après toute modification.**

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. **Une étape n'est terminée que si son essai passe.** Durées = estimations
pour une équipe disponible quelques heures par semaine ; dates réelles à compléter.

| Étape | Contenu | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Relecture des calculs et des règles de sécurité avec les encadrants ; recherche du lieu d'essai en mer et des autorisations ; commande | Validation écrite des encadrants (journal) | 2 semaines | — |
| 1 | **Étude de la ressource** : données de vagues du golfe (Copernicus Marine / ERA5), observations sur le site choisi | **E0** | 2 semaines (en parallèle) | — |
| 2 | Une bobine + un aimant lâché ou déplacé à la main : la tension apparaît à l'oscilloscope | **E1** | 1 semaine | Fil, aimants, oscilloscope |
| 3 | Programme de mesure écrit et simulé | **S0** | 2 semaines | — |
| 4 | Stator complet (6 bobines) et translateur ; **banc à mouvement imposé** : tension à vide selon la vitesse → `K` | **E2** | 3 semaines | Étape 2, banc |
| 5 | Redresseur + INA226 ; puissance selon la charge → charge optimale | **E3** | 1 semaine | E2 |
| 6 | Rendement du générateur (capteur de force) ; démonstration supercondensateur + DEL | **E4** | 1 semaine | E3 |
| 7 | **Échantillons de corrosion** mis à l'eau (8 semaines, en parallèle) | **E8** | 8 semaines | Échantillons |
| 8 | Enrobage du stator et du translateur ; **étanchéité** 7 jours en eau salée | **E5** | 2 semaines | E2 |
| 9 | **Canal à houle** construit ; vagues mesurées selon le réglage du batteur | **E6** | 3 semaines | Bac, batteur |
| 10 | Flotteur + générateur en bassin : P selon H et T | **E7** | 2 semaines | E5, E6 |
| 11 | **Mer calme** : essais courts depuis la jetée/le ponton, encadrant présent | **E9** | 2 à 4 semaines (selon la météo) | E7, autorisation, accord encadrant |
| 12 | Rapport chiffré, extrapolation, vidéo, démonstration devant les enseignants | Démonstration | 2 semaines | E8, E9 |

Jalons proposés : fin de l'étape 5 = **premier watt mesuré au banc** ; fin de l'étape 10 =
**courbe puissance / hauteur de vague en bassin** ; fin de l'étape 11 = **première mesure dans le golfe**
(résultat promis). Dates : à compléter.

## 12. Essais

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| S0 | Simulation du programme | Wokwi, potentiomètre à la place des capteurs | Vagues détectées = vagues faites (± 1 sur 30), période à ± 10 %, toutes les colonnes CSV, touche `x` arrête le moteur simulé | À faire |
| E0 | Étude de la ressource | Données Copernicus / ERA5 au large du site + observations (mire filmée) | Hs et Te typiques, puissance moyenne estimée en kW/m, jours calmes | À faire |
| E1 | Première bobine | Aimant déplacé dans 1 bobine, oscilloscope | Tension visible, alternance à chaque entretoise, plus grande si plus rapide ; B entre 0,15 et 0,35 T (sinon revoir K avant E2) | À faire |
| E2 | Constante K | Banc, 3 rayons × 4 fréquences, à vide | Tension proportionnelle à la vitesse, `K` ≈ 74 V/(m/s) ± 30 % | À faire |
| E3 | Charge optimale | Banc, ± 50 mm à 0,7 Hz, R de 10 à 220 Ω | Maximum de P avec R optimale entre 22 et 100 Ω (≈ 42 Ω) ; **P max ≥ 0,3 W** | À faire |
| E4 | Rendement et démonstration | Force × vitesse comparée à P électrique ; charge du supercondensateur | η mesuré et expliqué (estimation ≤ 50 %), frottements connus ; supercondensateur chargé à 5 V, DEL allumée | À faire |
| E5 | Étanchéité | Stator et translateur 7 jours en eau salée (≈ 38 g/L) | Isolement ≥ 20 MΩ à chaque mesure, R bobines ± 3 %, aucune rouille visible sur les aimants | À faire |
| E6 | Vagues du bassin | Réglages du batteur, JSN-SR04T + mire filmée | Vagues régulières 4 à 10 cm, 0,8 à 1,2 s ; écart capteur / vidéo ≤ 1 cm ; reproductibles à ± 10 % | À faire |
| E7 | Puissance en bassin | 3 hauteurs × 3 périodes × charge optimale, 3 min par point | 9 points mesurés ; P croît avec H (proche de H²) ; ordre de grandeur 0,1 à 0,5 W ; rapport de capture calculé | À faire |
| E8 | Tenue au sel | 8 semaines, immersion + aspersion, pesées et photos hebdomadaires | Toutes les fiches remplies ; classement établi ; choix de conception (PVC, PETG enrobé, inox A4, aimants enrobés) confirmé ou corrigé (surveiller la corrosion par crevasse de l'A4) | À faire |
| E9 | Mer calme | 3 séances de 30 min, jetée ou ponton, encadrant présent | ≥ 3 séances complètes ; P moyenne, H et T relevées ; comparaison avec le bassin (rapport de capture) et E0 ; aucun incident, tout le matériel récupéré | À faire |

Fiches détaillées à remplir : [`docs/essais.md`](docs/essais.md). **Aucun essai n'a été fait** (19/12/2026).

## 13. Sécurité

### Encadrement

- **Essais en mer (E9) et pose des échantillons en mer (E8, si en mer)** : **encadrant présent**
  (Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh ou personne désignée par eux), **au moins 3
  personnes** dont une reste toujours à terre sans tâche manuelle (surveillance et alerte).
- **Autorisation écrite** du gestionnaire du lieu (port, jetée, ponton) et, si nécessaire, des
  autorités maritimes : **à compléter** (qui demander, délai). Aucun essai sans elle.
- Les essais en bassin et au banc se font en présence d'au moins 2 personnes.

### Risques et protections

| Risque | Où | Protection |
|---|---|---|
| **Noyade, chute à l'eau** | Jetée, ponton | Gilets de sauvetage portés par tous ; personne ne se met à l'eau pour installer (tout se pose depuis la jetée) ; bouée de sauvetage avec corde à portée ; jamais seul ; téléphone chargé et numéro d'urgence noté |
| **Mer qui se lève, vent** | Mer | Mer calme seulement : prévision météo vérifiée la veille et le matin ; essai annulé si vent fort, vagues déferlantes ou orage ; **essais courts (≤ 1 h)** de jour |
| **Marée** | Mer | Hauteur du cadre réglée à chaque séance ; essai autour de l'étale ; flotteur retiré si le niveau sort de la course |
| **Perte de matériel, pollution** | Mer | Corde de sécurité reliant flotteur et cadre à un point fixe de la jetée ; tout est récupéré à la fin ; aucune résine non durcie ni pièce cassée laissée dans l'eau |
| **Gêne pour les bateaux** | Mer | Bouée orange de signalisation ; emplacement validé par le gestionnaire |
| **Chaleur, soleil** | Mer, bassin | Essais tôt le matin ; eau à boire, chapeau, pauses à l'ombre ; électronique à l'ombre |
| **Aimants néodyme** | Fabrication | Pincement grave des doigts entre deux aimants ou aimant/acier : gants épais, gabarit et étau pour l'empilage, aimants rangés séparés ; éloigner des **stimulateurs cardiaques**, téléphones et cartes ; lunettes (un aimant qui casse projette des éclats) |
| **Électrique** | Tous | Générateur toujours en très basse tension (écrêteur 24 V) ; **aucun secteur 230 V au bord de l'eau** ; alimentation 12 V sur prise avec différentiel 30 mA |
| **Pièces en mouvement** | Banc, batteur | Arrêt d'urgence coup de poing ; mains hors de la manivelle et du volet ; carter léger sur la manivelle |
| **Bac de 1,2 t d'eau** | Bassin | Posé au sol, jamais sur un étage ; vérifier la solidité des parois avant le premier remplissage (remplissage progressif) ; vidange prévue ; enfants et passants tenus à l'écart |
| **Résine époxy** | Fabrication | Gants nitrile, lunettes, local aéré ; fiche de sécurité du produit lue |
| **Soudure** | Fabrication | Fumées : local aéré ; support de fer |

### La mer et le risque de noyade, en détail

La mer est le **risque principal** du projet. Les chiffres de seuil ci-dessous sont des **valeurs de
prudence proposées** ; les encadrants peuvent les durcir, jamais les assouplir.

**Qui fait quoi (3 personnes au minimum, 4 recommandées) :**

| Rôle | Mission | Interdit |
|---|---|---|
| Chef de séance (encadrant ou personne désignée par lui) | Décide de commencer, de continuer et d'arrêter ; sa décision d'arrêt n'est jamais discutée | — |
| Surveillant à terre | Reste loin du bord, regarde les personnes sur la jetée et l'eau ; garde le téléphone, la bouée et la corde ; donne l'alerte | Toucher au matériel ; quitter son poste |
| Opérateurs (1 ou 2) | Montent et descendent le cadre et le flotteur, depuis la jetée seulement | Descendre dans l'eau, se pencher sans longe, travailler seul |

**Avant de partir (la veille et le matin) :**

- Prévision du vent et de la mer (service météo local ou application) ; **annuler** si vent établi
  ≳ 25 km/h (≈ 13 nœuds), si Hs prévue > 0,5 m, si vagues déferlantes sur la jetée, si orage visible
  ou en vue, si la visibilité est mauvaise (poussière, brume de chaleur). Seuils proposés, à valider
  par les encadrants.
- Heure et hauteur de marée notées (table de marée du port : **à compléter**). Le marnage de Djibouti est de
  l'ordre de 2 à 3 m en vive-eau (estimation à vérifier) : un cadre réglé à marée haute peut se retrouver
  trop haut à marée basse, et inversement ; **le courant de marée est plus fort entre les marées, on
  travaille autour de l'étale** (pleine ou basse mer).
- Reconnaissance du lieu avec l'encadrant : hauteur de la jetée au-dessus de l'eau, état de la surface
  (algues, sel, sable : **glissant**), échelle ou point de sortie de l'eau, trafic de bateaux, accès pour
  les secours, couverture du téléphone.
- Chaque participant a bu **au moins 1 L d'eau** avant la séance, porte chapeau, crème solaire, chaussures
  fermées **antidérapantes** (pas de tongs). La séance se fait **tôt le matin** et dure **1 h au plus**.

**Pendant la séance :**

- **Gilet de sauvetage porté et fermé par toute personne sur la jetée, en permanence** (gilet automatique
  ou à mousse de 100 N au minimum ; pas de gilet d'aide à la flottabilité de 50 N, trop faible si on perd
  connaissance). Les gilets sont essayés à sec avant la séance (sangles, taille).
- Personne n'entre dans l'eau, **pas même pour récupérer un objet** (flotteur, outil, aimant, téléphone).
  Un objet tombé est perdu : il vaut moins qu'une personne. Le flotteur est tenu par sa corde de sécurité.
- **Longe** ou bout de sécurité reliant à un point fixe toute personne qui travaille à moins de 1 m du
  bord quand la jetée est haute ou glissante.
- Travail **à deux mains libres** : le matériel monte avec une corde, pas porté en équilibre.
- Pas de nage, pas de baignade, pas de pêche, pas de téléphone en main près du bord, pas d'alcool,
  **pas de séance de nuit ni au crépuscule**, pas de séance si une seule personne reste sur la jetée.
- Les vagues de sillage des bateaux sont plus fortes que celles de la mer calme : le surveillant prévient
  quand un bateau approche ; on s'éloigne du bord.
- Le nombre de personnes sur la jetée est compté au début et à la fin ; tout le monde répond à l'appel
  avant de partir.

**Si quelqu'un tombe à l'eau (à relire avec l'encadrant avant la 1ʳᵉ séance, répétition à sec) :**

1. Crier « **homme à la mer** » et pointer du doigt la personne (ne jamais la quitter des yeux).
2. Le surveillant lance la **bouée avec sa corde** ; les autres jettent tout ce qui flotte.
3. **Personne ne plonge** : un sauveteur non formé se noie souvent avec la victime. Tirer la personne par
   la corde vers l'échelle ou le point de sortie.
4. Le surveillant **appelle les secours** (numéros d'urgence locaux : **à compléter** et à écrire sur la
   fiche du lieu) en donnant le lieu exact.
5. Une personne qui a avalé de l'eau ou perdu connaissance va **à l'hôpital** même si elle semble aller
   bien (un « presque noyé » peut se dégrader plusieurs heures plus tard).
6. Allonger sur le côté si elle respire ; sinon, si quelqu'un est formé, réanimation (formation aux
   premiers secours / réanimation : **à compléter**, au moins 1 personne par séance).

Une noyade est **silencieuse** : une personne en difficulté n'appelle presque jamais, elle n'agite pas les
bras et reste la tête à peine hors de l'eau. Le surveillant regarde l'eau, pas son téléphone.

**Autres dangers de la mer chaude et du bord de mer à Djibouti :**

| Danger | Prévention |
|---|---|
| Coup de chaleur, déshydratation (air souvent > 35 °C l'été) | Séance tôt le matin, 1 h au plus, eau en quantité, pauses à l'ombre ; arrêt à la moindre confusion, nausée, crampe, malaise |
| Soleil sur le métal et la résine | Gants, outils à l'ombre, pas de pièce métallique laissée au soleil à la main nue |
| Courants, marnage | Séance autour de l'étale ; ne jamais fixer le flotteur de façon rigide si le niveau peut dépasser la course (corde de sécurité avec du mou) |
| Faune marine (raies, oursins, poissons-pierre, méduses, requins au large) | Personne ne marche dans l'eau ni ne met les mains dans l'eau ; ne rien jeter à l'eau (déchets, nourriture) |
| Trafic de bateaux, pêcheurs | Bouée orange, emplacement validé par le gestionnaire, rien ne dépasse dans le chenal |
| Câble et corde dans les jambes | Câble du stator fixé le long de la potence, corde rangée en boucles, passage balisé |
| Aimants qui tombent à l'eau | Translateur toujours fermé aux deux bouts et retenu par sa corde ; aimants à nu **jamais** sur la jetée |
| Installation à l'arrivée d'une vague | Poser et reprendre le flotteur entre deux vagues, à deux, avec la corde ; ne jamais retenir le flotteur à la main contre la vague |

### Liste de contrôle avant chaque séance en mer

- [ ] Encadrant présent, autorisation du lieu en poche, au moins 3 personnes.
- [ ] Météo vérifiée (vent, vagues) la veille et le matin ; heure de marée notée.
- [ ] Gilets portés, bouée de sauvetage et corde prêtes, trousse de secours, eau.
- [ ] Isolement du stator mesuré (≥ 20 MΩ) avant de descendre le flotteur.
- [ ] Cadre serré, corde de sécurité attachée au flotteur et à la jetée.
- [ ] Boîtier électronique fermé, à l'ombre, hors de portée des éclaboussures.
- [ ] Rôles distribués (chef de séance, surveillant à terre, opérateurs) ; numéros d'urgence écrits sur la fiche.
- [ ] Gilets (≥ 100 N) essayés et fermés ; longes en place ; chaussures fermées antidérapantes ; 1 L d'eau par personne.
- [ ] Mouvement « homme à la mer » répété à sec (bouée lancée, appel simulé).
- [ ] Heure de fin fixée (≤ 1 h) ; tout le matériel et toutes les personnes comptés avant de partir.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 756 USD ≈ 134 300 FDJ (≈ 870 USD ≈ 154 600 FDJ avec imprévus), estimation détaillée dans
`docs/materiel.md`. Coût réel : à compléter.

### Coût d'utilisation (estimation)

| Poste | Énergie | Coût à 0,28 USD/kWh |
|---|---|---|
| Banc à mouvement imposé (≈ 30 W, ≈ 10 h d'essais) | ≈ 0,3 kWh | ≈ 0,08 USD ≈ 15 FDJ |
| Batteur du canal (≈ 50 W, ≈ 20 h) | ≈ 1 kWh | ≈ 0,28 USD ≈ 50 FDJ |
| ESP32 sur batterie USB (recharges) | < 0,1 kWh | négligeable |

### Ce que produit le prototype (estimation)

À 0,4 W en moyenne (milieu de la fourchette « mer calme ») le prototype donnerait ≈ 3,5 kWh/an, soit
≈ 1 USD ≈ 175 FDJ par an. À titre de plafond, à 1 W en continu : 24 Wh par jour ≈ 8,8 kWh par an ≈ **2,5 USD ≈ 440 FDJ par an** d'électricité au prix
local. Le prototype **n'est pas rentable** et ce n'est pas son but : il sert à mesurer.

### Ce que ça changerait à grande échelle

- On extrapole avec la **largeur de capture** : puissance captée = puissance de la vague (kW/m) × largeur
  de capture (m). Un capteur réel de quelques mètres de diamètre, bien accordé, capte typiquement une
  largeur comparable à son diamètre. Avec la ressource mesurée en E0/E9, on pourra estimer ce que donnerait
  une rangée de capteurs le long d'une digue (comme Eco Wave Power).
- Exemple de calcul (à refaire avec les vraies données) avec une ressource réaliste de **0,3 kW/m** :
  un capteur de 5 m de largeur de capture et 30 % de rendement global donnerait 0,3 × 0,3 × 5 ≈ 0,45 kW en
  moyenne, soit ≈ 3,9 MWh/an ≈ 1 100 USD/an ≈ 196 000 FDJ/an au prix local (≈ 2,3 kWc de solaire
  donneraient autant). Avec 2 kW/m (peu probable dans le golfe) on aurait ≈ 26 MWh/an. Ces chiffres sont
  **illustratifs**, pas une prévision.
- L'énergie des vagues reste aujourd'hui **plus chère** que le solaire et l'éolien selon l'IRENA (Wave
  Energy Technology Brief, 2014 : valeurs à reprendre dans la source). Le projet donnera à Djibouti un
  **premier chiffre local** pour décider si la piste mérite d'être suivie.

## 15. Entretien et durabilité

| Élément | Risque | Entretien |
|---|---|---|
| Aimants néodyme | Rouillent très vite au contact de l'eau salée, perdent leur aimantation au-delà de ≈ 80 °C (N42 standard) | Enrobage complet vérifié avant chaque séance ; ne jamais laisser le translateur au soleil dans un tube noir fermé |
| Bobines enrobées | Infiltration d'eau → court-circuit, corrosion du cuivre | Mesure d'isolement avant chaque séance ; résine refaite si fissure |
| Visserie | Piqûres, couple galvanique | Inox A4 uniquement ; pas de mélange avec aluminium ou acier zingué ; rinçage |
| Flotteur PVC / PETG | UV, encrassement (algues, coquillages) | Peinture blanche anti-UV sur le PETG ; nettoyage après chaque séance |
| Glissement du translateur | Sable et sel dans le tube → frottement | **Rinçage à l'eau douce après chaque séance en mer**, séchage, pas de graisse qui retient le sable |
| Cordes | Usure par frottement, UV | Inspection à chaque séance, remplacement si effilochées |
| Électronique | Chaleur, embruns, poussière | Boîtier IP65 à l'ombre, sachet déshydratant, connecteurs protégés |
| Canal à houle | Eau stagnante (moustiques), algues | Couvrir, vider ou traiter l'eau entre les campagnes |

Pièces d'usure : bagues de glissement, cordes, butées en caoutchouc, gaine du translateur.

## 16. Résultats et conclusion

**À compléter** après les essais. À remplir :

- Valeurs mesurées : `K`, `R_int`, charge optimale, puissance au banc, rendement, puissance en bassin
  selon H et T, puissance en mer, classement des matériaux.
- **Écart entre estimations et mesures** (tableau calculs ↔ essais) et explications.
- Ressource du golfe de Tadjourah estimée (kW/m) et sa variation (saisons, vent).
- Ce qui marche, ce qui ne marche pas.
- Améliorations possibles : stator avec culasse de fer (plus de champ), flotteur accordé sur la période
  des vagues (résonance), système à deux corps avec plaque d'amortissement (pas besoin de jetée),
  électronique de récupération (convertisseur qui suit le point de puissance maximale), essai de longue
  durée.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 2026 | Proposition du projet dans le dossier de présentation (catégorie II, faisabilité « ambitieuse ») |
| 19/12/2026 | Dossier de conception rédigé (README + `docs/`) : principe, calculs, nomenclature, plan, sécurité, fiches d'essais. Rien de commandé, rien de fabriqué, aucun programme écrit |
| 19 décembre 2026 | Relu et corrigé : (1) puissance de mer recalculée avec la formule irrégulière `0,49 · Hs² · Te` (mer calme Hs 0,3 m = 0,13 kW/m, plus 0,26) et hauteurs réalistes du golfe ajoutées ; production en mer ramenée de 0,5-1,5 W à ≈ 0,2-0,6 W (vague régulière → mer irrégulière) ; (2) erreur de l'eau « presque profonde » du bassin corrigée (la formule profonde sous-estime P de ≈ 2 / 10 / 17 % à 0,8 / 1,0 / 1,2 s, et non < 3 / < 5 %) ; (3) exemple d'extrapolation refait avec 0,3 kW/m au lieu de 2 kW/m ; (4) câble H07RN-F 2 × 1 mm² (n'existe pas) remplacé par 2 × 1,5 mm², résistance 0,035 Ω/m corrigée ; (5) TVS : dissipation continue signalée ; (6) sécurité en mer détaillée (noyade, marée, chaleur) ; corrosion en eau chaude ajoutée (calculs section 9) ; (7) critères du tableau d'essais alignés sur `docs/essais.md`. Vérifié : formules, sommes du budget (756 USD) et liens ; aucun code dans ce projet, donc aucun test à lancer |
| 25/12/2026 | Programme de mesure écrit, avec ses tests. Compilation ESP32 (carte 4.0.0) réussie le 26/12/2026, sans la partie VL53L1X : vrai montage 424 905 octets (32 %), simulation 422 085 octets (32 %) ; tests de la logique réussis. Partie VL53L1X non compilée. Aucun essai, aucun matériel. |
| 27/12/2026 | Partie VL53L1X compilée le 27/12/2026 (bibliothèque Pololu 1.3.1) : vrai montage 427 853 octets (32 %), simulation 422 137 octets (32 %). Deux défauts corrigés : position périmée gardée si le laser se débranche, démarrage figé si le laser est bloqué. Aucun essai avec le capteur. |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt.

## 18. Références et licences

- Puissance des vagues et théorie linéaire : manuels d'hydrodynamique côtière (par exemple R. G. Dean et
  R. A. Dalrymple, *Water Wave Mechanics for Engineers and Scientists*) ; J. Falnes, *Ocean Waves and
  Oscillating Systems* (largeur de capture maximale λ/2π d'un capteur ponctuel).
- M. Leijon et al., travaux de l'université d'Uppsala sur les générateurs linéaires houlomoteurs
  (site d'essai de Lysekil) : principe flotteur + générateur linéaire.
- IRENA, *Wave Energy Technology Brief* (2014) : état de l'art et coûts.
- Données de vagues : **Copernicus Marine Service** (produits de vagues mondiaux) et **ERA5** (ECMWF),
  gratuits après inscription (licence Copernicus : citer la source).
- Fiches techniques : Espressif **ESP32** ; Texas Instruments **INA226** ; STMicroelectronics
  **VL53L1X** ; **JSN-SR04T** ; Maxim **DS18B20**, **DS3231** ; Avia **HX711** ; diodes **SS34**,
  **SMBJ24CA**, **1N5338B** ; **BTS7960** (Infineon) ; fiches des aimants NdFeB (température maximale
  selon la nuance).
- Corrosion : tableaux de série galvanique en eau de mer (manuels de corrosion marine) ; inox 316 (A4)
  préféré au 304 (A2) en milieu marin.
- Prix de l'électricité : Africa Energy Portal (≈ 0,28 USD/kWh, 2022). Importations : Trésor français,
  fiche Djibouti. Parc du Ghoubet : FMO et African Business (2023), cités par le dossier.
  Taux : 1 USD ≈ 177,7 FDJ (franc arrimé au dollar).
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027, fiche E-09.
- Licences : ce dossier ne réutilise aucun code ni aucun fichier 3D extérieur. Les bibliothèques Arduino
  prévues sont sous licences libres (MIT, BSD ou LGPL selon la bibliothèque) : à noter au moment de les
  installer. Licence du dépôt : à compléter par le coordinateur.
