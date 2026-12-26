# U-10 · Le compteur qui prédit la facture

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti), projet U-10 du dossier de présentation.

> **La question posée :** et si l'on connaissait sa facture d'électricité avant qu'elle n'arrive ?

Une **pince ampèremétrique** (capteur de courant **non intrusif** : on ne coupe ni ne dénude aucun
fil) se referme sur le câble d'arrivée du logement. Un **ESP32** mesure la consommation en temps réel,
**reconnaît les principaux appareils** par leur signature électrique, **estime la facture du mois en
francs de Djibouti (FDJ)** avant la fin du mois et **alerte** en cas de consommation anormale. Le
tableau de bord est une page web servie par l'ESP32 lui-même, lisible sur le téléphone, sans internet.

Le programme de base existe déjà : il vient du dossier `compteur-energie/` du dépôt public
`hamdiahmedmoussa/Engineering-Project` (branche `claude/projets-ingenierie`), recopié ici dans
`firmware/` et `tests/` (voir [rubrique 10](#10-programme) et [rubrique 18](#18-références-et-licences)).
Ce programme mesure **un appareil à la fois** (courant, puissance estimée, kWh, coût) ; la mesure de la
maison entière, la reconnaissance des appareils, la prévision de la facture et les alertes restent à
écrire (liste des fonctions en rubrique 10).

## Sommaire

1. [Fiche d'identité](#1-fiche-didentité)
2. [Problème et contexte](#2-problème-et-contexte)
3. [Objectif et cahier des charges](#3-objectif-et-cahier-des-charges)
4. [Principe de fonctionnement](#4-principe-de-fonctionnement)
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel (nomenclature)](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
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

---

## 1. Fiche d'identité

| | |
|---|---|
| Code et titre | **U-10 · Le compteur qui prédit la facture** |
| Catégorie | I, projets utiles pour Djibouti (proposition venue d'un membre de la promotion) |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Bonne** : la mesure est déjà maîtrisée ; la reconnaissance des appareils est la partie la plus exigeante |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 60 à 80 $ (≈ 10 700 à 14 200 FDJ) pour un prototype complet, version 2 comprise (estimation, voir rubrique 7) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Programme de base : mesure d'un appareil, kWh, coût, tableau de bord, mode simulation | **Fait** (repris du dépôt d'origine) ; tests de calcul sur ordinateur réussis le 19/12/2026 (T0) ; compilation ESP32 réussie le 26/12/2026 (T1) |
| 1 | Prototype sur plaque d'essai, un appareil sur rallonge, calibration | À faire (matériel à commander) |
| 2 | Mémoire des kWh, horloge, mesure de la tension (puissance réelle et facteur de puissance) | À faire (code à écrire) |
| 3 | Pince sur l'arrivée du logement (**posée par un électricien**), maison entière | À faire |
| 4 | Reconnaissance des appareils, prévision de la facture, alertes | À faire (code à écrire) |
| 5 | Un cycle de facturation complet dans un logement pilote : comparaison avec la vraie facture | À faire |

## 2. Problème et contexte

### Le problème

Les ménages découvrent une facture élevée **sans savoir quel appareil en est responsable**. Le
compteur d'Électricité de Djibouti (EdD) donne un total ; il ne dit ni ce que coûte la climatisation,
ni ce que coûte le chauffe-eau, ni si le réfrigérateur consomme anormalement. Quand la facture arrive,
le mois est fini : il est trop tard pour changer ses habitudes.

### Pourquoi à Djibouti

- **L'électricité est chère** : environ **0,28 $ le kWh** en 2022 (source : Africa Energy Portal), soit
  ≈ **50 FDJ/kWh** (1 $ ≈ 177,7 FDJ, le franc de Djibouti étant arrimé au dollar). C'est l'un des
  tarifs les plus élevés d'Afrique de l'Est. Le tarif réel d'EdD (tranches, abonnement, taxes) est
  **à compléter** à partir d'une vraie facture.
- **La climatisation domine** : avec des températures qui dépassent souvent 40 °C de juin à
  septembre, un climatiseur tourne de nombreuses heures par jour. Un seul climatiseur de 1,2 kW qui
  fonctionne 10 h par jour consomme ≈ 360 kWh par mois, soit ≈ 18 000 FDJ (estimation, voir
  [`docs/calculs.md`](docs/calculs.md)).
- **Une partie de l'électricité est importée** d'Éthiopie (source : Trésor français, fiche Djibouti) :
  chaque kWh économisé par les ménages allège aussi le réseau aux heures de pointe.

### Ce qui existe déjà

| Solution | Ce qu'elle fait | Limite pour nous |
|---|---|---|
| Compteur EdD | Index total en kWh | Pas de détail par appareil, pas de prévision |
| Prise wattmètre du commerce | Mesure un appareil branché dessus | Un seul appareil, ne convient pas au chauffe-eau ni à une clim câblée en direct |
| Moniteurs du commerce à pince (Sense, Emporia Vue, Shelly EM…) | Mesure de la maison, parfois reconnaissance des appareils | Prix, souvent liés à un service en ligne (« cloud ») étranger, pas de tarif EdD |
| OpenEnergyMonitor (open source) | Pince + mesure de tension, très bien documenté | Pas de reconnaissance des appareils ni de facture en FDJ |
| NILMTK (open source, recherche) | Algorithmes de reconnaissance des appareils | Sur ordinateur, données de laboratoire, pas prévu pour un petit microcontrôleur |

**Ce que le projet apporte :** un boîtier peu coûteux, **sans internet et sans abonnement**, qui parle
en **francs de Djibouti** au **tarif EdD**, qui explique la facture appareil par appareil et qui la
prévoit avant la fin du mois. Les données restent dans la maison.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** indiquer à un foyer, avant la fin du mois, ce que lui coûteront sa
climatisation, son chauffe-eau et son réfrigérateur au tarif d'Électricité de Djibouti.

Les valeurs visées ci-dessous sont des **propositions** à valider avec les encadrants ; elles ne sont
pas encore mesurées.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Mesure non intrusive | Aucun fil dénudé ni coupé ; aucune liaison électrique entre l'ESP32 et le 220 V | Contrôle visuel, essai T8 |
| Mesure du courant (un appareil, après calibration) | Écart ≤ 3 % avec une pince multimètre, de 1 à 15 A | Essais T4, T5 |
| Mesure de la puissance réelle (version 2) | Écart ≤ 5 % avec une prise wattmètre | Essai T7 |
| Énergie de la maison sur 24 h | Écart ≤ 10 % (version 1, courant seul) puis ≤ 5 % (version 2) avec l'index du compteur EdD | Essai T8 |
| Kilowattheures conservés | Aucune perte après une coupure de courant | Essai T10 |
| Reconnaissance des appareils | ≥ 80 % des allumages et extinctions bien attribués pour les 3 appareils principaux (clim, chauffe-eau, réfrigérateur) | Essai T9 |
| **Prévision de la facture** | Écart ≤ 10 % entre la facture prévue au 20e jour et la facture réelle | Essai T11 |
| Alerte de consommation anormale | Alerte affichée en moins de 15 min (ex. chauffe-eau allumé depuis plus de 3 h) | Essai T12 |
| Tableau de bord | Lisible sur téléphone, en FDJ, sans internet, protégé par mot de passe | Essai T2 |
| Consommation du boîtier | ≤ 1 W (≈ 0,7 kWh par mois, estimation) | Essai T3 (mesure sur l'USB) |

**Contraintes :**
- **Budget** : moins de 15 000 FDJ par boîtier (estimation, budget réel à compléter).
- **Climat** : boîtier dans un local à plus de 40 °C l'été, poussière, air salin en bord de mer ;
  boîtier en **PETG** (le PLA ramollit vers 55-60 °C).
- **Sécurité** : la pince est posée **par un électricien**, tableau hors tension (rubrique 13).
- **Vie privée** : la consommation d'un logement révèle quand ses habitants sont présents ; les
  données restent dans le boîtier, accès par mot de passe.
- **Délai** : à compléter. Un cycle de facturation complet (≈ 1 mois) est nécessaire pour l'essai T11.

## 4. Principe de fonctionnement

### La pince : un transformateur de courant

Le courant alternatif qui traverse un fil crée autour de lui un champ magnétique qui varie 50 fois par
seconde. La pince (« transformateur de courant », ou TC) est un anneau de ferrite qui se referme
autour du fil : le fil joue le rôle de l'enroulement primaire (1 spire), la pince contient
l'enroulement secondaire (2 000 spires pour la SCT-013). Le courant secondaire vaut donc :

```
I_secondaire = I_primaire / 2000
```

Une résistance (dite « de charge ») transforme ce petit courant en tension : `U = R × I_secondaire`.
La SCT-013-030 contient déjà sa résistance : elle sort **1 V efficace pour 30 A**.

**La pince doit entourer un seul conducteur** (la phase, ou le neutre), jamais le câble entier : les
courants aller et retour s'annuleraient et on lirait 0 A.

### De la tension de la pince au courant efficace

L'ESP32 ne lit que des tensions positives (0 à 3,3 V). On décale donc le signal de la pince à
**1,65 V** avec deux résistances égales, puis on prend 2 000 échantillons en 200 ms (un toutes les
100 µs), soit **10 périodes entières** du secteur à 50 Hz. On retire la moyenne (le décalage), puis :

```
U_eff = √( moyenne( (u − u_moyen)² ) )        I_eff = U_eff × 30 A/V × CALIBRATION
```

### Puissance, énergie, coût

- **Version 1 (code actuel, courant seul)** : puissance **apparente** estimée `S = 220 V × I_eff` (en VA).
  Le compteur EdD facture l'énergie **active** ; pour une clim ou un réfrigérateur (moteurs), la
  puissance active est plus faible (facteur de puissance ≈ 0,8 à 0,95). La version 1 surestime donc
  la facture de ces appareils.
- **Version 2 (à faire)** : on mesure aussi la **tension**, sans toucher au 220 V, grâce à un petit
  adaptateur secteur à sortie alternative 9 V (transformateur isolé). On calcule alors la puissance
  active `P = moyenne(u × i)`, la puissance apparente `S = U_eff × I_eff`, le **facteur de puissance**
  `FP = P / S` et la puissance réactive `Q = √(S² − P²)`.
- **Énergie** : `E (kWh) = P (W) × durée (s) / 3 600 000`, ajoutée chaque seconde.
- **Coût** : `coût (FDJ) = E (kWh) × prix du kWh`, puis grille réelle EdD (tranches, abonnement,
  taxes) quand elle sera connue.

### Reconnaître les appareils par leur signature

Méthode classique de la « mesure de charge non intrusive » (NILM, G. Hart, 1992) : quand un appareil
s'allume ou s'éteint, la puissance totale de la maison **saute d'un palier à un autre**. La hauteur
du saut (ΔP, et ΔQ en version 2) est la **signature** de l'appareil :

| Appareil (valeurs typiques, à mesurer) | ΔP | Facteur de puissance | Autre indice |
|---|---|---|---|
| Chauffe-eau électrique | ≈ 1 500 à 2 000 W | ≈ 1 (résistance) | Palier très stable, pas de pic au démarrage |
| Climatiseur (non inverter) | ≈ 900 à 2 500 W | ≈ 0,8 à 0,95 | Pic de démarrage du compresseur, cycles marche/arrêt |
| Réfrigérateur | ≈ 80 à 200 W | ≈ 0,6 à 0,9 | Cycles réguliers de 15 à 40 min |
| Fer à repasser, bouilloire | ≈ 1 000 à 2 200 W | ≈ 1 | Durées courtes |

Le boîtier **apprend** chaque appareil (l'utilisateur l'allume seul et lui donne un nom), puis
attribue chaque saut à l'appareil connu le plus proche. Les sauts non reconnus vont dans « autres ».
Limite connue : les climatiseurs **inverter** changent de puissance en continu et ne font pas de
sauts nets ; ils sont reconnus moins bien (à mesurer, essai T9).

### Prévoir la facture

```
E_prévue = E_déjà consommée depuis le dernier relevé
         + P_moyenne des 7 derniers jours × heures restantes jusqu'au prochain relevé
Facture prévue = grille EdD (E_prévue)
```

La moyenne glissante sur 7 jours suit les saisons (la clim tourne beaucoup plus en juillet qu'en
janvier). La prévision s'affiche en FDJ, avec la part de chaque appareil reconnu.

### Schéma bloc

```
 Câble d'arrivée ──► Pince (TC) ──► Décalage 1,65 V ──► ESP32 (GPIO34, ADC1)
 Prise 220 V ──► Adaptateur 9 V AC ──► Diviseur + décalage ──► ESP32 (GPIO35)   [version 2]
                                                              │
                     Horloge DS3231 (I²C) ──────────────────► │  mesure 1 fois par seconde
                                                              ▼
                        P, S, FP, kWh ──► détection des sauts ──► reconnaissance des appareils
                                                              │
                   mémoire (kWh, appareils appris, historique)│
                                                              ▼
                 Tableau de bord web (téléphone) : en direct, par appareil, facture prévue, alertes
```

## 5. Choix de conception

| Question | Options étudiées | Retenue | Pourquoi |
|---|---|---|---|
| Capteur de courant | Shunt dans le câble ; capteur à effet Hall (ACS712) ; **pince TC SCT-013** | **Pince SCT-013** | Non intrusive (aucun fil coupé), isolée du 220 V, très courante, bien documentée |
| Calibre de la pince (maison entière) | SCT-013-030 (30 A, sortie 1 V) ; SCT-013-060 (60 A, sortie 1 V) ; **SCT-013-000** (100 A, sortie courant 50 mA) + résistance choisie par nous | **SCT-013-000 + résistance de 18 Ω** pour la maison ; SCT-013-030 pour les essais sur un appareil | L'arrivée d'un logement peut dépasser 30 A ; avec notre résistance on place le courant maximal là où l'ADC de l'ESP32 est le plus juste (rubrique 6) |
| Mesure de la tension | Supposer 220 V ; module PZEM-004T (branché sur le 220 V) ; **adaptateur 9 V AC** (transformateur isolé) | **220 V supposés (v1), puis adaptateur 9 V AC (v2)** | L'adaptateur se branche sur une prise comme un chargeur : aucun fil 220 V à manipuler, isolation garantie par le fabricant |
| Convertisseur | **ADC interne de l'ESP32** ; ADS1115 (16 bits) ; puce de comptage (ATM90E26, ADE7953) | **ADC interne** (v1, v2) | Suffisant pour 10 000 échantillons/s ; l'ADS1115 est trop lent (860 échantillons/s) ; une puce de comptage est plus précise mais demande un circuit imprimé : piste d'amélioration |
| Microcontrôleur | Arduino Uno ; **ESP32** ; Raspberry Pi | **ESP32** | Wi-Fi intégré, assez de calcul pour la reconnaissance simple, faible consommation, code déjà écrit |
| Interface | Application mobile ; service en ligne ; **page web servie par l'ESP32** | **Page web locale** | Aucune installation, aucun abonnement, marche sans internet, données privées |
| Reconnaissance | Réseau de neurones ; **détection de sauts + plus proche voisin** | **Sauts + plus proche voisin** | Tient dans un ESP32, explicable, s'apprend en quelques minutes par appareil |
| Horloge | Heure par internet (NTP) seule ; **module DS3231 + NTP si disponible** | **DS3231** | Le changement de mois et de jour doit être juste même sans internet et après une coupure |

**Écarté et pourquoi :**
- **Pince posée par les étudiants dans le tableau** : interdit ; un électricien la pose, tableau coupé.
- **PZEM-004T pour la maison entière** : il se raccorde directement au 220 V ; réservé, si besoin, à un
  montage préparé par l'électricien, avec l'encadrant.
- **ACS712** : il faut faire passer le courant à travers le module (couper le câble) : intrusif.
- **Service en ligne étranger** : dépendance à internet, données privées envoyées hors de la maison.

## 6. Dimensionnement et calculs

Détail des hypothèses et des formules : [`docs/calculs.md`](docs/calculs.md). Toutes les valeurs sont
des **estimations** tant que les essais ne les ont pas confirmées.

| Grandeur | Résultat (estimation) | Remarque |
|---|---|---|
| Décalage | 3,3 V / 2 = **1,65 V** ; courant du pont : 165 µA | 2 × 10 kΩ |
| Filtre du décalage | fc = 1 / (2π × 5 kΩ × 10 µF) ≈ **3,2 Hz** | Bien en dessous de 50 Hz : le décalage reste stable |
| SCT-013-030 à 30 A | crête 1,41 V → signal de 0,24 à 3,06 V | Mesurable, mais au-delà de 2,45 V l'ADC de l'ESP32 est moins précis : précision garantie jusqu'à ≈ 17 A |
| SCT-013-000 + 18 Ω à 60 A | crête 0,76 V → signal de 0,89 à 2,41 V | Dans la zone précise de l'ADC ; `AMPERE_PAR_VOLT = 2000 / 18 ≈ 111` |
| Échantillonnage | 2 000 échantillons en 200 ms, 10 périodes | À 49,8 Hz l'erreur de RMS reste ≈ 0,2 % (calcul vérifié) |
| Énergie de l'exemple de foyer | ≈ 510 kWh/mois ≈ **25 500 FDJ/mois** | Clim + chauffe-eau + réfrigérateur + reste, à 50 FDJ/kWh |
| Consommation du boîtier | ≈ 0,5 à 0,8 W → ≈ 0,36 à 0,58 kWh/mois ≈ **18 à 29 FDJ/mois** | Négligeable devant la facture |
| Erreur de la version 1 sur une clim | jusqu'à + 25 % | Facteur de puissance 0,8 non mesuré ; d'où la version 2 |

## 7. Matériel (nomenclature)

Détail, caractéristiques et matériel refusé : [`docs/materiel.md`](docs/materiel.md). Prix : estimations
en ligne, **pas encore payés** ; fournisseurs à Djibouti : à compléter.

| Pièce | Qté | Rôle | Prix estimé | Statut |
|---|---|---|---|---|
| ESP32 DevKit (ESP32-WROOM-32) | 1 | Mesure, calculs, serveur web | ≈ 6 à 10 $ | À commander |
| Pince SCT-013-030 (30 A / 1 V) | 1 | Essais sur un appareil (rallonge) | ≈ 5 à 8 $ | À commander |
| Pince SCT-013-000 (100 A / 50 mA) | 1 | Arrivée du logement | ≈ 6 à 10 $ | À commander |
| Résistance de charge 18 Ω, 1 %, 0,25 W | 2 | Pour la SCT-013-000 | < 1 $ | À commander |
| Prise jack femelle 3,5 mm (stéréo, pour circuit) | 2 | Brancher les pinces | ≈ 1 $ | À commander |
| Résistances 10 kΩ 1 % + condensateurs 10 µF / 16 V | 4 + 2 | Décalage à 1,65 V (une voie par signal) | ≈ 1 $ | À commander |
| Adaptateur secteur **9 V alternatif** (sortie AC, pas DC) | 1 | Mesure de la tension (v2) | ≈ 8 à 15 $ | À commander |
| Résistances 220 kΩ et 10 kΩ 1 % | 1 + 1 | Diviseur de tension (v2) | < 1 $ | À commander |
| Module horloge DS3231 + pile CR2032 | 1 | Date juste sans internet | ≈ 2 à 4 $ | À commander |
| Chargeur USB 5 V / 1 A + câble | 1 | Alimentation de l'ESP32 | ≈ 3 à 5 $ | À commander |
| Plaque à pastilles, borniers, fils | 1 lot | Version soudée | ≈ 3 $ | À commander |
| Filament **PETG** (≈ 80 g) | — | Boîtier | ≈ 2 $ | Fablab (à confirmer) |
| Prise wattmètre (instrument de référence) | 1 | Calibration, essais T4 à T7 | ≈ 10 à 15 $ | À commander |
| Rallonge « dédoublée » (gaine ouverte par un électricien) | 1 | Essais sur un appareil | ≈ 3 $ | À préparer |

**Outillage :** fer à souder, multimètre, **pince multimètre** (université ou électricien), imprimante
3D (à confirmer au fablab), tournevis isolés pour l'électricien.

**Budget total estimé :** ≈ 60 à 80 $ (≈ 10 700 à 14 200 FDJ), dont ≈ 30 à 45 $ pour le boîtier
lui-même (le reste : instruments de référence et pièces d'essai). **Budget réel : à compléter.**

**Matériel refusé :** ACS712 (intrusif), PZEM-004T pour une pose par les étudiants (raccordé au
220 V), pince SCT-013-000 **sans** résistance de charge (tension dangereuse à vide), ADS1115 (trop
lent), PLA (ramollit à la chaleur). Détails dans `docs/materiel.md`.

## 8. Alimentation et câblage

### Alimentation

- ESP32 alimenté par un **chargeur USB 5 V** branché sur une prise ordinaire. Le régulateur de la carte
  fournit le 3,3 V. Consommation ≈ 100 à 150 mA en Wi-Fi (estimation).
- **Aucune liaison électrique avec le 220 V** : la pince est isolée magnétiquement ; l'adaptateur 9 V AC
  (v2) est un transformateur isolé du commerce. La masse de l'ESP32 n'est **jamais** reliée au neutre ou
  à la terre du secteur.
- Protection : la pince SCT-013-000 ne doit **jamais** rester sans sa résistance de charge quand elle
  entoure un câble sous tension (rubrique 13). La résistance est soudée **dans le boîtier, au plus près
  du jack**, pour qu'elle soit toujours présente.

### Schéma de la voie courant (repris du dépôt d'origine)

```
          3,3 V (ESP32)
             │
           [10 kΩ]
             │
             ├──────────────┬──────────── fil 1 de la pince (manchon du jack)
             │              │
           [10 kΩ]       [10 µF]  (+ vers le haut)
             │              │
           GND ─────────────┘

   fil 2 de la pince (pointe du jack) ─────── GPIO34 (ESP32)
```

Pour la **SCT-013-000**, on ajoute la résistance de charge de **18 Ω entre la pointe et le manchon** du
jack (les deux fils de la pince). Le reste ne change pas. Dans `config.h` : `AMPERE_PAR_VOLT 111.1`.

### Schéma de la voie tension (version 2, à valider en essai T6)

```
 Adaptateur 9 V AC ──[220 kΩ]──┬──────────────► GPIO35
                               │
                             [10 kΩ]
                               │
                  point 1,65 V (même pont que la voie courant, ou un second pont)
 Adaptateur, 2e fil ───────────┘
```

Rapport du diviseur ≈ 23 : un adaptateur « 9 V » donne souvent 10 à 12 V efficaces à vide, soit ≈ 17 V
crête → ≈ 0,74 V crête sur l'ESP32, dans la zone précise. Le facteur exact se règle par calibration
(essai T6) avec un multimètre sur une prise.

### Tableau des broches

| Broche ESP32 | Branché sur | Remarque |
|---|---|---|
| GPIO34 (ADC1) | Pince (voie courant) | Entrée seule, idéale pour mesurer ; ADC1 = utilisable avec le Wi-Fi |
| GPIO35 (ADC1) | Adaptateur 9 V AC (voie tension, v2) | Entrée seule |
| GPIO21 / GPIO22 | SDA / SCL du DS3231 | I²C |
| GPIO2 | LED (celle de la carte) | Clignote à chaque mesure ; fixe = alerte |
| GPIO25 *(option)* | Buzzer actif 3,3 V via transistor | Alerte sonore |
| 3V3 / GND | Ponts de décalage, DS3231 | — |
| VIN / USB | Chargeur 5 V | — |

L'**ADC2** n'est pas utilisable quand le Wi-Fi est actif : toutes les mesures sont sur l'ADC1.

## 9. Fabrication et mécanique

Détail des étapes et réglages : [`docs/fabrication.md`](docs/fabrication.md).

- **Étape 1 : plaque d'essai** (sans soudure), pince SCT-013-030, rallonge dédoublée, un appareil.
- **Étape 2 : version soudée** sur plaque à pastilles : jacks, ponts de décalage, résistance de charge,
  DS3231, borniers. Fils courts ; condensateurs au plus près.
- **Étape 3 : boîtier imprimé en PETG** (≈ 100 × 70 × 35 mm, à concevoir) : trous d'aération protégés
  par des chicanes contre la poussière, sortie du câble de la pince par un passe-fil, fixation murale
  **à l'extérieur** du tableau électrique, LED visible.
- **Étape 4 : pose de la pince par l'électricien** autour de la phase de l'arrivée, tableau coupé ; le
  câble de la pince sort du tableau par un passage existant, sans abîmer l'isolation.

Photos de chaque étape dans `docs/photos/`.

## 10. Programme

### Origine

Code repris du dépôt public **`hamdiahmedmoussa/Engineering-Project`**, branche
**`claude/projets-ingenierie`**, dossier **`compteur-energie/`** (et `commun/securite.h`, dont une copie
identique est dans le dossier du programme ; règles décrites dans le `SECURITE.md` de ce dépôt).
Modifications faites en le recopiant ici :
- dans `config.exemple.h`, l'identifiant d'exemple du tableau de bord a été remplacé par
  `"utilisateur"` (pas de prénom dans un dépôt public) ;
- `tests/test_mesure.cpp` est repris tel quel ; `commun/test_securite.cpp` est recopié dans
  `tests/test_securite.cpp` avec le chemin d'inclusion adapté. Rien d'autre n'a été modifié.

Les commentaires de `securite.h` parlent de `commun/securite.h` et d'un script
`outils/verifier-securite.sh` : ils existent dans le dépôt d'origine, pas dans celui-ci.

### Fichiers

| Fichier | Rôle |
|---|---|
| `firmware/compteur-energie/compteur-energie.ino` | Programme principal : mesure chaque seconde, Wi-Fi, serveur web |
| `firmware/compteur-energie/mesure.h` | Les calculs : valeur efficace (RMS), courant, énergie (sans rien qui dépende de l'ESP32, donc testables sur ordinateur) |
| `firmware/compteur-energie/page.h` | Le tableau de bord (page web dans la mémoire de l'ESP32) |
| `firmware/compteur-energie/securite.h` | Mots de passe obligatoires, authentification Digest |
| `firmware/compteur-energie/config.exemple.h` | Modèle des réglages, à copier en `config.h` (**jamais publié**, voir `.gitignore`) |
| `tests/test_mesure.cpp` | Tests des calculs, sur ordinateur |
| `tests/test_securite.cpp` | Tests des vérifications de mots de passe, sur ordinateur |

### Architecture actuelle (ce qui marche déjà)

- **`loop()`** : le serveur web répond en permanence ; **chaque seconde**, `mesurerCourant()` lit la
  pince pendant 200 ms (2 000 échantillons à 100 µs, `analogReadMilliVolts()` donc tension corrigée par
  l'ESP32), calcule le courant efficace (`valeurEfficace()`, `courantEfficace()`), la puissance
  (`courant × TENSION_SECTEUR`) et ajoute l'énergie (`energieKWh()`).
- **Page web** : `/` (tableau de bord), `/mesures` (JSON lu chaque seconde : courant, puissance,
  énergie, tension, durée, simulation). Toutes les pages demandent le mot de passe (Digest).
- **Tableau de bord** : puissance en direct, kWh et coût depuis la mise en marche, estimation par jour
  et par mois (moyenne depuis la mise en marche), courbe des 2 dernières minutes. Le nom de l'appareil
  et le prix du kWh sont saisis sur la page et gardés dans le téléphone (`localStorage`).
- **Mode simulation** (`MODE_SIMULATION true`) : sans pince, une clim simulée (5,5 A pendant 35 s
  sur 60, 0,4 A le reste du temps).
- **Wi-Fi** : se connecte au réseau indiqué ; sinon crée son propre réseau (`Compteur-Energie`,
  adresse `http://192.168.4.1`). Adresse `http://compteur.local` aussi (mDNS).

**Limites du code actuel** (pour ne pas les découvrir en essai) : l'énergie repart de 0 à chaque
redémarrage ou coupure de courant ; pas de date (pas de mois de facturation) ; tension supposée
220 V et puissance apparente ; un seul appareil ; la mesure occupe 200 ms par seconde, pendant
lesquelles la page attend (sans gêne visible).

### Fonctions à écrire (pas encore codées)

Ce que le dossier de présentation promet et que le code de base ne fait pas encore. Règle de travail :
chaque calcul va dans un fichier `.h` sans dépendance à l'ESP32, **avec ses tests dans `tests/`, avant
d'être branché dans le `.ino`** (comme `mesure.h`).

| Fonction prévue | Rôle | Où |
|---|---|---|
| `mesurerTensionCourant()` | Échantillonner tension et courant en alternance ; rendre U_eff, I_eff, P, S, FP, Q | `.ino` + `mesure.h` |
| `puissanceActive(u, i, n)`, `facteurPuissance(P, S)` | Calculs testables ; correction du petit décalage de temps entre les deux lectures (comme `PHASECAL` d'EmonLib) | `mesure.h` + `tests/` |
| `sauvegarderCompteurs()` | Écrire les kWh (total, du jour, du cycle, par appareil) en mémoire (`Preferences`) toutes les 10 min et à chaque changement de jour | `.ino` |
| `lireHorloge()` | Date et heure du DS3231 (bibliothèque **RTClib** d'Adafruit), mise à l'heure par NTP si internet | `.ino` |
| `historiqueJournalier()` | Un enregistrement par jour (kWh total et par appareil) dans un fichier `LittleFS`, export CSV par `/historique.csv` | `.ino` |
| `detecterSaut(P, etat)` | Détecter un changement de palier : écart ≥ `SEUIL_SAUT_W` (ex. 60 W), nouveau palier stable ≥ 3 s ; rendre ΔP, ΔQ, pic de démarrage | `signatures.h` + `tests/` |
| `apprendreAppareil(nom)` | Mode apprentissage : moyenne de 3 à 5 allumages de l'appareil seul ; jusqu'à 10 appareils en mémoire | `.ino`, `page.h` |
| `reconnaitre(saut, appareils)` | Appareil connu le plus proche en (ΔP, ΔQ), tolérance ± 15 % ; sinon « inconnu » | `signatures.h` + `tests/` |
| `associerMarcheArret()` | Relier une extinction (−ΔP) à l'allumage correspondant ; durée et kWh par appareil | `signatures.h` + `tests/` |
| `prevoirFacture(Ecycle, Pmoy7j, heuresRestantes, grille)` | Énergie prévue au prochain relevé et montant en FDJ | `facture.h` + `tests/` |
| `appliquerGrilleTarifaire(E, grille)` | Tranches, abonnement, taxes d'EdD (**à compléter** avec une vraie facture) ; par défaut un prix unique | `facture.h` + `tests/` |
| `verifierAlertes()` | Puissance > seuil, appareil allumé trop longtemps (ex. chauffe-eau > 3 h), jour > 1,5 × moyenne des 7 jours, réfrigérateur qui ne s'arrête plus | `alertes.h` + `tests/` |
| Page « facture » | Facture prévue, part de chaque appareil, saisie du jour de relevé et de la grille ; page « appareils » (apprentissage) | `page.h` |
| `logiciel/analyse.py` *(option)* | Lire l'export CSV sur un PC, tracer les courbes, régler les seuils de reconnaissance | `logiciel/` (à créer) |

### Bibliothèques (versions utilisées pour la compilation du 26/12/2026)

| Bibliothèque | Version |
|---|---|
| Carte **esp32 by Espressif** | 4.0.0 |
| `WiFi`, `WebServer`, `ESPmDNS` | Fournies avec la carte esp32 (aucune installation) |
| **RTClib** (Adafruit) | Pas encore utilisée (version 2, à installer : `arduino-cli lib install RTClib`) |

### Configuration (`config.h`, non publié)

1. Copier `firmware/compteur-energie/config.exemple.h` en `config.h` (même dossier).
2. Remplir le Wi-Fi ; choisir **`MOT_DE_PASSE_TABLEAU`** (10 caractères minimum) et
   **`RESEAU_BOITIER_MOT_DE_PASSE`** (8 à 63 caractères). Avec les valeurs de l'exemple, **le
   programme refuse de compiler** (c'est voulu : elles sont publiques).
3. `MODE_SIMULATION true` pour essayer sans pince, `false` avec la pince.
4. `AMPERE_PAR_VOLT` : **30** pour la SCT-013-030 ; **111,1** pour la SCT-013-000 avec 18 Ω.
5. `CALIBRATION` : courant de la pince multimètre ÷ courant affiché (essai T4).
6. `TENSION_SECTEUR` : 220 V par défaut ; mettre la valeur mesurée au multimètre sur une prise.

### Compiler, téléverser, tester

```bash
# Compilation (après avoir créé config.h) : aucune bibliothèque à installer
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/compteur-energie
# Téléversement (adapter le port)
arduino-cli upload -p COM3 --fqbn esp32:esp32:esp32 firmware/compteur-energie
# Tests sur ordinateur (g++ nécessaire)
g++ -std=c++17 -o test_mesure tests/test_mesure.cpp && ./test_mesure
g++ -std=c++17 -o test_securite tests/test_securite.cpp && ./test_securite
```

Avec l'Arduino IDE : ajouter l'URL de cartes
`https://espressif.github.io/arduino-esp32/package_esp32_index.json`, installer **esp32** (Espressif),
ouvrir `compteur-energie.ino`, carte « ESP32 Dev Module », téléverser, puis ouvrir l'adresse affichée
par le Moniteur série (115200 bauds) sur un téléphone connecté au même Wi-Fi.

**Wokwi :** pas de `diagram.json` (Wokwi ne simule pas une pince ampèremétrique) ; le **mode
simulation** intégré remplace cette étape.

**Vérifié le 19/12/2026 :** tests C++ sur ordinateur réussis (g++ 13.3.0 : `test_mesure` et `test_securite` affichent « Tous les tests passent. », code de sortie 0). **Compilation ESP32 réussie le 26/12/2026** (carte 4.0.0) : vraie mesure 1 060 793 octets (80 %), simulation 1 051 568 octets (80 %) ; rien n'a été essayé sur une carte ESP32. Voir essais T0 et T1 (rubrique 12).

## 11. Plan de réalisation

Du plus simple au plus complet ; chaque étape se termine par un essai qui passe. Durées : estimations
pour une équipe qui travaille quelques heures par semaine ; dates réelles à compléter.

| N° | Étape | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Programme de base compilé ; tests de calcul | T0, T1 | Fait (T0 réussi le 19/12/2026 ; T1 réussi le 26/12/2026) | — |
| 1 | ESP32 seul en mode simulation, page sur le téléphone, mot de passe | T2 | 1 séance | Matériel reçu |
| 2 | Pince SCT-013-030 sur plaque d'essai, à vide puis sur une rallonge dédoublée avec un appareil résistif (bouilloire) ; calibration | T3, T4 | 1 à 2 séances | Rallonge préparée par l'électricien |
| 3 | Plusieurs charges (lampe, ventilateur, fer, clim mobile) : linéarité | T5 | 1 séance | Étape 2 |
| 4 | Mémoire des kWh et horloge DS3231 (code + tests) | T10 | 1 à 2 semaines | Étape 1 |
| 5 | Voie tension (adaptateur 9 V AC) : U, P, FP (code + tests) | T6, T7 | 2 semaines | Étape 3 |
| 6 | Version soudée + boîtier PETG | contrôle visuel, T3 refait | 1 à 2 semaines | Étapes 3 et 5 |
| 7 | **Pose de la pince SCT-013-000 par l'électricien** sur l'arrivée d'un logement pilote ; énergie sur 24 h comparée au compteur EdD | T8 | 1 séance + 24 h | Accord du foyer, électricien, encadrant |
| 8 | Détection des sauts, apprentissage, reconnaissance (code + tests sur des courbes enregistrées) | T9 | 3 à 4 semaines | Étape 7 (vraies courbes) |
| 9 | Prévision de la facture (grille EdD réelle), alertes | T11 (début), T12 | 2 semaines | Une vraie facture ; étape 4 |
| 10 | Cycle de facturation complet ; comparaison avec la facture réelle ; endurance chaleur | T11, T13 | ≈ 1 mois | Étapes 7 à 9 |

**Jalons :** J1 = étape 3 (la mesure d'un appareil est juste) ; J2 = étape 7 (la maison entière est
mesurée) ; J3 = étape 10 (la facture est prévue et comparée). Dates : à compléter.

## 12. Essais

Fiches détaillées : [`docs/essais.md`](docs/essais.md).

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| T0 | Tests des calculs sur ordinateur | `g++` + `tests/*.cpp` | « Tous les tests passent. » | **Réussi le 19/12/2026** (g++ 13.3.0) : les deux programmes affichent « Tous les tests passent. » |
| T1 | Compilation du programme | `arduino-cli compile`, carte esp32 4.0.0 | Compilation réussie ; refus avec les mots de passe d'exemple | **Réussi** le 26/12/2026 (80 %) |
| T2 | Mode simulation et tableau de bord | ESP32 seul, téléphone | Page lisible, mot de passe demandé, clim simulée | À faire |
| T3 | Pince à vide, consommation du boîtier | Pince sans câble ; mesure sur l'USB | 0 A affiché ; boîtier ≤ 1 W | À faire |
| T4 | Calibration sur un appareil résistif | Rallonge dédoublée, pince multimètre | Écart ≤ 3 % après calibration | À faire |
| T5 | Linéarité | 4 à 6 charges de 60 W à 2 kW | Écart ≤ 3 % de 1 à 15 A | À faire |
| T6 | Mesure de la tension (v2) | Multimètre sur la même prise | Écart ≤ 2 % | À faire |
| T7 | Puissance active et facteur de puissance (v2) | Prise wattmètre en référence | Écart ≤ 5 % | À faire |
| T8 | Maison entière sur 24 h | Index du compteur EdD relevé au début et à la fin | Écart ≤ 10 % (v1), ≤ 5 % (v2) | À faire |
| T9 | Reconnaissance des appareils | 20 allumages par appareil, notés à la main | ≥ 80 % bien attribués | À faire |
| T10 | Coupure de courant | Débrancher le boîtier 1 min | kWh conservés, date juste | À faire |
| T11 | Prévision de la facture | Prévision au 20e jour, comparée à la facture | Écart ≤ 10 % | À faire |
| T12 | Alerte | Chauffe-eau laissé allumé (seuil abaissé pour l'essai) | Alerte en < 15 min | À faire |
| T13 | Endurance chaleur et poussière | Boîtier en place 7 jours dans le local | Aucun redémarrage, aucune dérive | À faire |

## 13. Sécurité

Le risque principal de ce projet est le **courant du réseau (220 à 230 V, tension réelle à mesurer)** du
tableau électrique. La pince est non intrusive, mais **pour la poser il faut ouvrir le tableau**, où des
parties nues sous tension sont accessibles. Une électrisation par 230 V alternatif peut tuer (courant
au cœur supérieur à quelques dizaines de mA) ; un court-circuit dans un tableau peut aussi provoquer un
arc électrique (brûlures graves) et un incendie. Le sol humide, la sueur et l'air salin de Djibouti
aggravent le risque.

### Tableau des risques

| Risque | Où | Protection prévue |
|---|---|---|
| Électrisation (contact avec une partie sous tension) | Tableau, rallonge, prises | Étudiants jamais dans le tableau ; électricien qualifié ; consignation (règle 1) |
| Arc électrique, court-circuit | Tableau, rallonge ouverte | Rien n'est dénudé ni coupé par nous ; outils isolés ; lunettes et gants de l'électricien |
| Surtension aux bornes d'une pince à sortie courant ouverte (SCT-013-000) | Jack de la pince | Résistance de charge 18 Ω soudée au jack, avant toute pose |
| Surcharge et échauffement de la rallonge | Essais sur un appareil | Un seul appareil à la fois, ≤ 16 A, rallonge de bonne section, la dérouler entièrement |
| Défaut d'isolement du chargeur ou de l'adaptateur 9 V AC | Prises | Produits du commerce marqués de conformité, jamais ouverts ni modifiés ; pas d'adaptateur chauffant ou abîmé |
| Incendie (boîtier, câbles) | Boîtier | PETG ; câbles non pincés ; boîtier hors du tableau ; chargeur de bonne qualité |
| Données personnelles | Wi-Fi du boîtier | Mot de passe obligatoire, rien envoyé hors de la maison |

### Règles obligatoires

1. **Les étudiants n'ouvrent jamais un tableau électrique, ni ne touchent à un conducteur du tableau.**
   La pince est posée **par un électricien qualifié (habilité)**, en présence d'un encadrant, avec
   l'**accord écrit de l'occupant** du logement pilote.
2. **Consignation avant toute pose (faite par l'électricien) :** (a) **couper** le disjoncteur général ;
   (b) **verrouiller ou signaler** la coupure (cadenas ou étiquette « Ne pas rétablir, travail en
   cours ») ; (c) **vérifier l'absence de tension** avec un vérificateur d'absence de tension (VAT)
   essayé juste avant et juste après sur une source connue ; (d) seulement alors, ouvrir le tableau.
   Les bornes **en amont** du disjoncteur général restent sous tension même coupé (côté réseau
   EdD) : ne rien y toucher, et la pince se place après le disjoncteur général. Si une pose sous tension
   est un jour envisagée, c'est une décision de l'électricien et de l'encadrant, jamais des étudiants.
3. **Équipement de l'électricien :** tournevis isolés (1 000 V), gants isolants, lunettes ou écran
   facial, chaussures fermées ; sol sec, pas de bijoux métalliques ni de montre.
4. La pince entoure **un seul conducteur isolé** (la phase de l'arrivée, après le disjoncteur général) :
   on ne dénude, ne coupe et ne déplace aucun fil. Vérifier sur la fiche technique que l'isolant de la
   pince convient à la tension du réseau (à compléter) et que le câble enserré est intact. Le câble de la
   pince passe par une ouverture existante, sans être pincé par la porte du tableau, **à l'écart des bornes**.
5. **Pince à sortie courant (SCT-013-000) :** l'ordre est toujours (1) résistance de charge soudée et
   contrôlée au multimètre sur le jack, (2) pince branchée au boîtier, (3) pince refermée sur le câble.
   Ouverte, une pince de courant peut produire une tension élevée à ses bornes et se détruire. Le jack
   n'est **jamais** débranché pendant que la pince entoure un câble sous tension. (La SCT-013-030 a sa
   résistance intégrée.)
6. **Rallonge dédoublée** pour les essais sur un appareil : préparée par un électricien (gaine
   extérieure ouverte sur ≈ 10 cm, isolants des conducteurs intacts, recouverts d'un manchon isolant) ou
   adaptateur de mesure du commerce. **On ne fend jamais soi-même un câble branché.** Débrancher la
   rallonge **avant** de poser ou retirer la pince, puis la rebrancher. Contrôle visuel de l'isolant avant
   chaque séance ; rallonge abîmée = rallonge jetée.
7. **Mesure de la tension uniquement par un adaptateur 9 V AC du commerce** (transformateur isolé, marquage
   de conformité). Aucun montage fait maison relié au réseau ; pas de PZEM-004T câblé par les étudiants.
   Les fils sortant de l'adaptateur sont en très basse tension (≈ 12 V) mais la fiche reste branchée sur la
   prise : on la débranche avant de toucher le montage.
8. La masse de l'ESP32 n'est **jamais** reliée au neutre ni à la terre du secteur. L'ESP32 est alimenté
   par un chargeur USB du commerce (isolé) ; l'ordinateur ne sert que pour programmer.
9. **Pendant les essais :** mains sèches, sol sec (pas d'eau à proximité, attention à la condensation d'une
   clim), un seul appareil d'essai à la fois, ne pas dépasser le calibre de la rallonge (en général 16 A),
   une personne présente qui sait où est le disjoncteur et ne travaille pas seule.
10. Fixation du boîtier **à l'extérieur** du tableau, hors de portée des enfants ; étiquette « Ne pas ouvrir
    le tableau ».
11. **Avant de reprendre un essai après une coupure du disjoncteur** (déclenchement inexpliqué, odeur de
    brûlé, chaleur anormale) : arrêter, laisser l'électricien chercher la cause. Ne jamais réarmer
    plusieurs fois de suite.

### En cas d'accident

- **Électrisation :** ne pas toucher la personne tant que le courant n'est pas coupé (disjoncteur général
  ou débrancher) ou, à défaut, l'écarter avec un objet **sec et non conducteur** (manche en bois). Puis
  appeler les secours (numéros d'urgence de Djibouti : **à compléter**), pratiquer les gestes de
  premiers secours si formé, et faire examiner toute personne électrisée même si elle se sent bien.
- **Brûlure :** refroidir à l'eau tempérée 10 à 15 minutes, ne pas percer les cloques, consulter.
- **Début d'incendie électrique :** couper le courant, **pas d'eau** ; extincteur CO₂ ou poudre si formé,
  sinon évacuer et appeler les secours.

### Sécurité informatique et vie privée

Repris de `SECURITE.md` du dépôt d'origine : mot de passe obligatoire (le programme refuse de compiler
avec ceux de l'exemple), authentification Digest (le mot de passe ne circule pas en clair), pas de mise
à jour à distance (OTA). À faire : réseau invité de la box pour le boîtier, mots de passe différents par
boîtier. La courbe de consommation révèle les heures de présence : elle **reste dans le boîtier** et
n'est envoyée à aucun service extérieur.

## 14. Coût, énergie et impact

- **Coût de fabrication :** ≈ 30 à 45 $ par boîtier (≈ 5 300 à 8 000 FDJ), estimation ; budget réel à
  compléter.
- **Coût d'utilisation :** ≈ 0,5 à 0,8 W, soit ≈ 0,36 à 0,58 kWh/mois ≈ 18 à 29 FDJ/mois (estimation).
- **Économies possibles :** les études sur le retour d'information en temps réel aux ménages
  rapportent en général quelques pour cent à une dizaine de pour cent d'économie (à confirmer par
  notre propre essai). Pour le foyer d'exemple (≈ 25 500 FDJ/mois, estimation), 5 % d'économie
  représentent ≈ 1 300 FDJ par mois : le boîtier serait remboursé en ≈ 4 à 6 mois (estimation).
  Exemples d'actions que le compteur rend visibles : consigne de clim à 26 °C au lieu de 22 °C,
  chauffe-eau sur minuterie, réfrigérateur dont le joint fuit.
- **À grande échelle à Djibouti :** une baisse de la consommation des logements aux heures chaudes
  réduirait la pointe du réseau et les achats d'électricité importée. Chiffrage national : à
  compléter (nombre d'abonnés EdD et consommation résidentielle à rechercher).

## 15. Entretien et durabilité

- **Chaleur** : boîtier en PETG, ESP32 et DS3231 donnés pour fonctionner jusqu'à 85 °C, chargeur USB
  à choisir de bonne qualité (c'est souvent la pièce qui lâche à la chaleur).
- **Poussière** : aérations à chicane, pas de ventilateur ; nettoyage au pinceau tous les 6 mois.
- **Air salin** : plaque soudée recouverte de **vernis de tropicalisation** ; borniers étamés ; vérifier
  l'oxydation des jacks une fois par an.
- **Pile CR2032** du DS3231 : ≈ 5 ans (estimation), à changer si l'heure se perd.
- **Dérive** : refaire la calibration (essai T4) une fois par an ou après un changement de pince.
- **Mémoire flash** : écriture toutes les 10 min seulement, pour ne pas user la mémoire de l'ESP32.

## 16. Résultats et conclusion

**À compléter** après les essais. À remplir alors :
- ce qui marche, ce qui ne marche pas ;
- écart entre les estimations de `docs/calculs.md` et les mesures (précision, consommation du boîtier) ;
- écart entre la facture prévue et la facture réelle ; taux de reconnaissance par appareil ;
- améliorations possibles : puce de comptage (ATM90E26) pour plus de précision, deux ou trois pinces
  (arrivée triphasée, circuits séparés), reconnaissance des climatiseurs inverter, notification sur le
  téléphone quand internet est disponible.

**À ce jour (26/12/2026) :** les calculs du programme de base (repris du dépôt d'origine) passent leurs
tests sur ordinateur (T0). Le programme compile pour l'ESP32 (T1) ; aucun essai
matériel n'a encore été fait.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 11/12/2026 | Dossier créé selon `MODELE_PROJET.md` ; code de `compteur-energie/` repris du dépôt d'origine ; fonctions à écrire listées |
| 19 décembre 2026 | Relu et corrigé : tests g++ exécutés (T0 réussi, 2 programmes) ; mention « compilation vérifiée » retirée (T1 sans résultat enregistré, non vérifié ici) ; fiche T1 aux champs vides corrigée ; consommation du boîtier recalculée (18 à 29 FDJ/mois au lieu de 20 à 30) ; facteur de calibration de la tension corrigé (≈ 420 pour 12 V, `calculs.md` § 5) ; tension du réseau (220 ou 230 V) à mesurer ; rubrique 13 Sécurité détaillée (consignation, vérification d'absence de tension, EPI, rallonge, pince, conduite en cas d'accident) |
| 26 décembre 2026 | Essai T1 réussi : compilation ESP32 (carte 4.0.0), vraie mesure 1 060 793 octets (80 %), simulation 1 051 568 octets (80 %) ; mots de passe d'exemple refusés. Pas encore essayé sur une carte. |
| À compléter | Réception du matériel, premiers essais |

## 18. Références et licences

- **Code d'origine :** dépôt public `hamdiahmedmoussa/Engineering-Project`, branche
  `claude/projets-ingenierie`, dossiers `compteur-energie/` et `commun/`, et `SECURITE.md`. Licence du
  dépôt : à compléter (aucun fichier de licence repéré lors de la copie).
- **Prix de l'électricité :** Africa Energy Portal, prix du kWh à Djibouti (2022).
- **Importations d'électricité :** Trésor français (direction générale du Trésor), fiche pays Djibouti.
- **Pince :** YHDC, fiche technique de la série SCT-013 (SCT-013-000, -030, -060).
- **ESP32 :** Espressif, *ESP32 Technical Reference Manual* et documentation ESP-IDF sur l'ADC
  (plages d'atténuation recommandées, calibration, `analogReadMilliVolts`).
- **Horloge :** Analog Devices (Maxim), fiche technique DS3231 ; bibliothèque Adafruit RTClib (licence MIT).
- **OpenEnergyMonitor :** documentation « CT sensors » et bibliothèque EmonLib (méthode de mesure
  tension + courant, correction de phase) ; licence : voir le dépôt du projet.
- **Reconnaissance des appareils :** G. W. Hart, « Nonintrusive appliance load monitoring »,
  *Proceedings of the IEEE*, vol. 80, n° 12, 1992. N. Batra *et al.*, « NILMTK: an open source toolkit
  for non-intrusive load monitoring », ACM e-Energy, 2014 (NILMTK, licence Apache 2.0).
  J. Z. Kolter, M. J. Johnson, « REDD: A public data set for energy disaggregation research », 2011.
- **Tarif EdD :** à compléter (facture réelle ou grille tarifaire officielle).
