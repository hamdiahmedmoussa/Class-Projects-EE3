# E-05 · La route qui recharge

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (projets d'exploration scientifique).

> **Question posée :** un véhicule peut-il se recharger en roulant, sans jamais se brancher ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important :** le projet travaille en basse tension (bus continu de 15 V au plus), mais il fait
> circuler des courants alternatifs de 2 A environ à 100 kHz dans les bobines. Les risques principaux
> sont **l'échauffement** (bobines, condensateurs, objets métalliques posés sur la piste), le
> **court-circuit des supercondensateurs** et l'exposition au champ magnétique tout près des bobines.
> Règles de la rubrique 13 obligatoires ; les premiers essais de puissance se font **en présence d'un
> encadrant**.

## Sommaire

1. [Fiche d'identité](#1-fiche-didentité)
2. [Problème et contexte](#2-problème-et-contexte)
3. [Objectif et cahier des charges](#3-objectif-et-cahier-des-charges)
4. [Principe de fonctionnement](#4-principe-de-fonctionnement)
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
8. [Alimentation et câblage](#8-alimentation-et-câblage)
9. [Fabrication et mécanique](#9-fabrication-et-mécanique) (détail : [`docs/fabrication.md`](docs/fabrication.md))
10. [Programme](#10-programme)
11. [Plan de réalisation](#11-plan-de-réalisation)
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
| Code | **E-05** |
| Titre | La route qui recharge |
| Catégorie | II : projets d'exploration scientifique |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Bonne** : bien adapté à l'échelle miniature |
| Points de vigilance (dossier) | **Alignement entre bobines**, **échauffement** |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 360 USD ≈ 64 000 FDJ ; ≈ 415 USD ≈ 73 700 FDJ avec 15 % d'imprévus, **frais de port et de douane non compris**, sans l'alimentation de laboratoire ni l'oscilloscope (supposés prêtés par l'université, à confirmer) |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Une paire de bobines sur banc fixe : résonance, rendement selon la distance et le décalage | À faire |
| 2 | Électronique du véhicule : redressement et recharge des supercondensateurs, à l'arrêt | À faire |
| 3 | Piste de 8 bobines, commutation par détection de position (récepteur déplacé à la main) | À faire |
| 4 | Véhicule miniature qui roule sur la piste et se recharge ; bilan d'énergie par passage | À faire |
| 5 | Améliorations mesurées : 2 bobines à la fois, bobine rectangulaire, feuille de ferrite | À faire (bonus) |

## 2. Problème et contexte

### Le problème

Un véhicule électrique passe beaucoup de temps branché, et sa batterie est lourde, chère et souffre de
la chaleur. Si la route elle-même transmettait de l'énergie au véhicule pendant qu'il roule, on pourrait
réduire la taille de la batterie et supprimer les arrêts de recharge. C'est la **recharge dynamique par
induction** : des bobines enterrées sous la chaussée créent un champ magnétique alternatif, et une bobine
placée sous le véhicule le transforme à nouveau en électricité.

La difficulté : le rendement chute très vite quand la distance entre les bobines augmente ou quand le
véhicule n'est pas bien centré. Et une bobine allumée sans véhicule au-dessus gaspille de l'énergie et
chauffe. Ce projet mesure ces limites à petite échelle.

### Pourquoi à Djibouti

- **L'électricité est chère** : environ 28 cents de dollar le kWh en 2022 (Africa Energy Portal),
  contre environ 5 cents en Éthiopie voisine. Chaque point de rendement perdu coûte donc plus cher
  qu'ailleurs : il faut savoir **combien** la recharge sans fil perd par rapport à un câble.
- **La chaleur** abîme les batteries (vieillissement accéléré au-delà de 35 à 40 °C). Un véhicule qui
  se recharge souvent, par petites quantités, peut embarquer un stockage plus petit, voire des
  **supercondensateurs** qui supportent beaucoup mieux les cycles répétés : c'est le choix de ce prototype.
- **Les trajets répétitifs** (navettes du port, lignes de bus, corridor routier Djibouti-Éthiopie) sont
  les usages où la recharge en roulant a le plus de sens : le véhicule repasse toujours aux mêmes endroits.
- C'est un projet de catégorie II : il transforme une loi du cours (**induction de Faraday, circuits
  résonants, inductance mutuelle**) en démonstration mesurée.

### Ce qui existe déjà

| Solution | Principe | Ce qu'on en retient |
|---|---|---|
| Recharge sans fil des téléphones (norme **Qi**, WPC) | Bobines plates, 87 à 205 kHz, quelques mm, alignement presque parfait | Ordres de grandeur de fréquence et de taille de bobine |
| Recharge statique des voitures (norme **SAE J2954**, 85 kHz) | Plaque au sol, véhicule garé, quelques kW, 10 à 25 cm | Compensation par condensateurs, rendement élevé possible si l'alignement est bon |
| **OLEV** (KAIST, Corée du Sud, années 2010) | Bus rechargés par des câbles enterrés sous une partie du trajet | La recharge dynamique fonctionne en service réel |
| **Electreon** (Israël, Suède, États-Unis, années 2020) | Bobines segmentées sous la route, activées au passage du véhicule | Exactement notre principe : on n'allume que le segment sous le véhicule |
| Modules « chargeur sans fil 5 V » vendus en ligne | Émetteur et récepteur prêts à l'emploi | Utiles pour une démonstration rapide, mais ce sont des boîtes noires : impossible de commuter ou de mesurer proprement (rubrique 5) |

**Ce que le projet apporte :** une piste miniature à **bobines segmentées commutées**, entièrement
instrumentée (puissance d'entrée, puissance reçue, énergie stockée, températures), qui permet de tracer
**le rendement en fonction de la distance et du décalage** et de faire le **bilan d'énergie d'un passage**
du véhicule. Les mesures sont reproductibles et peuvent servir de travaux pratiques.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** construire une piste de 1,2 m dont 8 bobines s'allument une par une sous
un véhicule miniature qui roule, et mesurer le rendement du transfert selon la distance et le décalage
entre les bobines.

| N° | Exigence | Valeur visée (estimation) | Vérification |
|---|---|---|---|
| X1 | Fréquence de travail | ≈ 100 kHz, réglée à la résonance mesurée | Essai T2 |
| X2 | Puissance reçue en continu (DC), bobines centrées, écart 10 mm | ≥ 3 W | Essai T3 |
| X3 | Rendement continu-continu (bus 15 V → sortie redressée), centré, 10 mm | ≥ 50 % (plafond du modèle ≈ 72 %) | Essai T3 |
| X4 | Courbe de rendement selon la **distance** | 5 points au moins entre 6 et 30 mm | Essai T3 |
| X5 | Courbe de rendement selon le **décalage** latéral | 5 points au moins entre 0 et 40 mm, à 10 mm de distance | Essai T4 |
| X6 | Échauffement | Bobines et condensateurs < 60 °C après 10 min à pleine puissance (ambiance ≤ 35 °C) | Essai T5 |
| X7 | Recharge à l'arrêt des supercondensateurs | 2,0 → 5,2 V en ≤ 60 s, centré, 10 mm | Essai T6 |
| X8 | Commutation | Une seule bobine active à la fois, celle sous le véhicule ; bascule en < 5 ms après la détection | Essai T7 |
| X9 | Bobine sans véhicule | Aucune bobine ne reste allumée plus de 0,5 s sans récepteur au-dessus | Essais T7, T9 |
| X10 | Recharge en mouvement | Énergie reçue mesurable à chaque passage, de 0,1 à 0,5 m/s | Essai T9 |
| X11 | Rendement dynamique d'un passage | Mesuré et comparé au rendement statique | Essai T9 |
| X12 | Sécurité | Arrêt d'urgence matériel qui coupe le bus 15 V ; arrêt logiciel ; fusibles | Essais T1, T7 |

**Contraintes :**

- **Budget** : ≈ 415 USD au plus avec imprévus (montant disponible à compléter).
- **Taille** : piste de 1 200 × 250 mm, transportable par deux personnes, posée sur une table.
- **Masse du véhicule** : ≈ 250 g (estimation), véhicule de 160 × 100 mm.
- **Climat** : pièces imprimées en **PETG** (le PLA ramollit vers 55-60 °C) ; supercondensateurs gardés
  à l'ombre (65 °C au plus pour la plupart des modèles de 2,7 V) ; poussière : piste couverte d'une
  plaque d'acrylique, rangée dans une housse ; air salin : soudures vernies.
- **Sécurité** : basse tension uniquement (≤ 15 V continu), courant limité par l'alimentation de
  laboratoire et par fusible ; aucune pièce d'acier près des bobines.
- **Délai** : à compléter.

## 4. Principe de fonctionnement

### L'induction, en simple

Un courant **alternatif** dans une bobine crée un champ magnétique qui varie. Si une deuxième bobine
est placée dans ce champ, la variation du flux y fait apparaître une tension (loi de Faraday) :

```
e2 = − M · dI1/dt        en régime sinusoïdal : V2 = ω · M · I1
```

- `I1` : courant dans la bobine émettrice (A) ; `ω = 2πf` (rad/s) ;
- `M` : **inductance mutuelle** (H), qui mesure quelle part du champ de la bobine 1 traverse la bobine 2.

On l'exprime souvent par le **coefficient de couplage** `k = M / √(L1·L2)`, compris entre 0 et 1.
`k` ne dépend que de la géométrie : taille des bobines, **distance** et **décalage**. C'est lui que le
projet cherche à relier au rendement.

| Distance entre bobines (centrées) | k estimé |
|---|---|
| 5 mm | ≈ 0,66 |
| 10 mm | ≈ 0,46 |
| 15 mm | ≈ 0,34 |
| 20 mm | ≈ 0,25 |
| 30 mm | ≈ 0,15 |

| Décalage latéral (à 10 mm de distance) | 0 | 10 mm | 20 mm | 30 mm | 40 mm |
|---|---|---|---|---|---|
| k estimé | ≈ 0,46 | ≈ 0,40 | ≈ 0,28 | ≈ 0,15 | ≈ 0,05 |

Ces valeurs viennent d'un calcul numérique (formule de Neumann, bobines de 15 spires entre Ø 40 et
Ø 70 mm, détail dans `docs/calculs.md`). Le modèle filaire **surestime** un peu `k` (probablement de 10
à 20 %) : ce sont des estimations à remplacer par les mesures des essais T3 et T4.

### Pourquoi des condensateurs (la résonance)

Avec un couplage faible, une bobine seule laisse passer peu de puissance : son inductance s'oppose au
courant. On ajoute un **condensateur** qui compense l'inductance à une fréquence précise, la **fréquence
de résonance** :

```
f0 = 1 / (2π · √(L · C))
```

À cette fréquence, l'inductance et le condensateur « s'annulent » et seul reste la résistance du fil.
Le transfert devient efficace même à quelques centimètres. Le rendement maximal possible entre deux
bobines dépend seulement de `k` et de la **qualité** `Q = ωL / R` des bobines :

```
η_max = k²Q1Q2 / (1 + √(1 + k²Q1Q2))²
```

Avec Q ≈ 50 : η_max ≈ 92 % pour k = 0,46, ≈ 77 % pour k = 0,15, et ≈ 46 % pour k = 0,05
(valeurs recalculées le 19/12/2026). **Le rendement
s'effondre quand les bobines s'éloignent ou se décalent** : c'est exactement ce que le projet mesure.

### Le circuit retenu : LCC côté piste, série côté véhicule

```
 Bus 15 V ─► demi-pont (2 MOSFET, driver IR2184) ─► Lf ─┬─ C1 ── bobine de la piste L1
             commandé à 100 kHz par l'ESP32              Cf                ┊ couplage k (air, 10 mm)
                                                         ┴              bobine du véhicule L2 ── C2
                                                                                  │
                                       pont de diodes Schottky ─► condensateur ─► module abaisseur CC/CV
                                                                                  │ 5,2 V, 1 A max
                                                                     2 supercondensateurs 25 F en série
                                                                                  │
                                                              élévateur 5 V ─► ESP32-C3 + moteurs
```

Le réseau **LCC** (une inductance `Lf`, un condensateur `Cf` en parallèle et un condensateur `C1` en
série avec la bobine) a une propriété très utile pour une route segmentée : **le courant dans la
bobine de la piste reste le même, qu'il y ait un véhicule au-dessus ou non** (`I1 = V1 / (ω·Lf)`).
Sans véhicule, la bobine ne consomme que ses pertes (≈ 1 W) au lieu de partir en surintensité. Avec la
compensation série simple (SS), au contraire, le courant de la bobine **monte** quand le véhicule
s'éloigne (jusqu'à ≈ 25 A calculés sans récepteur à 12 V) : c'est dangereux pour la piste et c'est la
raison principale du choix (rubrique 5).

### La commutation : une seule bobine allumée

Chaque bobine a son propre demi-pont. Tous les demi-ponts reçoivent le même signal à 100 kHz, mais
chacun n'est **activé** que par sa broche `SD` (*shutdown*, **active au niveau haut** sur l'IR2184 :
SD = 1 coupe le driver, SD = 0 le laisse travailler) : l'ESP32 n'allume que la bobine sous le véhicule.
Un **capteur à effet Hall** est placé au centre de chaque bobine ; un petit aimant fixé sous le véhicule,
**40 mm devant** le centre de la bobine réceptrice (la moitié du pas de 80 mm), le déclenche. Quand le
capteur `i` voit l'aimant, le récepteur arrive à 40 mm de la bobine `i` : l'ESP32 allume la bobine `i`
et éteint la bobine `i − 1`. Il n'y a donc jamais plus d'une bobine allumée.

### Les mesures

- **Puissance d'entrée** : INA219 sur le bus 15 V de la piste (tension, courant).
- **Puissance reçue** : INA219 à la sortie du pont de diodes du véhicule ; envoyée par radio (ESP-NOW)
  à l'ESP32 de la piste, qui enregistre tout dans un même fichier CSV.
- **Énergie stockée** : tension des supercondensateurs, `E = ½ · C · V²`.
- **Températures** : sondes DS18B20 collées sur une bobine, un condensateur `C1` et l'inductance `Lf`,
  et thermomètre infrarouge.
- **Distance et décalage** : gabarit imprimé à cales (banc) puis support coulissant gradué sous le
  véhicule (piste).

Rendement continu-continu : `η = P_reçue / P_entrée` (inclut le demi-pont, les bobines et le pont de
diodes). Rendement dynamique d'un passage : `η_dyn = E_reçue / E_entrée`, énergies intégrées pendant
tout le passage.

### Schéma bloc

```
 Entrées                          Traitement                               Sorties
 ───────                          ──────────                               ───────
 8 capteurs Hall ─────────► ESP32 piste ─► 8 demi-ponts ─► 8 bobines ─► champ à 100 kHz
 INA219 bus, DS18B20 ──────►     │  ▲                                        │
 Bouton d'arrêt (NF) ──────►     │  │ ESP-NOW (P reçue, V supercond.)        ▼
 Arrêt d'urgence ──(coupe le bus 15 V)                         bobine du véhicule ─► supercondensateurs
                                 ▼                                                 ─► moteurs
                       Journal CSV (port série)         ESP32-C3 véhicule ◄── INA219, tension supercond.
```

## 5. Choix de conception

| Question | Options étudiées | Critères | Retenu | Pourquoi |
|---|---|---|---|---|
| Fréquence | 50 kHz / **100 kHz** / 200 kHz / 6,78 MHz | Pertes de commutation, effet de peau, composants courants, génération par l'ESP32 | **≈ 100 kHz** | Proche de Qi et de SAE J2954 ; le MOSFET et le driver commutent sans peine ; l'ESP32 génère 100 kHz avec 800 pas de résolution ; le fil de Litz 0,1 mm est efficace à cette fréquence |
| Compensation | Série-série (SS) / **LCC-série** / série-parallèle | Sécurité sans véhicule, courant constant, simplicité | **LCC côté piste, série côté véhicule** | Courant de bobine fixé par `Lf`, indépendant du véhicule : pas de surintensité quand le récepteur s'éloigne ou entre deux bobines. SS gardée seulement pour une comparaison à basse tension (essai T10) |
| Onduleur | Modules « chargeur sans fil » / circuit Royer (ZVS) / **demi-pont piloté** / pont complet | Contrôle de la fréquence et de l'activation, coût, mesure | **Demi-pont IR2184 + 2 MOSFET par bobine** | Une broche `SD` par bobine pour l'activer ; fréquence réglable par logiciel ; 2 MOSFET suffisent pour quelques watts. Pont complet = 4 MOSFET par bobine pour rien |
| Driver de grille | IR2104 / **IR2184** / transistors discrets | Compatibilité 3,3 V, temps mort intégré | **IR2184** | Entrées compatibles 3,3 V (à vérifier sur la fiche), temps mort interne ≈ 0,4 µs, broche d'arrêt séparée. L'IR2104 demande au moins 3 V en entrée haute : trop juste avec l'ESP32 |
| Bobines | Bobines Qi du commerce / **bobines plates enroulées au fablab** | Coût, taille réglable, mesure de L | **Spirales plates de 15 spires en fil de Litz, Ø 40-70 mm** | Taille adaptée au véhicule ; même bobine pour la piste et le véhicule ; les bobines Qi du commerce (Ø ≈ 43-53 mm, ≈ 6 µH) restent une solution de repli |
| Fil | Fil émaillé 0,5 mm / **Litz 0,1 mm × 60 brins** | Effet de peau (δ ≈ 0,21 mm à 100 kHz), qualité Q | **Litz** | Résistance en alternatif plus faible, donc Q plus élevé et moins d'échauffement |
| Condensateurs de résonance | Céramique X7R / électrolytique / **film polypropylène (MKP, FKP)** | Stabilité, pertes, courant admissible à 100 kHz | **Film polypropylène ≥ 250 V**, 2 ou 3 en parallèle | Les céramiques X7R changent de valeur avec la tension et la température ; les électrolytiques ne supportent pas l'alternatif |
| Stockage du véhicule | LiPo / Li-ion 18650 / **supercondensateurs** | Chaleur de Djibouti, sécurité, mesure de l'énergie, cycles | **2 supercondensateurs 2,7 V 25 F en série** | Pas de risque d'incendie, recharge rapide, millions de cycles, énergie lue directement par `½CV²`. Défaut : peu d'énergie (≈ 144 J utiles), suffisant à l'échelle miniature |
| Recharge des supercondensateurs | Directe / **module abaisseur à courant limité (CC/CV)** | Un supercondensateur vide est un court-circuit | **Module abaisseur CC/CV réglé à 5,2 V / 1 A** | Limite le courant de charge et la tension finale |
| Détection de position | Mesure du courant de chaque bobine / infrarouge (TCRT5000) / **capteur Hall + aimant** | Fiabilité sous l'acrylique, simplicité, insensibilité à la poussière | **Capteur Hall numérique DRV5023 (ou A3144 alimenté en 5 V)** | Traverse la plaque d'acrylique, insensible à la poussière et à la lumière. La détection par le courant reste une amélioration possible (rubrique 16) |
| Guidage du véhicule | Suiveur de ligne / **rails latéraux** / fente | Répétabilité du décalage | **Deux rails latéraux + 4 galets** | Le décalage est réglé par un support coulissant gradué sous le véhicule, pas par la direction : mesure reproductible |
| Piste | Droite / ovale en boucle | Simplicité | **Droite de 1,2 m, sens unique** | Le véhicule est ramené au départ entre deux passages. L'ovale est une amélioration possible |

**Écarté et pourquoi (pour ne pas reposer la question) :**

- **Modules « chargeur sans fil 5 V » ou XKT** : fréquence et activation non contrôlables, impossible de
  mesurer le courant de la bobine, une seule bobine par module. Acceptables seulement pour une vidéo de
  démonstration en début de projet.
- **Circuit Royer « ZVS » de chauffage par induction** : pas de commande, chauffe tout objet métallique,
  courants très élevés. Refusé.
- **Batterie LiPo sur le véhicule** : risque d'incendie, mauvaise tenue à la chaleur, circuit de charge
  spécifique. Refusée (les supercondensateurs suffisent).
- **Compensation série-série pour la piste segmentée** : surintensité quand le véhicule n'est pas
  au-dessus (calcul en rubrique 6). Gardée seulement pour un essai comparatif à basse tension.
- **PLA** pour les pièces : ramollit à la chaleur de Djibouti. **PETG** partout.
- **Vis et plaques en acier près des bobines** : courants de Foucault, échauffement, désaccord de la
  résonance. Vis en laiton ou en nylon.

## 6. Dimensionnement et calculs

Résumé (détail, hypothèses et formules dans [`docs/calculs.md`](docs/calculs.md)) :

| Grandeur | Valeur estimée |
|---|---|
| Bobine | 15 spires de Litz, Ø intérieur 40 mm, Ø extérieur 70 mm ; L ≈ 17 µH (formule de Wheeler) |
| Résistance en alternatif, qualité | R ≈ 0,22 Ω (0,095 Ω en continu), Q ≈ 50 (hypothèse prudente) |
| Fréquence de travail | f ≈ 100 kHz ; ωL ≈ 10,9 Ω |
| Condensateur série du véhicule `C2` | ≈ 146 nF → 150 nF (f0 ≈ 98,5 kHz) |
| Réseau LCC de la piste | `Lf` ≈ 5,6 µH (≈ 20 spires sur tore T106-2), `Cf` ≈ 450 nF, `C1` ≈ 215 nF |
| Bus et onduleur | 15 V, demi-pont : tension fondamentale ≈ 6,75 V efficaces |
| Courant de la bobine active | ≈ 1,9 A efficaces, **avec ou sans véhicule** |
| Tensions sur les composants | Bobine ≈ 21 V eff. (30 V crête), `C1` ≈ 14 V eff., `C2` ≈ 9 V eff. |
| Pertes d'une bobine allumée sans véhicule | ≈ 0,8 W (bobine) + ≈ 0,3 W (onduleur) |
| Puissance reçue (DC), centré, 10 mm | ≈ 6,5 W (modèle filaire), ≈ 4,5 W si `k` est surestimé de 15 % ; le module CC/CV plafonne à ≈ 6 W |
| Rendement continu-continu, centré, 10 mm | ≈ 72 % (plafond du modèle ; ≈ 67 % si `k` − 15 %) ; **50-65 % attendus en pratique** |
| Rendement à 20 mm / 30 mm | ≈ 47 % / ≈ 23 % (modèle) |
| Décalage où la recharge s'arrête | ≈ ± 15 mm à 10 mm de distance (≈ ± 10 mm si `k` − 15 %) ; tension redressée < ≈ 6,7 V |
| Énergie utile des supercondensateurs | `½ · 12,5 F · (5,2² − 2,0²)` ≈ 144 J |
| Temps de recharge à l'arrêt | ≈ 40 s à 1 A (de 2,0 à 5,2 V) |
| Consommation du véhicule | ≈ 1,9 W (estimation), autonomie ≈ 76 s, ≈ 23 m à 0,3 m/s |
| Énergie reçue par passage (8 bobines, 0,3 m/s) | ≈ 3,9 J (`k` − 15 %) à ≈ 5,8 J (modèle filaire) (estimation) |
| Énergie consommée sur 1,2 m à 0,3 m/s | ≈ 7,6 J (estimation) |

**À retenir :**

1. **Avec la compensation série-série, la piste segmentée serait dangereuse** : à 12 V, le courant de
   la bobine passe de 1 A (k = 0,6) à ≈ 10 A (k = 0,15) et ≈ 25 A sans récepteur, avec ≈ 260 V sur le
   condensateur (calcul avec R = 0,22 Ω ; en pratique le circuit se désaccorde et le courant serait un peu
   moins fort, mais de même ordre). Le réseau LCC fixe le courant à ≈ 1,9 A dans tous les cas.
2. **Le rendement statique est bon** (estimation 50-65 %) **tant que les bobines sont proches et
   centrées**. Il chute de moitié environ dès 20 mm de décalage.
3. **Le bilan d'énergie d'un passage est négatif avec une piste équipée sur la moitié de sa longueur** :
   le véhicule reçoit ≈ 50 % (`k` − 15 %) à ≈ 75 % (modèle filaire) de ce qu'il consomme. Pour un bilan
   nul, il faudrait des bobines sur ≈ 70 % de la longueur (modèle filaire) ; dans le cas prudent, même une
   piste entièrement équipée ne suffirait pas : il faudrait un meilleur couplage moyen (bobines plus
   longues dans le sens de la marche, ferrite, deux bobines allumées). À vérifier par les essais T9 et
   T10. C'est **le résultat scientifique attendu** du projet.

## 7. Matériel (nomenclature)

Résumé par groupe (détail, caractéristiques, rôle et matériel refusé : [`docs/materiel.md`](docs/materiel.md)).
**Prix = estimations** de vente en ligne en USD, hors port et douane ; 1 USD ≈ 177,7 FDJ. Fournisseurs à
Djibouti : à compléter. **Rien n'est encore commandé.**

| Groupe | Contenu principal | Prix estimé | Statut |
|---|---|---|---|
| Électronique de la piste | ESP32-DevKitC, 10 IR2184, 18 MOSFET IRFZ44N, 10 capteurs Hall, INA219, 4 DS18B20, régulateurs 5 V et 12 V, fusible, arrêt d'urgence, plaques à souder | ≈ 102 USD | À commander |
| Bobines et résonance | 50 m de fil de Litz 0,1 mm × 60 brins, condensateurs film MKP, 10 tores T106-2, feuilles de ferrite (option) | ≈ 90 USD | À commander |
| Véhicule | ESP32-C3 Super Mini, INA219, diodes Schottky, module abaisseur CC/CV, 2 supercondensateurs 25 F + carte d'équilibrage, élévateur MT3608, DRV8833, 2 moteurs N20, roues, galets, aimants | ≈ 68 USD | À commander |
| Piste et mécanique | Contreplaqué 12 mm, acrylique 2 mm, tasseaux, 1 kg de PETG, visserie laiton / nylon | ≈ 73 USD | À commander (contreplaqué : à compléter localement) |
| Charges et mesure | Résistances de puissance 4,7 à 33 Ω, thermomètre infrarouge | ≈ 27 USD | À commander |
| **Total** | | **≈ 360 USD ≈ 64 000 FDJ** | |
| **Total avec 15 % d'imprévus** | | **≈ 415 USD ≈ 73 700 FDJ** | |

**Supposé prêté par l'université ou le fablab (à confirmer) :** alimentation de laboratoire 0-30 V / 3 A
à limitation de courant (sinon ≈ 50 USD de plus), **oscilloscope** (indispensable pour régler la
résonance), multimètre, pont de mesure LCR (ou méthode par résonance, `docs/fabrication.md`), fer à
souder, imprimante 3D, scie.

**Budget réel :** à compléter (factures).

## 8. Alimentation et câblage

### Sources d'énergie

| Partie | Source | Tension | Courant | Protections |
|---|---|---|---|---|
| Piste (puissance) | Alimentation de laboratoire | 15 V (6 V pour les premiers essais) | Limitée à 3 A | **Arrêt d'urgence à coup de poing** sur le +, fusible 3 A, diode de protection contre l'inversion |
| Piste (commande) | Module abaisseur MP1584 depuis le bus (bus ≥ 6 V) | 5 V → broche VIN de l'ESP32 et capteurs Hall | < 0,3 A | — |
| Drivers IR2184 | **Source 12 V séparée** (VCC 10-20 V : impossible avec un bus de 6 V) : 2ᵉ sortie de l'alimentation de laboratoire ou module abaisseur ; masse commune | 12 V | quelques dizaines de mA | 100 nF + 10 µF au pied de chaque driver ; arrêt d'urgence aussi sur ce 12 V |
| Véhicule | Supercondensateurs 2 × 25 F en série | 2,0 à 5,2 V | ≈ 0,4 A | Fusible 2 A à la sortie des supercondensateurs, interrupteur, diode TVS SMBJ20A à la sortie du pont de diodes |

**Masses communes** sur la piste : bus 15 V, régulateur 5 V, ESP32, INA219 et capteurs Hall ont la même
masse, reliée en **étoile** au point de masse des demi-ponts (le courant à 100 kHz ne doit pas passer
dans les fils des capteurs).

**Arrêt d'urgence** : un bouton à coup de poing coupe le + du bus 15 V : toutes les bobines s'éteignent
quel que soit l'état du programme. Le bouton d'arrêt logiciel (NF) met en plus toutes les broches `SD`
à 1 (drivers coupés).

### Un étage de puissance (répété 8 fois)

```
 +U_bus ─┬─────────────┬──────────────── Drain MOSFET haut   (U_bus = 6 V puis 15 V)
 +12 V ───┤ UF4007      │   (VCC du driver : source 12 V séparée)
          └─►|─┬─ VB    │                 Source haut = point milieu ──► Lf ──┬── C1 ── bobine L1 ──┐
              │  1 µF    │                                                    Cf                     │
              └─ VS ─────┘                 Drain MOSFET bas = point milieu    │                      │
  ESP32 GPIO25 (100 kHz) ─► IN   IR2184  HO ─10 Ω─► grille haut               │                      │
  ESP32 GPIO SDi ─────────► SD          LO ─10 Ω─► grille bas                 │                      │
                  10 kΩ vers le 3,3 V (SD = 1 : bobine éteinte au démarrage) │                      │
  Source MOSFET bas ──────────────────────────────────────────────── masse puissance ───────────────┘
```

- Une résistance de **10 kΩ vers le 3,3 V sur chaque broche SD** : l'IR2184 est coupé quand SD est au
  niveau **haut**, donc au démarrage de l'ESP32, avant que le programme ne tourne, toutes les bobines sont
  **éteintes**. Pour *allumer* la bobine `n`, l'ESP32 met SD à **0** (sortie basse) ; pour l'éteindre, il
  remet SD à 1. *(Correction du 19/12/2026 : le dossier prévoyait un tirage vers la masse, qui aurait
  laissé les 8 drivers actifs au démarrage.)*
- Condensateur de découplage de 10 µF + 100 nF entre le bus de puissance et la masse au plus près de chaque demi-pont.
- `C1` et `Cf` sont faits de 2 ou 3 condensateurs film en parallèle (partage du courant à 100 kHz).

### Côté véhicule

```
 bobine L2 ── C2 (150 nF) ── pont de 4 diodes SS34 ──┬── 470 µF 35 V ── TVS SMBJ20A ── INA219 ── module CC/CV
                                                      │                                         (5,2 V, 1 A)
                                                      masse                                          │
                                         carte d'équilibrage ── 2 supercondensateurs 25 F ── fusible 2 A ── interrupteur
                                                                                                     │
                                                                        diviseur 100 kΩ / 68 kΩ ──► ADC GPIO0
                                                                        MT3608 (5 V) ──► ESP32-C3 (5V), DRV8833 ──► 2 moteurs N20
```

### Tableau des broches : ESP32 de la piste (ESP32-DevKitC)

| Fonction | Broche | Remarque |
|---|---|---|
| Signal 100 kHz commun (entrées IN des 8 IR2184) | GPIO 25 | Sortie LEDC, rapport cyclique 50 % |
| SD bobine 1 à 8 | GPIO 4, 13, 14, 16, 17, 18, 19, 23 | 10 kΩ vers le 3,3 V sur chacune ; **0 = bobine allumée, 1 = éteinte** |
| Capteur Hall 1 à 8 | GPIO 34, 35, 36 (VP), 39 (VN), 32, 33, 26, 27 | Sortie à collecteur ouvert, **10 kΩ vers 3,3 V** (34 à 39 n'ont pas de résistance interne), filtre 1 kΩ + 10 nF |
| I²C (INA219 du bus, adresse 0x40) | SDA 21, SCL 22 | — |
| DS18B20 (bus 1-Wire, 4 sondes) | GPIO 5 | 4,7 kΩ vers 3,3 V |
| Bouton d'arrêt logiciel NF | GPIO 15 | Résistance de tirage interne ; ouvert (appui ou fil coupé) = arrêt |
| LED d'état | GPIO 2 | LED de la carte |

Les capteurs Hall sont alimentés en **5 V** (l'A3144 ne fonctionne pas en dessous de 4,5 V ; le DRV5023
fonctionne dès 2,5 V) ; leur sortie à collecteur ouvert est ramenée à 3,3 V par la résistance de tirage,
ce qui protège les entrées de l'ESP32.

### Tableau des broches : ESP32-C3 du véhicule

| Fonction | Broche | Remarque |
|---|---|---|
| I²C (INA219, 0x40) | SDA 8, SCL 9 | — |
| Tension des supercondensateurs | GPIO 0 (ADC1) | Diviseur 100 kΩ / 68 kΩ : 5,4 V → 2,2 V |
| DRV8833 : AIN1, AIN2 (moteurs en parallèle sur les deux voies) | GPIO 3, 4 | PWM 20 kHz |
| DRV8833 : BIN1, BIN2 | GPIO 5, 6 | Même commande que A |
| DRV8833 : nSLEEP | GPIO 7 | Bas = moteurs coupés |
| Bouton de départ | GPIO 10 | Résistance de tirage interne |

Les numéros de broches de l'ESP32-C3 Super Mini sont à **vérifier sur la carte reçue** (les clones
varient). GPIO 2, 8 et 9 sont des broches de démarrage : ne rien y brancher qui les force à un niveau
au démarrage.

## 9. Fabrication et mécanique

Détail étape par étape et réglages : [`docs/fabrication.md`](docs/fabrication.md).

| Pièce | Fabrication | Matière / réglage |
|---|---|---|
| Gabarit d'enroulement des bobines | Impression 3D (disque à rainure spirale, Ø 72 mm) | PETG |
| 11 bobines (8 piste, 1 véhicule, 2 de rechange) | Enroulement à la main de 15 spires de Litz, collage | Litz 0,1 × 60, colle époxy ou vernis |
| 10 inductances `Lf` | ≈ 20 spires de Litz sur tore T106-2, ajustées à 5,6 µH | Mesure au LCR ou par résonance |
| 8 supports de bobine encastrés + support Hall | Impression 3D | PETG, remplissage 30 %, 4 parois |
| Base de la piste | Contreplaqué 1 200 × 250 × 12 mm, 8 lamages Ø 74 mm × 4 mm au pas de 80 mm | Défonceuse ou scie cloche (fablab) |
| Couvercle | Acrylique 2 mm (ou polycarbonate), vissé en laiton | — |
| Rails de guidage | 2 tasseaux 10 × 15 mm, écartement 104 mm | Bois |
| Châssis du véhicule | Impression 3D, 160 × 100 mm, logements pour moteurs N20, galets, supercondensateurs | PETG, 40 %, 4 parois |
| Support de bobine réceptrice | Impression 3D, **coulissant** (décalage 0 à 40 mm gradué) avec cales de hauteur (distance 6 à 30 mm) | PETG |
| Gabarit de mesure du banc | Impression 3D : plateau à cales de 2, 5, 10, 15, 20, 30 mm et glissière graduée | PETG |
| Cartes électroniques | Plaques à souder (8 étages identiques, 2 étages par plaque) ; circuit imprimé possible plus tard | — |

Règle de base : **aucun métal ferreux à moins de 5 cm des bobines** (vis, équerres, rondelles).

## 10. Programme

**Aucun programme n'est encore écrit.** Voici l'architecture prévue ; le code sera écrit aux étapes 1 à
4 du plan (rubrique 11), d'abord testé sur **Wokwi** (essai S0).

### Deux programmes

| Programme (prévu) | Carte | Rôle |
|---|---|---|
| `firmware/piste/` | ESP32-DevKitC | Génère le 100 kHz, active les bobines selon les capteurs Hall, mesure la puissance d'entrée et les températures, reçoit la télémétrie du véhicule, sécurités, journal CSV |
| `firmware/vehicule/` | ESP32-C3 Super Mini | Mesure la puissance reçue et la tension des supercondensateurs, commande les moteurs, envoie la télémétrie par ESP-NOW toutes les 20 ms |

### Boucle principale de la piste (sans `delay()`, comme dans E-02)

- **interruptions** des 8 capteurs Hall : notent le numéro et l'instant du passage ;
- dans la boucle, dès qu'un passage est noté : allumer la bobine `i`, éteindre `i − 1` (< 5 ms) ;
- toutes les **5 ms** : sécurités (bouton, courant, durée d'activation sans récepteur) ;
- toutes les **10 ms** : lire l'INA219 du bus, intégrer l'énergie d'entrée ;
- toutes les **1 000 ms** : températures ; ligne de synthèse.

### Fonctions à écrire (piste)

| Fonction | Rôle |
|---|---|
| `demarrerOscillateur(f)` | Configure le LEDC sur GPIO 25 : fréquence `f`, rapport cyclique 50 % |
| `activerBobine(n)` | **Seule** fonction qui touche aux broches SD : met toutes les autres à 1 (éteintes), puis met SD de `n` à 0 (allumée) ; `n = 0` : tout éteindre |
| `isrHall(n)` | Interruption de chaque capteur : enregistre `n` et `micros()` (rien d'autre dans l'interruption) |
| `suivreVehicule()` | Décide quelle bobine allumer à partir du dernier capteur déclenché ; calcule la vitesse (80 mm / Δt) |
| `lirePuissanceEntree()` | INA219 : tension, courant, puissance ; énergie cumulée en joules |
| `recevoirTelemetrie()` | Rappel ESP-NOW : puissance reçue, énergie reçue, tension des supercondensateurs, numéro de paquet |
| `lireTemperatures()` | DS18B20 : bobine, `C1`, `Lf`, ambiance |
| `verifierSecurite()` | Coupe tout si : bouton ouvert, courant > 2,8 A, température > 60 °C, bobine allumée > 0,5 s sans nouveau passage ni puissance reçue, perte de la télémétrie > 200 ms en mode dynamique, supercondensateurs pleins (≥ 5,2 V) |
| `arretUrgence(raison)` | `activerBobine(0)`, coupe le LEDC, bloque le réarmement, affiche et enregistre la raison |
| `balayageFrequence(fmin, fmax, pas)` | Banc : balaye la fréquence avec une bobine allumée et enregistre puissance d'entrée et puissance reçue pour trouver la résonance |
| `modeStatique(n)` | Banc : bobine `n` allumée en continu (limité à 10 min), pour les courbes distance / décalage |
| `bilanPassage()` | À la fin d'un passage : énergie d'entrée, énergie reçue, gain d'énergie stockée, vitesse moyenne, rendement dynamique |
| `traiterClavier()` | Commandes série : `1`-`8` allumer une bobine, `0` tout éteindre, `f` fréquence, `b` balayage, `d` mode dynamique, `i` infos, `x` arrêt |
| `journalCSV()` | `temps_ms;bobine;f_Hz;V_bus;I_bus;P_entree_W;P_recue_W;V_supercond;T_bobine;T_C1;T_Lf;vitesse_m_s` |

### Fonctions à écrire (véhicule)

| Fonction | Rôle |
|---|---|
| `lirePuissanceRecue()` | INA219 : tension et courant à la sortie du pont de diodes ; énergie cumulée |
| `lireSupercond()` | Tension par l'ADC (moyenne de 16 lectures, étalonnage au multimètre) et énergie `½CV²` |
| `ecrireMoteurs(pourcent)` | **Seule** fonction qui touche au DRV8833 ; rampe douce |
| `envoyerTelemetrie()` | Paquet ESP-NOW de taille fixe toutes les 20 ms (structure identique dans les deux programmes, numéro de groupe pour filtrer) |
| `gererCourse()` | Départ au bouton, vitesse de consigne, arrêt en fin de piste (temps ou commande de la piste), arrêt si tension < 2,2 V |

### Bibliothèques prévues (versions à noter au moment de l'écriture)

- Carte **esp32** (Espressif) pour l'IDE Arduino (LEDC, ESP-NOW et Wi-Fi intégrés) ;
- **Adafruit INA219** ; **OneWire** + **DallasTemperature**.

Pas de mot de passe : ESP-NOW fonctionne sans réseau Wi-Fi. Si un envoi vers un réseau est ajouté plus
tard, les identifiants iront dans un `config.h` **non publié** (ajouté au `.gitignore`).

### Simulation (Wokwi)

Simulation S0 du programme de la piste : les 8 capteurs Hall sont remplacés par des boutons, les broches
SD par des LED, l'INA219 par un potentiomètre ; on vérifie qu'une seule LED est allumée à la fois, que
l'arrêt fonctionne et que la bobine s'éteint au bout de 0,5 s sans nouveau passage.

## 11. Plan de réalisation

Du plus simple au plus complet. **Une étape n'est terminée que si son essai passe.** Durées = estimations
pour une équipe disponible quelques heures par semaine ; dates réelles à compléter.

| Étape | Contenu | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Enrouler 3 bobines (2 + 1 de rechange) ; mesurer L, R et Q ; choisir les condensateurs | **T0** | 1 semaine | Fil de Litz, gabarit imprimé, LCR ou oscilloscope |
| 1 | Un demi-pont + ESP32, sans bobine (charge résistive) ; arrêts ; simulation Wokwi du programme | **S0, T1** | 2 semaines | ESP32, IR2184, MOSFET, alimentation de labo |
| 2 | Une paire de bobines sur le banc, réseau LCC, **à 6 V** : trouver la résonance, premier transfert vers une résistance | **T2** | 1 à 2 semaines | T0, T1, oscilloscope |
| 3 | Courbes **rendement / distance** puis **rendement / décalage** à 15 V (résultat promis dans le dossier) | **T3, T4** | 2 semaines | T2, gabarit de mesure |
| 4 | Échauffement à pleine puissance, avec et sans récepteur | **T5** | 1 semaine | T3 |
| 5 | Électronique du véhicule sur le banc : pont de diodes, module CC/CV, supercondensateurs ; recharge à l'arrêt | **T6** | 1 à 2 semaines | T3, matériel du véhicule |
| 6 | Piste de 8 bobines ; commutation par capteurs Hall en déplaçant le récepteur à la main | **T7** | 3 semaines | T5, piste fabriquée |
| 7 | Véhicule roulant **sans recharge** (moteurs, guidage, télémétrie ESP-NOW, consommation) | **T8** | 2 semaines | Châssis imprimé |
| 8 | **Recharge en mouvement** : passages à 0,1 / 0,2 / 0,3 / 0,5 m/s, bilan d'énergie par passage | **T9** | 2 semaines | T7, T8 |
| 9 | Améliorations mesurées : 2 bobines à la fois, ferrite, bobine rectangulaire, comparaison SS / LCC | **T10** | 2 à 3 semaines | T9 |

Jalons proposés : fin de l'étape 3 = **premier résultat scientifique** (courbes rendement / distance et
décalage) ; fin de l'étape 8 = **démonstration complète** (le véhicule se recharge en roulant). Dates : à
compléter.

## 12. Essais

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| S0 | Simulation Wokwi du programme de la piste | Boutons à la place des capteurs, LED à la place des SD | Une seule LED à la fois, arrêts conformes | À faire |
| T0 | Caractérisation des bobines | LCR (ou résonance avec un condensateur connu) | L ≈ 17 µH ± 20 %, Q ≥ 40 à 100 kHz, bobines identiques à ± 5 % | À faire |
| T1 | Demi-pont et arrêts, sans bobine | Charge résistive 10 Ω, oscilloscope, bouton d'arrêt et arrêt d'urgence | Signal propre à 100 kHz, temps mort visible, arrêt < 10 ms | À faire |
| T2 | Résonance et premier transfert (6 V) | Balayage de 85 à 115 kHz, récepteur centré à 10 mm sur 15 Ω | Pic de puissance reçue près de 100 kHz, courant de bobine ≈ constant avec ou sans récepteur | À faire |
| T3 | Rendement selon la distance (15 V) | Cales de 6 à 30 mm, centré, charges 10 et 22 Ω | η ≥ 50 % à 10 mm ; décroissance proche du calcul | À faire |
| T4 | Rendement selon le décalage | 10 mm de distance, décalage de 0 à 50 mm par pas de 5 ou 10 mm | Chute d'environ moitié à 20 mm, presque nul à 40 mm | À faire |
| T5 | Échauffement | 10 min à 15 V, avec puis sans récepteur ; DS18B20 + thermomètre IR | Tout < 60 °C ; noter la température ambiante | À faire |
| T6 | Recharge à l'arrêt des supercondensateurs | Récepteur centré à 10 mm, 2,0 → 5,2 V | ≤ 60 s ; énergie stockée / énergie d'entrée mesurée | À faire |
| T7 | Commutation des bobines | Récepteur + aimant poussés à la main, puis bobine laissée seule | Une seule bobine active, bascule < 5 ms, extinction après 0,5 s sans passage | À faire |
| T8 | Véhicule sans recharge | Passages sur la piste éteinte, mesure de la consommation | Roule à 0,1-0,5 m/s, télémétrie reçue sans perte > 200 ms | À faire |
| T9 | Recharge en mouvement | Passages à 4 vitesses, 3 décalages ; énergie reçue, énergie d'entrée, ΔE stockée | Énergie reçue > 0 à chaque passage ; η_dyn mesuré ; bilan par passage | À faire |
| T10 | Améliorations | 2 bobines allumées ensemble, feuille de ferrite, bobine rectangulaire, montage SS à basse tension | Gain mesuré (ou absence de gain) pour chaque option | À faire |

Fiches détaillées à remplir : [`docs/essais.md`](docs/essais.md). **Aucun essai n'a été fait**
(19/12/2026).

## 13. Sécurité

### Risques et protections

| Risque | Où | Protection prévue |
|---|---|---|
| Échauffement des bobines, de `Lf` et des condensateurs | Piste | Une seule bobine active ; extinction automatique après 0,5 s sans passage ; arrêt à 60 °C (DS18B20) ; essai T5 avant tout fonctionnement prolongé |
| **Objet métallique sur la piste** (pièce, clé, bague, vis, outil) | Piste | Il chauffe par courants de Foucault et peut brûler : **rien de métallique sur le couvercle** ; retirer bagues et montres ; vis en laiton ou nylon. Contrôle visuel avant chaque mise sous tension |
| Court-circuit du demi-pont (les deux MOSFET conduisent ensemble) | Piste | Temps mort interne de l'IR2184 ; alimentation limitée à 3 A ; fusible 3 A ; premières mises sous tension à 6 V |
| Surtension sur les condensateurs de résonance | Piste et véhicule | Condensateurs film ≥ 250 V ; réseau LCC (pas de surintensité sans véhicule) ; montage série-série seulement à basse tension (≤ 6 V), courant limité, encadrant présent |
| **Court-circuit des supercondensateurs** | Véhicule | Résistance interne de quelques dizaines de mΩ : plus de 100 A possibles, étincelle, fils qui fondent. Fusible 2 A au plus près, **décharger** (résistance 10 Ω 5 W) avant toute intervention, bornes isolées |
| Surtension à la sortie du récepteur (véhicule arrêté, supercondensateurs pleins) | Véhicule | Diode TVS SMBJ20A, condensateur 35 V, module CC/CV accepté jusqu'à 35-40 V ; la piste éteint la bobine quand le véhicule annonce 5,2 V |
| Champ magnétique à 100 kHz | Autour des bobines actives | Calcul : ≈ 0,9 mT au centre d'une bobine, ≈ 19 µT à 10 cm, ≈ 2,4 µT à 20 cm (valeurs **crête** estimées ; niveau de référence ICNIRP du public : 27 µT **efficaces**, atteint vers 8 cm) ; garder les mains à plus de 10 cm d'une bobine active ; **aucune personne porteuse d'un stimulateur cardiaque ou d'un implant électronique à proximité** pendant les essais |
| Brûlure au fer à souder, vapeurs de vernis | Fabrication | Poste ventilé, support de fer, lunettes |
| Véhicule qui tombe de la table | Essais dynamiques | Butées en bout de piste ; arrêt automatique en fin de course |

### Règles pendant les essais

1. Les essais **T2 à T5 et T9** (puissance) se font **en présence d'un encadrant** (Dr Fathi Farah Fadoul
   ou Mme Hamda Abdi Atteyeh, ou une personne qu'ils désignent), au moins la première fois.
2. Avant chaque mise sous tension : couvercle propre, **aucun objet métallique** sur la piste,
   alimentation réglée (6 V pour un nouveau montage, 15 V ensuite) et **limitée à 3 A**, arrêt d'urgence
   à portée de main et essayé.
3. Toute modification du câblage se fait **bus coupé** et supercondensateurs déchargés.
4. Une odeur, une fumée ou un composant à plus de 60 °C : arrêt d'urgence, puis recherche de la cause
   avant de recommencer.
5. Montage série-série (essai T10 seulement) : **6 V au plus**, courant limité à 1 A, jamais sans
   récepteur au-dessus de la bobine.
6. Supercondensateurs rangés **déchargés**, à l'ombre (65 °C au plus pour les modèles courants de 2,7 V).

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 360 USD ≈ 64 000 FDJ (≈ 415 USD ≈ 73 700 FDJ avec imprévus), hors port, douane et matériel prêté
(rubrique 7). Coût réel : à compléter.

### Coût d'utilisation

La piste consomme au plus ≈ 18 W (estimation), en général moins de 10 W. Pour 100 heures d'essais à
10 W : `100 h × 10 W = 1 kWh`, soit ≈ 0,28 USD ≈ 50 FDJ au prix de 2022. **Négligeable.**

### Ce que le projet permet de chiffrer

Le projet ne fait pas économiser d'énergie : il **mesure ce que coûte le sans-fil**. Le chiffre utile est
le rendement de bout en bout comparé à une recharge par câble (≈ 90 % ou plus pour un bon chargeur).

Exemple à grande échelle (**hypothèses à vérifier**, pour montrer la méthode) : un bus électrique qui
consomme 1,2 kWh/km et roule 200 km par jour utilise 240 kWh par jour à la roue. Si la recharge sans
fil a un rendement de 80 % au lieu de 90 % par câble, il faut acheter environ
`240/0,80 − 240/0,90 ≈ 33 kWh` de plus par jour, soit ≈ 9 USD ≈ 1 650 FDJ par jour et par bus à 0,28 USD/kWh.
À Djibouti, où l'électricité est chère, **chaque point de rendement compte** : ce sont précisément les
pertes dues à la distance et au décalage que le projet mesure. En contrepartie, une batterie plus petite
coûte moins cher et souffre moins de la chaleur.

### Impact pour Djibouti

- **Formation** : banc de travaux pratiques sur l'induction, la résonance et l'électronique de puissance,
  réutilisable par les promotions suivantes.
- **Aide à la décision** : des mesures concrètes pour juger si la recharge dynamique a un sens pour les
  navettes du port ou une ligne de bus, avant tout investissement (une route à induction coûte, selon
  les projets pilotes publiés, plusieurs millions de dollars par kilomètre : ordre de grandeur à vérifier).
- **Lien avec le projet principal (P-00)** : la recharge sans contact d'un robot sur sa base est une
  application directe de l'étape statique de ce projet.

## 15. Entretien et durabilité

| Facteur | Effet | Mesure prévue |
|---|---|---|
| Chaleur (jusqu'à 45 °C en été) | PETG stable jusqu'à ≈ 70 °C ; supercondensateurs limités à 65 °C ; la résistance du cuivre augmente (≈ + 0,4 % par °C), Q baisse | Essais à l'intérieur, ambiance notée sur chaque fiche ; supercondensateurs à l'ombre |
| Poussière | Couvre la piste, gêne les galets et les roues | Couvercle acrylique lisse, nettoyage au chiffon sec avant chaque séance, housse de rangement |
| Air salin | Corrosion des soudures, des bornes et des broches | Vernis de protection sur les cartes, rangement dans une boîte fermée avec sachet déshydratant |
| Vieillissement des condensateurs film | Lent ; valeur stable | Vérifier la fréquence de résonance (balayage) une fois par trimestre |
| Pièces d'usure | Roues, galets, moteurs N20, engrenages | Pièces de rechange dans la nomenclature (1 moteur, roues) |
| Supercondensateurs | Perte lente de capacité, surtout au chaud | Mesurer la capacité (temps de charge à 1 A) au début et à la fin de l'année |

## 16. Résultats et conclusion

**À compléter** après les essais. Rien n'a encore été mesuré (19/12/2026).

À remplir :

- courbes mesurées **rendement / distance** et **rendement / décalage**, comparées aux estimations de
  `docs/calculs.md` (écart attendu : le modèle filaire surestime k) ;
- température atteinte par chaque composant ;
- rendement dynamique d'un passage et bilan d'énergie selon la vitesse ;
- ce qui marche, ce qui ne marche pas, et pourquoi.

**Améliorations possibles déjà identifiées :** bobines de piste **rectangulaires** allongées dans le sens
de la marche (couplage plus régulier) ; **feuille de ferrite** sous les bobines (meilleur couplage, moins
de champ vers le bas) ; **deux bobines allumées ensemble** quand le récepteur est entre deux ; détection
du véhicule **par le courant** sans capteur Hall ; piste en **boucle** pour des passages continus ;
réglage automatique de la fréquence ; circuit imprimé à la place des plaques à souder.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 2026 | Proposition du projet dans le dossier de présentation (catégorie II, faisabilité « bonne ») |
| 19/12/2026 | Dossier de conception rédigé (README + `docs/`) : principe, choix LCC, calculs, nomenclature, plan, sécurité, fiches d'essais. Rien de commandé, rien de fabriqué, aucun programme écrit |
| 19 décembre 2026 | Relu et corrigé : calculs refaits en Python (k, Wheeler, Neumann, η_max, SS, LCC confirmés) ; tableau rendement/puissance du § 8 recalculé (P reçue = Vdc²/R_dc : 6,5 W et 72 % à 10 mm, au lieu de 7,2 W et 78 %) ; bilan de passage recalculé (3,9 à 5,8 J reçus, pas 4,7 J ; une piste 100 % équipée ne suffit pas si k − 15 %) ; décalage limite ± 15 mm (au lieu de ± 17) ; courant du bus ≈ 1,2 A (et non 2,6 A, qui est le courant alternatif) ; **SD de l'IR2184 active au niveau haut** : tirage vers 3,3 V (et non la masse), logique inversée ; **drivers alimentés en 12 V séparés** (impossible avec un bus de 6 V) ; premier centre de bobine à 320 mm (et non 280) ; R = 0,22 Ω cohérent ; comparaison à l'ICNIRP en valeur efficace ; énergie d'entrée T6 ≈ 240 J ; budget 102 USD pour le groupe 1 (régulateur 12 V). Aucun code dans ce projet, aucune compilation |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt.

## 18. Références et licences

- **S. Li, C. C. Mi, « Wireless Power Transfer for Electric Vehicle Applications », IEEE Journal of
  Emerging and Selected Topics in Power Electronics, vol. 3, n° 1, 2015** : vue d'ensemble, compensations
  SS, SP, LCC, recharge dynamique.
- **S. Li, W. Li, J. Deng, T. D. Nguyen, C. C. Mi, « A Double-Sided LCC Compensation Network and Its
  Tuning Method for Wireless Power Transfer », IEEE Transactions on Vehicular Technology, 2015** :
  réseau LCC et méthode de réglage.
- **H. A. Wheeler, « Simple Inductance Formulas for Radio Coils », Proceedings of the IRE, 1928** :
  inductance des bobines plates.
- Formule de Neumann pour l'inductance mutuelle (tout manuel d'électromagnétisme).
- Normes : **Qi** (Wireless Power Consortium) ; **SAE J2954** (recharge sans fil des véhicules légers,
  85 kHz) ; **ICNIRP 2010**, lignes directrices sur l'exposition aux champs de 1 Hz à 100 kHz (et
  au-delà pour les effets de stimulation).
- Projets de recharge dynamique cités : OLEV (KAIST, Corée du Sud) ; Electreon (Israël, Suède,
  États-Unis). Aucune pièce ni aucun plan n'en est repris.
- Fiches techniques : Espressif **ESP32** et **ESP32-C3** ; Infineon **IR2184** ; Infineon **IRFZ44N** ;
  Texas Instruments **INA219**, **DRV5023**, **DRV8833** ; Maxim **DS18B20** ; Micrometals tores **T106-2** ;
  fiches des supercondensateurs et du module abaisseur choisis (à ajouter à la commande).
- Prix de l'électricité : Africa Energy Portal (≈ 0,28 USD/kWh, 2022). Taux : 1 USD ≈ 177,7 FDJ (franc
  arrimé au dollar).
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027, fiche E-05.
- Licences : ce dossier ne réutilise aucun code ni aucun fichier 3D extérieur. Les bibliothèques Arduino
  prévues sont sous licences libres (à noter au moment de les installer). Licence du dépôt : à compléter
  par le coordinateur.
