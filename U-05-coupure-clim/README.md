# U-05 · La climatisation qui s'éteint quand la salle se vide

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u05`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti), projet U-05 du dossier de présentation.

> **La question posée :** combien coûte une salle de classe vide et climatisée ?

Un petit boîtier posé dans chaque salle détecte les occupants avec un **radar** (qui voit même une
personne immobile) et **éteint le climatiseur par infrarouge**, comme sa télécommande, quand la salle
est vide depuis un certain temps ou à l'heure d'arrêt programmée. **Aucun fil 220 V n'est touché.**

Le programme de base existe déjà : il vient du dossier `coupure-clim/` du dépôt public
`hamdiahmedmoussa/Engineering-Project` (branche `claude/projets-ingenierie`), recopié ici dans
`firmware/` et `tests/` (voir [rubrique 10](#10-programme) et [rubrique 18](#18-références-et-licences)).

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
7. [Matériel (nomenclature)](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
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

---

## 1. Fiche d'identité

| | |
|---|---|
| Code et titre | **U-05 · La climatisation qui s'éteint quand la salle se vide** |
| Catégorie | I, projets utiles pour Djibouti (proposition venue d'un membre de la promotion) |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Élevée** : matériel peu coûteux, programme de base déjà écrit, terrain d'essai sur place |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 90 à 105 $ (≈ 16 000 à 18 700 FDJ) pour un prototype et deux salles pilotes (estimation, voir rubrique 7) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Programme de base (règles, infrarouge, radar, tableau de bord) | **Fait** (repris du dépôt d'origine) ; tests sur ordinateur passés le 19/12/2026 (essai T0) ; compilation ESP32 réussie le 26/12/2026 (essai T1) |
| 1 | Prototype sur plaque d'essai, mise au point des capteurs | À faire (matériel à commander) |
| 2 | Adaptation aux salles de classe (arrêt programmé, préavis, prolonger, mode observation, compteur mensuel) | Code écrit le 28/12/2026, à essayer (T14) |
| 3 | Salle pilote : semaine de référence puis mois actif | À faire (**autorisation de l'administration** demandée) |
| 4 | Deux salles + tableau de bord central | À faire |

## 2. Problème et contexte

Dans les établissements, des climatiseurs **restent allumés dans des salles vides** : pendant les
pauses, entre deux cours, et le soir quand le dernier sorti oublie la télécommande. À Djibouti, cette
consommation inutile coûte cher :

- l'électricité est l'une des plus chères de la région : **≈ 0,28 $ le kWh** en 2022 (Africa Energy
  Portal), soit ≈ 50 FDJ le kWh (1 USD ≈ 177,7 FDJ) ;
- une partie de l'électricité est **importée** d'Éthiopie (Trésor français, fiche pays) : chaque kWh
  évité allège aussi la facture du pays ;
- avec la chaleur de Djibouti, une clim de salle tourne presque en continu : une heure de clim inutile
  représente ≈ 1 kWh par appareil (voir rubrique 6).

**Pour qui :** l'université d'abord (terrain d'essai sur place), puis les lycées, administrations et
bureaux.

**Ce qui existe déjà :**
- Les thermostats et détecteurs de présence des **systèmes de gestion technique de bâtiment** : chers,
  installés par des professionnels, souvent raccordés au 220 V.
- Les **télécommandes Wi-Fi infrarouges** du commerce (pilotées depuis une application) : elles ne
  savent pas si la salle est occupée et dépendent d'un service en ligne étranger.
- Les **détecteurs PIR** : ils ne voient que les mouvements et éteindraient la clim pendant un examen
  silencieux.
- Projets libres : la bibliothèque **IRremoteESP8266** (protocoles de dizaines de marques de clim),
  des montages domotiques (ESPHome, Home Assistant) qui combinent radar et infrarouge.

**Ce que le projet apporte :** un boîtier à ≈ 25 $ (estimation) qui fonctionne **sans internet
étranger ni abonnement**, sans toucher au 220 V, qui **respecte** les occupants (radar, aucune image)
et surtout qui **mesure** l'économie réelle, en kWh et en francs, dans notre propre université.

## 3. Objectif et cahier des charges

**Objectif :** éteindre automatiquement la climatisation d'une salle vide, sans jamais l'éteindre
devant des étudiants, et mesurer les heures, les kWh et les francs économisés par mois.

| # | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| 1 | Maintenir la clim tant que des étudiants sont présents, même immobiles | 0 extinction devant des étudiants sur un mois | T5, T12 |
| 2 | Éteindre après une absence définie | Délai réglable, 15 min par défaut, précision ± 1 min | T8 |
| 3 | Arrêter à heure fixe, avec préavis et possibilité de prolonger | Préavis 10 min avant ; « prolonger » = + 30 min | T14 |
| 4 | Commande sans toucher au 220 V | Infrarouge uniquement ; fiabilité 10/10 à l'emplacement prévu | T3, T4 |
| 5 | Suivre la vraie télécommande | Tableau de bord à jour après un réglage manuel | T8 |
| 6 | Centraliser l'état des salles et l'énergie économisée | Une page qui montre toutes les salles | Étape 9 |
| 7 | Mesurer l'économie | Heures évitées, kWh et FDJ par salle et par mois | T11, T12 |
| 8 | Consommation propre du boîtier | ≤ 1,5 W | T9 |
| 9 | Accès protégé | Mot de passe + refus des commandes venant d'autres sites | T13 |
| 10 | Coût d'un boîtier | ≤ 30 $ | Factures |

**Contraintes :**
- **Budget :** faible (quelques dizaines de dollars par salle) ; réel à compléter.
- **Climat :** salles chaudes (boîtier en **PETG**, pas en PLA), **poussière** (boîtier fermé, filtres
  de clim encrassés), **air salin** (soudures protégées, connecteurs étamés).
- **Sécurité :** aucune intervention sur le secteur ; chargeur USB certifié.
- **Administratif :** **autorisation de l'administration** pour installer des boîtiers dans les salles
  (point de vigilance du dossier) ; information des usagers.
- **Délai :** à compléter.

## 4. Principe de fonctionnement

### Le radar voit la respiration

Le radar **LD2410C** émet des ondes radio à **24 GHz** et analyse l'écho. Une personne, même assise
sans bouger, déplace sa poitrine de quelques millimètres en respirant : le radar mesure ce petit
changement de distance (effet Doppler et variation de phase). Il distingue ainsi une salle **vide**
d'une salle **calme**. Il découpe la distance en « portes » de 0,75 m, jusqu'à ≈ 6 m. Sa sortie
**OUT** passe à l'état haut quand quelqu'un est détecté.

### L'infrarouge parle à la clim comme sa télécommande

Une télécommande de clim envoie, à chaque appui, un **message complet** (marche/arrêt, mode,
température, ventilation) codé en impulsions de lumière infrarouge à **940 nm**, modulées à
**≈ 38 kHz**. Chaque marque a son codage (son « protocole »). La bibliothèque **IRremoteESP8266**
connaît les protocoles de nombreuses marques (Gree, Midea, LG, Samsung, Daikin…) : le boîtier
fabrique le même message et l'envoie avec une LED infrarouge.

Le boîtier **écoute** aussi la vraie télécommande avec un **récepteur IR** : il sait toujours si la
clim est allumée et à quelle température.

### Les règles (fichier `regles.h`, testé sur ordinateur)

Chaque seconde, le boîtier regarde la situation et décide :

1. Clim éteinte → rien à faire.
2. Personne depuis 15 min → **éteindre** (sauf pendant la plage protégée, désactivée en salle de classe).
3. Réglée plus froid que 24 °C → **remonter à 24 °C**, une seule fois par allumage (si quelqu'un la
   rebaisse ensuite, on respecte son choix).
4. Encore 32 °C après 45 min de clim → **alerte** : filtre encrassé (très fréquent avec la poussière),
   fenêtre ouverte, ou manque de gaz.

Énergie économisée affichée : `E (kWh) = PUISSANCE_CLIM_W × temps évité / 1000` (borne haute, voir
rubrique 6).

### Schéma bloc

```
  ENTRÉES                          TRAITEMENT (ESP32)                   SORTIES
  Radar LD2410C (présence) ──┐                                     ┌──> LED IR 940 nm → climatiseur
  Récepteur IR (télécommande)├──> règles (regles.h) chaque seconde ├──> Tableau de bord web (téléphone)
  DHT22 (température)        │    + horloge (NTP, heure de Djibouti)├──> Journal des 12 derniers événements
  Heure (internet / DS3231)  ┘    + compteur de temps évité         └──> buzzer de préavis
  Bouton « prolonger » ──────┘                                           (lu par le tableau central, sur un PC)
```

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Comment couper la clim ? | Relais sur le 220 V ; prise connectée ; **infrarouge** | **Infrarouge** | Aucun travail sur le secteur (promis dans le dossier) ; pas de coupure brutale du compresseur ; permet aussi le mode éco (régler la température) |
| Comment détecter les occupants ? | PIR ; caméra ; CO₂ ; **radar 24 GHz** | **Radar LD2410C** | Voit les personnes immobiles ; aucune image (vie privée) ; ≈ 4 $ |
| Microcontrôleur | Arduino Uno ; ESP8266 ; **ESP32** | **ESP32** | Wi-Fi intégré (tableau de bord, heure par internet), assez de mémoire pour la bibliothèque IR et la page web ; même carte que les autres projets de la promotion |
| Savoir ce que fait la clim | Ne rien savoir ; capteur de courant sur le câble ; **écouter la télécommande** | **Récepteur IR** | Sans toucher au câble ; complété par l'alerte de température (option future : 2e capteur de température dans le souffle de la clim pour confirmer qu'elle tourne) |
| Température de la salle | DHT11 ; **DHT22** ; SHT31 | **DHT22** | Assez précis (± 0,5 °C), déjà géré par le code ; SHT31 possible plus tard |
| Interface | Écran sur le boîtier ; application ; **page web servie par l'ESP32** | **Page web** | Rien à installer, lisible sur n'importe quel téléphone du réseau |
| Alimentation | Pile ; batterie ; **chargeur USB sur prise** | **Chargeur USB 5 V certifié** | Le radar consomme en continu ; aucun entretien |

**Écarté (pour ne pas reposer la question) :** le relais sur le 220 V, le PIR, la caméra, la prise
connectée, le DHT11, le PLA (voir [`docs/materiel.md`](docs/materiel.md), § 5).

**Différences entre le code d'origine et l'usage en salle de classe.** Le code repris a été écrit pour
une **chambre** : il protège le sommeil avec un **mode nuit** (22 h – 7 h, jamais d'extinction
automatique). Pour une salle de classe, c'est l'inverse : la nuit, la salle **doit** être vide.
Décisions :
- la plage protégée est **désactivée** par défaut (`PLAGE_PROTEGEE_ACTIVE false`) ; la remettre sur `true` dans une chambre ;
- ont été ajoutés le 28/12/2026 : l'**arrêt programmé avec préavis et « prolonger »**, le **mode observation**, le **compteur mensuel en FDJ** et le
  **tableau de bord central**, promis dans le dossier (rubrique 10) ;
- le fil du radar débranché est lu comme « quelqu'un » : dans le doute, on laisse la clim allumée.

## 6. Dimensionnement et calculs

Résumé (détail et formules : [`docs/calculs.md`](docs/calculs.md)). **Toutes ces valeurs sont des
estimations.**

| Grandeur | Formule | Valeur estimée |
|---|---|---|
| Puissance d'une clim 12 000 BTU/h | P = 3,5 kW / EER 3 | ≈ 1,2 kW |
| Puissance moyenne (taux de charge 0,8) | P_moy = P × 0,8 | ≈ 0,96 kW |
| Économie, 2 h/j évitées, 22 j/mois | E = P_moy × 2 × 22 | ≈ 42 kWh/mois ≈ 11,8 $ ≈ **2 100 FDJ/mois** |
| Même calcul, salle à deux clims de 2 kW | — | ≈ 141 kWh/mois ≈ **7 000 FDJ/mois** |
| Consommation du boîtier | ≈ 0,9 W côté 5 V, ≈ 1,2 W à la prise | ≈ 0,86 kWh/mois ≈ 43 FDJ (≈ 2 % de l'économie) |
| Courant de la LED IR | (5 − 1,3 − 0,2) / 100 Ω | ≈ 35 mA (71 mA avec 47 Ω si la portée manque) |
| Courant de base du 2N2222 | (3,3 − 0,7) / 1 kΩ | ≈ 2,6 mA |
| Portée du radar | 8 portes × 0,75 m | ≈ 6 m |
| Retour sur investissement (boîtier ≈ 25 $) | coût / économie mensuelle | ≈ 1 à 4 mois selon le scénario |

**Marges et limites :** le compteur du tableau de bord multiplie le temps évité par une puissance
fixe : c'est une **borne haute**. L'économie réelle est plus faible (la clim reconsomme pour refroidir
la salle au retour) et se mesure par comparaison **semaine de référence / semaine active** au compteur
d'énergie (essais T11 et T12).

## 7. Matériel (nomenclature)

Résumé (détail, caractéristiques et matériel refusé : [`docs/materiel.md`](docs/materiel.md)).

| Pièce | Qté / boîtier | Rôle | Prix estimé | Statut |
|---|---|---|---|---|
| ESP32 DevKit V1 | 1 | Cerveau, Wi-Fi | ≈ 6 $ | À commander |
| Radar HLK-LD2410C | 1 | Présence, même immobile | ≈ 4 $ | À commander |
| LED IR 940 nm (TSAL6200) + 2N2222 + 100 Ω + 1 kΩ | 1 jeu | Envoyer les ordres | ≈ 1 $ | À commander |
| Récepteur IR VS1838B / TSOP38238 | 1 | Lire la télécommande | ≈ 1 $ | À commander |
| DHT22 (+ 10 kΩ) | 1 | Température de la salle | ≈ 4 $ | À commander |
| Chargeur USB 5 V / 1 A certifié + câble | 1 | Alimentation | ≈ 4 $ | À commander |
| Plaque à souder, barrettes, boîtier PETG, visserie | 1 lot | Montage | ≈ 3 $ | À commander / fablab |
| *(étape 8)* Bouton, buzzer, LED | 1 jeu | Préavis, « prolonger » | ≈ 1 $ | À commander |
| Wattmètre ou pince ampèremétrique | 1 (projet) | Mesurer la vraie puissance de la clim | ≈ 10–25 $ | À commander / emprunter |

**Où acheter :** en ligne (AliExpress, Amazon) ou commerces d'électronique de Djibouti : **fournisseurs
à compléter** (aucun n'a encore été contacté).

**Outillage :** fer à souder, multimètre, imprimante 3D (PETG) si disponible, ordinateur, téléphone.
Disponibilité au fablab : **à compléter**.

**Budget :** ≈ 22 à 25 $ par boîtier ; ≈ 90 à 105 $ pour tout le projet (prototype + 2 salles +
wattmètre). **Budget réel : à compléter.**

## 8. Alimentation et câblage

**Source :** un **chargeur USB 5 V / 1 A certifié** branché dans une prise existante de la salle.
Le boîtier ne contient **que du 5 V et du 3,3 V**. Le régulateur de la carte ESP32 fournit le 3,3 V.

**Règles :**
- **Masse commune** : tous les GND (ESP32, radar, DHT22, récepteur, transistor) sont reliés.
- Le **radar** est alimenté en **5 V** (il ne fonctionne pas bien en 3,3 V) ; sa sortie OUT est en
  3,3 V, compatible avec l'ESP32.
- Le **DHT22** et le **récepteur IR** sont alimentés en **3,3 V** : leurs sorties vont directement
  sur l'ESP32, qui n'accepte pas plus de 3,3 V sur ses broches.
- La **LED IR** est alimentée en 5 V à travers un **transistor** : une broche de l'ESP32 ne doit pas
  fournir les ≈ 35 mA de la LED.
- Pas de fusible nécessaire côté 5 V (le chargeur est limité et protégé) ; **aucune** liaison avec le
  220 V de la clim.

**Schéma (repris du dépôt d'origine) :**

```
  LED infrarouge (portée de plusieurs mètres grâce au transistor) :
    GPIO4 ──[1 kΩ]── base du 2N2222
    5 V ──[100 Ω]── (+) LED IR (−) ── collecteur du 2N2222
    émetteur du 2N2222 ── GND

  Récepteur VS1838B :  OUT → GPIO15   GND → GND   VCC → 3,3 V
  Radar LD2410C :      OUT → GPIO27   GND → GND   VCC → 5 V
  DHT22 :              DATA → GPIO26 (+ résistance 10 kΩ vers 3,3 V)   GND → GND   VCC → 3,3 V
```

| Élément | Broche ESP32 | Constante dans `config.h` |
|---|---|---|
| LED IR (via 2N2222) | GPIO4 | `BROCHE_IR_LED` |
| Récepteur IR | GPIO15 | `BROCHE_IR_RECEPTEUR` |
| Radar LD2410C (OUT) | GPIO27 | `BROCHE_PRESENCE` |
| DHT22 (DATA) | GPIO26 | `BROCHE_DHT` |
| Bouton « prolonger » (vers la masse) | GPIO32 | `BROCHE_BOUTON` |
| Buzzer actif (par un transistor) | GPIO25 | `BROCHE_BUZZER` |
| *(réservé)* UART du radar | GPIO16/17 | à créer |

**Placement :** la LED **face à la clim**, à moins de ≈ 6–8 m ; le radar **face aux tables**, à
1,5–2 m de haut. Schéma électrique dessiné (KiCad ou Fritzing) : **à compléter** dans `plans/`.

## 9. Fabrication et mécanique

Détail des étapes et des réglages : [`docs/fabrication.md`](docs/fabrication.md).

1. **Prototype sur plaque d'essai** : ESP32, récepteur IR, émetteur IR (contrôle de la LED avec
   la caméra d'un téléphone), radar, DHT22, un élément à la fois.
2. **Montage définitif** sur plaque à souder, ESP32 sur barrettes femelles (démontable).
3. **Boîtier imprimé en PETG** (≈ 235 °C buse / 80 °C plateau, parois 2 mm, remplissage 20 %),
   fenêtre pour l'infrarouge, aérations sur les côtés et en bas, fermeture par 4 vis. Le DHT22 est
   placé **hors** du boîtier ou dans un compartiment ventilé (sinon la chaleur de l'électronique
   fausse la mesure). Rien de métallique devant le radar.
4. **Installation en salle** (après autorisation) : à ≈ 2 m de haut, câble USB attaché le long du
   mur, étiquette d'information sans nom personnel.

Fichiers 3D et photos : **à compléter** (`plans/`, `docs/photos/`).

## 10. Programme

### Origine

Code repris du dépôt public **`hamdiahmedmoussa/Engineering-Project`**, branche
**`claude/projets-ingenierie`**, dossier **`coupure-clim/`** (et `commun/securite.h`, dont une copie
identique est dans le dossier du programme). Modifications faites en le recopiant ici :
- dans `config.exemple.h`, l'identifiant d'exemple du tableau de bord a été remplacé par
  `"responsable"` (pas de prénom dans un dépôt public) ;
- `commun/test_securite.cpp` est recopié dans `tests/test_securite.cpp` avec le chemin d'inclusion
  adapté. Rien d'autre n'a été modifié.

Les commentaires de `securite.h` parlent de `commun/securite.h` et d'un script
`outils/verifier-securite.sh` : ils existent dans le dépôt d'origine, pas dans celui-ci.

### Fichiers

| Fichier | Rôle |
|---|---|
| `firmware/coupure-clim/coupure-clim.ino` | Programme principal : infrarouge, capteurs, journal, serveur web |
| `firmware/coupure-clim/regles.h` | Les règles de décision (sans rien qui dépende de l'ESP32, donc testables sur ordinateur) |
| `firmware/coupure-clim/page.h` | Le tableau de bord (page web dans la mémoire de l'ESP32) |
| `firmware/coupure-clim/securite.h` | Mots de passe obligatoires, authentification Digest, protection contre les commandes d'autres sites |
| `firmware/coupure-clim/config.exemple.h` | Modèle des réglages, à copier en `config.h` (**jamais publié**, voir `.gitignore`) |
| `firmware/coupure-clim/salle.h` | Fonctions de la salle de classe : arrêt programmé, prolonger, temps évité, cumul par mois |
| `tests/test_salle.cpp` | Tests de `salle.h` et des règles, exécutés **par le compilateur** |
| `logiciel/central/` | Toutes les salles sur une page (Python, sur un PC) |
| `tests/test_regles.cpp` | Tests des règles, sur ordinateur |
| `tests/test_securite.cpp` | Tests des vérifications de mots de passe, sur ordinateur |

### Architecture

- **`loop()`** sans blocage : le serveur web répond en permanence ; la télécommande est écoutée en
  continu ; la température est lue toutes les 5 s ; la présence, la remise à zéro de minuit et les
  règles s'appliquent chaque seconde (`millis()`, pas de `delay()` dans la boucle).
- **`decider()`** (dans `regles.h`) prend une `Situation` (clim allumée ? consigne, présence, minutes
  sans présence, minutes depuis l'allumage, heure, température, mode éco déjà appliqué) et des
  `Reglages`, et rend une `Decision` (rien / éteindre / remonter la consigne, + alerte).
- **`envoyer()`** émet l'état voulu avec `IRac::sendAc()` (message complet, pas une simple bascule)
  et le retient ; **`ecouterTelecommande()`** décode les messages de la vraie télécommande avec
  `IRAcUtils::decodeToState()` pour garder l'état à jour.
- **Page web** : `/` (tableau de bord), `/etat` (JSON lu chaque seconde), `/commande` (POST,
  `action=allumer` ou `eteindre`, avec l'en-tête `X-Tableau: 1`). Toutes les pages demandent le mot
  de passe (Digest).
- **Mode simulation** (`MODE_SIMULATION true`) : sans capteurs ni clim, une « minute » dure une
  seconde ; on voit tout le scénario en 3 minutes.
- **Wi-Fi** : se connecte au réseau indiqué ; sinon crée son propre réseau (`Coupure-Clim`). L'heure
  vient d'internet (NTP, UTC+3).

### Bibliothèques (versions utilisées pour la compilation du 26/12/2026)

| Bibliothèque | Version |
|---|---|
| Carte **esp32 by Espressif** | 4.0.0 |
| **IRremoteESP8266** | 2.9.0 |
| **DHT sensor library** (Adafruit) | 1.4.7 |
| **Adafruit Unified Sensor** (demandée par la précédente) | 1.1.15 |

Le README d'origine conseille, si la compilation échoue dans IRremoteESP8266, d'installer sa dernière
version, puis en dernier recours la carte esp32 **2.0.17**.

### Configuration (`config.h`, non publié)

1. Copier `firmware/coupure-clim/config.exemple.h` en `config.h` (même dossier).
2. Remplir le Wi-Fi ; choisir **`MOT_DE_PASSE_TABLEAU`** (10 caractères minimum) et
   **`RESEAU_BOITIER_MOT_DE_PASSE`** (8 à 63 caractères). Avec les valeurs de l'exemple, **le
   programme refuse de compiler** (c'est voulu : elles sont publiques).
3. Régler `PROTOCOLE_CLIM` (étape de l'essai T3), `PUISSANCE_CLIM_W` (essai T10), les délais et
   seuils (`DELAI_SANS_PRESENCE_MIN`, `CONSIGNE_MIN`, `SEUIL_SURCHAUFFE_C`, etc.).
4. En salle de classe : laisser `PLAGE_PROTEGEE_ACTIVE false` ; choisir `ARRET_H` et `NOM_SALLE` (aussi réglables sur la page).

### Compiler, téléverser, tester

```bash
# Bibliothèques
arduino-cli lib install IRremoteESP8266 "DHT sensor library" "Adafruit Unified Sensor"
# Compilation (après avoir créé config.h)
arduino-cli compile --fqbn esp32:esp32:esp32:PartitionScheme=min_spiffs firmware/coupure-clim
# Téléversement (adapter le port)
arduino-cli upload -p COM3 --fqbn esp32:esp32:esp32:PartitionScheme=min_spiffs firmware/coupure-clim
# Tests sur ordinateur (g++ nécessaire)
g++ -std=c++17 -o test_regles tests/test_regles.cpp && ./test_regles
g++ -std=c++17 -o test_securite tests/test_securite.cpp && ./test_securite
```

Avec l'Arduino IDE : installer les mêmes bibliothèques, ouvrir `coupure-clim.ino`, choisir la carte
« ESP32 Dev Module », téléverser, puis ouvrir l'adresse affichée par le Moniteur série (115200 bauds).

**Wokwi :** pas de fichier `diagram.json` pour l'instant (Wokwi ne simule ni le radar LD2410 ni le
climatiseur) ; le **mode simulation** intégré remplace cette étape. Un `diagram.json` avec un bouton à
la place du radar et une LED à la place de l'émetteur est possible plus tard.

**Ce qui a été vérifié :**
- **19/12/2026 :** les deux programmes de `tests/` compilés avec **g++ 13.3.0** (`-std=c++17 -Wall`, sans avertissement) et exécutés : `test_regles` (16 vérifications `assert`) et `test_securite` (4 `static_assert`) affichent « Tous les tests passent. » (essai T0). Ces tests ne couvrent que `regles.h` et `securite.h`, pas le `.ino`.
- **Compilation ESP32 : réussie le 26/12/2026** (carte 4.0.0, essai T1) : vrais capteurs 1 230 079 octets (93 %), simulation 1 044 091 octets (79 %). Avant cela, une erreur empêchait le programme de compiler (appel `collectHeaders`) : corrigée. Les mots de passe d'exemple sont bien refusés. **Attention :** à 93 %, il reste ≈ 80 ko pour les fonctions à ajouter ; il faudra sans doute choisir un découpage de la mémoire avec plus de place pour le programme (à essayer).
- Aucun essai sur matériel (rien n'est encore commandé).

### Les fonctions de la salle de classe (écrites le 28/12/2026, jamais essayées sur une carte)

- **Arrêt à heure fixe** (18 h par défaut, réglable sur la page). Dix minutes avant : buzzer et message. Le préavis dure toujours 10 min, même si le
  boîtier démarre après l'heure prévue. Une clim rallumée après l'arrêt n'est plus coupée à heure fixe ce jour-là.
- **Prolonger** : bouton du boîtier ou de la page, pendant le préavis ; 30 min de plus à chaque fois, jamais après minuit. Hors préavis, si la salle
  semble vide, le bouton fait repartir l'attente de 15 min.
- **Mode observation** : tout est noté, rien n'est éteint (semaine de référence, essai T11).
- **Cumul par mois**, gardé 12 mois en mémoire (sauvegarde toutes les 10 min) : clim allumée, clim allumée dans une salle vide, temps évité, kWh et FDJ.
  Le temps évité est limité à **3 h par extinction** : personne ne sait quand la clim aurait été éteinte, et le compteur ne doit pas exagérer.
- **Plage protégée** : `PLAGE_PROTEGEE_ACTIVE false` dans une salle de classe. Le cas « début = fin », qui bloquait toute extinction, est corrigé.
- **Toutes les salles** : sur un PC, copier `logiciel/central/salles.exemple.json` en `salles.json` (jamais publié), puis `python central.py` et ouvrir
  `http://127.0.0.1:8090`. Le programme interroge chaque boîtier avec son mot de passe ; `historique.csv` garde une ligne par salle et par jour.

> **Découpage de la mémoire à choisir :** le programme est trop gros pour le réglage par défaut. Arduino IDE : *Outils → Partition Scheme →
> Minimal SPIFFS (1.9MB APP with OTA)*. En ligne de commande : `--fqbn esp32:esp32:esp32:PartitionScheme=min_spiffs`.

**Vérifié le 28/12/2026 :** Compilation ESP32 (carte 4.0.0, Minimal SPIFFS) réussie sur les serveurs de GitHub : vrais capteurs 1 239 655 octets (63 %), simulation 1 054 435 octets (53 %) ; tests des règles et de la page centrale réussis.

**Option restante :** lire la distance mesurée par le radar (UART) pour régler les fausses présences.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. Une étape n'est finie que lorsque son essai passe.
Les durées sont des **estimations** pour une équipe à temps partiel.

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Tests des règles sur ordinateur, compilation | T0, T1 | 1 séance | — |
| 1 | ESP32 seul en mode simulation, tableau de bord sur le téléphone | T2 | 1 séance | Étape 0, ESP32 reçu |
| 2 | Récepteur IR : trouver le protocole de la clim de la salle d'essai | T3 | 1 séance | Accès à la salle et à sa télécommande |
| 3 | Émetteur IR : allumer / éteindre la clim depuis le téléphone, mesurer la portée | T4 | 1–2 séances | Étape 2 |
| 4 | Radar seul : personne immobile, fausses présences, réglage des sensibilités | T5, T6 | 2 séances | LD2410C reçu |
| 5 | DHT22 contre un thermomètre | T7 | 1 séance | — |
| 6 | Boîtier complet au laboratoire, scénario complet, consommation | T8, T9 | 2 séances | Étapes 1 à 5 |
| 7 | Montage définitif et boîtier PETG | Boîtier fermé qui repasse T8 | 2–3 séances | Étape 6, imprimante 3D |
| 8 | Fonctions « salle de classe » (programme écrit le 28/12/2026) : essayer arrêt programmé, préavis, prolonger | T14 | 1 séance | Étape 6 |
| 9 | Salle pilote : mesure de la clim (T10), semaine de référence (T11), mois actif (T12) | Rapport chiffré kWh et FDJ | ≈ 6 semaines | **Autorisation de l'administration**, étapes 7 et 8 |
| 10 | Deuxième salle + tableau de bord central | Les deux salles visibles sur une seule page, sécurité (T13) | 3–4 séances + 1 mois de mesure | Étape 9 |

**Jalons :** démonstration en simulation (fin étape 1) ; clim pilotée au labo (fin étape 6) ; premier
mois mesuré (fin étape 9). Dates : **à compléter**.

## 12. Essais

Fiches détaillées : [`docs/essais.md`](docs/essais.md).

| N° | Essai | Méthode (résumé) | Résultat attendu | Statut |
|---|---|---|---|---|
| T0 | Tests sur ordinateur | `g++` sur `tests/` | « Tous les tests passent. » pour les 2 programmes | **Réussi le 19/12/2026** (g++ 13.3.0, 2 programmes sur 2) |
| T1 | Compilation ESP32 | `arduino-cli compile` | Sans erreur | **Réussi** le 26/12/2026 (93 % avec les vrais capteurs) |
| T2 | Simulation | ESP32 seul, `MODE_SIMULATION true` | Scénario complet visible en 3 min sur le téléphone | À faire |
| T3 | Protocole IR | Récepteur + télécommande de la salle | Protocole reconnu | À faire |
| T4 | Portée IR | 10 allumages / extinctions | 10/10 | À faire |
| T5 | Radar, personne immobile | Personne immobile 10 min, 3 positions dont la plus lointaine | Détectée 10/10 à chaque position | À faire |
| T6 | Radar, fausses présences | Salle vide, clim et ventilateurs en marche | « Personne » en < 2 min et aucune fausse présence > 1 min en 30 min | À faire |
| T7 | DHT22 | 3 relevés contre un thermomètre | Écart ≤ 1 °C | À faire |
| T8 | Scénario complet | Labo, délai 5 min | 4 règles observées, journal juste à ± 1 min | À faire |
| T9 | Consommation boîtier | Wattmètre USB | ≤ 1,5 W | À faire |
| T10 | Puissance de la clim | Wattmètre / service technique | Valeur mesurée, reportée dans `PUISSANCE_CLIM_W` | À faire |
| T11 | Semaine de référence | Mode observation, 5 jours de cours | kWh de référence | À faire (autorisation) |
| T12 | Mois actif | Mode actif, 1 mois | 0 extinction devant étudiants ; kWh et FDJ économisés | À faire (autorisation) |
| T13 | Sécurité web | Sans mot de passe, puis `POST` sans en-tête `X-Tableau` | 401 puis 403 | À faire |
| T14 | Arrêt programmé | Préavis 10 min avant, « prolonger » | Préavis entendu, report de 30 min, arrêt à l'heure | À faire |

**Essais déjà faits par l'équipe sur du vrai matériel :** aucun n'est documenté pour l'instant
(**à compléter** : le dossier de présentation indique que d'autres projets ont fait l'objet de
premiers essais ; si c'est le cas pour U-05, ajouter les mesures et photos).

## 13. Sécurité

Le boîtier ne contient que du **5 V**. Mais il est alimenté par une prise du **secteur (≈ 220–230 V,
50 Hz)** et il est installé près d'un climatiseur de **1 à 4 kW** : le **risque secteur est le plus
grave** du projet (électrocution, incendie). Il se supprime par une règle : **on ne touche jamais au
circuit 220–230 V**, et on ne branche que du matériel certifié.

### Sécurité du secteur 220–230 V (à lire avant tout branchement)

1. **Le boîtier ne fait aucune liaison avec le secteur.** La commande se fait par lumière infrarouge.
   Pas de relais, pas de prise coupée, pas de fil dénudé, pas de câble de la clim ouvert.
2. **Le seul contact avec le secteur est le chargeur USB** : marquage **CE**, boîtier plastique intact,
   fiche adaptée à la prise de la salle. **Interdits :** chargeur sans marque ni fiche de faible qualité
   (les faux chargeurs ont souvent un isolement insuffisant entre le secteur et le 5 V), chargeur
   fissuré, tordu, brûlé ou qui chauffe fort (on le remplace), **ouvrir** un chargeur, multiprise bricolée
   ou rallonge enroulée. Le chargeur reste branché sur une prise **fixe en bon état**, jamais sur une
   prise qui chauffe ou qui est lâche.
3. **Aucune intervention sur la clim :** ni son capot, ni sa prise, ni son disjoncteur, ni le tableau.
   Tout ce qui touche au 220–230 V (pose d'une pince ampèremétrique, déplacement d'une prise,
   raccordement) est fait **uniquement par un électricien habilité** du service technique, avec
   **consignation** (disjoncteur coupé, cadenassé, absence de tension vérifiée).
4. **Mesure de la puissance de la clim (essai T10)** : soit un **wattmètre enfichable** CE entre la prise
   et la clim si celle-ci est sur une prise standard et si le courant du wattmètre est supérieur à celui
   de la clim (16 A en général ; **vérifier la plaque de la clim**), soit une mesure faite par
   l'électricien. Un wattmètre enfichable ne se branche **jamais** sur un câble coupé, et on ne l'ouvre
   pas. On ne fait **jamais** de mesure « à la main » sur des fils sous tension.
5. **Protection de l'installation :** vérifier avec le service technique que la prise est protégée par un
   **disjoncteur** (et si possible un **différentiel 30 mA**). Le boîtier ne doit pas être branché sur
   un circuit qu'on soupçonne défectueux.
6. **Avant d'intervenir sur le boîtier :** **débrancher le chargeur de la prise** (pas seulement le câble
   USB), mains sèches, pas de bijoux métalliques. Un seul fil à la fois sur la plaque d'essai.
7. **Humidité, sel et poussière :** à Djibouti, l'air salin et l'humidité dégradent les prises et les
   chargeurs. Pas de prise ni de chargeur humide, rouillé ou couvert de dépôt blanc ; ne jamais nettoyer
   avec de l'eau un boîtier branché ; chargeur hors de portée de l'eau (condensation sous la clim).
8. **Incendie :** boîtier en **PETG** (le PLA ramollit), aérations, aucun papier ni tissu posé dessus,
   pas de modification du chargeur, extincteur **CO₂** de la salle repéré. Si une odeur de brûlé ou une
   étincelle apparaît : couper au **disjoncteur** (via le responsable de la salle), ne pas arroser.
9. **Personnes :** en cas d'électrisation, **ne pas toucher la victime** avant d'avoir coupé le courant
   (disjoncteur) ; appeler les secours. Le numéro d'urgence local est **à compléter** par l'équipe.
10. **Travail en hauteur :** escabeau stable, à deux, jamais sur une chaise ni une table.

### Autres risques

| Risque | Protection prévue |
|---|---|
| Électrocution, incendie (secteur) | Aucune intervention sur la clim, sa prise ou le tableau électrique ; seul un **chargeur USB certifié (CE)** est branché sur une prise existante. Toute mesure sur le câble de la clim (pince ampèremétrique) est faite par le **service technique** de l'université. |
| Chaleur dans le boîtier | ≈ 1 W seulement ; boîtier PETG aéré ; pas au soleil direct. |
| Chute ou arrachement | Boîtier fixé solidement à ≈ 2 m ; câble attaché le long du mur ; travail sur escabeau à deux. |
| **Clim coupée devant des étudiants** (inconfort, malaise par forte chaleur) | Radar qui voit les personnes immobiles ; délai de 15 min ; réglage des sensibilités **du côté de la présence** ; préavis et bouton « prolonger » (étape 8) ; la **télécommande reste toujours prioritaire** ; essai T12 avec suivi des plaintes. En cas de doute, le boîtier est débranché. |
| Usure du compresseur (redémarrages trop fréquents) | Délai minimal de 5 min, 15 min par défaut ; ordres IR « propres » (comme la télécommande), jamais de coupure de courant. |
| LED infrarouge et radar | Puissances très faibles (LED de télécommande ; radar 24 GHz de quelques milliwatts, bande libre) : pas de risque connu pour les yeux ni la santé. |
| Piratage (quelqu'un éteint toutes les clims) | Mots de passe obligatoires (le programme refuse de compiler avec ceux de l'exemple), authentification Digest, en-tête `X-Tableau` contre les commandes venant d'autres sites, pas de mise à jour par le Wi-Fi. À faire : réseau séparé pour les boîtiers, mots de passe différents par boîtier, boîtier fermé par vis (pas d'accès au port USB). Détail dans `SECURITE.md` du dépôt d'origine. |
| Vie privée | Le radar ne fait **aucune image** ; le journal ne contient que « présence / absence » de la salle, jamais de nom. Les relevés ne sont pas publiés avec des horaires de cours nominatifs. |

**Règles pendant les essais :** débrancher l'USB avant de modifier un fil ; jamais d'essai sur une
clim sans l'accord du responsable de la salle ; un enseignant ou le service technique est prévenu
avant toute installation ; **autorisation écrite de l'administration** avant l'étape 9.

## 14. Coût, énergie et impact

| | Estimation |
|---|---|
| Coût d'un boîtier | ≈ 22 à 25 $ (≈ 3 900 à 4 400 FDJ) |
| Consommation du boîtier | ≈ 1,2 W, ≈ 0,86 kWh/mois ≈ 43 FDJ/mois |
| Économie d'une salle (1 clim, 2 h/j évitées) | ≈ 42 kWh/mois ≈ **2 100 FDJ/mois** |
| Économie d'une salle (2 clims de 2 kW, 2 h/j) | ≈ 141 kWh/mois ≈ **7 000 FDJ/mois** |
| Retour sur investissement | ≈ 1 à 4 mois de cours |
| 100 salles (scénario 2 h/j, 1 clim) | ≈ 4 200 kWh/mois ≈ **210 000 FDJ/mois** |

Ce sont des **estimations brutes** (sans effet rebond). Le vrai chiffre viendra de l'essai T12 : c'est
le cœur du projet (« mesurer les économies réelles, en francs, dans notre propre université »).

**À grande échelle :** moins d'électricité importée ou produite, des factures plus basses pour les
établissements publics, et une habitude d'**économie mesurée** plutôt que supposée. Le nombre de salles
climatisées à Djibouti n'est pas connu : **à compléter**.

## 15. Entretien et durabilité

- **Chaleur :** boîtier en PETG, électronique ≈ 1 W ; composants choisis pour plus de 60 °C
  (DHT22 jusqu'à 80 °C ; ESP32 et LD2410 jusqu'à 85 °C d'après leurs fiches, à vérifier sur les
  modules achetés).
- **Poussière :** boîtier fermé, aérations sur les côtés et en bas ; **essuyer la fenêtre infrarouge**
  chaque mois. L'alerte « la clim ne refroidit plus » rappelle aussi de **nettoyer les filtres de la
  clim**, très vite encrassés à Djibouti (gain d'énergie supplémentaire).
- **Air salin :** soudures propres, vernis de protection (tropicalisation) possible sur la carte ;
  éviter les salles ouvertes face à la mer pour le pilote.
- **Pièces d'usure :** aucune pièce mobile. Le chargeur USB est la pièce la plus fragile (le
  remplacer s'il chauffe).
- **Logiciel :** pas de mise à jour par le Wi-Fi (choix de sécurité) : une mise à jour se fait au câble
  USB. Garder `config.h` de chaque salle en lieu sûr (hors du dépôt).
- **Changement de clim :** si la marque change, refaire l'essai T3 et changer `PROTOCOLE_CLIM`.

## 16. Résultats et conclusion

**À compléter** au fil des essais. État au 19/12/2026 :
- **Ce qui existe :** un programme complet pour une pièce (règles testables, infrarouge, radar,
  tableau de bord protégé, compteur de temps évité), repris du dépôt d'origine ; ses tests sur
  ordinateur passent (essai T0). Il compile pour ESP32 (essai T1, 26/12/2026).
- **Ce qui manque :** le matériel, les essais réels, les fonctions propres à la salle de classe
  (arrêt programmé, préavis, prolonger, mode observation, compteur mensuel en FDJ, tableau de bord
  central), et l'autorisation de l'administration.
- **Écart estimations / mesures :** pas encore de mesure.
- **Améliorations possibles :** réunir ce boîtier et le compteur d'énergie de la promotion dans un seul
  boîtier qui **mesure** la consommation et **pilote** la clim ; capteur de CO₂ pour la qualité de
  l'air ; 2e capteur de température dans le souffle de la clim pour confirmer qu'elle tourne.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| Avant 12/2026 | Programme de base écrit (dépôt `Engineering-Project`, dossier `coupure-clim/`). Date exacte : à compléter. |
| 11/12/2026 | Création de ce dossier : code recopié, rapport selon le modèle, nomenclature, calculs, fiches d'essais. Point relevé : plage « nuit » permanente si début = fin. |
| À compléter | Commande du matériel, demande d'autorisation à l'administration. |
| 19 décembre 2026 | Relu et corrigé : tests C++ hôte exécutés avec g++ 13.3.0 (2/2 réussis) ; espaces réservés « RESULTAT_… » supprimés (T1 : compilation ESP32 non vérifiée ici) ; rubrique 13 : sécurité secteur 230 V détaillée ; tableau des essais aligné sur `docs/essais.md` ; piège « début = fin » confirmé par un calcul (1440 min sur 1440 en « nuit »). Calculs refaits : valeurs inchangées et cohérentes. |
| 26 décembre 2026 | Essai T1 : une erreur empêchait le programme de compiler (appel `collectHeaders`) : corrigée. Compilation ESP32 réussie : vrais capteurs 1 230 079 octets (93 %), simulation 1 044 091 octets (79 %). Pas encore essayé sur une carte. |
| 28 décembre 2026 | Fonctions de la salle de classe écrites : arrêt programmé, préavis, prolonger, observation, cumul par mois en FDJ, page de toutes les salles. Compilation ESP32 (carte 4.0.0, Minimal SPIFFS) réussie sur les serveurs de GitHub : vrais capteurs 1 239 655 octets (63 %), simulation 1 054 435 octets (53 %). Pas encore essayé sur une carte. |

## 18. Références et licences

- **Code d'origine :** dépôt GitHub public `hamdiahmedmoussa/Engineering-Project`, branche
  `claude/projets-ingenierie`, dossiers `coupure-clim/` et `commun/`, et `SECURITE.md`. Licence du
  dépôt : **à compléter** (aucun fichier de licence repéré).
- **IRremoteESP8266** (crankyoldgit) : bibliothèque des protocoles infrarouges de climatiseurs, licence
  LGPL-2.1. <https://github.com/crankyoldgit/IRremoteESP8266>
- **DHT sensor library** et **Adafruit Unified Sensor** (Adafruit) : licence MIT / Apache-2.0
  (voir chaque bibliothèque).
- **Arduino-ESP32** (Espressif) : cœur de la carte, licence LGPL-2.1.
- **Hi-Link HLK-LD2410C** : fiche technique et manuel du protocole série (site de Hi-Link) ;
  application HLKRadarTool.
- Fiches techniques : **Vishay TSAL6200** (LED IR 940 nm), **TSOP382xx** / VS1838B (récepteur 38 kHz),
  **2N2222A**, **AM2302/DHT22**.
- **Africa Energy Portal** : prix de l'électricité à Djibouti (≈ 0,28 $/kWh, 2022).
- **Trésor français, fiche pays Djibouti** : importations d'électricité.
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027 : fiche U-05.
