# U-07 · Le réfrigérateur à vaccins sans batterie

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u07`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti).

> **Question posée :** comment conserver des vaccins au froid lorsque l'électricité disparaît la nuit ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important :** ce prototype est un **outil d'apprentissage et de mesure**. Il ne doit contenir
> **aucun vrai vaccin** : les essais se font avec des flacons témoins (eau ou eau glycolée). Un usage
> réel demanderait l'accord des autorités de santé (rubrique 13).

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
| Code | **U-07** |
| Titre | Le réfrigérateur à vaccins sans batterie |
| Catégorie | I : projets utiles pour Djibouti |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Bonne** : des compresseurs 12/24 V pour réfrigérateurs solaires existent ; le travail porte sur le dimensionnement du stockage de glace |
| Points de vigilance (dossier) | Charge du fluide frigorigène **par un professionnel** ; **précision** du contrôle de température |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 1 520 USD ≈ 269 700 FDJ ; ≈ 1 745 USD ≈ 310 100 FDJ avec 15 % d'imprévus (rubrique 7) |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Surveillance seule : ESP32 + sondes + enregistrement + alarmes (utile tout de suite sur n'importe quel réfrigérateur) | À faire |
| 2 | Caisson isolé + bain d'eau + compartiment : essais **sans compresseur**, avec de la glace faite dans un congélateur (principe de l'eau à 4 °C, autonomie) | À faire |
| 3 | Circuit frigorifique monté et chargé **par un frigoriste**, compresseur alimenté directement par le panneau | À faire (frigoriste à trouver) |
| 4 | Pilotage complet, sécurités, essais de 7 jours, autonomie sans soleil, saison chaude | À faire |

## 2. Problème et contexte

### Le problème (dossier de présentation)

- Dans les **dispensaires isolés**, les **coupures** et la **chaleur** compromettent la **chaîne du
  froid** des vaccins.
- Les vaccins doivent rester **entre +2 et +8 °C**. Trop chaud, ils perdent leur efficacité ; **gelés**,
  plusieurs d'entre eux (notamment ceux qui contiennent un adjuvant à base d'aluminium, comme les vaccins
  contenant les valences diphtérie-tétanos-coqueluche ou hépatite B) sont **détruits**, souvent sans que
  cela se voie. (D'autres vaccins, lyophilisés comme le BCG ou la rougeole, supportent le gel mais pas
  la chaleur, et leurs diluants ne doivent pas geler : le prototype vise donc 2-8 °C pour tous ;
  liste exacte et seuils : à confirmer avec le Programme élargi de vaccination.)
- Les réfrigérateurs solaires « classiques » stockent l'énergie dans une **batterie**, qui **se dégrade
  rapidement** au chaud et doit être remplacée régulièrement.

### Pourquoi à Djibouti

- **Électricité chère et réseau limité** : ≈ 28 cents de dollar le kWh en 2022 (Africa Energy Portal),
  contre ≈ 5 cents en Éthiopie voisine, soit ≈ 50 FDJ/kWh (1 USD ≈ 177,7 FDJ). Le pays dépend
  fortement de l'électricité importée (Trésor français, fiche pays). Hors de la capitale, de nombreux
  postes de santé n'ont pas un réseau fiable (**nombre exact : À compléter**, source à demander au
  ministère de la Santé / Programme élargi de vaccination).
- **Chaleur** : les maximales d'été dépassent couramment 40 °C (ordre de grandeur ; normales climatiques
  à citer avec leur source : **À compléter**). C'est exactement la condition où les batteries vieillissent
  le plus vite et où un réfrigérateur doit travailler le plus.
- **Soleil abondant** : irradiation de l'ordre de 5,5 kWh/m² par jour (ordre de grandeur à vérifier sur
  Global Solar Atlas ou PVGIS pour le site).
- Le dossier de présentation fixe comme priorité de « stocker sans dépendre de batteries qui souffrent
  de la chaleur » : ici, on stocke du **froid** (de la glace) au lieu de l'électricité.
- **Eau** : l'eau du robinet peut être un peu salée ; le principe physique du projet demande une **eau
  peu salée** (eau dessalée ou en bouteille, rubrique 4).

### Ce qui existe déjà

| Solution | Ce qu'elle fait | Ce qui manque |
|---|---|---|
| Réfrigérateurs à absorption (pétrole, gaz) | Fonctionnent sans électricité | Combustible à acheminer, réglage difficile, pannes fréquentes |
| Réfrigérateurs solaires **avec batterie** (1re génération) | Fonctionnent la nuit sur batterie | Batterie chère, à remplacer tous les quelques ans, encore plus vite au chaud ; vol de batteries |
| Réfrigérateurs solaires **à entraînement direct** (« SDD », préqualifiés par l'OMS, catégorie PQS E003) : doublure de glace ou d'eau (ex. technologie Sure Chill ; fabricants comme B Medical Systems, Dulas, Aucma, Godrej) | Compresseur sur panneau sans batterie, glace ou eau froide comme réserve, plusieurs jours d'autonomie | **Plusieurs milliers de dollars** l'appareil installé (ordre de grandeur, prix du catalogue UNICEF à vérifier) ; réparation dépendante du fabricant |
| Glacières passives longue durée (ex. Arktek) | Gardent le froid des semaines avec des accumulateurs de glace | Il faut congeler les accumulateurs ailleurs |
| Enregistreurs de température 30 jours (type « Fridge-tag ») | Surveillent et alertent localement | Ne refroidissent pas ; pas d'alerte à distance |

**Ce que le projet apporte :** un prototype **construit et réparable sur place**, **mesuré et publié**,
qui reprend le principe des réfrigérateurs SDD (froid stocké dans la glace et dans de l'eau à 4 °C),
dimensionné pour la chaleur de Djibouti, avec une **surveillance intégrée** (enregistrement continu,
alarmes) et un **protocole de mesure écrit avant les essais**.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** construire un réfrigérateur dont le compresseur 12/24 V tourne
directement sur un panneau solaire le jour, qui garde un compartiment entre +2 et +8 °C la nuit et
pendant au moins 24 h sans soleil grâce à une réserve de glace, sans batterie pour le froid, et le
prouver par des mesures.

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X1 | Plage de conservation | Compartiment (sonde « produit ») entre **+2 et +8 °C 100 % du temps** en fonctionnement normal | E8 |
| X2 | Jamais de gel | Aucune mesure < +2 °C dans le compartiment, même après plusieurs jours de plein soleil | E7, E8 |
| X3 | Autonomie sans soleil | **≥ 24 h** entre +2 et +8 °C, glace chargée, panneau débranché, air ≥ 35 °C ; objectif **≥ 48 h** (estimation ≈ 58 à 70 h) | E4, E9 |
| X4 | Sans batterie pour le froid | Le compresseur n'est alimenté **que** par le panneau | Contrôle du schéma, E6 |
| X5 | Énergie consommée | Mesurée chaque jour ; estimation ≈ 0,42 à 0,57 kWh/jour | E6, E8 |
| X6 | Recharge de la glace | Anneau de glace reconstitué en ≤ 3 jours de soleil après une autonomie complète | E9 |
| X7 | Enregistrement continu | Une mesure au moins toutes les 5 min, jour **et nuit**, sans trou de plus de 15 min sur 7 jours | E8, E12 |
| X8 | Alerte | Alarme sonore et visuelle (et message, en option) en **≤ 5 min** si < +2 °C, en ≤ 30 min si > +8 °C | E7 |
| X9 | Précision des mesures | Compartiment **± 0,3 °C** après étalonnage ; énergie ± 3 % | E1 |
| X10 | Volume utile | ≈ **10 L** de produits (bac GN 1/2) ; besoin réel d'un poste de santé : **À compléter** | Mesure |
| X11 | Tenue au climat | 7 jours sans panne en saison chaude ; électronique ≤ 60 °C | E11 |

**Contraintes :**

- Budget : rubrique 7 (**À compléter** : budget réellement disponible, qui paie).
- **Fluide frigorigène : aucune manipulation par l'équipe** ; circuit monté, tiré au vide et chargé par
  un **frigoriste qualifié** (point de vigilance du dossier, rubrique 13).
- Tout en **courant continu basse tension** (panneau ≤ ≈ 40 V, électronique 3,3-5 V) : pas de 230 V.
- Climat : chaleur (pièces imprimées en **PETG**, pas en PLA), poussière (filtre sur la grille du
  condenseur, boîtier IP65), air salin (vernis sur les cartes, visserie inox, contreplaqué peint).
- Délais : **À compléter**. Les essais « saison chaude » ne sont possibles qu'entre mai et septembre
  environ (rubrique 11).

## 4. Principe de fonctionnement

### Stocker du froid au lieu de l'électricité

Le jour, le compresseur tourne sur le panneau et **fabrique de la glace** autour d'un serpentin plongé
dans un bac d'eau. La nuit, le compresseur s'arrête : la **glace fond** et absorbe la chaleur qui
traverse l'isolant. Faire fondre 1 kg de glace absorbe **334 kJ ≈ 93 Wh** : 15 kg de glace stockent
≈ 1,4 kWh de froid ; avec un COP d'environ 1,4, c'est le froid que ≈ 1 kWh d'électricité
stockée dans une batterie produirait pour un réfrigérateur, mais sans s'user.

### L'eau à 4 °C protège les vaccins du gel

C'est le cœur du projet (point de vigilance « précision du contrôle de température ») :

- l'eau douce est **la plus lourde à 4 °C** ;
- dans le bac, l'eau entre 0 et 4 °C (et la glace) restent **en haut** ; l'eau réchauffée par les
  parois monte, se refroidit contre la glace et redescend à 4 °C ;
- **le fond du bac reste vers 4 °C** tant qu'il reste de la glace, **sans électricité** ;
- le compartiment des vaccins est plongé dans la **partie basse** du bac : il est entouré d'eau à
  ≈ 4 °C et ne voit jamais directement la glace ni le serpentin à −10 °C.

Il faut donc deux choses : que la glace **ne descende jamais** jusqu'au compartiment (surveillé par une
sonde et par un thermostat indépendant), et une **eau peu salée** (le sel abaisse la température de
densité maximale, d'environ 0,2 °C par gramme par litre).

### Schéma (coupe du coffre)

```
        couvercle isolé 150 mm (son joint ferme aussi le compartiment)
   ┌──────────────────────────────────────────────────────┐
   │ XPS ┌──────────────────────────────────────────┐ XPS │      ┌──────────────────────┐
   │ 150 │ ▓▓ glace ▓▓  ┌──────────────┐  ▓▓ glace ▓▓│ 150 │      │ Compartiment technique│
   │ mm  │ ▓ serpentin▓ │ manchon XPS  │ ▓serpentin ▓│ mm  │◄────►│ compresseur 12/24 V  │
   │     │ ▓▓ (−10 °C)▓ │ COMPARTIMENT │ ▓▓        ▓▓│     │ tubes│ + unité « solaire »  │
   │     │  eau 0-4 °C  │  VACCINS     │  eau 0-4 °C │     │      │ condenseur ventilé    │
   │     │              │  ≈ 4-6 °C    │             │     │      └──────────┬───────────┘
   │     │   eau ≈ 4 °C (la plus lourde, au fond)    │     │                 │
   │     └──────────────────────────────────────────┘     │          panneau solaire
   └──────────────────────────────────────────────────────┘          (sans batterie)
```

### Schéma bloc

```
 Soleil ─► panneau ≈ 430 Wc ─► sectionneur + fusible ─► INA228 (énergie) ─► unité électronique « solaire »
                                     │                                         du compresseur (vitesse adaptée)
                                     │                                               │ contact « thermostat »
                                     ▼                                               │ = relais NF (ESP32)
                     abaisseur 5 V ─► chargeur ─► cellule LiFePO4                   │   + thermostat mécanique
                     (surveillance seulement)        │                               ▼
                                                     ▼                      compresseur ─► serpentin ─► GLACE
                                                   ESP32 ◄── sondes : compartiment (TMP117 + flacon),
                                                     │         limite de glace, fond du bain, haut du bain,
                                                     │         air du coffre, air extérieur, couvercle
                                                     ▼
                              écran, buzzer, LED, page web (Wi-Fi), SMS (option), journal CSV
```

L'ESP32 **n'alimente pas** le compresseur : il **autorise** ou **interdit** sa marche par le contact
« thermostat » de l'unité électronique, en série avec un **thermostat mécanique de sécurité**. Si
l'ESP32 tombe en panne, le compresseur reste piloté par le thermostat mécanique, et la nuit le froid
vient de la glace sans aucune électronique.

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Stockage de l'énergie | Batterie ; supercondensateurs pour le compresseur ; **glace** | **Glace** | Promis par le dossier ; ne s'use pas ; 93 Wh/kg de froid ; pas de batterie qui souffre de la chaleur |
| Protection contre le gel | Accumulateurs de glace contre le compartiment (« ice-lined ») ; ventilateur entre glace et vaccins ; **bain d'eau à 4 °C** | **Bain d'eau** | Protection **physique** sans électricité ; le compartiment ne voit jamais de glace ; une panne de l'ESP32 ne peut pas geler les vaccins |
| Groupe froid | Glacière à compresseur du commerce ; module Peltier ; **compresseur 12/24 V nu + circuit fait par un frigoriste** | **Compresseur nu** | Seule façon de mettre l'évaporateur **dans l'eau** ; c'est ce que prévoit le dossier (« charge du fluide par un professionnel ») |
| Compresseur | Secop BD35F ; **Secop BD50F** ; compresseurs génériques | **BD50F** (provisoire) | Marque la plus utilisée dans les réfrigérateurs solaires ; le BD50F laisse une marge pour recharger la glace après des jours sans soleil ; choix final avec le frigoriste (courbes Secop) |
| Pilotage du compresseur | Hacheur MOSFET sur l'alimentation ; **contact « thermostat » de l'unité électronique** | **Contact thermostat** | On ne coupe jamais le courant d'un compresseur en marche ; l'unité gère elle-même le démarrage et la vitesse |
| Relais d'interdiction | Relais travail (NO) ; **relais repos (NF)** | **NF** | Sans ESP32, le compresseur reste autorisé, sous la garde du thermostat mécanique |
| Fluide frigorigène | R600a (isobutane) ; **R134a** | **R134a** (à confirmer avec le frigoriste) | Ininflammable pour un prototype manipulé par des étudiants ; courant chez les frigoristes. Inconvénient : fort effet de serre (rubrique 13) |
| Isolant | Polyuréthane projeté ; panneaux sous vide ; **XPS 3 × 50 mm** | **XPS** | Facile à découper et à coller, peu cher, ne prend pas l'eau ; 150 mm = bon compromis (voir `calculs.md`, section 3) |
| Ouverture | Porte frontale ; **coffre (ouverture par le haut)** | **Coffre** | L'air froid, plus lourd, ne s'échappe pas à l'ouverture |
| Compartiment | Bac plastique ; **bac gastronorme inox GN 1/2 (200 mm)** | **Inox GN 1/2** | Bon échange avec l'eau, ne rouille pas, standard de cuisine facile à trouver, couvercles et paniers existants |
| Sondes du compartiment | DHT22 ; DS18B20 seule ; **TMP117 (air) + DS18B20 dans un flacon** | **TMP117 + flacon** | TMP117 : ± 0,1 °C (fiche Texas Instruments) ; la sonde en flacon donne la température « du produit » et évite les fausses alarmes à l'ouverture |
| Mesure de l'énergie | INA219 (26 V) ; INA226 (36 V) ; **INA228 (85 V)** | **INA228** | La tension à vide du panneau peut dépasser 36 V ; l'INA228 compte aussi l'énergie lui-même |
| Alimentation de la surveillance | Aucune (surveillance seulement le jour) ; supercondensateurs ; **petite cellule LiFePO4 3 Ah** | **Cellule LiFePO4** | La surveillance doit tourner la nuit (alarme). La cellule ne sert **pas** au froid ; LiFePO4 = chimie la plus tolérante à la chaleur. Supercondensateurs : essai possible plus tard |
| Alerte à distance | Wi-Fi seul ; LoRa ; **Wi-Fi + SMS en option** | **Wi-Fi + SMS (option)** | Un dispensaire isolé n'a souvent pas de Wi-Fi ; le module SMS dépend du réseau mobile disponible (**À compléter**) |

### Écarté (pour ne pas reposer la question)

- **Batterie pour faire tourner le compresseur la nuit** : contraire au dossier ; s'use vite au chaud.
- **Module Peltier** : rendement (COP ≈ 0,3-0,6) beaucoup trop faible pour fabriquer de la glace au
  solaire.
- **Glacière à compresseur du commerce** (choix du projet U-04) : son évaporateur est dans les parois,
  pas dans l'eau ; on ne peut pas y créer la couche d'eau à 4 °C sans percer la glacière (interdit :
  on risquerait de percer un tube du circuit).
- **Accumulateurs de glace collés au compartiment** : risque de **gel des vaccins** connu sur les
  anciens réfrigérateurs « à doublure de glace ».
- **Glycol ou sel dans le bain** : ils suppriment l'effet « eau la plus lourde à 4 °C » ; le bain est
  en **eau douce**.
- **Couper l'alimentation du compresseur avec un MOSFET ou un relais de puissance** : démarrages
  brutaux ; l'unité électronique sait le faire proprement.
- **Ouvrir ou recharger soi-même le circuit frigorifique** : interdit à l'équipe (rubrique 13).

## 6. Dimensionnement et calculs

Détail, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Résumé (toutes des **estimations**) :

| Grandeur | Valeur estimée |
|---|---|
| Caisson | Intérieur 60 × 50 × 35 cm, XPS 150 mm, extérieur ≈ 90 × 80 × 65 cm (+ contreplaqué et compartiment technique) |
| Coefficient de déperdition UA | ≈ 0,49 W/K (parois) + 40 % de ponts thermiques ≈ **0,68 W/K** |
| Fuite de chaleur | ≈ 22,5 W à 35 °C, ≈ 28 W à 43 °C |
| Besoin de froid par jour | ≈ **550 Wh** (35 °C), ≈ **680 Wh** (43 °C), utilisation comprise |
| Bain | ≈ 64 L d'eau douce peu salée |
| Compartiment des vaccins | Bac inox GN 1/2 de 200 mm, ≈ 10 L utiles, entouré d'eau à ≈ 4 °C |
| Glace | Anneau de 6 cm × 14 cm le long des parois ≈ **14,5 kg** |
| Froid stocké | ≈ 1 345 Wh (glace) + ≈ 300 Wh (eau) ≈ **1 640 Wh** |
| Autonomie sans soleil | ≈ **70 h** à 35 °C, ≈ **58 h** à 43 °C (exigence ≥ 24 h) |
| Température du compartiment | ≈ 4,4 à 5,3 °C (sensible au joint du couvercle : à mesurer) ; marge ≈ 2,4 K avant 2 °C et ≈ 2,7 K avant 8 °C |
| Bilan thermique sur 24 h (35 °C / 43 °C dehors) | Fuite ≈ 541 / 672 Wh + ouvertures et produits ≈ 7,5 Wh → besoin ≈ 550 / 680 Wh ; la nuit fait fondre ≈ 4,2 / 5,2 kg de glace (≈ 30-36 % de l'anneau), refaite le jour (`calculs.md`, section 4 bis) |
| Fluide | R134a ≈ 0,2-0,3 kg (frigoriste) ; ≈ 15 bar abs. à 55 °C de condensation ; GWP ≈ 1 300-1 430 |
| Puissance froide nécessaire | ≈ 80 à 100 W pendant ≈ 7 h de soleil |
| Compresseur | Secop BD50F (provisoire), évaporation ≈ −10 °C, COP ≈ 1,25 à 1,5 |
| Électricité consommée | ≈ **0,42 à 0,57 kWh/jour** |
| Panneau | ≈ 400-450 Wc (ou 2 × 200 Wc en parallèle selon la tension admise par l'unité) |
| Serpentin | ≈ 8 m de tube cuivre 3/8", 4 tours (défini par le frigoriste) |
| Jauge de glace | ≈ 0,47 mm de montée du niveau par kg de glace (≈ 6,8 mm pour l'anneau complet) |
| Cellule de surveillance | LiFePO4 3,2 V 3 Ah : ≈ 72 h sans soleil avec une marge ≈ 2 |
| Poussée d'Archimède sur le compartiment | ≈ 135 N : il doit être **bloqué** |

## 7. Matériel (nomenclature)

Nomenclature complète (référence, caractéristiques, rôle, prix, statut, matériel refusé) :
[`docs/materiel.md`](docs/materiel.md). Résumé :

| Groupe | Contenu principal | Prix estimé |
|---|---|---|
| Froid | Compresseur Secop BD50F + unité électronique « solaire », condenseur ventilé, tube cuivre, filtre, capillaire, R134a, main-d'œuvre du frigoriste | ≈ 670 USD ≈ 119 100 FDJ |
| Énergie | Panneau ≈ 430 Wc, support, câble solaire 4 mm² + MC4, sectionneur DC, fusible | ≈ 216 USD ≈ 38 400 FDJ |
| Caisson et bain | XPS 50 mm (≈ 15 panneaux), contreplaqué, colle sans solvant, joint, charnières, bac PP ≈ 90 L, bac inox GN 1/2, cage, tube de niveau, eau peu salée | ≈ 359 USD ≈ 63 800 FDJ |
| Électronique et surveillance | ESP32 (×2), 2 × TMP117, 7 × DS18B20, INA228, DS3231, OLED, relais NF, thermostat mécanique, cellule LiFePO4 + chargeur, convertisseurs, boîtier IP65 | ≈ 175 USD ≈ 31 100 FDJ |
| Impression 3D | ≈ 0,5 kg de PETG | ≈ 13 USD ≈ 2 300 FDJ |
| Essais | Thermomètre de référence, résistance chauffante, balance, thermomètre min/max | ≈ 85 USD ≈ 15 100 FDJ |
| **Total estimé** | | **≈ 1 518 USD ≈ 269 700 FDJ** |
| **Avec 15 % d'imprévus** | | **≈ 1 745 USD ≈ 310 100 FDJ** |
| Option | Module SMS 4G | ≈ 25 USD |
| Budget réel | | **À compléter** (factures) |

Prix en ligne courants convertis à 1 USD ≈ 177,7 FDJ, **port et douane non compris**. Le compresseur
avec son unité électronique et la main-d'œuvre du frigoriste sont les postes les plus incertains.

Équipements de sécurité (gants, lunettes, masque, extincteur, étiquettes) : à ajouter au budget
(`docs/materiel.md`, section 9 bis ; prix **À compléter**).

**Statut de tout le matériel : À commander.** Matériel déjà disponible au fablab ou à l'université
(panneaux, multimètre, imprimante 3D, congélateur pour la phase 2) : **À compléter**.

**Outillage nécessaire :** multimètre (calibre 10 A DC), pince ampèremétrique DC si possible,
thermomètre de référence étalonné, balance (pour peser de la glace), cutter à lame longue et règle
métallique (XPS), scie et visseuse (contreplaqué), fer à souder, pince à sertir MC4, imprimante 3D
(PETG). Brasage, tirage au vide et charge : **outillage du frigoriste**. Disponibilité au fablab :
**À compléter**.

## 8. Alimentation et câblage

### Puissance (compresseur) : directement sur le panneau

```
Panneau ≈ 430 Wc ─► sectionneur DC 2 pôles ─► fusible 15 A ─► shunt de l'INA228 ─► unité électronique
   (Voc ≤ entrée max de l'unité, à vérifier)                                       « solaire » Secop
                                                                                    │      │
                                                                                    │      └─► ventilateur du condenseur
                                                                                    └─► compresseur BD50F
Contact « thermostat » de l'unité (bornes de la notice) :
   ── relais NF (piloté par l'ESP32) ── thermostat mécanique de sécurité (bulbe à la limite de glace) ──
```

- **Pas de batterie** entre le panneau et le compresseur (exigence X4).
- L'unité électronique adapte la vitesse du compresseur à la puissance disponible (fonction décrite par
  le fabricant pour son unité « solaire » ; **référence exacte et bornes à vérifier sur la notice**).
  Avec l'unité classique Secop (101N0210), la vitesse se règle par une résistance en série dans la
  boucle du thermostat (0 Ω = 2 000 tr/min … ≈ 1,5 kΩ = 3 500 tr/min, valeurs de la notice à vérifier).
- **Contact thermostat fermé** = marche autorisée ; **ouvert** = arrêt. Le relais est **NF** : au repos
  (ESP32 éteint ou nuit), le contact est fermé et seul le thermostat mécanique décide.
- **Thermostat mécanique à bulbe** (type Danfoss 077B ou Ranco K50, modèle exact à choisir avec le
  frigoriste), bulbe à la **limite de glace** : il s'ouvre si la glace l'atteint (≈ −2 °C) et se
  referme vers +2 °C. C'est la sécurité **indépendante de l'ESP32**.
- Polarité vérifiée au multimètre **avant** de brancher l'unité ; ordre : unité branchée, puis
  fermeture du sectionneur.
- **Point à faire confirmer par le fabricant ou le frigoriste avant tout achat** : une unité
  électronique « batterie » classique n'est pas faite pour un panneau sans batterie (sa protection de
  tension peut couper quand le panneau « s'effondre » au démarrage) ; il faut une unité prévue pour le
  solaire direct. Avec 2 panneaux « 12 V » en parallèle : un fusible par panneau (`calculs.md`, section 7).
- Le contact du relais et celui du thermostat mécanique sont dans une boucle **à très faible courant** :
  vérifier sur la notice de l'unité la tension et le courant de cette boucle (contacts adaptés).

### Surveillance : cellule de secours

```
Panneau ─► fusible 1 A ─► abaisseur 5-60 V → 5 V (XL7015 ou LM2596HV) ─► chargeur LiFePO4 (CN3058E ou TP5000)
                                         │                                      │
                                         └─► bobine du relais NF                ▼
                                                                     cellule LiFePO4 26650 3,2 V 3 Ah
                                                                                │
                                                                   élévateur-abaisseur 3,3 V (TPS63020)
                                                                                │
                                                                     ESP32 + sondes + écran
```

- La bobine du relais est alimentée **par le 5 V du panneau**, pas par la cellule : la nuit, le relais
  est forcément au repos (fermé), ce qui ne gêne pas puisque le compresseur ne peut pas tourner sans
  soleil.
- La cellule n'alimente **que** la surveillance (≈ 20 mA en moyenne) : elle ne sert jamais au froid.
  **Fusible 2 A** sur sa sortie (une cellule 26650 peut débiter plusieurs dizaines d'ampères en court-circuit) ;
  charge **LiFePO4 uniquement** (3,6 V) ; cellule à l'ombre dans le boîtier (charge à éviter au-dessus
  de ≈ 45 °C : valeur de la fiche à vérifier ; aucune sortie ne permet au programme de couper cette charge).
- **Masse commune** : le − du panneau (après le shunt, côté choisi pour l'INA228), le − de l'abaisseur
  et le GND de l'ESP32 se rejoignent en un seul point.

### Tableau des broches (ESP32 DevKit V1)

| Broche | Branché sur | Remarque |
|---|---|---|
| GPIO 21 / 22 | SDA / SCL (I²C) | TMP117 compartiment haut (0x48), TMP117 compartiment bas (0x49), INA228 (0x40), DS3231 (0x68), OLED (0x3C) |
| GPIO 4 | Bus 1-Wire des 7 DS18B20 | Flacon « produit », limite de glace, fond du bain, haut du bain, air du coffre, air extérieur, boîtier ; résistance 4,7 kΩ vers 3,3 V |
| GPIO 26 | Relais NF « interdire le compresseur » | Par le module relais optocouplé (bobine sur le 5 V du panneau) |
| GPIO 27 | MOSFET du petit ventilateur intérieur (option) | MLI possible |
| GPIO 25 | Buzzer | Par un transistor |
| GPIO 33 | LED rouge (alarme) | Résistance série |
| GPIO 13 | LED verte (tout va bien) | Résistance série |
| GPIO 32 | Bouton (acquitter l'alarme, changer d'écran) | `INPUT_PULLUP` ; sert aussi à réveiller l'ESP32 |
| GPIO 14 | Contact du couvercle (interrupteur à lame souple + aimant) | `INPUT_PULLUP` ; compte les ouvertures |
| GPIO 35 | Tension de la cellule | Pont 100 kΩ / 100 kΩ (entrée seule, ADC1) |
| GPIO 16 / 17 | RX2 / TX2 du module SMS (option) | Alimentation du module à prévoir (pointes de courant) |

On évite les broches de démarrage (0, 2, 5, 12, 15). Les sorties sont au repos tant que l'ESP32 n'a pas
démarré (relais NF au repos = compresseur sous la garde du thermostat mécanique). **Vérifier** si le
module relais s'active à l'état haut ou bas, et que le contact NF est bien fermé pendant le démarrage
de l'ESP32 (mesure au multimètre) ; ajouter une résistance de rappel si la broche flotte.

## 9. Fabrication et mécanique

Procédure complète, réglages et contrôles : [`docs/fabrication.md`](docs/fabrication.md). Résumé :

1. **Caisson** : XPS 3 × 50 mm, joints décalés, collé avec une colle **sans solvant** (les solvants
   dissolvent le polystyrène), coque en contreplaqué peint en **blanc** (moins de chaleur du soleil),
   couvercle de 150 mm avec joint de congélateur et fermeture à levier.
2. **Bain** : bac en polypropylène alimentaire (≈ 58 × 48 × 32 cm intérieur) posé dans le caisson,
   robinet de vidange, **tube de niveau** gradué (jauge de glace).
3. **Compartiment** : bac inox GN 1/2 suspendu par son rebord sur deux traverses, **bloqué contre la
   poussée de l'eau** (≈ 135 N), manchon XPS 20 mm sur les 10 cm du haut de ses parois, joint sur son
   rebord contre le couvercle, paniers pour les flacons.
4. **Cage d'écartement** (tube PVC ou grille PP) à ≈ 5 cm du compartiment : la glace ne doit jamais
   la dépasser.
5. **Circuit frigorifique (frigoriste)** : serpentin cuivre ≈ 8 m dans le haut du bain, compresseur et
   condenseur dans un **compartiment technique ventilé** à l'extérieur du caisson, passage des tubes
   rebouché à la mousse PU, essai d'étanchéité, tirage au vide, charge.
6. **Sondes** : supports imprimés en **PETG** qui fixent chaque sonde à sa place exacte (limite de
   glace à 7 cm de la paroi et à 21 cm de hauteur, fond, haut, compartiment haut et bas, flacon).
7. **Boîtier électronique** IP65 à l'ombre, cartes vernies, presse-étoupes en bas.
8. **Panneau** orienté plein sud, incliné de 10 à 15° (latitude ≈ 11,6° N), solidement fixé (vent).

> **Statut :** rien n'est fabriqué. Les photos de chaque étape iront dans `docs/photos/`.

## 10. Programme

Le programme est **écrit** (25/12/2026) dans [`firmware/frigo_vaccins/`](firmware/frigo_vaccins/). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 1 218 313 octets (92 %), simulation 1 142 938 octets (87 %) ; tests de la logique réussis.
Il n'a **jamais tourné sur une vraie carte ni avec de vrais capteurs** : il ne prouve rien sur la conservation des produits.

### Ce qu'il fait

Deux régimes, choisis d'après la tension du panneau (jour au-dessus de 12 V, nuit sous 8 V pendant 1 min) :

- **Jour :** ESP32 éveillé, Wi-Fi et page web actifs, températures toutes les 10 s, énergie toutes les secondes.
- **Nuit ou sans soleil :** l'ESP32 dort et se réveille **toutes les 5 min** pour mesurer, enregistrer et vérifier les alarmes. Le bouton et
  l'ouverture du couvercle le réveillent aussi. Si une alarme sonne, il se réveille chaque minute. Le Wi-Fi reste coupé.

**Autorisation du compresseur (`froid.h`) :**

```
autoriser = capteurs valides
        ET T_limite_glace > −0,5 °C   (relance seulement quand T_limite_glace > +1,0 °C : hystérésis)
        ET T_fond_bain   > +2,5 °C    (sinon : le bain gèle trop, anomalie)
        ET T_produit     > +3,0 °C    (le compartiment n'a pas besoin de plus de froid)
        ET arrêt depuis au moins 5 min (anti-court-cycle)
Sinon : relais excité = compresseur interdit.  En cas de doute (capteur absent) : interdire + alarme.
Le thermostat mécanique reste en série dans tous les cas.
```

**Alarmes :**

| Alarme | Condition | Réaction |
|---|---|---|
| **GEL** (critique) | T_produit < 2 °C pendant 5 min, ou air du compartiment < 1 °C | Buzzer, LED rouge, page ; compresseur interdit |
| **CHAUD** | T_produit > 8 °C pendant 30 min | Buzzer, LED rouge, page |
| Sonde absente | PRODUIT, LIMITE ou FOND muette, ou les deux TMP117 | Buzzer, LED rouge ; compresseur interdit |
| Fond trop froid | T_fond ≤ 2,5 °C | Buzzer, LED rouge ; compresseur interdit |
| Couvercle ouvert | Plus de 2 min | Bip |
| Pile faible, pré-alerte (< 3 ou > 7 °C), moins de 25 % de glace, horloge pas réglée | | LED rouge clignotante, page |

Le bouton (ou la page) **coupe le son, pas l'alarme**. Une alarme qui disparaît puis revient sonne de nouveau. Chaque alarme est notée dans
`evenements.csv`.

On garde aussi, comme les enregistreurs 30 jours utilisés dans la chaîne du froid, le **cumul de minutes
hors plage** par jour. Les seuils de ces enregistreurs (OMS, PQS E006) serviront de référence : **à
vérifier**. Nos seuils (gel < 2 °C pendant 5 min, chaud > 8 °C pendant 30 min) sont volontairement
**plus stricts** que ceux de ces enregistreurs (qui tolèrent des durées plus longues et un gel
légèrement sous 0 °C : valeurs à relever dans la norme) : on préfère une fausse alarme à un vaccin abîmé.

### Fichiers

```
firmware/frigo_vaccins/
  frigo_vaccins.ino      régimes jour et nuit, sommeil, relais, signaux, page web
  froid.h                compresseur et alarmes, avec leurs seuils             (logique pure, testée)
  bilan.h                glace, autonomie, bilan du jour, jour ou nuit         (logique pure, testée)
  simulation.h           réfrigérateur imaginaire                              (logique pure, testée)
  materiel.h             broches et capteurs
  journal.h              fichiers CSV
  page.h                 page du téléphone
  securite.h             mots de passe (copie de celle de U-10)
  config.exemple.h       modèle de réglages (publié) ; config.h, le vrai, n'est jamais publié
tests/
  test_frigo.cpp         tous les tests de la logique
```

### Mise en route

1. Arduino IDE : carte **esp32 d'Espressif**, bibliothèques `OneWire`, `DallasTemperature`, `Adafruit SSD1306`, `Adafruit GFX Library`.
   TMP117, INA228 et DS3231 sont lus directement, sans bibliothèque.
2. Copier `config.exemple.h` en `config.h` et changer les **deux mots de passe**.
3. Laisser `MODE_SIMULATION true` : un ESP32 seul suffit, une journée dure 24 min, le relais n'est pas commandé. Wi-Fi « Frigo-vaccins »,
   puis `http://192.168.4.1`. Au Moniteur série : `s` plus de soleil, `d` sonde débranchée, `g` produit à 1,5 °C, `o` couvercle ouvert.
4. Avec le montage : `MODE_SIMULATION false`, vérifier `RELAIS_ACTIF_HAUT` au multimètre, régler l'heure depuis la page, puis `l` et `p`
   pour dire quelle sonde est où (1 PRODUIT, 2 LIMITE, 3 FOND, 4 HAUT, 5 COFFRE, 6 EXT, 7 BOITIER).

La page affiche aussi **la mesure promise** : le temps passé entre 2 et 8 °C depuis le dernier arrêt du compresseur. Le compteur se fige dès que
le produit sort de la plage.

### Choix faits en écrivant le programme

- **Alarme GEL la nuit :** avec un réveil toutes les 5 min **puis** 5 min de confirmation, l'alarme serait arrivée au bout de 10 min (exigence X8 :
  5 min). Le programme compte donc tout l'intervalle écoulé dès la première mesure sous 2 °C : une seule mesure suffit la nuit.
- **30 jours de mesures au lieu de 90 :** ≈ 30 ko par jour pour ≈ 1,4 Mo de mémoire. Les bilans et les alarmes ne sont pas effacés.
- **La réserve de glace est une estimation**, recalée quand la glace atteint la sonde LIMITE, quand le haut du bain se réchauffe, ou quand on
  saisit la lecture de la jauge sur la page.

### Limites connues

- **La nuit, pas de message sur le téléphone :** le Wi-Fi est coupé. Il faut entendre le buzzer. Le SMS (option) n'est pas écrit : il dépend du
  module et du réseau mobile sur le site.
- **Une sonde vitale en panne interdit le compresseur** : c'est le choix du dossier (pas de risque de gel), mais il faut réparer avant que la glace soit épuisée.
- Le programme ne coupe pas la charge de la pile si le boîtier est trop chaud : aucune sortie ne la commande.

### Tests de la logique

Les tests sont exécutés **par le compilateur** (`static_assert`, ≈ 1 min) : scénarios de la fiche E0, puis trois jours de soleil suivis d'un panneau
couvert jusqu'à la sortie de la plage. Dans ce **modèle** (pas une mesure), la réserve tient entre 48 et 90 h à 35 °C, comme l'estimation de
`docs/calculs.md`. Commande dans l'en-tête de `tests/test_frigo.cpp`.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. Chaque étape n'est finie que lorsque son essai passe.

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Dossier de conception (ce rapport), avis des encadrants ; recherche d'un frigoriste | Dossier relu ; frigoriste d'accord | 1-2 semaines | — |
| 1 | Simulation Wokwi : autorisation du compresseur, alarmes, régimes jour / nuit | **E0** réussi | 2 semaines | 0 |
| 2 | Surveillance sur table : sondes étalonnées, INA228, enregistrement, alarmes ; puis essai sur un réfrigérateur existant | **E1** réussi, **E12** (autonomie de la cellule) | 2 semaines | matériel reçu |
| 3 | Caisson isolé seul | **E2** réussi (UA mesuré) | 2-3 semaines | 0 |
| 4 | Bain + compartiment, **glace faite dans un congélateur** : stratification à 4 °C, température du compartiment, réglage du manchon | **E3** réussi | 1-2 semaines | 3, congélateur disponible (**À compléter**) |
| 5 | Autonomie passive avec une masse de glace connue (toujours sans compresseur) | **E4** réussi : le dimensionnement de la glace est validé **avant** de payer le circuit frigorifique | 1 semaine | 4 |
| 6 | Circuit frigorifique monté et chargé par le frigoriste ; essai sur une alimentation de laboratoire puis sur le panneau | **E5** et **E6** réussis | 2-4 semaines | 5, frigoriste, compresseur reçu |
| 7 | Pilotage par l'ESP32 + sécurités (relais NF, thermostat mécanique, alarmes) | **E7** réussi | 1-2 semaines | 2, 6 |
| 8 | Fonctionnement complet automatique pendant 7 jours | **E8** réussi | 2 semaines | 7 |
| 9 | Autonomie sans soleil, recharge, ouvertures et chargement de produits chauds | **E9** et **E10** réussis | 2 semaines | 8 |
| 10 | Saison chaude (mai à septembre) : répétition de E8 et E9 | **E11** réussi | 2-3 semaines | 9, saison |
| 11 | Rapport chiffré final, démonstration | Rubrique 16 remplie | 2 semaines | 10 |

Durée totale estimée : ≈ 20 à 26 semaines, sans compter l'attente de la saison chaude. Les étapes 1, 2
et 3 peuvent se faire en parallèle pendant l'attente du compresseur. **Dates des jalons : À compléter**
(calendrier universitaire, délais de livraison, disponibilité du frigoriste).

## 12. Essais

Fiches à remplir : [`docs/essais.md`](docs/essais.md). Le protocole est **écrit avant les essais**, comme
le demande le dossier de présentation. Les deux mesures promises sont : **heures passées entre 2 et
8 °C sans soleil** (E4, E9) et **énergie consommée par jour** (E6, E8).

| N° | Essai | Méthode (résumé) | Critère de réussite | Statut |
|---|---|---|---|---|
| E0 | Simulation Wokwi | Journée et nuit accélérées, glace à la limite, fond trop froid, capteur débranché | Toutes les décisions correctes ; jamais 2 démarrages à moins de 5 min | À faire |
| E1 | Étalonnage | Bain eau + glace (0 °C), eau à ≈ 8 °C et à ≈ 25 °C, thermomètre de référence ; INA228 / multimètre | Écart ≤ 0,3 °C après correction (sondes du compartiment), ≤ 0,5 °C (autres sondes) ; énergie ± 3 % | À faire |
| E2 | Caisson seul (UA) | Résistance chauffante de puissance connue dedans, régime établi | UA mesuré ≤ 0,9 W/K (estimation 0,68) | À faire |
| E3 | Eau à 4 °C | Bain + glace du congélateur, 48 h de mesures | Fond du bain 3,5-4,5 °C tant qu'il reste de la glace ; compartiment entre 3 et 7 °C | À faire |
| E4 | Autonomie passive | Masse de glace pesée (≈ 14 kg), aucun compresseur | ≥ 24 h entre 2 et 8 °C ; froid stocké déduit ; écart avec l'estimation (ramenée à la température réelle) expliqué | À faire |
| E5 | Circuit frigorifique (frigoriste) | Étanchéité, vide, charge ; marche sur alimentation de laboratoire | Aucune fuite ; fiche du frigoriste remplie ; glace sur tout le serpentin ; puissance électrique ≈ 60-130 W ; pas de bruit anormal | À faire |
| E6 | Entraînement direct sur panneau | 3 journées de soleil ; puissance, démarrages, jauge de glace | Démarrage seul le matin, sans batterie ; énergie/jour mesurée ; glace/jour ≥ fuite du jour ; COP estimé | À faire |
| E7 | Sécurités | Sonde limite refroidie, ESP32 débranché (thermostat seul), sonde débranchée, compartiment à 1 °C et 9 °C | Arrêts et alarmes conformes ; alarme gel en ≤ 5 min | À faire |
| E8 | 7 jours automatiques | Fonctionnement normal, 4 ouvertures par jour | 100 % du temps entre 2 et 8 °C ; énergie/jour publiée | À faire |
| E9 | Autonomie sans soleil + recharge | Glace pleine, panneau couvert jusqu'à 8 °C, puis recharge | ≥ 24 h (objectif 48 h) ; recharge en ≤ 3 jours | À faire |
| E10 | Utilisation | Ouvertures répétées, 1 kg de flacons à 25 °C ajoutés | Retour sous 8 °C en ≤ 2 h, jamais < 2 °C | À faire |
| E11 | Saison chaude | E8 + E9 avec air ≥ 38 °C | Mêmes critères ; électronique ≤ 60 °C | À faire |
| E12 | Surveillance sur cellule | 72 h sans soleil, ESP32 en régime nuit | Aucun trou > 15 min dans le journal ; cellule > 3,0 V | À faire |

## 13. Sécurité

Ce projet est classé **à risque** : **fluide frigorigène sous pression**, **brasage** à la flamme,
installation **solaire** en courant continu, **isolant inflammable**, **eau et électricité** côte à
côte, **charges lourdes**, travail **à la chaleur** et, surtout, il touche à la **santé** (vaccins).
L'encadrement prévu par le dossier est **obligatoire**. Règle générale : en cas de doute, on s'arrête
et on demande à un encadrant ou au frigoriste.

### Tableau des risques

| Risque | Gravité | Cause | Protection prévue | Qui |
|---|---|---|---|---|
| Fluide frigorigène sous pression | Élevée | R134a ≈ 15 bar abs. côté condenseur à 55 °C ; gelures et projection en cas de fuite | Circuit **ouvert, brasé, vidé, chargé et récupéré uniquement par le frigoriste** ; l'équipe ne dévisse rien ; zone des tubes marquée « NE PAS PERCER » | Frigoriste |
| Décomposition du R134a | Élevée | Au contact d'une flamme ou d'une surface très chaude, il se décompose en gaz irritants et corrosifs | Aucune flamme près d'une fuite : aérer, quitter la zone ; brasage seulement par le frigoriste, circuit vidé et rincé à l'azote | Frigoriste |
| Asphyxie | Faible ici | Gaz plus lourd que l'air, charge ≈ 0,3 kg (≈ 0,4 % dans 20 m³ fermés) | Local aéré ; ne jamais travailler dans une fosse ou un local clos sans ventilation | Tous |
| Incendie | Élevée | XPS et mousse PU brûlent (fumées toxiques) ; flamme de brasage | XPS **jamais près d'une flamme** ; tubes brasés **avant** de les installer dans le caisson, ou écran thermique ; extincteur poudre / CO₂ à portée ; pas d'étincelle de meulage | Frigoriste, encadrant |
| Surfaces chaudes | Moyenne | Compresseur et tube de refoulement ≈ 80-100 °C ; panneau et métal au soleil 60-70 °C | Gants ; carter ou grille autour du compresseur ; ne pas toucher un tube sans l'avoir mesuré (sonde) | Tous |
| Pièces tournantes | Moyenne | Ventilateur du condenseur | Grille de protection ; couper le sectionneur avant de nettoyer | Tous |
| Courant continu du panneau | Moyenne | ≈ 40 V à vide, courant disponible dès qu'il y a du soleil ; **un arc continu ne s'éteint pas** | Sectionneur DC 2 pôles ; **panneau couvert avant toute intervention** ; jamais débrancher un MC4 en charge ; fusible sur le + ; câbles UV ; polarité vérifiée | Tous |
| Court-circuit de la cellule LiFePO4 | Moyenne | Cellule 26650 : plusieurs dizaines d'ampères en court-circuit | Fusible 2 A sur sa sortie ; chargeur LiFePO4 (3,6 V) ; cellule dans le boîtier, à l'ombre ; ne jamais la percer ni l'écraser | Équipe |
| 230 V du secteur | Élevée | Alimentation de laboratoire (E5), adaptateur de l'E2, chargeur d'ordinateur | Seuls appareils sur le secteur ; prise avec terre et **disjoncteur différentiel** ; loin du bain ; pas de rallonge posée dans l'eau | Encadrant |
| Eau et électronique | Moyenne | Bain de ≈ 64 L, condensation dans le coffre | Électronique **au-dessus** et **hors** du bain ; presse-étoupes en bas ; sondes étanches ; bain vidé avant de déplacer ; sol sec | Équipe |
| Charges lourdes | Moyenne | Coffre plein ≈ 100 kg ou plus ; bain ≈ 64 kg ; panneau ≈ 22 kg | Vider le bain avant de déplacer ; chariot ; à plusieurs ; jamais seul pour le panneau | Équipe |
| Chute en hauteur, vent | Moyenne | Pose du panneau | À deux, jamais par vent fort ; toit seulement avec l'accord de l'université et un encadrant ; lestage ou fixation solide | Encadrant |
| Poussière, colle, mousse | Faible à moyenne | Découpe de l'XPS ; mousse PU non durcie (irritante, isocyanates) ; colle | Lunettes, gants, masque ; local aéré ; fiches de données de sécurité des produits lues avant usage | Équipe |
| Coupures | Faible | Cutter long, tôle inox du bac | Gants de découpe, lame rétractée après usage | Équipe |
| Gelure | Faible | Contact avec la glace dense, le serpentin à −10 °C ou une fuite de R134a | Gants ; ne jamais toucher le serpentin ni les tubes givrés | Tous |
| Chaleur (coup de chaud) | Moyenne | Essais de saison chaude, panneau au soleil | Essais à l'ombre ; eau à boire ; pauses ; ne pas travailler seul | Tous |
| Produits | Faible | Glycol des flacons témoins | **Propylène-glycol alimentaire** seulement (jamais d'éthylène-glycol) ; flacons étiquetés « NE PAS BOIRE » | Équipe |
| Eau stagnante | Faible | Algues, bactéries | Bain fermé et opaque ; changement annuel ; ne jamais boire l'eau du bain ; mains lavées après contact | Équipe |
| **Santé : gel ou chaleur des vaccins** | **Élevée** | Panne de la glace, du compresseur ou d'un capteur | Bain à 4 °C (protection **physique** contre le gel) ; thermostat mécanique **indépendant** de l'ESP32 ; relais NF ; alarmes ; enregistrement continu ; **aucun vrai vaccin** dans le prototype | Équipe |

### Règles pour tous les essais

1. **Aucun vrai vaccin**, jamais : flacons témoins seulement, étiquetés. Aucun médicament, aucun
   produit biologique dans le coffre.
2. **Encadrant présent** pour : première mise en route, E5 (circuit frigorifique), E6 (panneau), E7
   (sécurités) et toute intervention sur le câblage de puissance.
3. **Avant chaque séance** : relire la liste de contrôle de `docs/fabrication.md` (section 9) ; vérifier
   que le compartiment est bloqué, que le sectionneur est ouvert et le panneau couvert pendant le câblage.
4. **Jamais seul** sur un essai avec le panneau, le compresseur ou le bain plein.
5. **Pontage du thermostat (E7)** : seulement pour tester la sécurité de l'ESP32, avec un encadrant, avec
   des flacons témoins, un pont court repéré par une étiquette rouge, **≤ 10 min**, retiré aussitôt et
   noté dans la fiche.
6. **Arrêt d'urgence** : ouvrir le sectionneur DC (le compresseur s'arrête), puis couvrir le panneau. Tout
   le monde connaît son emplacement avant le premier essai.
7. Une odeur de brûlé, de la fumée, un bruit anormal, de l'eau sur l'électronique : **arrêt immédiat**,
   sectionneur ouvert, panneau couvert, on prévient l'encadrant.
8. Les valeurs de sécurité (seuils, pressions, courants) de ce rapport sont des **estimations** : les
   notices du fabricant et les consignes du frigoriste passent toujours avant.

### Fluide frigorigène et brasage

- **L'équipe ne manipule jamais le fluide frigorigène** : pas de brasage, de tirage au vide, de charge
  ni d'ouverture du circuit. Tout est fait par un **frigoriste qualifié** (attestation de capacité pour
  les fluides : **À compléter**), qui remplit la fiche de l'essai E5.
- Le R134a n'est pas inflammable mais il est **sous pression** (≈ 10 bar absolus à 40 °C, ≈ 15 bar à 55 °C) et
  peut provoquer des **gelures** en cas de fuite ; dans une petite pièce fermée, il prend la place de
  l'air. C'est aussi un gaz à **fort effet de serre** : jamais relâché dans l'air, récupéré par le
  frigoriste en fin de vie.
- Le brasage (flamme, ≈ 600-800 °C) se fait par le frigoriste, loin de l'XPS (**inflammable**) :
  tubes brasés **avant** de les installer dans le caisson, ou écran thermique.
- Personne ne perce ni ne visse dans la zone où passent les tubes (zones marquées sur le caisson).
- **En cas de fuite suspectée** (sifflement, givre sur un raccord, huile) : couper le sectionneur, aérer,
  s'éloigner de toute flamme, appeler le frigoriste ; ne pas serrer un raccord sous pression.

### Électricité (courant continu)

- Panneau ≈ 40 V à vide : basse tension, mais **un arc en courant continu ne s'éteint pas tout seul**.
  Couvrir le panneau ou ouvrir le sectionneur avant toute intervention ; ne jamais débrancher un MC4
  en charge.
- Fusible sur le + au plus près du panneau ; câbles solaires résistants aux UV ; polarité vérifiée
  avant le premier branchement.
- Pose du panneau en hauteur : à deux, avec un encadrant, jamais par vent fort ; travail sur un toit
  seulement avec l'accord de l'université.
- **Ordre de mise sous tension** : unité branchée, puis fermeture du sectionneur. **Ordre de coupure** :
  sectionneur ouvert, puis panneau couvert, puis seulement débrancher.

### Eau et électronique

- Électronique **au-dessus** et **à l'extérieur** du bain ; presse-étoupes ; sondes étanches ;
  condensation possible dans le coffre.
- Vider le bain (≈ 64 kg) avant tout déplacement ; le coffre plein pèse **≈ 100 kg** ou plus : à
  déplacer à plusieurs, sur un chariot.
- La glace prend ≈ 9 % de volume en plus : garder **4 cm** entre le niveau d'eau et le bord du bac,
  ne jamais laisser la surface se couvrir entièrement de glace (le bac pourrait se fendre) : la jauge de
  glace et la sonde `HAUT` servent aussi à cela.

### Santé et vaccins (chaîne du froid)

- **Aucun vrai vaccin** dans le prototype : flacons témoins uniquement.
- La conception empile **trois protections indépendantes** contre le gel : (1) l'eau à 4 °C, qui éloigne
  physiquement la glace du compartiment ; (2) le thermostat mécanique à bulbe, sans électronique ;
  (3) l'ESP32 (limite de glace, fond du bain, produit) et ses alarmes. Contre la chaleur : la réserve de
  glace (≈ 58-70 h), l'alarme CHAUD et l'enregistrement continu.
- Aucune de ces protections n'a été essayée : **E3, E4, E7 doivent réussir** avant d'imaginer un vrai usage.
- Une utilisation réelle demanderait au minimum : des essais longs dans les conditions de la norme de
  l'OMS (PQS), l'accord du **ministère de la Santé** et du **Programme élargi de vaccination**, et un
  enregistreur de température indépendant homologué. Ce n'est **pas** l'objectif de ce projet étudiant.

### Chaleur pendant les essais

- Les essais de saison chaude se font dans un local à l'ombre ; eau à boire, pauses ; panneaux et
  pièces métalliques au soleil à 60-70 °C : gants.

## 14. Coût, énergie et impact

### Coût de fabrication

- Prototype : ≈ 1 518 USD ≈ 269 700 FDJ (≈ 1 745 USD ≈ 310 100 FDJ avec imprévus), rubrique 7.
  Coûts réels : **À compléter**.
- Une deuxième unité coûterait moins (pas de matériel d'essai, pas de rechange), mais la main-d'œuvre
  du frigoriste reste à payer.

### Coût d'utilisation

| Grandeur | Valeur estimée |
|---|---|
| Électricité consommée | ≈ 0,42 à 0,57 kWh/jour, entièrement solaire |
| Même appareil sur le réseau | ≈ 183 kWh/an ≈ 51 USD/an ≈ 9 100 FDJ/an |
| Réfrigérateur solaire **à batterie** | Batterie à remplacer tous les quelques ans (plus souvent au chaud) : coût **À compléter** avec des prix locaux |
| Ce prototype | 0 FDJ d'électricité ; pas de batterie de stockage ; entretien : nettoyage du panneau et du condenseur, eau du bain |

### Service rendu

- Des vaccins **utilisables** dans un poste de santé sans réseau fiable, sans transport quotidien de
  glacières depuis la ville.
- Une chaîne du froid **mesurée** : le journal montre à tout moment si les vaccins sont restés entre
  2 et 8 °C.

### À grande échelle à Djibouti

Le nombre de postes de santé sans électricité fiable et leur équipement actuel sont **À compléter**
(source : ministère de la Santé). Les réfrigérateurs SDD du commerce sont financés notamment par des
programmes comme celui de Gavi pour les équipements de la chaîne du froid ; un modèle **conçu,
réparé et entretenu localement** réduirait la dépendance aux pièces importées. Le projet produit aussi
une compétence locale (dimensionnement, mesure, entretien) utile pour les appareils du commerce.

## 15. Entretien et durabilité

| Élément | Risque à Djibouti | Mesure prévue | Entretien |
|---|---|---|---|
| Panneau | Poussière (perte de quelques % à plus de 10 %), chaleur | Inclinaison 10-15° | Nettoyer à l'eau douce sans abrasif, tôt le matin, chaque semaine ou deux ; comparer la puissance avant/après |
| Condenseur | Poussière (moins de froid, plus de consommation), air salin | À l'ombre, grille avec filtre amovible, compartiment ventilé | Nettoyer le filtre chaque mois, souffler le condenseur tous les 3 mois |
| Bain d'eau | Algues, odeur, sel | Eau peu salée, coffre fermé (noir), bac alimentaire | Contrôler le niveau (jauge) chaque semaine ; changer l'eau une fois par an |
| Compartiment inox | Condensation | Bac inox, paniers | Essuyer chaque semaine |
| Joint du couvercle | Vieillissement, sable | Joint de congélateur | Nettoyer, vérifier avec une feuille de papier (elle doit tenir) chaque mois |
| Caisson (XPS + contreplaqué) | UV, humidité, termites | Contreplaqué peint en blanc, XPS jamais au soleil | Repeindre si besoin |
| Électronique | Chaleur, sel, poussière | Boîtier IP65 à l'ombre, cartes vernies | Contrôle visuel mensuel ; vérification de l'étalonnage tous les 6 mois (bain eau + glace) |
| Cellule LiFePO4 | Chaleur | À l'ombre, dans le boîtier | Tension notée au bilan ; remplacer si l'autonomie de surveillance passe sous 48 h |
| Circuit frigorifique | Fuite, vibrations | Brasures du frigoriste, tubes fixés | Contrôle par le frigoriste une fois par an |
| Pièces imprimées | Ramollissement | **PETG** (pas de PLA) | Remplacer si déformées |

## 16. Résultats et conclusion

**À compléter** après les essais. À remplir :

- Heures passées entre 2 et 8 °C sans soleil (E4, E9), à comparer à l'estimation (≈ 58 à 70 h).
- Énergie consommée par jour (E6, E8), à comparer à l'estimation (≈ 0,42 à 0,57 kWh/jour).
- UA du caisson, masse de glace par jour, COP mesuré, température réelle du compartiment (haut et bas).
- Écart entre estimations (`docs/calculs.md`) et mesures, et ce qu'il nous apprend.
- Ce qui marche, ce qui ne marche pas. Améliorations possibles : plus d'isolant ou panneaux sous vide
  (viser 72 h), surveillance par une carte basse consommation, alerte par SMS, compartiment plus grand,
  comparaison avec un réfrigérateur SDD du commerce si un dispensaire en possède un.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 11/12/2026 | Création du dossier : rapport complet, calculs, nomenclature, fabrication et protocole d'essais, à partir de la fiche du dossier de présentation. Aucun matériel commandé, aucun essai fait, aucun programme écrit. |
| 19 décembre 2026 | Relu et corrigé : calculs refaits (UA 0,68 W/K, 22,5 W à 35 °C, 14,5 kg de glace, autonomie 59-71 h et 47-58 h, 0,47 mm/kg, T compartiment 4,4-5,3 °C : tous confirmés) ; corrigés : volume d'XPS 0,43 → 0,36 m³ (13 panneaux + marge), autonomie avec UA +50 % 47 → 48 h, glace pour 72 h (≈ 15 kg à 35 °C, ≈ 19 kg à 43 °C, et non « ≈ 20 kg »), température sans manchon ≈ 3,5-4,2 °C (et non 3 °C), équivalence glace/batterie précisée (COP) ; ajouts : bilan thermique sur 24 h (`calculs.md` 4 bis), pressions et GWP du R134a, fusibles (cellule 2 A, un par panneau), mise en garde sur l'unité « batterie » sur panneau, propylène-glycol, rubrique 13 réécrite (tableau des risques, règles d'essai, arrêt d'urgence), critères E1/E4/E5/E6 alignés sur `docs/essais.md`, statut « À faire » sur chaque fiche d'essai. Aucun code dans ce projet (rien à tester). |
| 25/12/2026 | Programme écrit (`firmware/frigo_vaccins/`) avec ses tests. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 1 218 313 octets (92 %), simulation 1 142 938 octets (87 %) ; tests de la logique réussis. Aucun essai sur carte, aucun matériel. |
| À compléter | Avis des encadrants sur le dossier |
| À compléter | Frigoriste trouvé ; choix final du compresseur (BD35F ou BD50F) et du fluide |
| À compléter | Commande du matériel |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt (par le coordinateur).

## 18. Références et licences

Contexte de Djibouti (sources citées dans le dossier de présentation) :

- Africa Energy Portal : prix du kWh à Djibouti (2022).
- Trésor français, fiche pays Djibouti : importations d'électricité.
- Normales climatiques de Djibouti, nombre de postes de santé sans réseau : **À compléter** (sources à citer).

Chaîne du froid et vaccins :

- OMS, système PQS (Performance, Quality and Safety) : catégorie E003 (réfrigérateurs et congélateurs,
  dont les réfrigérateurs solaires à entraînement direct) et E006 (enregistreurs de température) :
  spécifications à consulter pour l'autonomie, les températures d'essai et les seuils d'alarme.
- OMS / UNICEF : documents sur la gestion efficace des vaccins et sur la sensibilité des vaccins au gel.
- Documentation publique de la technologie Sure Chill (principe de l'eau à 4 °C ; **brevets** : usage
  pédagogique seulement).

Physique et froid :

- Cours de thermodynamique : cycle frigorifique, COP, chaleur latente de fusion (334 kJ/kg), densité
  maximale de l'eau à ≈ 4 °C.
- Fiches techniques Secop : compresseurs BD35F / BD50F (courbes de puissance frigorifique), unité
  électronique standard (101N0210) et unité « solaire » (référence à confirmer).
- Fiche du thermostat mécanique retenu, fiche de l'XPS retenu (conductivité).

Soleil : Global Solar Atlas (Banque mondiale / Solargis) et PVGIS (Commission européenne).

Fiches techniques électroniques : ESP32 (Espressif), TMP117 et INA228 (Texas Instruments), DS18B20 et
DS3231 (Analog Devices / Maxim), SSD1306, chargeur LiFePO4 et convertisseurs retenus.

Logiciel : bibliothèques Arduino listées en rubrique 10 (licences à noter à l'installation). Le futur
programme reprendra la méthode de sécurité de la page web utilisée dans les autres projets du dépôt
(mots de passe dans un `config.h` non publié).
