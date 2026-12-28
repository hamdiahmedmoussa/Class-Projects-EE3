# E-03 · La main bionique

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py e03`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (projets d'exploration scientifique).

> **Question posée :** peut-on commander une main artificielle avec l'activité électrique des muscles ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important :** une personne porte des électrodes collées sur la peau. Le brassard est **toujours sur
> batterie** et n'a **aucun fil** vers la main, un PC ou un appareil branché sur le secteur : la liaison se
> fait par radio. Aucun essai sur une personne avant la vérification de sécurité E1 (rubrique 13).
> Ce prototype est un **démonstrateur pédagogique**, pas un appareil médical.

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
| Code | **E-03** |
| Titre | La main bionique |
| Catégorie | II : projets d'exploration scientifique |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Bonne** : capteurs accessibles ; la reconnaissance de plusieurs gestes est l'étape la plus exigeante |
| Points de vigilance (dossier) | **Qualité du contact des électrodes**, **isolation électrique de l'utilisateur** |
| Projet voisin | E-02 (bras et main robotiques) : même type de main à tendons, mêmes servos, même ESP32 + PCA9685 |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 378 USD ≈ 67 200 FDJ ; ≈ 435 USD ≈ 77 300 FDJ avec 15 % d'imprévus, **frais de port et de douane non compris** (rubrique 7) |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Acquisition : capteurs EMG du commerce, canal fait maison sur fantôme puis sur le bras | À faire |
| 2 | Main imprimée en 3D commandée au clavier, mesure de la force | À faire |
| 3 | Ouvrir / fermer par les muscles (tout-ou-rien, puis deux sites proportionnels avec dosage de la force) | À faire |
| 4 | Reconnaissance de plusieurs gestes (classifieur LDA embarqué) | À faire |
| 5 | Endurance, démonstration, rapport chiffré | À faire |

## 2. Problème et contexte

### Ce que le projet cherche à montrer

Quand un muscle se contracte, ses fibres produisent de petits courants électriques. À la surface de la
peau, on recueille une tension de **quelques dizaines de microvolts à quelques millivolts** :
l'**électromyogramme** (EMG). Le défi annoncé dans le dossier est de capter et d'interpréter ces signaux à
travers la peau, malgré le bruit du réseau électrique (50 Hz), les mouvements des câbles et la sueur, puis
de s'en servir pour commander une main.

C'est le principe des **prothèses myoélectriques** : chez une personne amputée de la main, les muscles de
l'avant-bras restant fonctionnent encore ; des électrodes dans l'emboîture de la prothèse captent leur
activité et commandent un moteur.

Pour qui : les étudiants (électronique analogique, traitement du signal, commande, mécanique) ; à plus long
terme, les personnes amputées, si le projet se poursuit avec des professionnels de l'appareillage.

### Pourquoi à Djibouti

- C'est d'abord un projet **d'exploration scientifique** (catégorie II) : une chaîne de mesure complète,
  de l'électrode jusqu'au moteur, avec des signaux très faibles.
- Le dossier vise aussi un intérêt pratique : une main commandée par les muscles **pour une fraction du prix
  d'une prothèse importée**, avec des pièces **imprimées et réparables sur place**. Une main
  myoélectrique du commerce coûte de l'ordre de plusieurs milliers à plusieurs dizaines de milliers de
  dollars (ordre de grandeur souvent cité, à vérifier), sans compter l'importation et l'entretien par le
  fabricant. Une pièce cassée d'une main imprimée se réimprime en quelques heures.
- La chaleur, la poussière et l'air salin de Djibouti imposent des choix : PETG plutôt que PLA, électronique
  dans un boîtier fermé, essais dans une salle non climatisée pour voir l'effet de la **sueur** sur les
  électrodes (essai E12).
- Le nombre de personnes amputées à Djibouti et l'offre locale d'appareillage : **à compléter** (aucune
  source vérifiée à ce jour ; à demander aux encadrants ou au ministère de la Santé).

### Ce qui existe déjà

| Solution | Principe | Ce qu'on en retient |
|---|---|---|
| Prothèses myoélectriques du commerce | 2 électrodes (fléchisseurs / extenseurs), moteur électrique ; les plus récentes reconnaissent des gestes | La commande « à deux sites » est la référence ; on la reproduit en phase 3 |
| Mains imprimées e-NABLE | Mécaniques, commandées par le mouvement du poignet ou du coude, sans électronique | Peu chères, mais il faut un poignet fonctionnel |
| Main InMoov (open source) | Main robotique à tendons, 5 servos | Base mécanique retenue (comme E-02) |
| Brunel Hand / Open Bionics, HACKberry (open source) | Mains de prothèse imprimées, moteurs plus compacts | Idées pour une version plus légère (rubrique 16) |
| Capteurs MyoWare, OYMotion (Gravity) | Cartes EMG prêtes à l'emploi | Utilisées pour avancer vite et comparer au canal fait maison |

Ce que le projet apporte : une chaîne complète **mesurée** (gain, bande, taux de reconnaissance, délai,
force), un canal d'amplification **fait maison** compris étage par étage, et une main réparable localement.

## 3. Objectif et cahier des charges

**Objectif :** commander une main imprimée en 3D à 5 doigts par l'EMG de l'avant-bras, pour l'ouvrir, la
fermer, reconnaître plusieurs gestes et doser la force de serrage, en mesurant le taux de reconnaissance,
le délai de réaction et la force.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Qualité du signal | Rapport signal/bruit (RMS contraction / RMS repos) ≥ 10 sur chaque canal | E2, E3 |
| Canal fait maison | Gain ≈ 1 000 ± 20 %, bande 20-450 Hz à − 3 dB, bruit ramené à l'entrée < 5 µV eff. | E0 |
| Ouvrir / fermer | Taux ≥ 95 % sur 40 commandes ; ≤ 1 mouvement parasite en 2 min au repos | E6 |
| Plusieurs gestes (repos, ouvrir, fermer, pince, pointer) | Hors ligne ≥ 85 % (3 gestes : ≥ 90 %) ; en ligne ≥ 80 % sur 100 commandes | E9, E10 |
| Délai de réaction | Début du mouvement ≤ 300 ms après le début de la contraction ; fermeture complète ≤ 1 s | E11 |
| Force de serrage | Prise globale ≥ 15 N ; pince ≥ 3 N ; tenir une bouteille de 0,5 L pendant 30 s | E5, E8 |
| Dosage de la force | 3 niveaux distincts (≈ 3, ≈ 8, ≥ 15 N) commandés par l'intensité de la contraction | E7 |
| Fiabilité dans la durée | Taux en baisse de moins de 10 points sur 30 min sans recalibrer ; servos < 60 °C | E12 |
| Masse main + avant-bras | ≤ 800 g | E4 (pesée) |
| Autonomie du brassard | ≥ 8 h | Calcul + E12 |
| Isolation de l'utilisateur | Aucun chemin électrique entre les électrodes et le secteur | E1 |
| Réaction aux pannes | Liaison perdue ou contact douteux → la main **garde** sa position ; arrêt d'urgence coupe les servos | S0, E1 |

Contraintes :

- **Budget** : ≈ 435 USD avec imprévus (rubrique 7) ; budget disponible **à compléter**.
- **Climat** : chaleur (pièces en PETG, servos surveillés en température), poussière (boîtiers fermés), air
  salin (connecteurs à l'abri, rangement au sec).
- **Sécurité** : brassard sur batterie, radio seulement, électrodes sur un seul avant-bras, volontaires
  informés (rubrique 13).
- **Données** : les enregistrements EMG sont des données personnelles : codes à la place des noms.
- **Délai** : à compléter.

## 4. Principe de fonctionnement

### La physique en termes simples

1. Le cerveau envoie un ordre au muscle par un nerf. Chaque fibre du muscle qui reçoit l'ordre produit un
   petit signal électrique (potentiel d'action) qui se propage le long de la fibre.
2. Des milliers de fibres se déclenchent à des instants différents : à la surface de la peau, leurs signaux
   s'additionnent en un signal qui ressemble à un **bruit** dont l'amplitude augmente avec la force de la
   contraction (≈ 0,05 à 5 mV, fréquences ≈ 20 à 450 Hz).
3. On mesure la **différence** de tension entre deux électrodes posées sur le même muscle (mesure
   différentielle), par rapport à une troisième électrode de **référence** posée sur un os. Le parasite du
   réseau électrique (50 Hz) arrive presque pareil sur les deux électrodes (mode commun) : l'amplificateur
   d'instrumentation le supprime en grande partie.
4. Le signal est **amplifié** (≈ × 1 000), **filtré** (20-450 Hz), puis **numérisé** (2 000 échantillons par
   seconde et par canal).
5. Le microcontrôleur découpe le signal en **fenêtres** de 200 ms, calcule des **caractéristiques**
   (amplitude moyenne, longueur de la courbe, passages par zéro, changements de pente) et un
   **classifieur** décide du geste. L'amplitude donne en plus l'**intensité** voulue, qui sert à doser la force.
6. La main reçoit le geste et l'intensité, et des **servos** tirent des **tendons** qui plient les doigts.

Formules utiles :

```
Mesure différentielle :   V_sortie = G × (V+ − V−)          G ≈ 1 000
Gain de l'AD623 :         G1 = 1 + 100 kΩ / R_G
Filtres du 2ᵉ ordre :     f0 = 1 / (2π √(R1 R2 C1 C2))
Amplitude moyenne :       MAV = (1/N) Σ |xᵢ|
Classifieur LDA :         g_k = Σ w_kj zⱼ + b_k  →  geste = celui qui a le plus grand score
Tendon :                  course = r × θ ;  force = couple / rayon de poulie
```

### Schéma bloc

```
  ┌──────────────── BRASSARD (sur l'avant-bras, batterie USB) ────────────────┐
  │ électrodes ─► capteur EMG 1 (MyoWare, fléchisseurs) ─┐                    │
  │ électrodes ─► capteur EMG 2 (MyoWare, extenseurs)  ──┼─► ADC ─► ESP32 ──┐ │
  │ électrodes ─► canal 3 fait maison (AD623 + filtres) ─┘    filtres,     │ │
  │                                                           fenêtres,    │ │
  │ LED « contact douteux », bouton de calibration            LDA          │ │
  └────────────────────────────────────────────────────────────────────────┼─┘
                                         radio ESP-NOW (aucun fil)         │
                                         geste + intensité + qualité  ◄────┘
  ┌──────────────── MAIN (sur support de table, bloc 6 V) ─────────────────────┐
  │ ESP32 ─(I²C)─► PCA9685 ─► 5 servos ─► tendons ─► 5 doigts imprimés         │
  │   ▲   └(I²C)─► INA219 (courant)       FSR pouce / index ─► ADC (force)     │
  │   └── USB ─► PC (enregistrement, entraînement du classifieur)              │
  │ Arrêt d'urgence + fusible 5 A sur le + des servos                          │
  └────────────────────────────────────────────────────────────────────────────┘
```

## 5. Choix de conception

| Question | Options étudiées | Critères | Choix retenu et pourquoi |
|---|---|---|---|
| Capteurs EMG | (a) cartes du commerce ; (b) chaîne faite maison ; (c) module cardiaque AD8232 | Fiabilité, délai, apprentissage, coût | **(a) pour 2 canaux + (b) pour le 3ᵉ** : on avance vite avec des capteurs éprouvés, et on construit quand même la partie « amplification et filtrage » promise, mesurée étage par étage. (c) écarté : filtres réglés pour l'ECG. |
| Nombre de canaux | 1, 2, 3, 4 ou plus | Gestes reconnaissables, coût, nombre d'électrodes | **3** : 2 suffisent pour ouvrir / fermer ; un 3ᵉ aide à distinguer la pince et le pointer. 4 et plus : plus cher, plus long à poser. |
| Isolation de l'utilisateur | (a) brassard sur batterie + radio ; (b) tout sur un seul ESP32, câble USB vers le PC ; (c) isolateur USB | Sécurité, simplicité | **(a)** : aucun chemin électrique possible vers le secteur, quelle que soit la panne côté main ou PC. (c) seulement en secours. Même principe que le gant d'E-02 (ESP-NOW). |
| Microcontrôleur | ESP32, Arduino Uno, STM32, Raspberry Pi | ADC rapide, calcul, radio, prix, compatibilité E-02 | **ESP32** : ADC 12 bits assez rapide, 240 MHz, ESP-NOW intégré, déjà utilisé par E-02. |
| Reconnaissance des gestes | Seuils ; LDA ; SVM ; réseau de neurones | Fiabilité avec peu de données, calcul embarqué, compréhension | **Seuils puis LDA** : la LDA est le classifieur de référence de la commande myoélectrique, rapide à entraîner, quelques dizaines de multiplications par décision. Réseau de neurones : plus tard si la LDA plafonne. |
| Caractéristiques | Temporelles (MAV, WL, ZC, SSC) ; fréquentielles (FFT) | Calcul, efficacité connue | **Temporelles** (Hudgins) : simples et efficaces. |
| Main | InMoov ; Brunel Hand ; HACKberry ; dessin propre | Documentation, prix, robustesse, compatibilité E-02 | **InMoov** : très documentée, déjà choisie par E-02 (échange de pièces et d'expérience). Licence non commerciale : dessin propre si production locale plus tard. |
| Actionneurs | Servos de modélisme ; micromoteurs à réducteur et vis sans fin ; vérins linéaires | Prix, commande, force, masse | **Servos 15 kg·cm** (comme E-02) : commande simple en position. Les micromoteurs à vis sans fin (tiennent la prise sans courant, plus légers) sont l'amélioration prévue. |
| Nombre de servos | 3 (pouce, index, 3 autres doigts ensemble) ; 5 | Gestes, prix, masse | **5** : un par doigt, même code que E-02. 3 servos reste la solution de repli si la masse ou le budget posent problème. |
| Mesure de la force | Cellule de charge ; FSR ; courant des servos | Précision, utilisable pendant la saisie | **Les trois** : cellule pour la mesure de référence (E5, E7), FSR et courant pour la régulation en direct. |
| Matériau | PLA, PETG, ABS, TPU | Chaleur de Djibouti, facilité d'impression | **PETG** pour la structure, **TPU** pour les embouts (adhérence). PLA écarté (ramollit vers 55-60 °C), ABS écarté (odeur, déformation à l'impression). |

Écarté et pourquoi (pour ne pas reposer la question) : électrodes « maison » (pièces, aluminium) : contact
instable et peu hygiénique ; convertisseur ADS1115 : trop lent ; alimentation du brassard par le secteur ou
par un PC branché : interdit (rubrique 13) ; LiPo nue sur le bras : risque d'incendie.

## 6. Dimensionnement et calculs

Détail complet, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Résumé (estimations) :

| Grandeur | Valeur estimée | Calcul (`calculs.md`) | Vérifié par |
|---|---|---|---|
| Gain total de la chaîne | ≈ 1 000 (AD623 × 5, étage de gain × 201) | §1, §2 | E0 |
| Tension continue d'électrodes tolérée | ≈ ± 220 mV (grâce au petit gain du 1ᵉʳ étage) | §2.2 | E3 |
| Passe-haut / passe-bas | 20,3 Hz (Q 0,70) / 447 Hz (Q 0,74) | §2.4, §2.6 | E0 |
| Courant maximal possible dans la peau en cas de panne | ≈ 7,5 µA (résistances de 220 kΩ) | §2.3 | E1 |
| Bruit ajouté par ces résistances | ≈ 1,8 µV eff. | §2.3 | E0 |
| Échantillonnage | 2 000 Hz par canal, 6 000 éch./s au total | §3 | S0, E2 |
| Résolution ramenée à l'entrée | ≈ 0,8 µV par pas de l'ADC | §3 | E2 |
| Fenêtre / décision | 200 ms / toutes les 50 ms | §4.2 | E9, E11 |
| Délai de réaction | ≈ 170 à 280 ms (≈ 220 ms en moyenne) jusqu'au début du mouvement | §5 | E11 |
| Course d'un tendon / rotation du servo | ≈ 28 mm / ≈ 161° (poulie de 10 mm) | §6.1 | E4 |
| Tension du tendon (40 % du blocage) | ≈ 59 N, ≈ 31 N après frottements | §6.2, §6.3 | E5 |
| Force de serrage | pince ≈ 2,7 N ; prise globale ≈ 23 N | §6.4 | E5 |
| Force nécessaire pour une bouteille de 0,5 L | ≈ 5 N (≈ 10 N avec sécurité ×2) | §6.5 | E8 |
| Masse main + avant-bras | ≈ 670 à 770 g (E-02 estime ≈ 900 g : fourchette peut-être optimiste) | §6.7 | E4 |
| Courant des servos | ≈ 1,5 A en mouvement, ≈ 4 A en serrage, pire cas ≈ 12 A (empêché par le programme) | §7.1 | E5 |
| Autonomie du brassard | ≈ 39 h (batterie 10 000 mAh, ≈ 0,8 W) | §7.3 | E12 |
| Répétitions nécessaires | 40 (ouvrir/fermer), 100 (5 gestes) pour ± 7 à 8 points | §9 | — |
| Coût de l'énergie pendant le projet | ≈ 0,76 kWh ≈ 0,21 USD ≈ 38 FDJ | §10 | — |

## 7. Matériel (nomenclature)

Tableau complet (références, caractéristiques, rôle, prix, statut) et **matériel à éviter** :
[`docs/materiel.md`](docs/materiel.md). Tous les prix sont des **estimations** hors port et douane ;
aucun fournisseur à Djibouti vérifié ; tout est **à commander**.

| Partie | Principaux éléments | Estimation |
|---|---|---|
| Brassard | ESP32, 2 capteurs MyoWare 2.0 (ou OYMotion), électrodes Ag/AgCl (150), canal fait maison (AD623, MCP6004, MCP1700, passifs), batterie USB 10 000 mAh, bandes à scratch | ≈ 172 USD |
| Main | ESP32, PCA9685, 6 servos 15 kg·cm (dont 1 de rechange), bloc 6 V / 6 A, fusible, arrêt d'urgence, INA219 + shunt 0,01 Ω, 2 FSR 402, fil tressé, visserie, PETG 1 kg, TPU 0,5 kg | ≈ 180 USD |
| Mesure | Cellule 5 kg + HX711, isolateur USB optionnel | ≈ 26 USD |
| **Total** | | **≈ 378 USD ≈ 67 200 FDJ** |
| Avec 15 % d'imprévus | | **≈ 435 USD ≈ 77 300 FDJ** |

Outillage : imprimante 3D PETG/TPU, fer à souder, multimètre, oscilloscope et générateur (seulement sur le
fantôme, E0), téléphone filmant à 240 images/s. Disponibilité au fablab : **à compléter**.

Budget réel : **à compléter**. Possibilité d'emprunter du matériel en surplus au projet E-02 (PCA9685) :
**à demander**.

## 8. Alimentation et câblage

### Deux îlots électriques séparés

| | Brassard | Main |
|---|---|---|
| Source | Batterie externe USB 5 V (10 000 mAh) **uniquement** | Bloc secteur 6 V / 6 A (sortie isolée) + USB du PC pour l'ESP32 |
| Tensions | 5 V (USB) → 3,3 V de l'ESP32 ; 3,3 V **séparé** (MCP1700) pour l'analogique | 6 V servos ; 3,3 V logique |
| Protections | Résistances de 220 kΩ sur les entrées du canal fait maison ; batterie avec protections intégrées | Fusible 5 A temporisé, arrêt d'urgence NF sur le + des servos, condensateur 1 000 µF, limite de courant logicielle (INA219) |
| Liaison avec l'autre îlot | **Aucune** (radio ESP-NOW) | **Aucune** (radio ESP-NOW) |

**Masse commune à l'intérieur de chaque îlot** (servos, PCA9685, INA219 et ESP32 de la main), mais
**jamais** de liaison entre la masse du brassard et celle de la main.

### Brassard : broches de l'ESP32 (proposition)

| Fonction | Broche | Remarque |
|---|---|---|
| Canal 1 (MyoWare fléchisseurs, sortie brute) | GPIO 36 (VP) | ADC1 (l'ADC2 ne marche pas avec la radio active) |
| Canal 2 (MyoWare extenseurs, sortie brute) | GPIO 39 (VN) | ADC1 |
| Canal 3 (fait maison) | GPIO 32 | ADC1, par 1 kΩ |
| LED « contact douteux » | GPIO 25 | |
| LED « début de contraction » (mesure du délai, E11) | GPIO 26 | |
| Bouton de calibration | GPIO 0 (BOOT) ou GPIO 27 | Résistance de rappel interne |
| Alimentation des MyoWare et du canal 3 | 3,3 V du MCP1700 | Pas le 3,3 V de l'ESP32 (bruit de la radio) |

Les capteurs MyoWare donnent un signal centré sur la moitié de leur alimentation : vérifier sur la fiche du
modèle acheté quelle sortie utiliser (brute ou enveloppe) et son niveau.

### Main : broches et câblage

| Élément | Branché sur |
|---|---|
| PCA9685 VCC / GND / SDA / SCL | ESP32 3V3 / GND / GPIO 21 / GPIO 22 |
| INA219 (même bus I²C) | Adresse **0x41** (cavalier A0) car le PCA9685 est déjà en 0x40 |
| Bloc 6 V (+) | Fusible 5 A → arrêt d'urgence NF → INA219 IN+ → IN− → bornier V+ du PCA9685 |
| Bloc 6 V (−) | Bornier GND du PCA9685 et GND de l'ESP32 |
| Canaux 0 à 4 du PCA9685 | Pouce, index, majeur, annulaire, auriculaire (comme E-02) |
| Canal 5 | Réservé (poignet, comme E-02) |
| FSR pouce / index | Pont avec 10 kΩ entre 3,3 V et masse ; milieu sur GPIO 34 / GPIO 35 (ADC1) |
| HX711 du cylindre dynamométrique (pendant E5 et E7 seulement) | DT sur GPIO 16, SCK sur GPIO 17, alimentation 3,3 V (proposition ; ou carte Arduino séparée) |
| Surveillance du 6 V (facultatif) | Pont 22 kΩ / 10 kΩ sur GPIO 33 (6 V → ≈ 1,9 V) : savoir si l'arrêt d'urgence est enfoncé |
| USB | PC (enregistrement et entraînement). Le PC peut être sur secteur : la main n'a aucun lien électrique avec l'utilisateur. |

Schéma électrique dessiné (KiCad ou Fritzing) : **à compléter** dans `plans/`.

## 9. Fabrication et mécanique

Étapes détaillées et réglages : [`docs/fabrication.md`](docs/fabrication.md).

- **Canal fait maison** sur plaque à pastilles, circuits sur supports, essayé d'abord sur un **fantôme**
  (générateur + diviseur), jamais directement sur un bras.
- **Brassard** : boîtier PETG, bandes à scratch, câbles fixés contre l'arrachement. **Protocole de pose des
  électrodes** (nettoyage, position selon les recommandations SENIAM, électrodes à 20 mm, référence sur le
  coude, photo de la position).
- **Main** : main InMoov imprimée en **PETG** (structure) et **TPU** (embouts des doigts), un doigt d'essai
  d'abord, puis les 5 ; servos dans l'avant-bras, poulies de 10 mm, fil tressé 30 kg, retour par élastique
  ou par 2ᵉ fil ; FSR sous les embouts du pouce et de l'index. La main est fixée sur un **support de
  table** (elle n'est pas portée par l'utilisateur dans ce projet).
- **Cylindre dynamométrique** (Ø 50 mm, cellule de charge 5 kg) pour mesurer la force de serrage.

Plans et fichiers 3D : **à compléter** dans `plans/` (pièces InMoov : liens et licence en rubrique 18).
Photos de chaque étape : `docs/photos/`.

## 10. Programme

Les programmes sont **écrits** (25/12/2026). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : brassard 979 873 octets (74 %), main 1 008 081 octets (76 %), simulations 991 268 et 1 004 865 octets ; tests de la logique réussis.
Ils n'ont **jamais tourné sur une vraie carte, ni avec un vrai signal de muscle** : les taux de reconnaissance restent à mesurer.

| Dossier | Machine | Rôle |
|---|---|---|
| [`firmware/brassard_emg/`](firmware/brassard_emg/) | ESP32 du brassard | Acquisition, filtres, caractéristiques, contact, geste, radio |
| [`firmware/main_bionique/`](firmware/main_bionique/) | ESP32 de la main | Radio, doigts, dosage de la force, limite de courant, relais vers le PC |
| [`logiciel/`](logiciel/) | PC (Python 3) | `enregistrer.py` (enregistrement guidé), `entrainer.py` (apprentissage, taux, export du modèle) |

> ⚠️ **Dès qu'une électrode touche une personne : brassard sur batterie externe seulement, jamais en charge, aucun câble USB.** Le PC se branche sur
> la **main**. Changer de modèle demande de téléverser le brassard : **électrodes débranchées**.

### Brassard

- **2 000 mesures par seconde et par canal.** L'ADC de l'ESP32 ne descend pas sous 20 000 mesures/s en continu : on en prend 20 000 par canal et on
  fait la moyenne par 10.
- Toutes les 50 ms : MAV, WL, ZC, SSC sur 200 ms, contrôle du contact, décision, vote 2 sur 3, envoi.
- **Sans apprentissage : commande à deux sites** (canal 1 = fermer, canal 2 = ouvrir). Après `entrainer.py --exporter` : 5 gestes.
- **Bouton** : appui court = calibration (5 s de repos, puis 9 s de contractions maximales ; refusée si le signal est trop faible) ;
  3 s = mode apprentissage.
- LED GPIO 25 : fixe = contact douteux, clignote = pas calibré. LED GPIO 26 : début de contraction (essai E11).

### Main

| Situation | Réaction |
|---|---|
| Repos, radio perdue depuis 300 ms, contact douteux, brassard pas calibré | **Garde sa position** : ne lâche pas, ne serre pas plus |
| Fermer ou pincer, FSR étalonnés | Serre jusqu'à la force demandée (3 N à 15 N selon l'intensité), lentement après le contact |
| Fermer ou pincer, FSR pas étalonnés | L'intensité dose la position |
| Courant > 4 A pendant 0,2 s | Relâche de 5 % et ne resserre pas avant un autre geste |

Au démarrage, les servos sont **relâchés** : taper `a` pour les activer. Autres commandes : `x` relâcher, `g 2 50` geste au clavier, `o` et `f`
angles des doigts (E4), `k` capteurs de force (E5), `t` et `n` cylindre (E5), `j` journal, `i` infos, `b` retour au brassard.

### Apprendre les gestes (E9)

```
pip install pyserial
python logiciel/enregistrer.py V01 --port COM5
python logiciel/entrainer.py donnees/V01_*.csv
python logiciel/entrainer.py donnees/V01_*.csv --exporter
```

L'écran annonce chaque geste, dans un ordre au hasard. Le taux est calculé en gardant chaque répétition de côté à tour de rôle. Le code du volontaire
est obligatoirement de la forme V01 : **un nom est refusé**. Le dossier `donnees/` n'est pas publié (`.gitignore`). L'analyse discriminante est écrite
en Python simple : ni numpy ni scikit-learn à installer.

### Mise en route sans matériel (S0)

`MODE_SIMULATION true` dans les deux programmes, deux ESP32 seuls suffisent. Brassard : taper `c`, puis `e 80 0 0`, `e 0 80 0` pendant la phase des
contractions, puis `e 60 5 0` (fermer), `e 5 60 0` (ouvrir), `e 100 0 0` (contact douteux). Main : `g 2 50`, `c 5` (courant trop fort).
Bibliothèque à installer : `Adafruit PWM Servo Driver Library`. INA219 et HX711 sont lus directement.

### Limites connues

- Au repos complet, le signal est très faible : si le 50 Hz y domine, le contact peut être déclaré douteux à tort. Seuil à régler en E2.
- « Bruit au repos trop fort » (`docs/calculs.md` § 4.6) n'est pas surveillé en continu : refaire la calibration si la sueur change le signal (E12).
- Sans INA219, la limite de courant ne protège pas les servos : le programme l'annonce au démarrage.
- `paquet_emg.h` existe en deux copies : les changer ensemble.

### Tests

`tests/test_emg.cpp` et `tests/test_doigts.cpp`, exécutés **par le compilateur** (`static_assert`) : coefficients et caractéristiques comparés à
`docs/calculs.md`, contact, vote, garde de la position, trois niveaux de force sur un objet imaginaire, limite de courant. `tests/test_logiciel.py` :
apprentissage sur des gestes inventés, et vérification qu'avec des étiquettes au hasard le taux reste proche du hasard (la validation ne triche pas).

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet ; une étape est finie quand son essai passe. Durées : **estimations à
confirmer** par l'équipe (dates de présentation à compléter).

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Commande du matériel ; programmes simulés sur Wokwi | **S0** réussi | 2-3 semaines (livraison) | Budget |
| 1 | Canal fait maison sur plaque, mesuré sur fantôme | **E0** réussi | 1-2 semaines | Composants |
| 2 | Brassard monté ; liste de sécurité | **E1** réussi | 1 semaine | Étape 1 |
| 3 | Premier EMG avec les capteurs du commerce ; choix des positions ; canal fait maison sur le bras | **E2**, **E3** réussis | 1-2 semaines | Étape 2 |
| 4 | Un doigt imprimé, puis la main complète ; calibration au clavier | **E4** réussi | 2-4 semaines | Imprimante |
| 5 | Cylindre dynamométrique ; force maximale ; étalonnage courant / FSR | **E5** réussi | 1 semaine | Étape 4 |
| 6 | Ouvrir / fermer par seuil sur un canal | **E6** réussi | 1 semaine | Étapes 3 et 4 |
| 7 | Commande à deux sites proportionnelle + dosage de la force ; objets du quotidien | **E7**, **E8** réussis | 2 semaines | Étapes 5 et 6 |
| 8 | Enregistrement guidé, entraînement de la LDA sur PC | **E9** réussi | 2 semaines | Étape 3 |
| 9 | LDA embarquée dans le brassard, 5 gestes en direct ; mesure du délai | **E10**, **E11** réussis | 2 semaines | Étapes 7 et 8 |
| 10 | Séance longue au chaud ; démonstration ; rapport chiffré | **E12** réussi, rapport rendu | 1-2 semaines | Étape 9 |

Jalons : fin de l'étape 3 (on voit et on comprend le signal) ; fin de l'étape 7 (la main obéit aux muscles
et dose sa force : l'essentiel de la promesse est tenu) ; fin de l'étape 9 (plusieurs gestes reconnus).
Les étapes 1-3 (électronique) et 4-5 (mécanique) peuvent avancer **en parallèle** avec deux sous-groupes.

## 12. Essais

Fiches détaillées à remplir : [`docs/essais.md`](docs/essais.md). Aucun essai fait (19/12/2026).

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| S0 | Simulation Wokwi | Potentiomètres à la place des capteurs ; commandes série | Réactions conformes (repos, gestes, pannes) | À faire |
| E0 | Canal fait maison sur fantôme | Générateur + diviseur 1 000:1, balayage 5-1 000 Hz | Gain 1 000 ± 20 %, coupures 20 et 450 Hz, bruit < 5 µV | À faire |
| E1 | Sécurité électrique | Liste à cocher, isolement au multimètre | Aucun chemin vers le secteur ; arrêt d'urgence OK | À faire |
| E2 | Premier EMG (commerce) | Repos / contractions, 2-3 positions par canal | Signal/bruit ≥ 10 ; alerte de contact qui marche | À faire |
| E3 | Canal fait maison sur le bras | Même protocole, comparaison | Signal/bruit ≥ 10, pas de saturation | À faire |
| E4 | Course et calibration des doigts | Clavier, rapporteur, pesée | Rotation ≤ 180°, pas de butée, ≤ 800 g | À faire |
| E5 | Force maximale et courant | Cylindre dynamométrique, INA219, FSR | Globale ≥ 15 N, pince ≥ 3 N | À faire |
| E6 | Ouvrir / fermer | 40 commandes au hasard ; 2 min de repos | ≥ 95 % ; ≤ 1 mouvement parasite | À faire |
| E7 | Dosage de la force | 3 niveaux × 10 essais sur le cylindre | 3 niveaux distincts | À faire |
| E8 | Objets du quotidien | 5 objets × 5 tentatives | Bouteille 0,5 L tenue ; gobelet non écrasé | À faire |
| E9 | Gestes hors ligne | 5 gestes × 10 répétitions, validation croisée | ≥ 85 % (3 gestes : ≥ 90 %) | À faire |
| E10 | Gestes en ligne | 100 commandes au hasard | ≥ 80 % | À faire |
| E11 | Délai de réaction | LED + vidéo 240 images/s ; journal | ≤ 300 ms ; fermeture ≤ 1 s | À faire |
| E12 | Endurance, sueur, chaleur | 30 min sans recalibrer, test toutes les 10 min | Baisse < 10 points ; servos < 60 °C | À faire |

## 13. Sécurité

Les deux points de vigilance du dossier sont la **qualité du contact des électrodes** et l'**isolation
électrique de l'utilisateur**. Les tensions en jeu sont faibles (5 V côté brassard, 6 V côté main), mais une
personne est reliée au montage par la peau : les règles ci-dessous sont **obligatoires**.

### Risques et protections

| Risque | Protection prévue |
|---|---|
| **Chemin électrique entre la personne et le secteur** (chargeur, PC branché, oscilloscope relié à la terre, alimentation de labo) | Brassard **uniquement sur batterie externe**, jamais en charge pendant le port ; **aucun câble** entre le brassard et la main ou le PC : radio ESP-NOW ; vérifié par **E1** avant toute séance et après toute modification |
| Panne d'un composant du canal fait maison | Résistances de 220 kΩ sur les 3 entrées : courant limité à ≈ 7,5 µA même en cas de court-circuit vers le 3,3 V (`calculs.md` §2.3) |
| Courant traversant le thorax | Toutes les électrodes (mesure et référence) sur le **même avant-bras** |
| Mesures à l'oscilloscope | Oscilloscope **seulement sur le fantôme** (E0), jamais sur le brassard porté, sauf appareil portable sur batterie non relié à autre chose |
| Irritation, allergie, hygiène | Électrodes Ag/AgCl hypoallergéniques à **usage unique** ; pas d'électrode sur une peau blessée ou irritée ; retirer et arrêter en cas de démangeaison ; nettoyer la peau après |
| Personnes porteuses d'un stimulateur cardiaque ou d'un autre implant électronique | **Ne participent pas** aux essais |
| Batterie | Batterie externe du commerce (protections intégrées), pas de LiPo nue ; pas au soleil ni dans une voiture ; pas portée contre la peau |
| Doigts pincés par la main | Servos limités en courant (INA219) et en course (calibration) ; ne pas mettre les doigts dans la main en mouvement ; **arrêt d'urgence** coupant le + des servos |
| Mouvement imprévu de la main | Liaison perdue ou contact douteux → la main garde sa position ; aucune personne ne porte la main dans ce projet (support de table) |
| Échauffement des servos (blocage) | Limite de courant logicielle, pas plus de 2 s au blocage pendant E5, mesure de température (E12) |
| Court-circuit sur le 6 V | Fusible 5 A temporisé, bornier vissé, câbles de section suffisante (≥ 0,75 mm² pour le 6 V) |
| Données personnelles (signaux EMG, vidéos) | Codes de volontaires (V01…), aucun nom ni visage dans le dépôt public ; accords et correspondances chez le coordinateur |

### Règles pendant les essais sur une personne

1. **E1 réussi** (liste de sécurité cochée) le jour même.
2. Le volontaire est **informé** de ce qui va être fait et peut **arrêter à tout moment**. Pas de personne
   mineure, pas de stimulateur cardiaque.
3. Un encadrant (Dr Fathi Farah Fadoul ou Mme Hamda Abdi Atteyeh) est **prévenu** des séances ; la
   présence d'un encadrant pour la première séance sur une personne (E2) est demandée.
4. Batterie externe débranchée de son chargeur ; aucun câble entre le brassard et quoi que ce soit d'autre.
5. Électrodes sur un seul avant-bras ; peau saine ; électrodes neuves.
6. Arrêt d'urgence de la main à portée de main de l'opérateur.
7. À la fin : retirer les électrodes, nettoyer la peau, ranger la batterie à l'abri de la chaleur.

**Ce projet ne teste pas la main sur des personnes amputées.** Le faire demanderait un cadre médical et
éthique (orthoprothésiste, médecin, accord formel) : question à poser aux encadrants si le projet se
poursuit.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 378 USD (≈ 67 200 FDJ), ≈ 435 USD (≈ 77 300 FDJ) avec imprévus, hors port et douane (rubrique 7). Pour
une **deuxième** main, sans les instruments de mesure, sans le canal fait maison et avec les électrodes déjà
achetées, le coût baisserait à ≈ 250-300 USD (estimation).

### Coût d'utilisation

Énergie négligeable : ≈ 0,76 kWh pendant tout le projet, soit ≈ 0,21 USD ≈ 38 FDJ au prix de ≈ 28 cents de
dollar le kWh (Africa Energy Portal, 2022). Pour un usage quotidien d'une main myoélectrique (≈ 1 W en
moyenne, 16 h par jour) : ≈ 5,8 kWh par an ≈ 1,6 USD ≈ 290 FDJ par an (`calculs.md` §10).

Ce qui coûte en usage : les **électrodes à usage unique** (≈ 0,13 USD pièce, 9 par séance ≈ 1,2 USD) ; une
vraie prothèse utilise des électrodes sèches intégrées à l'emboîture, réutilisables (amélioration possible).

### Impact

- **Pédagogique** : chaîne complète de mesure de signaux faibles, filtres, traitement du signal,
  apprentissage automatique simple, commande de moteurs, mesure et statistiques.
- **À grande échelle à Djibouti** : si une version adaptée était développée avec des professionnels de
  l'appareillage, une main imprimée et réparable localement pourrait coûter **une fraction** du prix d'une
  prothèse importée (ordre de grandeur : quelques centaines de dollars de matériel contre plusieurs milliers
  ou dizaines de milliers ; à vérifier) et être réparée au fablab au lieu d'être renvoyée chez le fabricant.
  Le nombre de personnes concernées est **à compléter**.
- **Synergie** : les mêmes compétences servent au projet E-02 (bras robotique) et au projet E-06 (drone
  piloté par les doigts) ; la reconnaissance des gestes par EMG pourrait aussi commander le bras d'E-02.

## 15. Entretien et durabilité

| Élément | Effet du climat de Djibouti | Entretien prévu |
|---|---|---|
| Pièces imprimées | PETG : tient ≈ 75-80 °C ; ne pas laisser au soleil derrière une vitre | Contrôle visuel des charnières ; réimpression des pièces cassées (fichiers dans `plans/`) |
| Embouts TPU | Vieillissent au soleil (UV), s'encrassent | Nettoyer à l'eau savonneuse ; remplacer si durcis |
| Tendons (fil tressé) | S'usent aux points de frottement ; la poussière augmente le frottement | Contrôler l'effilochage tous les 10 h d'usage ; remplacer ; ébavurer les canaux |
| Élastiques de retour | Fatiguent vite à la chaleur | Remplacer dès qu'ils se détendent (ou passer au 2ᵉ fil) |
| Servos | Chauffent au blocage ; poussière dans les engrenages | Surveiller la température (E12) ; servo de rechange prévu |
| Électronique | Poussière, air salin (corrosion des connecteurs) | Boîtiers fermés ; ranger dans une boîte avec sachet déshydratant ; contrôler les soudures et connecteurs |
| Électrodes | Le gel sèche plus vite à la chaleur ; la sueur peut les décoller | Stocker les sachets fermés, au frais ; ne pas utiliser après la date limite ; essai E12 |
| Câbles d'électrodes | Se cassent au niveau des pressions | Vérifier la continuité avant chaque séance |
| Batterie externe | Vieillit vite au-dessus de ≈ 35-40 °C | Stocker à l'ombre, à mi-charge si elle n'est pas utilisée longtemps |
| Modèle LDA | Les signaux changent d'un jour à l'autre (position des électrodes, peau) | Recalibration courte au début de chaque séance ; réentraînement si le taux baisse |

## 16. Résultats et conclusion

**À compléter** : aucun essai n'a encore été fait (19/12/2026).

À remplir à la fin : taux mesurés (avec incertitude), délai, forces, comparaison avec les estimations de
`calculs.md` et le cahier des charges (rubrique 3), ce qui marche, ce qui ne marche pas.

Améliorations déjà envisagées :

- **Micromoteurs à réducteur et vis sans fin** (type N20 à fort rapport) à la place des servos : main plus
  légère, et la prise tient **sans consommer** (la vis sans fin ne revient pas en arrière).
- Électrodes **sèches réutilisables** intégrées dans un manchon.
- Plus de canaux (4 à 8) ou un bracelet d'électrodes, et un classifieur plus riche si la LDA plafonne.
- Retour sensoriel (vibreur qui indique la force de serrage à l'utilisateur).
- Commande du bras d'E-02 par l'EMG.
- Dessin propre de la main (licence libre permettant une production locale).

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 19/12/2026 | Création du dossier de conception : rapport (18 rubriques), calculs, nomenclature, fabrication, fiches d'essais. Rien de commandé, rien de fabriqué, aucun programme écrit. |
| 19/12/2026 | Relecture du dossier : calculs refaits (filtres, biquads, bruit, forces, budget : justes) ; délai estimé corrigé en ≈ 170 à 280 ms ; note sur la masse (E-02 estime ≈ 900 g) ; branchement du HX711 précisé ; extrapolation de l'autonomie ajoutée à E12. Aucun code repris ni écrit, donc rien à compiler. |
| 25/12/2026 | Programmes du brassard et de la main, outils d'apprentissage et tests écrits. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : brassard 979 873 octets (74 %), main 1 008 081 octets (76 %), simulations 991 268 et 1 004 865 octets ; tests de la logique réussis. Aucun essai, aucun matériel. |
| À compléter | |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt (par le coordinateur).

## 18. Références et licences

Fiches techniques et documents (à télécharger depuis le site du fabricant) :

- Analog Devices, **AD623** (amplificateur d'instrumentation) : fiche technique.
- Microchip, **MCP6004** (amplificateurs opérationnels) et **MCP1700** (régulateur) : fiches techniques.
- Texas Instruments, **INA219** : fiche technique. NXP, **PCA9685** : fiche technique.
- Espressif, **ESP32** : fiche technique et documentation de l'ADC et d'ESP-NOW.
- MyoWare 2.0 Muscle Sensor (Advancer Technologies / SparkFun) : guide de l'utilisateur. DFRobot / OYMotion,
  Gravity Analog EMG Sensor : page produit.
- Interlink Electronics, **FSR 402** : guide d'intégration.
- Avia Semiconductor, **HX711** : fiche technique.

Articles et guides :

- B. Hudgins, P. Parker, R. N. Scott, « A new strategy for multifunction myoelectric control », *IEEE
  Transactions on Biomedical Engineering*, 1993 (caractéristiques MAV, WL, ZC, SSC).
- T. R. Farrell, R. F. Weir, « The optimal controller delay for myoelectric prostheses », *IEEE Transactions
  on Neural Systems and Rehabilitation Engineering*, 2007 (délai acceptable).
- Recommandations **SENIAM** (Surface EMG for Non-Invasive Assessment of Muscles, projet européen) pour la
  pose des électrodes.
- R. Bristow-Johnson, « Audio EQ Cookbook » (formules des filtres biquad).
- Norme **IEC 60601-1** (sécurité des appareils électromédicaux) : citée seulement comme ordre de grandeur
  des courants admissibles ; ce prototype n'est pas certifié.
- Africa Energy Portal : prix du kWh à Djibouti (2022).

Projets open source :

- **InMoov** (Gaël Langevin) : main et avant-bras, licence **CC BY-NC** (usage non commercial).
- Brunel Hand / Open Bionics et HACKberry (exiii) : consultés pour les idées ; licences à vérifier avant
  toute réutilisation.
- Projet **E-02** de ce dépôt (architecture du programme de la main, gant ESP-NOW).
- Bibliothèques : Adafruit PWM Servo Driver, Adafruit INA219 (licence BSD) ; scikit-learn (BSD).

Sites consultés et liens précis : **à compléter** au fur et à mesure.
