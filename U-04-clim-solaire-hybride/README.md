# U-04 · Le climatiseur solaire et hybride

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u04`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti).

> **Question posée :** pourquoi payer la climatisation au prix fort, alors qu'elle fonctionne surtout aux
> heures de plus fort ensoleillement ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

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
| Code | **U-04** |
| Titre | Le climatiseur solaire et hybride |
| Catégorie | I : projets utiles pour Djibouti |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Origine | Proposition venue d'un membre de la promotion (dossier de présentation) |
| Faisabilité annoncée | **Bonne** : réalisable d'abord en maquette, puis sur une pièce réelle avec un partenaire |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé (maquette) | ≈ 1 065 USD ≈ 189 300 FDJ, ≈ 1 225 USD ≈ 217 700 FDJ avec 15 % d'imprévus (rubrique 7) |
| Budget estimé (pièce réelle) | ≈ 1 940 USD ≈ 344 700 FDJ hors climatiseur et hors pose (rubrique 14) ; à financer avec un partenaire : **À compléter** |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Maquette : chaîne d'énergie solaire + réseau, mesures, pièce maquette isolée | À faire |
| 2 | Maquette : stockage de froid à glace, pré-refroidissement, pilotage automatique, comparaison avec des journées de référence | À faire |
| 3 | Pièce réelle avec un partenaire : climatiseur split inverter, onduleur hybride, panneaux, pilotage par infrarouge, mesures sur 30 jours | À faire (partenaire à trouver) |
| 4 | Option : stockage de glace à l'échelle de la pièce (groupe froid installé par un frigoriste) | À décider après la phase 3 |

## 2. Problème et contexte

### Le problème (dossier de présentation)

- La **climatisation est le premier poste de consommation électrique des ménages djiboutiens**
  (affirmation du dossier de présentation ; **source chiffrée à compléter** : enquête de l'EDD ou étude
  publiée sur la consommation des ménages).
- Son **pic coïncide avec celui de la production solaire** : il fait le plus chaud entre 11 h et 16 h,
  quand le soleil est le plus fort.
- Le kWh du réseau est **cher** et en partie **importé**.

### Pourquoi à Djibouti

- **Électricité chère** : ≈ 28 cents de dollar le kWh en 2022 (Africa Energy Portal), contre ≈ 5 cents en
  Éthiopie voisine, soit **≈ 50 FDJ/kWh** (1 USD ≈ 177,7 FDJ, le franc de Djibouti étant arrimé au dollar).
  Le pays dépend fortement de l'électricité importée (Trésor français, fiche pays Djibouti).
- **Chaleur presque toute l'année** : les maximales d'été dépassent couramment 40 °C à Djibouti-ville,
  avec une forte humidité sur la côte (ordre de grandeur ; normales climatiques à citer avec leur source :
  **À compléter**). La climatisation n'est pas un confort mais souvent une nécessité.
- **Soleil abondant** : irradiation de l'ordre de 5,5 à 6 kWh/m² par jour (ordre de grandeur, à vérifier
  pour le site exact sur Global Solar Atlas ou PVGIS).
- **Batteries et chaleur** : les batteries vieillissent vite au chaud. Le dossier de présentation fixe
  comme priorité de « stocker sans dépendre de batteries qui souffrent de la chaleur » : d'où l'idée de
  stocker du **froid** (glace, masse de la pièce) plutôt que de l'électricité.
- **Poussière et air salin** : à prendre en compte pour les panneaux, le condenseur du climatiseur et
  l'électronique (rubrique 15).

### Ce qui existe déjà

| Solution | Ce qu'elle fait | Ce qui manque |
|---|---|---|
| Climatiseur split « inverter » sur le réseau | Compresseur à vitesse variable, 30 à 50 % d'économie par rapport à un climatiseur « tout ou rien » (ordre de grandeur courant des fabricants) | Paie chaque kWh au prix du réseau |
| Climatiseur + installation solaire hors réseau avec grosse batterie | Fonctionne sans réseau | Batterie chère, qui vieillit vite au chaud ; installation coûteuse |
| Climatiseurs « hybrides AC/DC » vendus par plusieurs fabricants | Acceptent directement les panneaux et le réseau | Chers, disponibilité à Djibouti inconnue (**À compléter**), données de fonctionnement fermées |
| Stockage de glace pour la climatisation (ex. : Ice Bear d'Ice Energy aux États-Unis, nodules de glace encapsulée pour les grands bâtiments) | Fabrique de la glace aux heures creuses, la restitue au pic | Conçu pour de grands bâtiments et des tarifs heures creuses, pas pour le solaire d'une maison |
| Projets libres de mesure d'énergie (ex. : OpenEnergyMonitor) | Mesurent la consommation | Ne pilotent pas la climatisation ni le stockage de froid |

**Ce que le projet apporte :** un ensemble **mesuré et publié**, adapté à Djibouti, qui combine les trois
leviers : (1) donner la priorité au solaire au moment exact où la clim en a besoin, (2) **pré-refroidir**
la pièce pendant le pic solaire, (3) **stocker du froid** sous forme de glace pour la soirée ; avec des
chiffres réels : part solaire, kWh achetés au réseau, température de la pièce, et une comparaison honnête
avec une clim classique.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** démontrer, d'abord sur une maquette puis sur une pièce réelle, qu'une
climatisation alimentée en priorité par le soleil, avec le réseau en appoint, un pré-refroidissement à
midi et un stockage de froid sous forme de glace, réduit fortement les kWh achetés au réseau tout en
gardant la pièce à une température confortable, et le prouver par des mesures.

### Exigences de la maquette (phases 1 et 2)

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X1 | Priorité au solaire | La glace n'est **jamais** fabriquée avec l'électricité du réseau ; le compresseur ne tourne sur le réseau qu'en mode « appoint » | E7, E8 (journal) |
| X2 | Bascule automatique vers le réseau | Panneaux masqués + batterie basse → le réseau prend le relais **sans redémarrage de l'ESP32** ni arrêt de la régulation | E7 |
| X3 | Température de la pièce maquette | Entre 24 et 27 °C de 10 h à 21 h, au moins 90 % du temps, avec un air extérieur ≥ 33 °C et une charge intérieure de 5 W | E8 |
| X4 | Pré-refroidissement | Pièce abaissée à 23 °C (± 0,5 °C) entre 12 h et 15 h les jours de soleil | E8 |
| X5 | Stockage de froid | ≥ 1,5 kg de glace formée au solaire par jour de soleil | E5 |
| X6 | Restitution le soir | ≥ 3 h (18 h-21 h) avec la pièce ≤ 27 °C **compresseur arrêté** | E6 |
| X7 | Part solaire | ≥ 80 % de l'énergie de la climatisation maquette un jour de soleil | E8 |
| X8 | kWh achetés | Réduction ≥ 70 % par rapport aux journées de référence (réseau seul, thermostat simple), à degrés-heures égaux | E4, E8 |
| X9 | Précision des mesures | Énergie DC ± 3 % ; énergie réseau ± 2 % ; températures ± 0,3 °C après étalonnage | E1 |
| X10 | Protection du compresseur | Au moins 5 min d'arrêt entre deux démarrages | E0, E2 |
| X11 | Tenue au climat | 7 jours sans panne ; boîtier ≤ 60 °C à l'intérieur ; batterie ≤ 45 °C pendant la charge | E9, E10 |

### Exigences de la pièce réelle (phase 3)

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X12 | Mesure de référence | 7 jours de clim sur le réseau seul, avec la même consigne, mesurés **avant** toute modification | R1 |
| X13 | Part solaire de la clim | Mesurée sur 30 jours ; valeur visée à fixer après R1 (estimation : 50 à 70 %) | R3, R5 |
| X14 | kWh achetés | Réduction mesurée par rapport à R1, à degrés-heures égaux | R5 |
| X15 | Confort | Température de la pièce dans la plage choisie avec l'occupant (par ex. 24-26 °C) au moins 90 % du temps d'occupation | R4, R5 |
| X16 | Aucune modification du circuit frigorifique | Pilotage uniquement par la télécommande infrarouge et par l'alimentation électrique | Contrôle visuel, R2 |

**Contraintes :**

- Budget : voir rubriques 7 et 14 (**À compléter** : budget réellement disponible, qui paie la phase 3).
- Maquette : tout en **très basse tension** (12 V) côté charges ; la seule partie en 230 V est l'entrée de
  l'alimentation « réseau », enfermée dans un boîtier.
- Climat : chaleur (pièces imprimées en **PETG**, pas en PLA ; ASA pour les pièces au soleil), poussière
  (boîtier IP65), air salin (vernis de protection des cartes, visserie inox).
- Fluide frigorigène : **aucune manipulation par l'équipe** (point de vigilance du dossier, rubrique 13).
- Délais : **À compléter**.

## 4. Principe de fonctionnement

### Une clim, c'est une pompe à chaleur

Un climatiseur ne « fabrique » pas du froid : il **déplace de la chaleur** de la pièce vers l'extérieur,
grâce à un compresseur. Son efficacité se mesure par le **COP** (ou EER) :

```
COP = chaleur retirée de la pièce (W) / puissance électrique consommée (W)
```

Un split inverter récent a un COP d'environ 3 aux conditions normales (35 °C dehors) : 1 kW électrique
retire ≈ 3 kW de chaleur. Le COP **baisse** quand il fait plus chaud dehors et quand on produit du froid
plus froid (pour fabriquer de la glace, il faut un évaporateur sous 0 °C : le COP baisse nettement).

### Les trois leviers du projet

1. **Priorité au solaire.** Les panneaux alimentent la clim en premier ; le réseau ne fournit que ce qui
   manque. Comme la clim tourne surtout quand le soleil brille, une grande part de son énergie peut venir
   des panneaux, **sans grosse batterie**.
2. **Pré-refroidissement.** Pendant le pic solaire (≈ 12 h-15 h), on refroidit la pièce un peu plus que
   nécessaire (par ex. 23 °C au lieu de 25 °C). Les murs, le sol et les meubles « stockent » ce froid et
   la pièce se réchauffe lentement le soir : la clim démarre plus tard.
3. **Stockage de froid sous forme de glace.** Le surplus solaire sert à fabriquer de la glace. Le soir,
   on fait circuler de l'eau glacée dans un échangeur de la pièce : la glace fond et absorbe la chaleur,
   sans compresseur. Faire fondre 1 kg de glace absorbe **334 kJ ≈ 93 Wh** de chaleur (chaleur latente de
   fusion), soit 80 fois plus que réchauffer 1 kg d'eau de 1 °C.

### Ce qu'il faut savoir dès le départ (bilan honnête)

- Fabriquer de la glace **coûte plus d'électricité** que refroidir directement la pièce (le COP est plus
  bas sous 0 °C, et le réservoir perd du froid). Sur la maquette, la consommation totale augmente
  d'environ 45 % (estimation, `docs/calculs.md`), mais cette énergie supplémentaire vient du soleil.
  **Le stockage de glace n'est intéressant que s'il remplace des kWh achetés au réseau le soir.**
- Le pré-refroidissement est le levier le **moins cher** (rien à acheter) ; le stockage de glace est le
  plus démonstratif, mais à l'échelle d'une vraie pièce il demande un groupe froid dédié (phase 4).
- Les mesures doivent donc toujours être **comparées à des journées de référence** (clim classique sur le
  réseau), à température extérieure comparable.

### Maquette (phases 1 et 2) : une clim en miniature, sans toucher au fluide frigorigène

Le « climatiseur » de la maquette est une **glacière à compresseur 12 V** du commerce (circuit
frigorifique fermé en usine, compresseur à vitesse variable de type Secop BD35F ou équivalent). Elle joue
à la fois le rôle de **groupe froid** et de **réservoir de froid** :

- elle contient un bac de **liquide caloporteur** (eau + ≈ 25 % de monopropylène glycol alimentaire, qui
  ne gèle pas avant ≈ −10 °C) et **4 bouteilles d'eau** (≈ 1,5 kg) qui, elles, gèlent à 0 °C ;
- une petite **pompe** fait circuler le liquide froid jusqu'à un **radiateur + ventilateur** placé dans
  la **pièce maquette** (boîte isolée de ≈ 96 L, avec une charge thermique simulée par une résistance) ;
- le jour, le compresseur tourne au solaire : il refroidit la pièce **et** fait geler les bouteilles ;
- le soir, le compresseur est arrêté : la pompe continue de refroidir la pièce avec le froid de la glace.

### Schéma bloc de la maquette

```
                    ┌──────────────── ÉNERGIE ────────────────┐
 2 panneaux 100 W ─►│ MPPT ─► batterie tampon LiFePO4 12,8 V  │
                    │              │ (bus 12 V)               │──► glacière à compresseur (groupe froid)
 Réseau 230 V ─────►│ relais ─► alim. 12 V ─► diode ─┘        │──► pompe ─► radiateur + ventilateur (pièce)
  (appoint)         └──────────────────────────────────────────┘──► ESP32 + capteurs
                               ▲ 3 × INA226, PZEM-004T
                               │
 Capteurs : SHT31 (pièce, extérieur), DS18B20 (bac, aller, retour, batterie, boîtier)
                               │
                            ESP32 ── décide : compresseur, pompe, ventilateur, réseau autorisé
                               │
                   Écran OLED, page web (téléphone), journal CSV
```

### Pièce réelle (phase 3)

```
 Panneaux ≈ 1,8 kWc ─► onduleur hybride 3 kW (MPPT intégré, priorité solaire) ─► climatiseur split inverter
 Réseau 230 V ───────► entrée « réseau » de l'onduleur (appoint)       │
 Petite batterie LiFePO4 (tampon, ou aucune si l'onduleur le permet) ──┘
 ESP32 : 2 × PZEM-004T (clim, réseau acheté), SHT31 (pièce, extérieur), LED infrarouge (consigne de la clim)
```

L'ESP32 ne coupe **jamais** la clim de force et ne touche pas à son électronique : il change seulement la
**consigne** par la télécommande infrarouge (pré-refroidissement à midi, consigne normale le soir). Si
l'ESP32 tombe en panne, la clim continue avec sa dernière consigne.

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| « Climatiseur » de la maquette | Module Peltier ; mini-climatiseur 230 V ; compresseur nu à faire installer ; **glacière à compresseur 12 V du commerce** | **Glacière à compresseur** | Vrai cycle frigorifique à compresseur à vitesse variable (comme un inverter), circuit **fermé en usine** (aucun fluide à manipuler), descend sous 0 °C pour faire de la glace, fonctionne en 12 V |
| Stockage de froid | Bouteilles de glace déplacées à la main ; **glace encapsulée (bouteilles) dans un bac de liquide glycolé** ; matériau à changement de phase du commerce | **Glace encapsulée** | Automatique, bon marché, même principe que les « nodules » des grandes installations ; la glace est la meilleure réserve de froid par kg (334 kJ/kg) |
| Échangeur dans la pièce | Air soufflé directement depuis la glacière ; **boucle d'eau + radiateur cuivre + ventilateur** | **Boucle d'eau** | Sépare la production et la restitution du froid, comme un « ventilo-convecteur » ; la glace sert le soir sans compresseur |
| Source d'énergie de la maquette | Panneau seul ; grosse batterie ; **panneaux + MPPT + petite batterie tampon + alimentation réseau en appoint** | **Hybride** | Reproduit la logique « solaire d'abord, réseau en appoint » ; la petite batterie lisse les nuages et le démarrage du compresseur |
| Mise en commun solaire / réseau | Relais inverseur ; **« OU » par diode avec alimentation réglée plus bas que la batterie** | **Diode** | Le réseau prend le relais **tout seul** dès que la batterie descend, sans coupure ; aucun contact à faire basculer sous courant |
| Coupure du réseau | Relais travail (NO) ; **relais repos (NF)** | **NF** | Sans ESP32 (panne), le réseau reste disponible : pas de blocage si la batterie se vide |
| Mesure DC | INA219 ; **INA226 + shunts 20 A / 75 mV** ; ACS712 | **INA226** | 36 V max, 16 bits, courant jusqu'à 20 A avec le shunt externe ; l'INA219 (3,2 A avec son shunt) est trop juste pour le compresseur |
| Mesure du réseau (kWh achetés) | Compteur à impulsions ; **PZEM-004T v3** ; prise wattmètre du commerce | **PZEM-004T** | Tension, courant, puissance, **kWh**, lu par l'ESP32 (UART) ; isolé du 230 V côté communication |
| Température | DHT22 ; **SHT31 (air) + DS18B20 étanches (liquide)** | **SHT31 + DS18B20** | SHT31 : ± 0,3 °C, stable ; DS18B20 : étanche, plusieurs sur un seul fil |
| Batterie tampon | Plomb 12 V ; Li-ion ; **LiFePO4 12,8 V 20 Ah** | **LiFePO4** | Supporte mieux la chaleur et le cyclage, plus sûre que le Li-ion classique ; petite (256 Wh) car la glace fait le stockage du soir |
| Pièce réelle : alimentation | Onduleur réseau (injection) ; climatiseur hybride AC/DC ; **onduleur hybride avec priorité solaire et entrée réseau** | **Onduleur hybride** | Ne renvoie rien sur le réseau de l'EDD (pas d'autorisation d'injection à demander), fonctionne avec un split inverter du commerce ; le climatiseur hybride AC/DC reste une option si le partenaire en a un |
| Pièce réelle : pilotage | Relais sur l'alimentation de la clim ; **commande infrarouge** (comme la télécommande) | **Infrarouge** | Ne modifie rien dans la clim, garde ses protections ; couper l'alimentation d'un compresseur en marche l'abîme |

### Écarté (pour ne pas reposer la question)

- **Module Peltier** : COP ≈ 0,3 à 0,6, très inférieur à un compresseur ; donnerait une image fausse
  d'une clim solaire.
- **Compresseur nu (Secop, etc.) à monter soi-même** : il faut braser, tirer au vide et charger en fluide
  frigorigène : travail **réservé à un frigoriste qualifié**. La glacière du commerce donne le même
  compresseur sans risque.
- **Ouvrir, modifier ou recharger un climatiseur** : interdit à l'équipe (rubrique 13).
- **Onduleur « réseau » (injection)** : renvoie le surplus sur le réseau, ce qui demande l'accord de
  l'EDD (**À vérifier**) ; s'arrête quand le réseau est coupé.
- **Grosse batterie pour la soirée** : chère, vieillit vite au chaud (règle courante des fabricants : durée
  de vie environ divisée par deux pour chaque 8 à 10 °C au-dessus de 25 °C pour le plomb) ; c'est ce que le
  stockage de froid veut remplacer.
- **Éthylène glycol** (antigel auto) : **toxique** ; on utilise du monopropylène glycol alimentaire.
- **Radiateur en aluminium avec des raccords en laiton ou cuivre** : corrosion galvanique ; on prend un
  radiateur cuivre/laiton.

## 6. Dimensionnement et calculs

Détail, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Résumé (toutes des **estimations**) :

| Grandeur | Valeur estimée |
|---|---|
| Pièce maquette | Intérieur 60 × 40 × 40 cm (≈ 96 L), parois XPS 50 mm |
| Coefficient de déperdition de la pièce maquette (UA) | ≈ 1,2 W/K (à mesurer en E3) |
| Charge thermique de la pièce maquette | ≈ 16 W par les parois (38 °C dehors, 25 °C dedans) + 5 W simulés + ≈ 1 W du ventilateur ≈ **22 W** |
| Constante de temps de la pièce maquette (3 L d'eau comme « murs ») | ≈ 3 h |
| Froid stocké par le pré-refroidissement (26 → 22 °C) | ≈ 14 Wh, soit ≈ 40 min de climatisation de la maquette |
| Glace + bac (1,5 kg de glace, 5 kg de liquide de −4 à +8 °C) | ≈ 139 Wh (glace) + 65 Wh (liquide) ≈ **204 Wh de froid utilisable** |
| Besoin du soir (3 h, pertes comprises) | ≈ 113 Wh de froid : marge ≈ 1,8 |
| Froid à produire le jour (8 h : pièce + glace + bac + pertes) | ≈ 530 Wh, soit ≈ 66 W de froid en moyenne |
| Cas défavorable : compresseur arrêté dès 16 h (5 h sur la glace) | besoin ≈ 188 Wh pour 204 Wh disponibles : marge ≈ 1,1 seulement |
| COP de la glacière à compresseur (bac à −4 °C, 38 °C dehors) | ≈ 1,2 à 1,5 (à mesurer en E2) |
| Puissance moyenne du compresseur le jour | ≈ 45 à 55 W : il tourne presque en continu (**limite de la maquette**) |
| Consommation électrique de la maquette | ≈ 480 Wh/jour (compresseur ≈ 400 Wh) |
| Production des 2 panneaux de 100 W | ≈ 825 Wh/jour de soleil (≈ 600 Wh par temps poussiéreux) |
| Référence (réseau seul, sans glace) | ≈ 330 Wh DC/jour, ≈ 0,38 kWh achetés au réseau/jour |
| Surcoût énergétique de la glace | ≈ + 45 % d'énergie totale, mais fournie par le soleil |
| Pièce réelle : charge de climatisation (12 m², 2 occupants) | ≈ 1,6 kW de froid au plus chaud à un étage intermédiaire → split **9 000 BTU/h** (≈ 2,6 kW) ; ≈ 2,75 kW au dernier étage (toit au soleil) → split **12 000 BTU/h** (≈ 3,5 kW) |
| Pièce réelle : consommation de la clim (cas du dernier étage) | ≈ 7 kWh/jour (≈ 0,6 kW en moyenne sur 12 h, à mesurer en R1) |
| Pièce réelle : panneaux | ≈ 1,8 kWc (4 × 450 W), ≈ 7,4 kWh/jour de soleil |
| Pièce réelle : part solaire attendue | ≈ 50 à 70 % (estimation, dépend de la batterie et des horaires) |
| Pièce réelle : glace pour 3 h de soirée (phase 4) | ≈ 65 kg de glace, groupe froid ≈ 1,4 kW de froid : **hors de portée d'un congélateur** |

## 7. Matériel (nomenclature)

Nomenclature complète (référence, caractéristiques, rôle, prix, statut, matériel refusé) :
[`docs/materiel.md`](docs/materiel.md). Résumé pour la **maquette** :

| Groupe | Contenu principal | Prix estimé |
|---|---|---|
| Énergie | 2 panneaux 100 W, régulateur MPPT 100/20, batterie LiFePO4 12,8 V 20 Ah, alimentation Mean Well 12 V 150 W, diode Schottky 30 A, convertisseur 5 V | ≈ 366 USD ≈ 65 000 FDJ |
| Froid | Glacière à compresseur 12 V 30-40 L, bac, glycol alimentaire, pompe 12 V, radiateur cuivre 120 mm + ventilateur, tuyaux isolés | ≈ 376 USD ≈ 66 800 FDJ |
| Pièce maquette | Panneaux XPS 50 mm, colle sans solvant, ruban alu, résistance 10 Ω 50 W, fusible thermique, alimentation 12 V de la charge simulée | ≈ 55 USD ≈ 9 800 FDJ |
| Électronique et mesure | ESP32 (×2), 3 × INA226 + shunts, PZEM-004T v3, 2 × SHT31, 5 × DS18B20, DS3231, OLED, modules MOSFET, relais, débitmètre (option), LED infrarouge | ≈ 121 USD ≈ 21 500 FDJ |
| Protections, câbles, boîtier | Fusibles, coupe-batterie, disjoncteur DC, câbles + MC4, prise avec différentiel 30 mA, boîtier IP65, vernis | ≈ 122 USD ≈ 21 700 FDJ |
| Impression 3D | ≈ 1 kg de PETG | ≈ 25 USD ≈ 4 400 FDJ |
| **Total estimé** | | **≈ 1 065 USD ≈ 189 300 FDJ** |
| **Avec 15 % d'imprévus** | | **≈ 1 225 USD ≈ 217 700 FDJ** |
| Budget réel | | **À compléter** (factures) |

Prix en ligne courants convertis à 1 USD ≈ 177,7 FDJ, **port et douane non compris**. La glacière à
compresseur est le poste le plus cher et le plus incertain (≈ 200 à 450 USD selon la marque).

**Statut de tout le matériel : À commander.** Matériel déjà disponible au fablab (panneaux, multimètre,
imprimante 3D…) : **À compléter**.

**Outillage nécessaire :** multimètre (calibre 10 A DC), pince ampèremétrique si possible, prise
wattmètre du commerce (référence pour étalonner le PZEM), thermomètre de référence, balance de cuisine
(1 g), fer à souder, pince à sertir MC4 et cosses, cutter à lame longue et règle métallique (XPS),
imprimante 3D (PETG). Disponibilité au fablab : **À compléter**.

## 8. Alimentation et câblage

### Bus 12 V de la maquette

```
Panneaux 2 × 100 W (en parallèle) ─► disjoncteur DC 16 A ─► MPPT 100/20 ─► shunt INA226 n°1 ─┐
                                                                                            │
Batterie LiFePO4 12,8 V 20 Ah ─► fusible 30 A (au plus près de la borne) ─► coupe-batterie ─┤
                                                                                            ├─► BUS 12 V ─► shunt INA226 n°3 ─► répartiteur à fusibles
Prise 230 V (différentiel 30 mA) ─► PZEM-004T ─► fusible 2 A ─► relais NF ─► alim. Mean Well │
                                       12 V réglée à ≈ 13,3 V ─► shunt INA226 n°2 ─► diode ──┘

Répartiteur : glacière (fusible 10 A) · pompe (3 A) · ventilateur (2 A) · convertisseur 5 V → ESP32 (2 A)
```

**Comment le réseau prend le relais tout seul :** la batterie LiFePO4 tient le bus vers 13,3 à 13,6 V
quand elle est chargée. L'alimentation réseau est réglée à ≈ 13,3 V ; après la diode (≈ 0,45 V de chute)
elle présente ≈ 12,85 V. Tant que la batterie est au-dessus, la diode est bloquée et **le réseau ne
fournit rien**. Quand la batterie se vide (tension au repos ≈ 12,8-12,9 V, soit ≈ 10 % de charge pour une
LiFePO4 : estimation, courbe à relever en E7), le réseau fournit le courant, sans coupure. La diode
empêche le réseau de recharger la batterie au-delà de cette tension (un faible courant passe quand elle
est presque vide).

> **Attention (correction du 19/12/2026) :** la tension d'une LiFePO4 est très plate. 12,4 V correspond
> à une batterie **presque vide** (≈ 3,1 V par élément, proche de la coupure du BMS), et non à 10 %.
> Un réglage à 12,9 V aurait fait prendre le relais au réseau trop tard. Le réglage de 13,3 V est un
> point de départ (estimation) : on le fixe en E7 en relevant la tension réelle de la batterie sous charge.

L'ESP32 peut en plus **interdire le réseau** en ouvrant le relais (relais **NF** : sans ESP32, le réseau
reste autorisé).

**Règles :**

- **Masse commune** : le − de la batterie, du MPPT, de l'alimentation réseau, des shunts et le GND de
  l'ESP32 se rejoignent en **un seul point** (barrette de masse dans le boîtier).
- Les shunts sont **côté −** ou côté + selon le montage choisi pour les INA226 ; les INA226 mesurent la
  tension du bus jusqu'à 36 V (le bus ne dépasse pas ≈ 14,6 V).
- Ordre de branchement du MPPT : **batterie d'abord, panneaux ensuite** ; débranchement dans l'ordre
  inverse (règle des fabricants de régulateurs).
- Câbles : 6 mm² entre batterie, fusible et bus ; 4 mm² solaire (UV) + MC4 pour les panneaux ; 2,5 mm²
  pour la glacière ; 1,5 mm² pour la pompe et le ventilateur.
- Partie 230 V (PZEM, relais, entrée de l'alimentation) dans un **compartiment fermé**, vérifiée par un
  encadrant avant la première mise sous tension.

### Commande des charges

| Charge | Commande | État au démarrage de l'ESP32 |
|---|---|---|
| Glacière (≈ 4-6 A) | Module MOSFET 15 A sur le − (ou relais auto 30 A piloté par transistor) | **Arrêtée** (résistance 10 kΩ grille → GND) |
| Pompe 12 V | Module MOSFET, MLI possible | Arrêtée |
| Ventilateur 12 V | Module MOSFET, MLI | Arrêté |
| Résistance de charge simulée (alim. séparée) | Module MOSFET, MLI à 1 kHz | Arrêtée ; fusible thermique 72 °C sur le dissipateur |
| Relais « réseau interdit » (NF) | Module relais optocouplé | **Réseau autorisé** (relais au repos) |

### Tableau des broches (ESP32 DevKit V1, maquette)

| Broche | Branché sur | Remarque |
|---|---|---|
| GPIO 21 / 22 | SDA / SCL (I²C) | INA226 n°1 solaire (0x40), n°2 réseau (0x41), n°3 charges (0x42) ; SHT31 pièce (0x44), extérieur (0x45) ; DS3231 (0x68) ; OLED (0x3C) |
| GPIO 4 | Bus 1-Wire des DS18B20 | Bac, aller, retour, batterie, boîtier ; résistance 4,7 kΩ vers 3,3 V |
| GPIO 16 / 17 | RX2 / TX2 vers PZEM-004T | Côté TTL du PZEM alimenté en 5 V ; sa sortie TX (niveau 5 V) vers GPIO 16 passe par un pont diviseur ou un adaptateur de niveau (entrée de l'ESP32 limitée à 3,3 V) ; à vérifier en E1 |
| GPIO 25 | MOSFET de la glacière | 10 kΩ vers GND |
| GPIO 26 | Relais « réseau interdit » | Relais NF |
| GPIO 27 | MOSFET de la pompe | MLI |
| GPIO 14 | MOSFET du ventilateur | MLI (la broche bouge brièvement au démarrage : sans danger pour un ventilateur) |
| GPIO 33 | MOSFET de la résistance de charge | MLI |
| GPIO 34 | Débitmètre YF-S401 (option) | Entrée seule ; pont 10 kΩ / 20 kΩ (5 V → 3,3 V) |
| GPIO 32 | Bouton (acquitter, changer d'écran) | `INPUT_PULLUP` |
| GPIO 23 | Buzzer | Par un transistor |
| GPIO 13 | LED infrarouge (phase 3) | Par un transistor, résistance série |

On évite les broches de démarrage (0, 2, 5, 12, 15). Les sorties de puissance sont à l'arrêt tant que
l'ESP32 n'a pas démarré.

### Pièce réelle (phase 3)

Installation faite par un **électricien qualifié** (et le climatiseur posé par un **frigoriste
qualifié**), avec : sectionneur DC et parafoudre DC côté panneaux, fusibles de chaîne si plus de 2
chaînes en parallèle, fusible ou disjoncteur DC au plus près de la batterie, disjoncteur + différentiel
30 mA en sortie de l'onduleur, **inverseur manuel « réseau direct / onduleur »** pour pouvoir remettre la
clim sur le réseau à tout moment, mise à la terre selon la notice de l'onduleur (régime de neutre à
valider par l'électricien). Les deux PZEM-004T (tores 100 A) mesurent la ligne de la clim et l'arrivée
réseau de l'onduleur ; leur partie 230 V est dans un boîtier fermé.

## 9. Fabrication et mécanique

Procédure complète, réglages et contrôles : [`docs/fabrication.md`](docs/fabrication.md). Résumé :

1. **Pièce maquette** en XPS 50 mm (intérieur 60 × 40 × 40 cm), collée avec une colle **sans solvant**
   (les solvants dissolvent le polystyrène), joints au ruban aluminium, couvercle avec joint mousse,
   passages de tuyaux et de câbles étanchés. 3 L d'eau en bouteilles à l'intérieur comme « masse des
   murs ». Résistance de charge sur un petit dissipateur, avec fusible thermique.
2. **Réservoir de froid** : bac étanche dans la glacière, liquide à ≈ 25 % de glycol alimentaire,
   4 bouteilles PET de 0,5 L remplies à 75 % (la glace prend ≈ 9 % de volume en plus), aspiration de la
   pompe au centre du bac.
3. **Boucle d'eau** : pompe → radiateur cuivre 120 mm + ventilateur (dans la pièce) → retour au bac ;
   tuyaux isolés (mousse), point haut pour purger l'air, essai d'étanchéité avant de brancher
   l'électronique ; bac de condensats sous le radiateur.
4. **Pièces imprimées en PETG** : support du radiateur et du ventilateur, supports des capteurs,
   passe-câbles, support des bouteilles dans le bac ; abri ventilé du capteur extérieur (de préférence en
   **ASA blanc**, plus résistant aux UV).
5. **Boîtier électrique** IP65 à l'ombre : MPPT, fusibles, diode sur dissipateur, ESP32, compartiment
   230 V fermé ; presse-étoupes en bas, cartes vernies.
6. **Panneaux** orientés plein sud, inclinés de 10 à 15° (latitude ≈ 11,6° N), solidement fixés (vent).
   La glacière et la pièce maquette sont **à l'ombre**, glacière ventilée (condenseur dégagé).

> **Statut :** rien n'est fabriqué. Les photos de chaque étape iront dans `docs/photos/`.

## 10. Programme

Le programme de la **maquette** est **écrit** (25/12/2026) dans [`firmware/clim_maquette/`](firmware/clim_maquette/). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 1 210 508 octets (92 %), simulation 1 145 512 octets (87 %) ; tests de la logique réussis.
Il n'a **jamais tourné sur une vraie carte ni avec de vrais capteurs** : les seuils restent des estimations jusqu'aux essais.
Le programme de la **pièce réelle** (phase 3, `clim_piece`) n'est pas écrit : il dépend de la marque du climatiseur (protocole infrarouge).

### Ce qu'il fait

| Tâche | Période | Rôle |
|---|---|---|
| Mesure électrique | 1 s | 3 × INA226, PZEM-004T, charge de la batterie (comptage des ampères-heures) |
| Pilotage | 1 s | Machine à états, compresseur, pompe, réseau, charge simulée, alarmes |
| Températures | 10 s | 2 × SHT31, 5 × DS18B20 (une lecture ratée est tolérée pendant 45 s) |
| Journal | 2 min | Ligne CSV dans la mémoire de l'ESP32, 12 derniers jours gardés |
| Bilan du jour | à minuit | Part solaire, kWh achetés, degrés-heures, confort, glace estimée ; jamais effacé |
| Page web / écran | en continu / 2 s | Téléphone et OLED |

### Machine à états du froid

```
 NUIT (21 h-8 h) : tout arrêté sauf l'ESP32
   │ soleil (P > 40 W ou batterie > 60 %)          │ 10 h et toujours pas de soleil
   ▼                                               ▼
 CHARGE_SOLAIRE : bac de −4 à −2 °C, pièce à 25 °C ─────► RESTITUTION : pièce à 26 °C avec la glace ;
   │ ▲  (16 h, ou 30 min sans soleil : P < 20 W            compresseur seulement avec le soleil qui
   ▼ │   et batterie < 50 %)                               reste, et jamais après 18 h
 PRE_REFROIDISSEMENT : pièce à 23 °C                       │ pièce > 28 °C et bac > 10 °C
 (12 h-15 h, soleil fort : P > 80 W                        ▼
  ou batterie > 80 %)                              APPOINT_RESEAU : réseau autorisé, bac de +4 à +6 °C (pas de glace)

 Le soleil revient 5 min avant 16 h : retour en CHARGE_SOLAIRE.
 REFERENCE (choisi sur la page) : thermostat à 25 °C de 9 h à 21 h, bac de +4 à +6 °C.
 DEFAUT (capteur absent, boîtier > 60 °C, batterie > 50 °C, heure pas réglée) : froid arrêté, réseau autorisé.
   Sortie automatique quand la cause a disparu depuis 5 min.
```

Règles fixes :

- **Jamais de glace avec le réseau** : dans les modes solaires, le relais interdit le réseau tant que le compresseur tourne.
- **Batterie faible** (< 15 % ou < 12,7 V) : le compresseur s'arrête **d'abord**, puis le réseau est autorisé. Reprise au-dessus de 30 %.
- **Relais collé** : si l'INA226 n°2 voit du courant alors que le réseau est interdit, la fabrication de glace s'arrête et une alarme s'affiche.
- **Compresseur** : 5 min d'arrêt minimum, toujours ; 5 min de marche minimum, sauf défaut, batterie faible ou changement de mode.

**Indicateurs calculés chaque jour :**

```
Part solaire = 1 − E_réseau,DC / E_charges          (E_réseau,DC : INA226 n°2 ; E_charges : INA226 n°3)
kWh achetés  = E_PZEM (côté 230 V, pertes de l'alimentation comprises)
Degrés-heures = Σ max(0 ; T_ext − 25 °C) × durée     (pour comparer des journées de températures différentes)
Économie (FDJ) = (kWh achetés en référence − kWh achetés) × 0,28 USD × 177,7 FDJ/USD ≈ ΔkWh × 49,8 FDJ
```

La part solaire n'est juste que si la batterie a le même état de charge au début et à la fin de la
journée : le programme note l'écart et le corrige (énergie de la batterie comptée à part).

### Fichiers

```
firmware/clim_maquette/
  clim_maquette.ino      tâches, sorties, alarmes, page web, clavier
  froid.h                machine à états, seuils de température     (logique pure, testée)
  energie.h              batterie, glace estimée, lecture du PZEM   (logique pure, testée)
  indicateurs.h          bilan du jour                              (logique pure, testée)
  simulation.h           maquette imaginaire                        (logique pure, testée)
  materiel.h             broches et capteurs
  journal.h              fichiers CSV
  page.h                 page du téléphone
  securite.h             mots de passe (copie de celle de U-10)
  config.exemple.h       modèle de réglages (publié) ; config.h, le vrai, n'est jamais publié
tests/
  test_clim.cpp          tous les tests de la logique
```

### Mise en route

1. Arduino IDE : carte **esp32 d'Espressif**, bibliothèques `OneWire`, `DallasTemperature`, `Adafruit SSD1306`, `Adafruit GFX Library`.
   INA226, SHT31, DS3231 et PZEM-004T sont lus directement, sans bibliothèque.
2. Copier `config.exemple.h` en `config.h` et changer les **deux mots de passe**.
3. Laisser `MODE_SIMULATION true` : un ESP32 seul suffit, une journée dure 24 min, aucune sortie n'est commandée.
   Se connecter au Wi-Fi « Clim-solaire », ouvrir `http://192.168.4.1`. Au Moniteur série : `n` nuages, `d` capteur débranché,
   `r` relais collé, `+` vitesse.
4. Avec la maquette : `MODE_SIMULATION false`, régler l'heure depuis la page, puis `l` et `p` pour dire quelle sonde est où.

### Limites connues

- **Le programme ne peut pas couper la charge solaire** : aucune sortie ne commande le MPPT ni les panneaux. Au-dessus de 45 °C sur la
  batterie, il alerte seulement ; il faut ouvrir le disjoncteur des panneaux à la main.
- **La glace affichée est une estimation** (COP supposé de 1,3) : la vraie masse se pèse en E5. Remplacer le COP et les UA de `energie.h` après E2 et E3.
- **La charge de la batterie est inconnue au premier démarrage** (50 % supposés) : elle devient juste après une charge complète.
- La journée va de minuit à minuit ; pour E4, choisir « Journée de référence » la veille au soir.

### Tests de la logique

Les tests sont exécutés **par le compilateur** (`static_assert`) : un test raté empêche la compilation (≈ 2 min). Ils simulent aussi deux
journées, seconde par seconde, et vérifient à chaque seconde que la glace n'est jamais fabriquée avec le réseau et que le compresseur
ne fait pas de court-cycle. Résultats du **modèle** (pas des mesures) : au soleil, ≈ 1,5 kg de glace, ≈ 480 Wh, 0 Wh du réseau ; temps gris,
pas de glace et ≈ 120 Wh fournis par le réseau sur ≈ 325 Wh. Commande dans l'en-tête de `tests/test_clim.cpp`.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. Chaque étape n'est finie que lorsque son essai passe.

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Dossier de conception (ce rapport), avis des encadrants | Dossier relu par les encadrants | 1-2 semaines | — |
| 1 | Simulation Wokwi : machine à états, anti-court-cycle, indicateurs, journée accélérée | **E0** réussi | 2 semaines | 0 |
| 2 | Mesures seules sur table : 3 INA226, PZEM, SHT31, DS18B20, étalonnés | **E1** réussi | 1-2 semaines | matériel reçu |
| 3 | Chaîne d'énergie : panneaux + MPPT + batterie + alimentation réseau + diode, avec une charge résistive | **E7** réussi (bascule sans coupure) | 2 semaines | 2 |
| 4 | Glacière à compresseur seule : consommation, descente en température, redémarrage après coupure | **E2** réussi | 1 semaine | 2 |
| 5 | Pièce maquette fabriquée, coefficient UA mesuré | **E3** réussi | 2 semaines | 0 |
| 6 | Boucle d'eau + régulation de la pièce sur le réseau seul : **journées de référence** | **E4** (au moins 3 journées de référence) | 2 semaines | 4, 5 |
| 7 | Stockage de glace : charge au solaire, puis restitution le soir | **E5** et **E6** réussis | 2-3 semaines | 3, 6 |
| 8 | Pilotage complet automatique + page web + bilans ; journées comparées aux références | **E8** réussi | 3 semaines | 7 |
| 9 | Endurance au soleil et tenue à la chaleur | **E9** (7 jours) et **E10** | 2-3 semaines | 8 |
| 10 | Pièce réelle avec un partenaire : référence, puis solaire + pilotage infrarouge + pré-refroidissement | **R1** à **R5** | ≈ 8-10 semaines (dont 7 jours de référence et 30 jours de mesures) | 8, partenaire, électricien et frigoriste |
| 11 | Option : stockage de glace à l'échelle de la pièce | Étude chiffrée validée par les encadrants avant tout achat | À compléter | 10 |

Durée totale estimée de la maquette : ≈ 18 à 22 semaines (la simulation et la pièce maquette peuvent se
faire pendant l'attente du matériel). **Dates des jalons : À compléter** (calendrier universitaire, délais
de livraison, disponibilité d'un partenaire pour la phase 3).

## 12. Essais

Fiches à remplir : [`docs/essais.md`](docs/essais.md). Le protocole est **écrit avant les essais**, comme
le demande le dossier de présentation.

| N° | Essai | Méthode (résumé) | Critère de réussite | Statut |
|---|---|---|---|---|
| E0 | Simulation Wokwi | Journée accélérée : soleil, nuage, soir, glace épuisée, capteur débranché | Toutes les transitions correctes ; jamais 2 démarrages du compresseur à moins de 5 min | À faire |
| E1 | Étalonnage des mesures | INA226 / multimètre ; PZEM / prise wattmètre ; capteurs de température dans un même bain | DC ± 3 %, réseau ± 2 %, températures ± 0,3 °C après correction | À faire |
| E2 | Glacière seule | Bac plein, 24 h de mesure ; coupure et retour de l'alimentation | Redémarre seule ; puissance, temps de descente et COP estimé notés | À faire |
| E3 | Pièce maquette | Chauffage connu, régime établi ; puis refroidissement libre | UA mesuré (attendu ≈ 1,2 W/K ± 30 %) ; constante de temps notée | À faire |
| E4 | Journées de référence | Réseau seul, thermostat 25 °C, 9 h-21 h | ≥ 3 journées complètes ; kWh achetés et degrés-heures notés | À faire |
| E5 | Charge de glace au solaire | Journée de soleil, réseau interdit ; bouteilles vérifiées et pesées à 16 h | ≥ 1,5 kg de glace ; 0 Wh du réseau pendant la charge | À faire |
| E6 | Restitution du soir | Compresseur arrêté à 18 h, pièce régulée par la glace | Pièce ≤ 27 °C pendant ≥ 3 h | À faire |
| E7 | Priorité solaire et bascule | Panneaux masqués, batterie qui se vide ; panneaux découverts | Réseau pris sans redémarrage de l'ESP32 ; réseau rendu dès que la batterie remonte | À faire |
| E8 | Journée complète automatique | 3 journées au moins, comparées à E4 | X3, X4, X7, X8 atteints | À faire |
| E9 | Endurance | 7 jours au soleil, sans intervention | Aucune panne ; bilans complets ; aucune fuite | À faire |
| E10 | Chaleur et sécurité | Températures du boîtier, de la batterie, de la diode, de la résistance | Boîtier ≤ 60 °C ; batterie ≤ 45 °C en charge ; fusible thermique jamais atteint | À faire |
| R1 | Pièce réelle : référence | 7 jours, clim sur le réseau seul, consigne habituelle | kWh/jour, degrés-heures et températures enregistrés | À faire (phase 3) |
| R2 | Commande infrarouge | Consigne envoyée par l'ESP32, vérifiée sur l'écran de la clim | 20 commandes sur 20 reçues | À faire (phase 3) |
| R3 | Onduleur hybride, priorité solaire | 3 jours : puissances clim, réseau, solaire | Réseau ≈ 0 W quand le solaire suffit ; bascule sans arrêt de la clim | À faire (phase 3) |
| R4 | Pré-refroidissement | Consigne 23 °C de 12 h à 15 h, puis 25-26 °C | Démarrage du compresseur retardé le soir ; confort respecté | À faire (phase 3) |
| R5 | Bilan 30 jours | Comparaison avec R1 | Part solaire, kWh achetés, économie en FDJ publiés | À faire (phase 3) |

## 13. Sécurité

Ce projet est classé **à risque** : il touche au **fluide frigorigène** (point de vigilance du dossier),
au **230 V**, à une **batterie LiFePO4** et, en phase 3, à une installation solaire de forte puissance.
Règles à respecter :

### Fluide frigorigène (point de vigilance du dossier)

- **L'équipe ne manipule jamais le fluide frigorigène** : pas d'ouverture, de brasage, de tirage au vide,
  de recharge ni de démontage d'un circuit frigorifique, ni sur la glacière, ni sur un climatiseur.
- La pose, la mise en service et tout dépannage du climatiseur de la phase 3 sont faits par un
  **frigoriste qualifié** (attestation de capacité pour les fluides frigorigènes : **À compléter** avec
  le partenaire). Les fluides courants : R32 (légèrement inflammable, classe A2L) et R410A (haute
  pression) ; une fuite dans une petite pièce fermée est dangereuse.
- **Noter le fluide** inscrit sur la plaque de la glacière et du climatiseur (photo dans `docs/photos/`).
  Les petites glacières à compresseur contiennent quelques dizaines de grammes de R134a (ininflammable)
  ou de **R600a (isobutane, très inflammable)** : à vérifier avant l'achat, la plaque fait foi. Dans tous
  les cas : pas de flamme, d'étincelle ni de meuleuse près du circuit ; glacière dans un local **aéré**,
  jamais dans une petite pièce fermée.
- **En cas de fuite** (sifflement, trace d'huile sur un tube, glacière qui ne refroidit plus, odeur) :
  arrêter l'appareil, le débrancher sans l'ouvrir, **aérer**, s'éloigner, prévenir un encadrant puis un
  frigoriste. Le fluide liquide qui s'échappe provoque des **brûlures par le froid** ; en grande quantité
  il chasse l'oxygène.
- **Jamais de rejet à l'air libre** : les fluides sont de puissants gaz à effet de serre (R134a ≈ 1 430,
  R32 ≈ 675, R410A ≈ 2 090 fois le CO₂). Fin de vie de la glacière ou du climatiseur : récupération du
  fluide par un frigoriste. Obligation locale d'attestation : **À compléter**.
- Phase 3 : la quantité de fluide de la clim doit rester compatible avec le volume de la pièce (règle de
  charge maximale des normes de sécurité, notamment pour le R32) : le frigoriste le vérifie.
- La glacière est utilisée **telle qu'elle est vendue** : on ne perce pas ses parois (risque de percer
  un tube du circuit, souvent noyé dans l'isolant). Les tuyaux passent par le couvercle ou par un joint.

### 230 V

- La seule partie en 230 V de la maquette (prise, PZEM, relais, entrée de l'alimentation) est dans un
  **compartiment fermé**, câblée hors tension, **vérifiée par un encadrant avant la première mise sous
  tension**, branchée sur une prise protégée par un **différentiel 30 mA**.
- Jamais de travail sous tension : débrancher la prise, vérifier l'absence de tension.
- Phase 3 : tout le câblage 230 V et DC de l'onduleur est fait par un **électricien qualifié** ;
  l'équipe ne fait que les mesures, en présence d'un encadrant.

### Panneaux et courant continu

- Maquette : 2 panneaux 12 V en parallèle (≈ 22 V à vide) : très basse tension, mais forts courants.
- Phase 3 : les chaînes de panneaux peuvent dépasser 100 V continu : **dangereux**, et un arc en courant
  continu ne s'éteint pas tout seul. Sectionneur DC, ne jamais débrancher un MC4 en charge, **couvrir
  les panneaux** avant toute intervention.

### Batterie LiFePO4

- Un court-circuit fait passer des centaines d'ampères (câbles qui fondent, brûlures). **Fusible au plus
  près de la borne +**, coupe-batterie, outils isolés, bornes protégées.
- Batterie avec **BMS**, à l'ombre et ventilée, jamais chargée au-dessus de ≈ 45 °C (limite courante des
  fabricants, à vérifier sur la fiche). Le programme **alerte** au-delà, mais il ne peut pas arrêter la charge :
  ouvrir le disjoncteur des panneaux.

### Eau, glycol et condensats

- Liquide caloporteur : **monopropylène glycol alimentaire** (pas d'éthylène glycol, toxique), étiqueté,
  hors de portée ; rincer à l'eau en cas de contact avec les yeux.
- Électronique **au-dessus** de la boucle d'eau, bac sous le radiateur (condensats), essai d'étanchéité
  de la boucle **avant** de brancher l'électronique.

### Chaleur

- La résistance de charge simulée chauffe : montée sur dissipateur, **fusible thermique 72 °C**,
  puissance limitée à ≈ 14 W.
- La glacière rejette sa chaleur par le condenseur : ne pas obstruer ses grilles (surchauffe).
- Travail en extérieur aux heures fraîches si possible, eau à boire ; panneaux et pièces métalliques au
  soleil à 60-70 °C : gants.

## 14. Coût, énergie et impact

### Coût de fabrication

- Maquette : ≈ 1 065 USD ≈ 189 300 FDJ (≈ 1 225 USD ≈ 217 700 FDJ avec imprévus), rubrique 7.
- Pièce réelle (hors climatiseur et hors pose) : ≈ 1 940 USD ≈ 344 700 FDJ (détail dans
  `docs/materiel.md`). Coûts réels : **À compléter**.

### Coût d'utilisation (maquette)

- Référence (réseau seul) : ≈ 0,38 kWh achetés par jour, soit ≈ 19 FDJ/jour.
- Système solaire : ≈ 0 à 0,05 kWh achetés par jour de soleil (objectif X8 : − 70 % au moins).
- La maquette ne sert pas à économiser de l'argent : elle sert à **valider la méthode et les
  mesures** à petite échelle, sans risque.

### Pièce réelle (estimations, à remplacer par les mesures R1 et R5)

| Grandeur | Valeur estimée |
|---|---|
| Consommation de la clim (12 m², 12 h/jour) | ≈ 7 kWh/jour, ≈ 1 750 kWh/an (250 jours équivalents) |
| Coût sur le réseau | ≈ 490 USD/an ≈ 87 100 FDJ/an |
| Part solaire | ≈ 60 % (50 à 70 %) |
| Économie brute | ≈ 1 050 kWh/an ≈ 294 USD/an ≈ 52 200 FDJ/an |
| Consommation à vide de l'onduleur (≈ 40 W la nuit si laissé allumé) | ≈ 120 kWh/an ≈ 34 USD/an à retrancher |
| **Économie nette** | **≈ 260 USD/an ≈ 46 200 FDJ/an** |
| Investissement (panneaux, onduleur, batterie 2,5 kWh, protections) | ≈ 1 940 USD |
| Temps de retour | ≈ 7 à 8 ans ; ≈ 5 à 7 ans sans batterie si l'onduleur le permet |

**Point d'attention :** la batterie peut s'user avant la fin du temps de retour au chaud. C'est
pourquoi le projet mesure ce qu'on gagne **sans** batterie (ou avec une très petite), grâce au
pré-refroidissement et, plus tard, à la glace.

### À grande échelle à Djibouti

Si 1 000 foyers équipaient une clim de cette façon (estimation) : ≈ 1 050 MWh/an achetés en moins et,
surtout, ≈ 0,4 MW de moins appelés sur le réseau au moment du pic de midi (1 000 × 0,7 kW × 60 % ; 0,7 kW = hypothèse de puissance électrique de la clim l'après-midi). À
comparer aux 60 MW du parc éolien du Ghoubet. Le nombre réel de foyers climatisés et la part de la clim
dans la consommation nationale sont **À compléter** (source à trouver).

## 15. Entretien et durabilité

| Élément | Risque à Djibouti | Mesure prévue | Entretien |
|---|---|---|---|
| Panneaux | Poussière (perte de quelques % à plus de 10 %), chaleur (− 0,3 à − 0,4 %/°C) | Inclinaison 10-15°, ventilés par l'arrière | Nettoyer à l'eau douce sans abrasif, tôt le matin, toutes les 1 à 2 semaines ; comparer la production avant/après |
| Glacière / condenseur de la clim | Poussière dans le condenseur, air salin (corrosion des ailettes) | À l'ombre, grilles dégagées ; pour la clim : condenseur avec traitement anticorrosion si possible | Souffler la poussière chaque mois ; nettoyage du condenseur de la clim par le frigoriste |
| Boucle d'eau | Algues, corrosion, bulles d'air | Glycol avec inhibiteur, radiateur cuivre (pas de mélange de métaux), boucle fermée | Contrôle du niveau chaque semaine ; liquide changé tous les 2-3 ans |
| Pompe | Usure, marche à sec | Aspiration noyée au centre du bac | Écouter / vérifier le débit chaque mois ; pièce d'usure |
| Batterie LiFePO4 | Chaleur | À l'ombre, ventilée, BMS, alarme > 45 °C | Tension et température notées chaque semaine ; capacité mesurée tous les 6 mois |
| Boîtier électrique | Chaleur, sel, poussière | IP65, à l'ombre, cartes vernies, presse-étoupes en bas | Contrôle visuel mensuel (corrosion, joints) |
| Connecteurs | Corrosion saline | MC4, cosses serties, graisse diélectrique, visserie inox | Contrôle tous les 3 mois |
| Pièces imprimées | Ramollissement, UV | **PETG** (pas de PLA) ; **ASA** pour les pièces au soleil | Remplacer si déformées |
| Pièce maquette (XPS) | UV (le polystyrène jaunit et s'effrite) | À l'ombre ou recouverte de ruban aluminium | Contrôle des joints |
| Clim de la phase 3 | Filtres encrassés (sable) | — | Nettoyer les filtres tous les 15 jours en saison chaude |

## 16. Résultats et conclusion

**À compléter** après les essais. À remplir :

- Part solaire mesurée (maquette et pièce réelle) et kWh achetés, comparés aux journées de référence.
- Température de la pièce : temps passé dans la plage de confort.
- Masse de glace formée, autonomie du soir, COP mesuré de la glacière.
- Écart entre estimations (`docs/calculs.md`) et mesures, et ce qu'il nous apprend.
- Ce qui marche, ce qui ne marche pas. Améliorations possibles : glacière à plus gros compresseur,
  matériau à changement de phase vers 5-8 °C (au lieu de la glace) pour un meilleur COP, prévision
  météo pour décider la veille, stockage de glace à l'échelle de la pièce (phase 4), climatiseur hybride
  AC/DC.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 11/12/2026 | Création du dossier : rapport complet, calculs, nomenclature, fabrication et protocole d'essais, à partir de la fiche du dossier de présentation. Aucun matériel commandé, aucun essai fait, aucun programme écrit. |
| 19/12/2026 | Relu et corrigé : (1) réglage de l'alimentation réseau 12,9 V → ≈ 13,3 V (12,4 V = LiFePO4 presque vide, pas 10 %) ; (2) charge de la pièce réelle : 1,6 kW (étage intermédiaire) ou 2,75 kW (dernier étage), au lieu de « 2,3 à 2,8 kW » ; (3) marge de glace du soir ≈ 1,1 si le compresseur s'arrête dès 16 h ; (4) niveau logique du PZEM (5 V → pont diviseur) ; (5) fusible 230 V temporisé, plage de réglage de la Mean Well ; (6) sécurité du fluide frigorigène détaillée (plaque, R600a, fuite, rejet interdit) ; (7) fiches R1 à R5 avec statut ; arithmétique recalculée (valeurs inchangées sinon). |
| 25/12/2026 | Programme de la maquette écrit (`firmware/clim_maquette/`) avec ses tests. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 1 210 508 octets (92 %), simulation 1 145 512 octets (87 %) ; tests de la logique réussis. Page essayée dans un navigateur avec de fausses valeurs. Aucun essai sur carte, aucun matériel. |
| À compléter | Avis des encadrants sur le dossier (maquette, puis choix d'un partenaire pour la pièce réelle) |
| À compléter | Commande du matériel de la maquette |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt (par le coordinateur).

## 18. Références et licences

Contexte de Djibouti (sources citées dans le dossier de présentation) :

- Africa Energy Portal : prix du kWh à Djibouti (2022).
- Trésor français, fiche pays Djibouti : importations d'électricité.
- FMO et African Business : parc éolien du Ghoubet (60 MW, 2023).
- Source sur la part de la climatisation dans la consommation des ménages : **À compléter**.

Soleil et climat :

- Global Solar Atlas (Banque mondiale / Solargis) et PVGIS (Commission européenne) : irradiation du site
  (à consulter et citer avec la date).
- Normales climatiques de Djibouti (températures, humidité) : **À compléter** (source à citer).

Froid et thermique :

- Cours de thermodynamique : cycle frigorifique, COP, chaleur latente de fusion de la glace (334 kJ/kg).
- Fiche technique du compresseur de la glacière retenue (ex. : Secop BD35F, courbes de puissance
  frigorifique) et de la glacière.
- Fiche du monopropylène glycol retenu (point de congélation selon la concentration).
- Documentation publique sur le stockage de glace (Ice Energy « Ice Bear » ; glace encapsulée).

Fiches techniques : ESP32 (Espressif), INA226 (Texas Instruments), PZEM-004T v3 (Peacefair), SHT31
(Sensirion), DS18B20 et DS3231 (Analog Devices / Maxim), SSD1306, alimentation Mean Well LRS-150-12,
régulateur MPPT, batterie LiFePO4, onduleur hybride retenu (phase 3).

Logiciel : bibliothèques Arduino listées en rubrique 10 (licences à noter à l'installation ;
`IRremoteESP8266` est sous licence LGPL-2.1). OpenEnergyMonitor (GPL) peut servir d'exemple pour la
mesure d'énergie. Le futur programme reprendra la méthode de sécurité de la page web utilisée dans les
autres projets du dépôt (mots de passe dans un `config.h` non publié).
