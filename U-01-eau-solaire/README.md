# U-01 · L'eau par le soleil, de la mer et de l'air

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u01`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti).

> **Question posée :** peut-on produire de l'eau potable, à partir de la mer et même de l'air, avec la
> seule énergie du soleil ?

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
| Code | **U-01** |
| Titre | L'eau par le soleil, de la mer et de l'air |
| Catégorie | I : projets utiles pour Djibouti |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | Bonne : matériaux simples, mesures accessibles, quelques litres par jour et par module |
| Date de début | À compléter (conception du volet dessalement engagée, selon le dossier de présentation) |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 747 USD ≈ 133 000 FDJ, ≈ 859 USD ≈ 153 000 FDJ avec 15 % d'imprévus (voir rubrique 7) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Station de mesure + distillateur simple de référence | À faire |
| 2 | Distillateur multi-étages (eau de mer) | À faire |
| 3 | Captage de l'eau de l'air (dessiccant) | À faire |
| 4 | Traitement de l'eau + analyse en laboratoire | À faire |
| 5 | Campagne de mesures saisonnière, comparaison, démonstration | À faire |

## 2. Problème et contexte

**Le problème.** Djibouti dispose de très peu d'eau douce. Sur la côte, le dessalement classique consomme
beaucoup d'électricité, alors que l'électricité y est chère : en 2022, le kilowattheure coûtait environ
**28 cents de dollar** à Djibouti contre 5 cents en Éthiopie voisine (Africa Energy Portal), et le pays
importe une grande partie de son électricité. Pour soulager des nappes souterraines épuisées, l'usine de
dessalement de **Doraleh**, ouverte en 2021, produit **22 500 m³ par jour** (Union européenne, projet PEPER ;
Banque européenne d'investissement). À l'intérieur du pays, loin de la mer et des puits, certaines
localités n'ont **aucune source fiable**.

**Pour qui.** Les familles et petites communautés de la côte (eau de mer disponible, pas de réseau fiable)
et les villages isolés de l'intérieur (ni mer ni puits).

**Pourquoi le soleil.** Djibouti reçoit de l'ordre de **6 kWh/m² de soleil par jour** (ordre de grandeur,
Global Solar Atlas ; à confirmer par nos mesures). Cette énergie est gratuite et sur place.

**Ce qui existe déjà.**

| Solution | Principe | Limite |
|---|---|---|
| Usine d'osmose inverse (comme Doraleh) | Pompe haute pression à travers une membrane, ≈ 3 à 4 kWh/m³ | Très efficace mais centralisée : réseau électrique, pompes, membranes, techniciens |
| Distillateur solaire à un bac (connu depuis plus d'un siècle) | Le soleil évapore, la vapeur se condense sous la vitre | Simple mais peu productif : ≈ 2 à 4 L/m²/jour, rendement 30-40 % |
| Distillateurs multi-étages passifs (prototypes de recherche, voir références) | La chaleur de condensation d'un étage chauffe le suivant | Rendements publiés au-delà de 100 % en laboratoire ; peu de prototypes testés en climat chaud et salin |
| Générateurs d'eau atmosphérique à compression | Un climatiseur refroidit l'air sous le point de rosée | Électricité : de l'ordre de 0,3 à 1 kWh par litre selon l'humidité (ordre de grandeur, à vérifier) |
| Captage par dessiccant (prototypes de recherche, panneaux du commerce) | Le matériau capte l'humidité la nuit, le soleil la libère le jour | Faible production, matériaux de pointe chers (MOF) |

**Ce que le projet apporte.** Une **comparaison mesurée, dans le climat de Djibouti**, de deux procédés
solaires construits avec les moyens de l'université : litres par jour, énergie par litre, salinité, selon
la saison. Et une chaîne de traitement qui rend l'eau buvable, vérifiée par un laboratoire.

## 3. Objectif et cahier des charges

**Objectif :** produire de l'eau douce **sans électricité du réseau**, à partir de l'eau de mer (distillateur
solaire multi-étages) et de l'humidité de l'air (dessiccant régénéré par le soleil), et mesurer laquelle
des deux méthodes est la plus efficace dans le climat de Djibouti.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Production du distillateur multi-étages (0,25 m²) | **≥ 1,5 L/jour** par jour clair (visé 2 à 3 L/jour) | Essai A4 |
| Gain par rapport au distillateur simple | ≥ 2 fois la production du distillateur simple de même surface | Essais A2, A4 |
| Salinité du distillat (avant reminéralisation) | **< 50 mg/L** (eau de mer ≈ 38 000 mg/L) | Essais A2, A4 |
| Tenue dans le temps | Après 7 jours, ≥ 80 % de la production du 1ᵉʳ jour (à soleil égal) | Essai A5 |
| Production du captage d'air (0,5 m², 2 kg de gel de silice) | ≥ 0,1 L/jour mesurable (estimation 0,15-0,20 L/jour) | Essai B2 |
| Énergie électrique du réseau pour produire l'eau | **0** (alimentation par gravité) | Conception |
| Énergie électrique de l'instrumentation | ≤ 30 Wh/jour, fournie par un panneau de 10 W | Essai E1 |
| Mesures | Litres/jour, kWh/L (solaire et électrique), salinité, températures, humidité, éclairement, toutes les minutes | Essai M0 |
| Traitement | Filtration, reminéralisation (TDS 30-100 mg/L), désinfection UV-C | Essai T1 |
| Qualité sanitaire | Conforme aux valeurs guides de l'OMS, par un laboratoire | Essai T2 |

**Ce qui a été promis dans le dossier de présentation, et où c'est traité**

| Promesse de la fiche U-01 | Où c'est couvert dans ce dossier |
|---|---|
| Produire de l'eau douce à partir d'eau de mer, sans électricité du réseau | Distillateur multi-étages passif, alimentation par gravité (rubriques 4, 5, 6 ; essais A1 à A5) |
| Capter l'humidité de l'air dans les zones sans source d'eau | Caisson à dessiccant régénéré au soleil (rubriques 4.2, 6 ; essais B1 à B4) |
| Mesurer les litres produits par jour et par kWh selon la saison | Pesée continue, cellule de référence, bilan du jour ; campagne saisonnière (essais M0, A4, B2, S1) |
| Filtrer, désinfecter et reminéraliser l'eau produite | Sédiments 5 µm → charbon → calcite → LED UV-C (rubrique 9 ; essais T1, T2) |
| Composants : distillateur multi-étages (verre, métal, isolant) | Verre trempé, inox 316L, isolant PIR (rubrique 7, `docs/materiel.md` § 3) |
| Composants : lit de dessiccant et condenseur | Gel de silice puis CaCl₂ / vermiculite, condenseur à ailettes à l'ombre (`docs/materiel.md` § 4) |
| Composants : capteurs d'humidité, de température et de débit | SHT31, DS18B20, thermocouple K ; le « débit » d'eau produite est mesuré par **pesée continue** (quelques mL/min, trop faible pour un débitmètre à turbine), le débit d'alimentation à l'éprouvette (rubrique 5) |
| Composants : filtration et désinfection UV | `docs/materiel.md` § 5 |
| Mesures : litres par jour, kWh/L, salinité | Rubrique 6 et `docs/calculs.md` § 2.1 ; TDS (distillat) et réfractomètre (eau de mer) |
| Faisabilité « bonne », quelques litres par jour et par module | Estimation ≈ 1,6 à 3,4 L/jour pour 0,25 m² (volet A), beaucoup moins pour le volet B (rubrique 6) |
| Vigilance : qualité sanitaire (traitement obligatoire) | Interdiction de boire avant l'analyse de laboratoire T2 et l'accord des encadrants (rubrique 13) |
| Vigilance : étanchéité des distillateurs | Essai A1, contrôle des mèches à la cale, TDS du distillat < 50 mg/L (rubriques 9, 12) |

**Contraintes**

- Budget : ≈ 860 USD avec imprévus (estimation) ; budget réel disponible **À compléter**.
- Taille : modules de 0,25 à 0,5 m², transportables par deux personnes (≈ 10-15 kg).
- Climat : soleil fort, 40 °C et plus l'été, poussière, air salin, vent. Matériaux : inox 316L, verre trempé,
  silicone neutre, PETG seulement pour les pièces froides.
- Sécurité : eau non buvable avant analyse ; surfaces chaudes ; verre ; UV-C ; produits (CaCl₂) ; essais au
  bord de la mer sous encadrement (rubrique 13).
- Délai : **À compléter**.

## 4. Principe de fonctionnement

### 4.1 Distiller l'eau de mer

L'eau qui s'évapore laisse le sel derrière elle. Si l'on condense cette vapeur, on obtient de l'eau douce.
Il faut environ **2,4 MJ (0,67 kWh) pour évaporer 1 litre**. Dans un distillateur simple, cette énergie est
perdue quand la vapeur se condense sous la vitre : on n'utilise le soleil qu'une fois.

**Le multi-étages réutilise cette chaleur.** Quand la vapeur se condense, elle rend exactement la chaleur
qu'il a fallu pour l'évaporer. Si l'on condense la vapeur sur une plaque dont l'autre face porte un tissu
mouillé d'eau de mer, cette chaleur évapore à nouveau de l'eau : le même rayon de soleil distille l'eau
2, 3 ou 4 fois.

```
            soleil
              ▼
   ═══════════════════════  vitre
   ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓  plaque 1 noire (≈ 75 °C)   ─┐
   ~~~~~~~~~~~~~~~~~~~~~~~  mèche d'eau de mer         │ la vapeur traverse 4 mm d'air
          ↓ vapeur ↓                                   │
   ───────────────────────  plaque 2 : condensation dessus → eau douce vers la gouttière
   ~~~~~~~~~~~~~~~~~~~~~~~  mèche (chauffée par la condensation)
          ↓ vapeur ↓
   ───────────────────────  plaque 3 ...
   ~~~~~~~~~~~~~~~~~~~~~~~
          ↓ vapeur ↓
   ───────────────────────  plaque 4 ...
   ~~~~~~~~~~~~~~~~~~~~~~~
          ↓ vapeur ↓
   ───────────────────────  plaque 5 : dernier condenseur (≈ 40 °C), refroidi par le réservoir
   ░░░░░ réservoir d'eau de mer / dissipateur ░░░░░
```

La vapeur passe d'une plaque chaude à une plaque plus froide parce que la **pression de vapeur** augmente
très vite avec la température (elle double environ tous les 12 à 16 °C entre 25 et 60 °C) :

```
p_sat(T) = 0,6108 × exp(17,27 × T / (T + 237,3))   en kPa (formule de Tetens)
```

Rendement à mesurer :

```
η = m × L / (H × A)     m : litres produits ; L = 2,4 MJ/kg ; H : énergie solaire par m² ; A : surface
```

Avec plusieurs étages, η peut dépasser 100 % : ce n'est pas une erreur, c'est la chaleur réutilisée.

### 4.2 Tirer l'eau de l'air

L'air contient de la vapeur d'eau : la nuit, sur la côte, ≈ 15 à 19 g par m³ ; à l'intérieur du pays, ≈ 9 g/m³
(hypothèses à mesurer). Pour la condenser directement, il faudrait refroidir sous le **point de rosée**
(10 à 22 °C), ce qui demande un réfrigérateur. On fait autrement :

1. **La nuit**, le caisson est ouvert : un dessiccant (gel de silice, ou sel de chlorure de calcium dans de
   la vermiculite) **absorbe l'humidité** de l'air qui passe.
2. **Le jour**, on ferme le caisson. Le soleil chauffe le dessiccant à 70-90 °C : il **libère sa vapeur**,
   très concentrée dans le caisson fermé.
3. Cette vapeur se **condense** sur un condenseur à ailettes placé à l'ombre, même à 35-40 °C, puis
   l'eau coule vers une bouteille.

Point clé pour Djibouti : plus le condenseur est chaud, moins le dessiccant peut rendre d'eau
(voir [`docs/calculs.md`](docs/calculs.md) § 3.2). Lit chaud, condenseur froid.

### 4.3 Schéma bloc

```
 ENTRÉES                     TRAITEMENT                                   SORTIES
 Soleil ───────┐
 Eau de mer ───┼──► Distillateur multi-étages ──► distillat ─┐
               │          └──► saumure (rejetée diluée)       │
 Air humide ───┼──► Caisson dessiccant + condenseur ─► condensat ┼─► Filtre 5 µm ► charbon ► calcite ► UV-C ─► eau traitée
               │                                               │                                         (analyse labo
 Soleil ─► panneau 10 W ─► batterie LiFePO4 ─► ESP32 + capteurs ◄┘                                          avant de boire)
                                                     └──► carte SD (CSV) : L/jour, kWh/L, TDS, T, HR, W/m²
```

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Procédé côte | Distillateur simple ; multi-étages passif ; osmose inverse solaire (PV + pompe) | **Multi-étages passif**, avec un distillateur simple comme référence | Pas d'électricité, matériaux simples ; le simple sert à mesurer le gain. L'osmose inverse demande pompe haute pression et membranes : hors du sujet « seule énergie du soleil » et plus coûteux |
| Procédé intérieur | Condensation par réfrigération (Peltier, compresseur) ; dessiccant régénéré au soleil ; filets à brouillard | **Dessiccant** | Peltier : rendement très faible et beaucoup d'électricité ; filets à brouillard : il faut du brouillard, rare à Djibouti |
| Dessiccant | MOF (recherche) ; zéolite ; gel de silice ; composite CaCl₂ / vermiculite | **Gel de silice d'abord, puis CaCl₂ / vermiculite** | MOF introuvables et chers ; zéolite demande > 150 °C pour se régénérer ; le gel est sans danger ; le CaCl₂ capte plus, même en air sec, mais il est corrosif : essai séparé |
| Plaques | Aluminium ; cuivre ; inox 316L | **Inox 316L 0,5 mm** | Résiste à l'eau de mer ; à 0,5 mm la conduction suffit (la chaleur traverse l'épaisseur, pas la largeur) |
| Couvercle | Verre trempé ; PMMA ; polycarbonate | **Verre trempé 4 mm** | Ne se raye pas au sable, ne jaunit pas, tient la chaleur |
| Alimentation en eau de mer | Pompe ; gravité + flotteur + goutteurs | **Gravité** | 0 W, rien qui tombe en panne ; débit constant grâce au niveau constant |
| Mesure de l'eau produite | Débitmètre à turbine ; pluviomètre à augets ; pesée | **Pesée continue** (cellule de charge + HX711) | Débits de quelques mL/min : trop faibles pour une turbine ; la pesée donne directement les litres |
| Mesure du soleil | Pyranomètre ; cellule PV de référence ; capteur de lumière (lux) | **Cellule PV de référence** + INA219, étalonnée | Pyranomètre trop cher (sauf s'il existe à l'université) ; un capteur de lux sature et ne mesure pas les W/m² |
| Humidité | DHT22 ; BME280 ; SHT31 | **SHT31** | Plus fiable en air humide et salin |
| Électronique | Arduino Uno ; ESP32 | **ESP32** | 2 bus I²C, ADC, Wi-Fi pour plus tard, même carte que les autres projets de la promotion |
| Batterie | Plomb ; Li-ion / LiPo ; LiFePO4 | **LiFePO4** | Supporte mieux la chaleur que le Li-ion, sans risque d'emballement des LiPo ; plus léger que le plomb |
| Désinfection | Chlore ; ébullition ; UV-C mercure ; UV-C LED | **UV-C LED** en boîtier fermé | Pas de produit ajouté, pas de mercure ; volumes petits |

**Écarté et pourquoi (pour ne pas reposer la question)** : PLA (ramollit), polystyrène près de l'absorbeur
(fond), pompe d'alimentation (inutile), Peltier (énergivore), gel de silice bleu au cobalt (toxique),
débitmètre à turbine (débit trop faible). Liste complète : [`docs/materiel.md`](docs/materiel.md) § 9.

## 6. Dimensionnement et calculs

Détail des hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Résumé (estimations) :

| Grandeur | Valeur estimée |
|---|---|
| Soleil reçu par le prototype (0,25 m², 6 kWh/m²/jour) | ≈ 1,5 kWh/jour = 5,4 MJ/jour |
| Distillateur simple (η ≈ 35 %) | **≈ 0,6 à 0,9 L/jour** (≈ 3,2 L/m²/jour) |
| Multi-étages, 4 étages, 75 °C → 40 °C, lames d'air de 4 mm | **≈ 1,6 à 3,4 L/jour**, probable ≈ 2,2 L/jour (η ≈ 100 %) |
| Débit d'eau de mer | ≥ 2 × production (≈ 4,5 L/jour) pour ne pas encrasser les mèches de sel |
| Captage d'air, 2 kg de gel de silice | **≈ 0,15 à 0,20 L/jour** |
| Captage d'air, 2 kg de CaCl₂ / vermiculite | ≈ 0,4 à 0,6 L/jour |
| Énergie solaire par litre | ≈ 0,7 kWh/L (multi-étages) ; ≈ 17 kWh/L (gel de silice) |
| Consommation de l'instrumentation | ≈ 27 Wh/jour ; panneau 10 W ≈ 38 Wh/jour ; batterie ≈ 2 jours |
| Énergie électrique par litre (volet A) | ≈ 0,007 kWh/L (capteurs seulement, fournie par le panneau) |

Marges : le multi-étages est dimensionné pour l'objectif ≥ 1,5 L/jour (cas pessimiste) ; le panneau a
≈ 40 % de marge ; l'absorbeur et tout ce qui le touche doivent tenir 120 °C (cas où les mèches sèchent).

Ce que les calculs montrent déjà : **le dernier condenseur limite tout**. À Djibouti, il ne descend pas sous
≈ 40 °C à midi : au-delà de 4 à 5 étages, le gain devient faible, et le volet B produit beaucoup moins que
le volet A. Les essais diront de combien.

## 7. Matériel (nomenclature)

Nomenclature complète avec caractéristiques, rôle, prix estimé et statut : [`docs/materiel.md`](docs/materiel.md).

| Poste | Principales pièces | Estimation |
|---|---|---|
| Instrumentation | ESP32, 3 × SHT31, 8 × DS18B20 silicone, MAX31855 + thermocouple K, 2 × cellule de charge + HX711, capteur TDS, testeur TDS, réfractomètre, cellule PV de référence, 2 × INA219, DS3231, microSD | ≈ 164 USD ≈ 29 100 FDJ |
| Alimentation | Panneau 10 W, régulateur LiFePO4, batterie LiFePO4 12,8 V 6 Ah, abaisseur 5 V, fusibles, ventilateur 12 V + MOSFET, boîtier IP65 | ≈ 101 USD ≈ 17 900 FDJ |
| Volet A | 2 verres trempés, 5 tôles inox 316L, bac de référence, mèches, isolant PIR, cadres, silicone neutre, réservoirs, goutteurs | ≈ 281 USD ≈ 49 900 FDJ |
| Volet B | Gel de silice, CaCl₂, vermiculite, caisson vitré, condenseur à ailettes, grillage inox | ≈ 106 USD ≈ 18 800 FDJ |
| Traitement | Cartouches sédiments / charbon / calcite, module LED UV-C | ≈ 70 USD ≈ 12 400 FDJ |
| Fabrication | Filament PETG | ≈ 25 USD ≈ 4 400 FDJ |
| **Total** | | **≈ 747 USD ≈ 133 000 FDJ** (≈ 859 USD ≈ 153 000 FDJ avec 15 % d'imprévus) |

- Statut de toutes les pièces : **À commander** (inventaire du fablab **À compléter**).
- Où acheter : Djibouti pour le verre, l'inox, la plomberie et le gel de silice si possible ; en ligne pour
  l'électronique. Fournisseurs et prix réels : **À compléter**.
- Budget réel : **À compléter**. Hors budget : analyse de l'eau en laboratoire (**À compléter**).
- Outillage : fer à souder, multimètre, cisaille à tôle, perceuse, pistolet à silicone, imprimante 3D
  (à confirmer), balance, éprouvette, chronomètre, équipements de protection.
- Matériel refusé et pourquoi : [`docs/materiel.md`](docs/materiel.md) § 9.

## 8. Alimentation et câblage

### Sources et protections

```
Panneau 10 W ──► Régulateur PWM (LiFePO4) ──► Batterie LiFePO4 12,8 V 6 Ah (fusible 5 A au + batterie)
                         │
                         └─ sortie charge ─► fusible 2 A ─► interrupteur général ─┬─► abaisseur 12 V → 5 V ─► ESP32 (5V/VIN)
                                                                                 ├─► ventilateur 12 V (via MOSFET IRLZ44N, diode 1N5819)
                                                                                 └─► module UV-C 12 V (interrupteur à couvercle)
```

- Tensions : 12,8 V nominal (batterie), 5 V (ESP32), 3,3 V (capteurs, depuis le régulateur de l'ESP32).
- **Masse commune** : tous les GND reliés en un seul point dans le boîtier.
- Fusible 5 A au plus près du + de la batterie, fusible 2 A sur la sortie. **Interrupteur général** accessible.
- La batterie et l'électronique sont dans un boîtier IP65 **à l'ombre** (batterie < 45 °C en charge).
- Pendant les premiers essais : alimentation USB 5 V sur secteur, **loin de l'eau**, sur une prise protégée
  par un disjoncteur différentiel 30 mA.
- Tension de la batterie lue par un pont diviseur 100 kΩ / 27 kΩ (14,6 V → 3,1 V max).

### Tableau des broches (ESP32 DevKit V1, module WROOM-32)

| Broche ESP32 | Branché sur | Remarque |
|---|---|---|
| GPIO 21 (SDA) / GPIO 22 (SCL) | Bus I²C n° 1 : SHT31 n° 1 (0x44, air extérieur), SHT31 n° 2 (0x45, caisson dessiccant), INA219 n° 1 (0x40, cellule de référence), INA219 n° 2 (0x41, consommation), DS3231 (0x68) | Résistances de tirage déjà sur les modules |
| GPIO 16 (SDA) / GPIO 17 (SCL) | Bus I²C n° 2 : SHT31 n° 3 (0x44, sortie du condenseur) | Le 2ᵉ bus évite le conflit d'adresse. GPIO 16/17 sont libres sur le WROOM (pas sur le WROVER) |
| GPIO 4 | Bus 1-Wire : 8 × DS18B20 | 4,7 kΩ entre GPIO 4 et 3,3 V |
| GPIO 18 (SCK), 19 (MISO), 23 (MOSI) | Bus SPI : module microSD et MAX31855 | Prendre un module microSD à tampon (type 74LVC125) qui libère MISO quand il n'est pas sélectionné, sinon il bloque le MAX31855 ; à défaut, MAX31855 sur un 2ᵉ bus SPI |
| GPIO 5 | CS de la carte microSD | GPIO 5 est aussi une broche de démarrage : elle doit être à l'état haut au démarrage, ce que fait la résistance de tirage du module microSD (à vérifier au premier démarrage) |
| GPIO 13 | CS du MAX31855 (thermocouple de l'absorbeur) | |
| GPIO 26 (DOUT) / GPIO 27 (SCK) | HX711 n° 1 : bouteille du volet A | |
| GPIO 32 (DOUT) / GPIO 33 (SCK) | HX711 n° 2 : bouteille du volet B | |
| GPIO 34 (ADC1) | Capteur TDS (sortie analogique) | Entrée seule ; ADC1 utilisable avec le Wi-Fi |
| GPIO 35 (ADC1) | Pont diviseur de la tension batterie | Entrée seule |
| GPIO 25 | Grille du MOSFET du ventilateur (résistance 220 Ω en série, 100 kΩ vers GND) | Ventilateur arrêté au démarrage |
| GPIO 14 | Réservé (vérin des volets du caisson, plus tard) | |
| 3V3 / GND | Alimentation des capteurs | |

Les broches de démarrage (GPIO 0, 2, 12, 15) sont laissées libres. Schéma électrique complet dans `plans/` :
**À compléter** (à dessiner une fois les capteurs reçus).

## 9. Fabrication et mécanique

Procédure complète, réglages d'impression et précautions : [`docs/fabrication.md`](docs/fabrication.md).

Pièces à fabriquer :

- **Station de mesure** : carte à souder dans un boîtier IP65, abri ventilé imprimé pour les SHT31, supports
  de cellules de charge.
- **Distillateur simple** de 0,5 × 0,5 m, vitre inclinée de 12 à 15°, isolé (référence).
- **Module multi-étages** : 5 tôles inox de 0,55 × 0,55 m, mèches collées sous les plaques 1 à 4, écarteurs
  de 4 mm, gouttières séparées pour le distillat et la saumure, alimentation par gravité à niveau constant.
- **Caisson à dessiccant** de 0,5 m² vitré, bacs grillagés, volets, condenseur à ailettes à l'ombre.
- **Chaîne de traitement** : 3 cartouches + module UV-C sur une planchette.

Étapes dans l'ordre : station de mesure → distillateur simple → 1 étage → 4 étages → caisson dessiccant →
traitement. Chaque étape se termine par un essai (rubrique 11). Photos : `docs/photos/` (**À compléter**).

PETG uniquement pour les pièces qui restent sous ≈ 70 °C ; tout ce qui touche l'absorbeur est en inox,
aluminium ou silicone haute température. Plans et cotes dans `plans/` : **À compléter**.

## 10. Programme

Le programme est **écrit** (25/12/2026) dans [`firmware/station_eau/`](firmware/station_eau/). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 437 818 octets (33 %), simulation 384 726 octets (29 %) ; tests de la logique réussis.
Il n'a **jamais tourné sur une vraie carte ni avec de vrais capteurs** : les étalonnages se font à l'essai M0.

### Ce qu'il fait

| Tâche | Période | Rôle |
|---|---|---|
| Mesure rapide | 1 s | Soleil et consommation (moyennés sur la minute) ; les balances sont lues ≈ 10 fois par seconde |
| Mesure complète | 60 s | Tous les capteurs, une ligne sur la carte SD, alarmes, ventilateur |
| Bilan | chaque jour à **6 h** | Litres, L/m², rendement, kWh de soleil et d'électricité par litre, TDS, air de la nuit |
| Sauvegarde | 10 min | La journée en cours est gardée en mémoire : une coupure de courant ne l'efface pas |
| Commandes | en continu | Moniteur série (115 200 bauds) |

### Fichiers

```
firmware/station_eau/
  station_eau.ino      tâches, commandes au clavier, mémoire
  physique.h           humidité, point de rosée, TDS, décodage des capteurs   (logique pure, testée)
  bilan.h              pesée continue, bilan du jour, indicateurs             (logique pure, testée)
  surveillance.h       ventilateur de nuit, alarmes                           (logique pure, testée)
  simulation.h         journée inventée pour essayer sans capteur             (logique pure, testée)
  materiel.h           broches et lecture des capteurs
  enregistrement.h     fichiers CSV sur la carte SD
  config.h             réglages (aucun mot de passe : pas de Wi-Fi)
tests/
  test_station.cpp     tous les tests de la logique
```

### Mise en route

1. Arduino IDE : carte **esp32 d'Espressif**, bibliothèques `OneWire` et `DallasTemperature` (les autres capteurs sont lus directement).
2. Laisser `MODE_SIMULATION true` dans `config.h`, téléverser : un ESP32 seul suffit. Une journée inventée défile en 24 min.
   Taper `z 1`, `z 2`, `z 3` pour provoquer une panne et voir l'alarme.
3. Avec les capteurs : `MODE_SIMULATION false`, puis dans l'ordre : `h` (heure), `l` et `p` (sondes), `t` et `c` (balances),
   `s` (TDS), `e` (soleil), `n` (nom de l'essai).

### Commandes (Moniteur série, fin de ligne « Nouvelle ligne »)

| Commande | Effet |
|---|---|
| `?` | Liste des commandes |
| `i` / `b` | Dernières mesures / bilan de la journée en cours (« nan » = pas mesuré) |
| `h 2026-12-25 14:30` | Régler l'horloge, à l'heure de Djibouti |
| `n A4` | Nom de l'essai : fichier `AAAA-MM-JJ_A4.csv` |
| `t 1` | Tare de la balance 1, bouteille vide et sonde TDS en place |
| `c 1 500` | Étalonner la balance 1 avec une masse connue de 500 g |
| `s 320` | Étalonner le TDS dans une eau à 320 mg/L |
| `e 950` | Étalonner la cellule solaire : il y a 950 W/m² en ce moment |
| `l` / `p 3 6` | Liste des sondes / la sonde n° 3 est à la position 6 |
| `v 0`, `v 1`, `v 2` | Ventilateur : arrêt, toutes les nuits, **une nuit sur deux** (essai B3 automatique) |

### Choix faits en écrivant le programme

- **Journée de 6 h à 6 h**, et non minuit à minuit : le distillateur produit encore le soir (règle de `docs/essais.md`).
- **Vider une bouteille ne fausse pas la production.** Un saut de plus de 30 g en une minute est une manipulation : le programme
  attend 3 pesées calmes et repart de la nouvelle masse. On perd ≈ 1 minute de production (moins de 1 % par vidange).
  Limite : vider une bouteille qui contient **moins de 30 g** est compté comme une petite perte.
- **Une mesure absente reste vide**, jamais 0. Une balance non étalonnée ne donne aucune masse.
- **Journée « complète »** seulement avec 23 h de mesures au moins ; sinon la colonne `complet` indique `non`.
- **Alarme « capteur perdu »** seulement pour un capteur qui a déjà répondu : le volet B peut manquer au début du projet.
- **Ventilateur** : la nuit (19 h à 7 h et moins de 20 W/m²), arrêt sous 12,4 V, reprise à 12,8 V.
- **Alarmes** : LED de la carte (GPIO 2) qui clignote, message, et code dans le CSV. GPIO 2 est une broche de démarrage : ne rien y brancher d'autre.
- **Essai A4** (deux distillateurs côte à côte) : le distillateur simple va sur la balance 2, avec `SURFACE_2_M2 0.25`.
- **CSV avec virgule décimale** pour Excel en français (`SIGNE_DECIMAL` dans `config.h`).
- **Limites connues** : le TDS est corrigé avec la température de l'air (la bouteille est à l'ombre) ; une sonde TDS débranchée
  n'est pas détectée ; les cellules de charge dérivent un peu avec la chaleur (à mesurer en M0).

### Tests de la logique

Les tests sont exécutés **par le compilateur** (`static_assert`) : un test raté empêche la compilation. Ils comparent les formules
aux tableaux de `docs/calculs.md`, le décodage aux exemples des fiches techniques, et vérifient trois journées simulées : l'eau comptée
correspond à l'eau produite à ≈ 1 % près, avec deux vidanges par jour. Commande dans l'en-tête de `tests/test_station.cpp`.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. Une étape n'est finie que quand son essai passe. Durées : **estimations**,
dates réelles **À compléter** (selon le calendrier des cours et des soutenances).

| Étape | Contenu | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Protocole de mesure écrit (ce dossier), commande du matériel | Validation par les encadrants | 2 semaines | — |
| 1 | Programme de la station en simulation (ESP32 seul ou Wokwi) | Simulation : CSV et bilan corrects | 1 semaine | 0 |
| 2 | Station de mesure réelle + étalonnage + 3 jours de mesure du site | Essais **M0**, **E1** | 2 semaines | 1, matériel reçu |
| 3 | Distillateur simple de référence | Essais **A1**, **A2** | 2 semaines | 2 |
| 4 | Un étage du multi-étages, réglage de l'alimentation en eau de mer | Essai **A3** | 2 semaines | 3 |
| 5 | Module 4 étages (puis variantes 3 / 5 étages, lames d'air) | Essai **A4** | 3 semaines | 4 |
| 6 | Endurance du module | Essai **A5** | 1 semaine | 5 |
| 7 | Absorption nocturne des dessiccants (pesée simple) | Essai **B1** | 1 semaine | 2 (en parallèle de 3-6) |
| 8 | Caisson à dessiccant complet, gel de silice, ventilateur | Essais **B2**, **B3** | 3 semaines | 7 |
| 9 | Composite CaCl₂ / vermiculite (sous encadrement) | Essai **B4** | 2 semaines | 8 |
| 10 | Chaîne de traitement, puis analyse en laboratoire | Essais **T1**, **T2** | 2 semaines + délai du laboratoire | 5 ou 8 |
| 11 | Campagne saisonnière (saison fraîche, saison chaude), comparaison A / B | Essai **S1** | 1 semaine par saison | 6, 8 |
| 12 | Rapport chiffré final et démonstration devant les enseignants | Démonstration | 2 semaines | 11 |

Jalons : **J1** station qui mesure (fin de l'étape 2) ; **J2** premier litre de distillat multi-étages
mesuré (étape 5) ; **J3** premier condensat du volet B (étape 8) ; **J4** analyse de laboratoire conforme
(étape 10) ; **J5** comparaison des saisons (étape 11). Le volet B (étapes 7-9) peut avancer en parallèle
du volet A si l'équipe est assez nombreuse.

## 12. Essais

Fiches détaillées, méthodes et tableaux à remplir : [`docs/essais.md`](docs/essais.md).

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| M0 | Étalonnage + mesure du site | Masses connues, bain d'eau, testeur TDS, 3 jours de mesure | Balance ± 2 g, sondes ± 0,5 °C | À faire |
| E1 | Consommation électrique | INA219, 48 h, puis sans soleil | ≤ 30 Wh/jour, ≥ 48 h d'autonomie, boîtier < 50 °C | À faire |
| A1 | Étanchéité | Alimentation de nuit, vitre couverte | 0 mL dans la bouteille de distillat | À faire |
| A2 | Distillateur simple | 3 jours clairs, pesée continue | ≈ 0,6-0,9 L/jour, TDS < 50 mg/L | À faire |
| A3 | Un étage, débit d'eau de mer | 3 débits | ≥ simple, pas de croûte de sel | À faire |
| A4 | Module 4 étages | 3 jours, à côté du simple | ≥ 1,5 L/jour, TDS < 50 mg/L | À faire |
| A5 | Endurance | 7 jours | ≥ 80 % de la production du 1ᵉʳ jour | À faire |
| B1 | Absorption nocturne | Pesée de 200 g de dessiccant toute la nuit | Capacité mesurée vs estimation | À faire |
| B2 | Cycle gel de silice | 3 cycles nuit / jour | ≥ 0,1 L/jour | À faire |
| B3 | Ventilateur | Nuits alternées | Gain mesuré vs énergie | À faire |
| B4 | Composite CaCl₂ | 3 cycles, bac de rétention | Comparaison, condensat < 50 mg/L | À faire |
| T1 | Traitement | TDS avant / après, débit | TDS 30-100 mg/L, débit ≤ max UV | À faire |
| T2 | Laboratoire | Échantillons A et B traités | Conforme OMS | À faire |
| S1 | Saisons | 1 semaine par saison | L/jour et kWh/L des deux volets | À faire |

## 13. Sécurité

Ce projet a des risques réels : **eau consommée, chaleur, verre, mer, produits chimiques, UV-C, batterie**.
Les règles ci-dessous sont obligatoires pendant tous les essais.

### Encadrement obligatoire

- Les **prélèvements d'eau de mer au bord de la mer**, la **manipulation du chlorure de calcium** (essai B4)
  et la **première mise en service du module UV-C** se font **uniquement en présence d'un encadrant**
  (Dr Fathi Farah Fadoul ou Mme Hamda Abdi Atteyeh) ou d'une personne désignée par eux.
- Le lieu des essais en extérieur (toit ou terrain de l'université) doit être **autorisé** par l'université :
  **À compléter**.

### Risques et protections

| Risque | Protection |
|---|---|
| **Boire une eau non contrôlée** (bactéries, sel, métaux, résidus de peinture ou de colle) | **Interdiction de boire** l'eau produite avant l'essai T2 conforme **et** l'accord écrit des encadrants. Bouteilles marquées « NON POTABLE — ESSAI ». Le distillat seul n'est pas désinfecté (bactéries possibles dans les gouttières tièdes) |
| Eau tiède stagnante (prolifération de bactéries) | Vider et rincer réservoirs et bouteilles chaque jour ; nettoyage hebdomadaire ; pas d'eau qui stagne dans les tuyaux |
| Surfaces chaudes : absorbeur et vitre jusqu'à ≈ 100 °C ou plus | Gants de protection thermique, ne pas toucher l'absorbeur en milieu de journée ; étiquette « SURFACE CHAUDE » |
| Verre (coupure, casse) | Verre **trempé** uniquement ; gants anti-coupure pour le manipuler ; module lesté ou fixé contre le vent |
| Tôles inox (bords coupants) | Ébavurer tous les bords, gants anti-coupure, lunettes au perçage |
| **Bord de la mer** (glissade, vagues, courant, chaleur) | Jamais seul (au moins 2 personnes + encadrant) ; ne pas entrer dans l'eau, prélever depuis un endroit stable ; chaussures fermées ; vérifier la marée et la météo ; téléphone chargé |
| Chaleur et soleil pour l'équipe | Travailler tôt le matin ou en fin d'après-midi, chapeau, eau à boire (en bouteille !), pauses à l'ombre, ne jamais rester seul sur le toit |
| **Chlorure de calcium** (irritant pour les yeux, dissolution très exothermique, corrosif pour les métaux) | Lunettes et gants nitrile ; verser le sel **petit à petit** dans l'eau ; lire la fiche de données de sécurité ; bac de rétention ; stocker fermé et étiqueté |
| Gel de silice au cobalt (toxique) | **Interdit** dans ce projet (gel blanc ou orange sans cobalt seulement) |
| **UV-C** (brûlure des yeux et de la peau) | Module LED en boîtier fermé ; allumage seulement couvercle fermé ; ne jamais regarder la source ; pas de lampe à mercure nue |
| Batterie LiFePO4 | BMS intégré, fusible 5 A au + ; boîtier à l'ombre (< 45 °C en charge) ; pas de LiPo ni de Li-ion au soleil |
| Électricité près de l'eau | Très basse tension (12 V) dehors ; le chargeur 230 V reste à l'intérieur, sur prise protégée par un différentiel 30 mA ; électronique en boîtier IP65 |
| Manutention (module ≈ 13-15 kg, verre) | Porter à deux, gants, jamais en tenant la vitre ; fixer ou lester avant de laisser dehors (vent) |
| Saumure rejetée | Diluer avant de la rendre à la mer ; ne pas la verser sur le sol (sel) |

## 14. Coût, énergie et impact

**Coût de fabrication (estimation)** : ≈ 747 USD ≈ 133 000 FDJ pour tout le projet (deux volets, mesures
et traitement). Coût propre d'un module : volet A ≈ 281 USD, volet B ≈ 106 USD. Coût réel : **À compléter**.

**Coût d'utilisation**

| | Volet A (multi-étages, 0,25 m²) | Volet B (gel de silice, 0,5 m²) |
|---|---|---|
| Électricité du réseau | **0 kWh** | **0 kWh** |
| Électricité de l'instrumentation | ≈ 0,007 kWh/L, du panneau de 10 W (0 FDJ) | Ventilateur ≈ 12 Wh/jour, du panneau |
| Si cette électricité venait du réseau (≈ 50 FDJ/kWh) | ≈ 0,35 FDJ/L | ≈ 3 FDJ/L |
| Énergie solaire par litre | ≈ 0,7 kWh/L (estimation) | ≈ 17 kWh/L (estimation) |
| Coût du litre (matériel amorti sur 5 ans, 300 jours/an) | ≈ 0,09 USD ≈ 17 FDJ/L | ≈ 0,39 USD ≈ 70 FDJ/L |

À comparer avec le prix de l'eau en bouteille et le tarif de l'eau du réseau à Djibouti : **À compléter**
(relevés à faire). Pour comparaison énergétique, l'osmose inverse consomme ≈ 3 à 4 kWh d'électricité par m³
(≈ 0,15 à 0,20 FDJ d'électricité par litre à 50 FDJ/kWh) : elle reste la meilleure solution pour une ville
raccordée au réseau. Le distillateur solaire répond à un autre besoin : **l'eau là où il n'y a ni réseau
ni usine**.

**À grande échelle (ordre de grandeur)** : un village de 200 personnes qui veut **5 L d'eau de boisson par
personne et par jour** a besoin de 1 000 L/jour. Avec ≈ 9 L/m²/jour (cas probable du volet A), il faudrait
≈ **110 m² de modules** multi-étages, soit environ 450 modules de 0,25 m² ou des modules plus grands ; avec le
volet B (≈ 0,35 L/m²/jour), ce serait près de 3 000 m² : le captage d'air ne peut fournir qu'un **appoint**
(quelques litres par jour pour une famille isolée). Ces chiffres seront recalculés avec les mesures réelles.
Pour comparaison, l'usine de Doraleh produit 22 500 m³ par jour.

## 15. Entretien et durabilité

| Agresseur | Effet attendu | Parade / entretien |
|---|---|---|
| **Sel** (eau de mer, air salin) | Croûtes dans les mèches, corrosion | Débit ≥ 2 × production ; rinçage des mèches chaque soir ; inox 316L et visserie A4 ; mèches à changer ≈ chaque mois (**à confirmer**, essai A5) |
| **Poussière et sable** | Vitre moins transparente (perte à mesurer), dessiccant encrassé | Nettoyage de la vitre chaque matin pendant les essais ; filtre sur l'entrée d'air du caisson ; mesurer la perte de production sans nettoyage |
| **Chaleur** (absorbeur > 100 °C à sec, 40 °C+ dehors) | Pièces plastiques déformées, joints qui vieillissent | PETG seulement pour les pièces froides ; silicone haute température ; contrôle des joints chaque mois |
| **UV du soleil** | Plastiques fragilisés | Pièces imprimées peintes en blanc ; tuyaux silicone ; verre plutôt que plastique |
| **Vent** | Module renversé, vitre cassée | Lestage ou fixation au sol |
| Dessiccant | Perd de la capacité s'il est encrassé (poussière, sel) | Le gel de silice se régénère au four ; le composite CaCl₂ se refait |
| Bactéries | Biofilm dans les gouttières et réservoirs | Nettoyage hebdomadaire, réservoirs opaques et fermés |
| Électronique | Corrosion des contacts | Boîtier IP65, borniers à vis, vernis de tropicalisation sur la carte |

Pièces d'usure : mèches, cartouches de filtration (selon le volume traité), joints silicone, LED UV-C
(durée de vie indiquée par le fabricant), dessiccant.

## 16. Résultats et conclusion

**À compléter** : aucun essai n'a encore été fait. Cette rubrique contiendra :

- ce qui marche et ce qui ne marche pas ;
- l'écart entre les estimations (rubrique 6) et les mesures (rubrique 12) ;
- la réponse à la question du projet : quelle méthode est la plus efficace dans le climat de Djibouti,
  en L/jour, L/m²/jour et kWh/L, selon la saison ;
- les améliorations possibles (plus d'étages, matériaux, grande taille) et la suite du projet.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 11/12/2026 | Création du dossier : rapport complet, calculs, nomenclature, fabrication et protocole de mesure, à partir de la fiche du dossier de présentation. Aucun matériel commandé, aucun essai fait. |
| 19/12/2026 | Relecture du dossier : calculs refaits (pression de vapeur, humidité, production, budget, bilan électrique : justes) ; masse du verre corrigée dans `docs/calculs.md` § 7 (module ≈ 13-15 kg) ; note sur la broche GPIO 5 ; tableau de correspondance avec la fiche du dossier de présentation (rubrique 3). Toujours aucun matériel commandé, aucun essai, aucun programme. |
| 25/12/2026 | Programme de la station écrit (`firmware/station_eau/`) avec ses tests. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 437 818 octets (33 %), simulation 384 726 octets (29 %) ; tests de la logique réussis. Aucun essai sur carte, aucun matériel. |
| À compléter | Validation du protocole par les encadrants |
| À compléter | Commande du matériel |
| 19 décembre 2026 | Relu et corrigé (2ᵉ relecture) : tous les calculs refaits avec python3 (Tetens, humidité absolue, points de rosée, flux par étage, productions, bilan électrique, budget en USD et FDJ, coût du litre) : valeurs justes. Corrigé : règle « la pression de vapeur double tous les 11 à 12 °C » (en réalité 12 à 16 °C entre 25 et 60 °C) ; lame d'air de 4 mm comptée depuis la face de la mèche (écarteur = 4 mm + épaisseur de la mèche) ; vermiculite ≈ 10 L au lieu de 5 L pour 1 kg de CaCl₂ ; note sur le partage du bus SPI (microSD / MAX31855) ; risque de manutention ajouté ; critères des essais E1, A1, A2, B3, B4, S1 alignés entre le rapport et `docs/essais.md`, statut « à faire » ajouté à chaque fiche. Aucun code dans ce projet : rien à compiler. |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt (par le coordinateur).

## 18. Références et licences

Contexte de Djibouti (sources citées dans le dossier de présentation) :

- Africa Energy Portal : prix du kWh à Djibouti (2022).
- Trésor français, fiche pays Djibouti : importations d'électricité.
- FMO et African Business : parc éolien du Ghoubet (2023).
- Union européenne (projet PEPER) et Banque européenne d'investissement : usine de dessalement de Doraleh.

Ressource solaire et climat :

- Global Solar Atlas (Banque mondiale / Solargis) : irradiation à Djibouti (à consulter et citer avec la date).
- NASA POWER : données de température et d'humidité (à consulter pour comparer à nos mesures).

Distillation et captage d'eau (articles de recherche, à lire pour le rapport) :

- E. Chiavazzo et al., « Passive solar high-yield seawater desalination by modular and low-cost
  distillation », *Nature Sustainability*, 2018 (distillateur multi-étages passif).
- Z. Xu et al., « Ultrahigh-efficiency desalination via a thermally-localized multistage solar still »,
  *Energy & Environmental Science*, 2020.
- H. Kim et al., « Water harvesting from air with metal-organic frameworks powered by natural sunlight »,
  *Science*, 2017 (captage par adsorbant régénéré au soleil).
- Revues sur les distillateurs solaires à un bac (rendements de 30 à 40 %) et sur les composites à base de
  chlorure de calcium : à compléter avec les références exactes lues par l'équipe.

Eau potable :

- Organisation mondiale de la santé (OMS), *Directives de qualité pour l'eau de boisson* (valeurs guides).

Fiches techniques : ESP32 (Espressif), SHT31 (Sensirion), DS18B20 et MAX31855 (Analog Devices / Maxim),
HX711 (Avia Semiconductor), INA219 (Texas Instruments), DS3231 (Analog Devices / Maxim).

Licences : ce projet n'utilise encore aucun code ni plan open source. Les bibliothèques Arduino prévues
(rubrique 10) ont leurs propres licences, à noter au moment de leur installation.
