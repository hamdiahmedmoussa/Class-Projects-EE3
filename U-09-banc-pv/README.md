# U-09 · Le solaire à l'épreuve du climat

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u09`.*

**Que perd réellement un panneau solaire sous la chaleur et la poussière de Djibouti ?**

Rapport de projet. Promotion Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I : projets utiles pour Djibouti. Proposition venue d'un membre de la promotion
(le « banc d'essai photovoltaïque »).

> Point de départ : un programme de suivi d'un panneau solaire (ESP32 + INA219 + DS18B20) existe déjà et
> a été repris dans ce dossier (`firmware/suivi-solaire/`, voir [§ 10](#10-programme)). Le reste du banc
> (4 panneaux, cellule de référence, nettoyage motorisé, enregistrement d'une année) est **conçu sur papier**
> et reste à construire.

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

| Rubrique | Contenu |
|---|---|
| Code et titre | **U-09 · Le solaire à l'épreuve du climat** |
| Catégorie | I (projets utiles pour Djibouti) |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Élevée** : mesures simples, un programme de suivi solaire existe déjà |
| Point de vigilance annoncé | Durée de la campagne : **au moins une année** pour couvrir les saisons |
| Date de début | À compléter |
| Date visée de fin | À compléter (campagne de 12 mois après l'installation sur le toit) |
| Budget estimé | **≈ 510 $ ≈ 90 600 FDJ**, ≈ 590 $ ≈ 104 000 FDJ avec 15 % de marge (estimation, [§ 7](#7-matériel-nomenclature)) |
| Budget réel | À compléter |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Programme d'un panneau (repris), simulation | **Code repris**, compilation ESP32 réussie le 19/12/2026 ; pas encore essayé sur une carte |
| 1 | Un panneau réel au soleil | À faire (matériel à commander) |
| 2 | 4 panneaux + enregistrement sur carte SD | À faire (conception faite) |
| 3 | Cellule de référence + mesure de Isc | À faire (conception faite) |
| 4 | Alimentation autonome + boîtier étanche | À faire (conception faite) |
| 5 | Nettoyage motorisé + déclenchement automatique | À faire (conception faite) |
| 6 | Installation sur le toit, campagne d'un an, base de données ouverte | À faire (autorisation du toit à obtenir) |

## 2. Problème et contexte

### Le problème

- **La chaleur** fait baisser le rendement des panneaux : environ −0,4 % de puissance par degré au-dessus
  de 25 °C. À Djibouti, un panneau au soleil dépasse facilement 60 à 70 °C (estimation, [§ 6](#6-dimensionnement-et-calculs)).
- **La poussière** recouvre les panneaux et bloque une partie de la lumière.
- **Les données de terrain propres à Djibouti sont rares** : les installateurs et les décideurs utilisent
  des chiffres venus d'autres climats.

### Pourquoi c'est important à Djibouti

- En 2022, le kilowattheure coûtait **environ 28 cents de dollar** à Djibouti (≈ 50 FDJ), contre
  ≈ 5 cents en Éthiopie voisine (source : Africa Energy Portal). Le pays importe une grande partie de son
  électricité (source : Trésor français, fiche Djibouti).
- Le solaire est la ressource la plus évidente du pays (≈ 5,5 à 6 kWh/m²/jour, estimation à vérifier
  sur un atlas solaire) : chaque pourcentage perdu à cause de la chaleur ou de la poussière coûte de l'argent.
- Savoir **quand nettoyer** a une valeur directe : nettoyer trop souvent coûte de l'eau et du travail,
  pas assez fait perdre de la production ([§ 14](#14-coût-énergie-et-impact)).

### Ce qui existe déjà

| Existant | Ce qu'il fait | Ce que U-09 apporte |
|---|---|---|
| Stations de mesure de l'encrassement du commerce (« soiling stations » : deux cellules, une nettoyée, une sale) | Mesure professionnelle de la perte due à la poussière | Coût bien plus faible, conçu et réparable sur place, et **ajoute** la chaleur, le refroidissement et la technologie |
| Robots de nettoyage à sec des grandes centrales | Nettoient sans eau | Le banc **mesure** le gain de chaque nettoyage et cherche le meilleur moment |
| Programme `suivi-solaire` (repris ici) | Suit **un** panneau : puissance, température, perte due à la chaleur (modèle) | Passe à **4 panneaux comparés**, mesure la poussière, nettoie et enregistre une année |
| Atlas et logiciels de simulation (PVGIS, Global Solar Atlas) | Estimations par satellite et modèles | Des **mesures au sol** à Djibouti, pour vérifier ces modèles |

## 3. Objectif et cahier des charges

**Objectif en une phrase :** mesurer pendant au moins une année, sur un toit de l'université, ce que la
chaleur et la poussière font perdre à des panneaux solaires à Djibouti, et le gain apporté par chaque
nettoyage, puis publier ces données.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Panneaux comparés | 4 : P1 référence nettoyée, P2 jamais nettoyé, P3 refroidi, P4 autre technologie (+ cellule de référence) | Visuelle |
| Mesure continue | U, I, P, T de chaque panneau chaque seconde ; une ligne par minute enregistrée | E5, E9 |
| Précision relative entre panneaux | Écart ≤ 0,5 % après intercalibration | E3, E6 |
| Température des panneaux | ± 1 °C | E4 |
| Perte due à la poussière | Mesurée en %, médiane quotidienne, résolution ≈ 0,5 % | E7, E16 |
| Perte due à la chaleur | Mesurée en % (P3/P1 et modèle par le coefficient) | E14, E16 |
| Gain de chaque nettoyage | Mesuré en % à chaque passage de la brosse | E12, E13 |
| Nettoyage automatique | À sec, déclenché quand la perte dépasse un seuil réglable (3 % au départ), au plus 1 fois par jour | E11, E13 |
| Durée de la campagne | ≥ 12 mois, ≥ 95 % de jours complets | E16 |
| Données | Fichier CSV ouvert, publié avec une licence libre | E16 |
| Autonomie | Fonctionne sans le secteur, ≥ 2 jours sans soleil | E10 |
| Climat | Boîtier IP65 à l'ombre, pièces imprimées en PETG, visserie inox A4 | E17 |

**Contraintes :** budget ≈ 590 $ avec marge (estimation) ; panneaux « 12 V » (Voc ≤ 22,5 V, limite des
26 V de l'INA219) ; pas d'eau pour nettoyer ; toit de l'université (autorisation, lest, accès sécurisé) ;
chaleur ≥ 45 °C dans le boîtier en été ; poussière et air salin ; un an de fonctionnement sans surveillance.

## 4. Principe de fonctionnement

### La physique en termes simples

- **Puissance :** P = U × I. **Énergie :** somme de P × durée.
- **Chaleur :** une cellule chaude produit moins de tension. Perte (modèle) ≈ 0,40 % × (T − 25 °C).
  Température d'un panneau (modèle NOCT) : Tcellule ≈ Tair + (NOCT − 20) ÷ 800 × G.
- **Poussière :** elle bloque la lumière. Le **courant de court-circuit Isc** est proportionnel à la lumière
  qui traverse le verre et presque insensible à la température : c'est la meilleure mesure de la poussière
  (méthode de la norme IEC 61724-1).
- **Comparer plutôt que deviner :** deux panneaux identiques côte à côte voient le même soleil. Si l'un est
  sale et l'autre propre, le rapport de leurs Isc donne directement la perte due à la poussière.

### Les quatre panneaux

```
          Rangée nettoyée par la brosse                  Hors de la brosse
   ┌──────────┬──────────┬──────────┐             ┌──────────┐ ┌─────┐ ┌──────────┐
   │ P1 mono  │ P3 mono  │ P4 poly  │  ◄── brosse │ P2 mono  │ │ réf │ │ panneau  │
   │ référence│ refroidi │ autre    │   (aller-   │ jamais   │ │ 2 W │ │ d'alim.  │
   │          │ (ailettes)│ techno  │   retour)   │ nettoyé  │ │     │ │ (boîtier)│
   └──────────┴──────────┴──────────┘             └──────────┘ └─────┘ └──────────┘
```

| Comparaison | Ce qu'on mesure |
|---|---|
| P2 / P1 | Perte due à la poussière (et sa vitesse : % par jour) |
| P1 juste avant / juste après un passage de brosse (rapporté à P2) | Gain de chaque nettoyage |
| P3 / P1 | Gain d'un refroidissement passif (et donc effet réel de la chaleur) |
| P4 / P1 | Différence entre technologies (mono / poly) sous le climat de Djibouti |
| P1 / cellule de référence | Production par rapport à la lumière reçue (déclenchement du nettoyage) |

### Schéma bloc

```
 Entrées                         Traitement (ESP32)                         Sorties
 ───────                         ──────────────────                         ───────
 4 × INA219 (U, I des panneaux) ─┐                                    ┌─► Page web (téléphone)
 INA219 cellule de référence (G)─┤   mesures chaque seconde           ├─► Carte microSD (CSV, 1 ligne/min)
 4 × DS18B20 (T des panneaux) ───┼─► Isc chaque minute (MOSFET)  ─────┼─► MOSFET de court-circuit (Isc)
 BME280 (air, humidité) ─────────┤   pertes, gain, décision           ├─► DRV8871 → moteur de la brosse
 DS3231 (heure) ─────────────────┤   de nettoyage                     └─► Journal d'alarmes
 Fins de course, bouton ─────────┘
 INA219 batterie ─────────────────► surveillance de l'alimentation
```

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Microcontrôleur | Arduino Uno, ESP32, Raspberry Pi | **ESP32** | Wi-Fi, 2 bus I2C, faible consommation, programme existant déjà sur ESP32 ; le Raspberry Pi consomme trop pour une alimentation solaire et supporte mal les coupures |
| Mesure U et I | Diviseur + shunt + ADC de l'ESP32, INA219, INA226 | **INA219** | Simple, I2C, ≈ ±1 %, programme existant ; ADC de l'ESP32 trop imprécis ; INA226 (36 V) seulement si de plus gros panneaux |
| Mesure de la poussière | Puissance sur charge fixe, Isc, traceur de courbe I-V | **Isc** (court-circuit bref par MOSFET) | Linéaire avec la lumière, presque insensible à la température, méthode normalisée ; la charge fixe fausse la perte ([§ 6](#6-dimensionnement-et-calculs)) ; traceur I-V gardé pour la version 3 |
| Charge des panneaux | Résistance fixe, batterie + régulateur, charge électronique MPPT | **Résistance fixe** (version 1-2) | Simple, identique pour tous les panneaux ; MPPT en amélioration |
| Mesure de l'éclairement | Pyranomètre, cellule de référence, aucun | **Cellule de référence** (mini-panneau 2 W en court-circuit) ; pyranomètre en option | Bon marché ; le gain de nettoyage se mesure même sans elle |
| Température des panneaux | Thermistance, DS18B20, thermocouple | **DS18B20** | Numérique, plusieurs sur un fil, étanche, ±0,5 °C, programme existant |
| Nettoyage | Eau, brosse rotative, brosse à sec sur rails, à la main | **Brosse à poils souples sur chariot, à sec** | Pas d'eau (rare et chère, traces de sel) ; à la main impossible chaque jour pendant un an |
| Entraînement de la brosse | Vis, crémaillère, courroie GT2 | **Courroie GT2 + motoréducteur 12 V** | Pièces courantes d'imprimante 3D, course de 1,75 m facile |
| Refroidissement de P3 | Eau, ventilateur, dissipateur passif | **Dissipateur passif** | Sans eau, sans énergie, sans entretien |
| Enregistrement | Mémoire de l'ESP32, envoi internet seul, carte SD | **Carte SD** (+ envoi internet en option) | Une année de données ne tient pas en mémoire vive ; le Wi-Fi du toit n'est pas garanti |
| Alimentation | Secteur, batterie plomb, LiFePO4 + panneau | **LiFePO4 + panneau 20 W** | Indépendante des coupures ; LiFePO4 supporte mieux la chaleur que le plomb ; plus sûre que la LiPo |
| Matière des pièces imprimées | PLA, PETG, ASA | **PETG** | Tient la chaleur (le PLA ramollit vers 55-60 °C) ; ASA meilleur aux UV mais plus difficile à imprimer |

**Écarté et pourquoi (pour ne pas reposer la question) :** panneaux « 24 V » (détruiraient l'INA219) ;
nettoyage à l'eau ; batterie LiPo ou plomb ouvert ; fils Dupont et plaque d'essai sur le toit ; un seul
panneau (pas de comparaison possible, c'était la limite du programme d'origine).

## 6. Dimensionnement et calculs

Détail complet, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Toutes les valeurs sont des **estimations**.

| Grandeur | Résultat (estimation) |
|---|---|
| Température d'un panneau à midi | ≈ 57 °C en janvier, ≈ 72 °C en juillet |
| Perte due à la chaleur à midi (coef. −0,40 %/°C) | ≈ 13 % en janvier, ≈ 19 % en juillet |
| Résistance de charge (20 W, Vmp 18 V, Imp 1,11 A) | R = Vmp ÷ Imp ≈ 16 Ω → 15 Ω, 50 W sur dissipateur |
| Chaleur à évacuer par les 4 résistances | ≈ 80 W ; dissipateur à ailettes ≈ 0,3 K/W → ≈ 70 °C |
| Marge de tension de l'INA219 | Voc ≈ 22 V pour 26 V maximum (≈ 15 %) |
| Courant de court-circuit (Isc) | ≈ 1,25 A ; tension résiduelle ≈ 0,25 V (erreur ≪ 0,1 %) |
| Gain attendu du refroidissement passif | ≈ 1 à 3 % (si ΔT ≈ 3 à 8 °C) |
| Vitesse d'encrassement (hypothèse, à mesurer) | ≈ 0,1 à 1 %/jour dans les déserts ; exemple 0,3 %/jour |
| Brosse | Couple ≈ 2,5 kg·cm avec marge, ≈ 150 tr/min, aller-retour ≈ 35 s, ≈ 0,12 Wh |
| Consommation du boîtier | ≈ 17 à 24 Wh/jour |
| Batterie / panneau d'alimentation | LiFePO4 12,8 V 6 Ah (≈ 2,5 jours) / 20 W |
| Données d'une année | ≈ 79 Mo (carte SD de 8 Go) |
| Effort du vent (rafale 25 m/s) | ≈ 345 N → lest ≈ 100 kg (glissement μ ≈ 0,5, sécurité × 1,5) ou fixation approuvée |
| Intervalle de nettoyage optimal (exemple toit 3 kWc) | T* = √(2C ÷ (s × E × p)) ≈ 32 jours |

**Limite importante :** avec une résistance fixe, le panneau ne travaille pas toujours à son point de
puissance maximale. La puissance mesurée sur cette charge peut surestimer (lumière faible) ou sous-estimer
(panneau très chaud) la perte due à la poussière. C'est pourquoi la poussière est mesurée par **Isc**.

## 7. Matériel (nomenclature)

Nomenclature complète (quantités, caractéristiques, rôle, prix estimé, statut, matériel refusé) :
[`docs/materiel.md`](docs/materiel.md). Résumé :

| Poste | Pièces principales | Estimation |
|---|---|---|
| Panneaux | 3 × mono 20 W « 12 V » (même lot), 1 × poly 20 W, 1 mini-panneau 2 W (référence) | ≈ 106 $ |
| Mesure | ESP32, 7 × INA219, 5 × DS18B20, BME280, DS3231, lecteur microSD, 4 × MOSFET IRLZ44N | ≈ 76 $ |
| Charges | 4 × résistances 15 Ω 50 W, dissipateur à ailettes, grille | ≈ 36 $ |
| Refroidissement P3 | Plaque ou profilés aluminium, colle thermique | ≈ 20 $ |
| Nettoyage | 2 rails V-slot 1,8 m, chariot, motoréducteur 12 V, courroie GT2, DRV8871, brosse souple, 2 fins de course IP67, arrêt d'urgence | ≈ 75 $ |
| Alimentation | Panneau 20 W, régulateur PWM LiFePO4, batterie LiFePO4 12,8 V 6 Ah, convertisseur 12 → 5 V, fusibles | ≈ 81 $ |
| Boîtier et structure | Boîtier IP65 blanc, presse-étoupes, câble UV, PETG, cornières, visserie inox A4 | ≈ 116 $ |
| **Total** | | **≈ 510 $ ≈ 90 600 FDJ** (≈ 590 $ ≈ 104 000 FDJ avec 15 % de marge) |

Statut de toutes les pièces : **À commander**. Prix réels, fournisseurs à Djibouti et matériel déjà
disponible au fablab : **À compléter**. Outillage : multimètre, fer à souder, perceuse, imprimante 3D (PETG),
thermomètre de référence.

## 8. Alimentation et câblage

### Alimentation

- Panneau 20 W → régulateur de charge PWM (réglé LiFePO4) → batterie LiFePO4 12,8 V 6 Ah (BMS intégré).
- Batterie → fusible 5 A → interrupteur général → répartition :
  - fusible 1 A → convertisseur 12 → 5 V (réglé à 5,0 V) → ESP32 (broche 5V/VIN) → 3,3 V pour les capteurs ;
  - fusible 2 A → **interrupteur d'arrêt d'urgence** → DRV8871 → moteur de la brosse.
- **Masse commune** : − de la batterie, GND de l'ESP32, − des 4 panneaux étudiés et de la cellule de
  référence. Ne pas prendre la masse sur la sortie « charge » du régulateur (souvent coupée côté −).
- Tout reste en **très basse tension continue** (≤ 23 V) : aucun 220 V sur le banc.

### Circuit de mesure d'un panneau (répété 4 fois)

```
 Panneau Pi + ──── VIN+ [ INA219 ] VIN− ──┬──── Résistance 15 Ω 50 W ────┐
                                          │                              │
                                          └── Drain [MOSFET IRLZ44N]     │
                                              Source ────────────────────┤
                                              Grille ── 100 Ω ── GPIO    │
                                              (100 kΩ grille → source)   │
 Panneau Pi − ───────────────────────────────────────────────────────────┴──── GND commun
```

Cellule de référence : + → VIN+, VIN− → − (court-circuit permanent à travers le shunt de 0,1 Ω).

### Tableau des broches de l'ESP32 (version complète)

| Broche | Branchée sur | Remarque |
|---|---|---|
| GPIO21 / GPIO22 | Bus I2C n° 0 : INA219 P1 (0x40), P2 (0x41), P3 (0x44), P4 (0x45), BME280 (0x76), DS3231 (0x68) | Câblage du programme d'origine (INA219 0x40) |
| GPIO32 / GPIO33 | Bus I2C n° 1 : INA219 référence (0x40), INA219 batterie (0x41) | Second bus pour éviter les conflits d'adresses |
| GPIO4 | Bus 1-Wire : 4 sondes DS18B20 (rappel 4,7 kΩ vers 3,3 V) | Comme le programme d'origine |
| GPIO5, 18, 19, 23 | Lecteur microSD : CS, SCK, MISO, MOSI | Bus SPI par défaut |
| GPIO13, 14, 16, 17 | Grilles des MOSFET Isc de P1, P2, P3, P4 | Pull-down 100 kΩ sur chaque grille |
| GPIO25 / GPIO26 | DRV8871 IN1 / IN2 | Avant / arrière / frein |
| GPIO34 / GPIO35 | Fins de course gauche / droite | Entrées seules, rappel 10 kΩ externe obligatoire ; contacts **normalement fermés** |
| GPIO27 | Bouton « nettoyer maintenant » | INPUT_PULLUP |
| GPIO2 | LED d'état (sur la carte) | Clignote si alarme |

Broches évitées : GPIO0, 12 et 15 (broches de configuration au démarrage ; GPIO2 aussi, d'où son seul usage
pour la LED de la carte), 6 à 11 (mémoire flash). GPIO5 est aussi une broche de configuration, mais
c'est la broche CS standard du lecteur SD (rappel vers le haut au repos, sans gêne au démarrage). GPIO14
peut émettre de brèves impulsions au démarrage : au pire un court-circuit de quelques millisecondes de P2,
sans danger (courant limité à Isc) ; ignorer les mesures des 10 premières secondes après un redémarrage.
Le schéma électrique complet ira dans `plans/` (**À compléter**).

## 9. Fabrication et mécanique

Étapes détaillées, réglages et ordre de montage : [`docs/fabrication.md`](docs/fabrication.md). Résumé :

1. Boîtier de mesure sur table, un panneau (montage du programme d'origine).
2. Quatre voies de mesure, adresses I2C, plaque à souder.
3. Cellule de référence et MOSFET de mesure de Isc.
4. Alimentation autonome dans un boîtier IP65 blanc placé à l'ombre, presse-étoupes par le dessous.
5. Châssis incliné à 15° plein sud, ≥ 30 cm de garde au sol, visserie inox A4.
6. Dissipateur passif collé au dos de P3 (après l'intercalibration).
7. Brosse : 2 rails V-slot de 1,8 m, chariot à plaques PETG et roues en V, courroie GT2, fins de course,
   brosse qui effleure le verre (≈ 2 mm d'écrasement), parking hors des panneaux.
8. Installation sur le toit : autorisation, lest, câbles attachés, abri du BME280 en PETG blanc.

Pièces à imprimer en **PETG** : plaques du chariot, capot du moteur, supports des fins de course, abri
météo du BME280, supports des sondes. Fichiers STL : **À compléter** (`plans/`).

## 10. Programme

### Origine du code

Le dossier `firmware/suivi-solaire/` et les tests `tests/` viennent du dossier `suivi-solaire/` du dépôt
public GitHub `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`
(`suivi-solaire/firmware/suivi-solaire/` et `suivi-solaire/tests/test_solaire.cpp`). Le fichier
`securite.h` est identique à `commun/securite.h` de ce même dépôt (le dépôt d'origine en place déjà une
copie à côté du programme, car l'Arduino IDE ne sait pas inclure un fichier d'un autre dossier) ;
`tests/test_securite.cpp` vient de `commun/test_securite.cpp`. Adaptations faites lors de la copie :
chemin d'inclusion de `tests/test_securite.cpp`, et identifiant d'exemple du tableau de bord remplacé par
`banc-pv` dans `config.exemple.h` (aucun nom de personne dans ce dépôt public). Comparaison fichier par
fichier avec le dépôt d'origine refaite le 19/12/2026 : ce sont les **seules** différences.

### Ce que fait le programme existant (version 1 : un panneau)

- **Chaque seconde :** tension et courant (INA219) → puissance → énergie du jour (remise à zéro à minuit
  si l'heure est connue).
- **Toutes les 2 secondes :** température du dos du panneau (DS18B20, lecture non bloquante).
- **Chaque minute :** moyenne de la puissance et de la température gardée pour la courbe des 24 dernières
  heures (1 440 points en mémoire vive, **perdus si le courant est coupé**).
- **Calculs** (`solaire.h`) : énergie, perte due à la chaleur (modèle par le coefficient du panneau),
  puissance ramenée à 25 °C, production en % de la puissance nominale.
- **Page web** sur le téléphone, protégée par mot de passe (méthode Digest) : phrases simples (« La chaleur
  lui fait perdre environ 13 %. À 25 °C, il donnerait 15,9 W. »), courbe de la journée, bouton
  « J'ai nettoyé le panneau » (la date du dernier nettoyage est gardée **dans le téléphone**, pas dans l'ESP32).
- **Mode simulation** (`MODE_SIMULATION true`) : sans panneau ni capteur, l'ESP32 invente une journée de
  soleil (courbe en cloche de 6 h à 18 h, avec l'heure d'internet ; sinon une journée en 24 minutes).
- **Wi-Fi :** se connecte au Wi-Fi configuré ; sinon crée son propre réseau (`RESEAU_BOITIER_NOM`). Heure
  par internet (NTP), fuseau de Djibouti UTC+3.
- **Expériences simples proposées par le README d'origine** (reprises dans E5) : la chaleur (production à
  9 h, panneau frais, puis à 13 h, panneau brûlant) ; la poussière (quelques jours sans nettoyer, puis
  nettoyage, comparaison à la même heure par beau temps avec la valeur « à 25 °C ») ; l'inclinaison
  (à plat, 10 à 15° vers le sud, vers l'est).
- **Sécurité** (`securite.h`) : le programme **refuse de compiler** tant que les mots de passe sont ceux de
  l'exemple ou trop courts ; pas de mise à jour à distance (OTA).

| Fichier | Rôle |
|---|---|
| `firmware/suivi-solaire/suivi-solaire.ino` | Programme principal : mesures, courbe, Wi-Fi, serveur web (`/`, `/mesures`, `/courbe`) |
| `firmware/suivi-solaire/solaire.h` | Calculs (sans dépendance à l'ESP32, testables sur ordinateur) |
| `firmware/suivi-solaire/page.h` | Tableau de bord (HTML + JavaScript) |
| `firmware/suivi-solaire/securite.h` | Mots de passe obligatoires, authentification Digest |
| `firmware/suivi-solaire/config.exemple.h` | Modèle des réglages (à copier en `config.h`, jamais publié : voir `.gitignore`) |
| `tests/test_solaire.cpp`, `tests/test_securite.cpp` | Tests sur ordinateur |

### Bibliothèques et compilation

- Carte : **esp32 par Espressif** (essayé avec la version 4.0.0).
- Bibliothèques : **Adafruit INA219** (essayé : 1.2.3, avec Adafruit BusIO 1.17.4), **OneWire** (2.3.8),
  **DallasTemperature** (4.0.6).
- Étapes :
  1. Copier `config.exemple.h` en `config.h` (même dossier), remplir le Wi-Fi, **choisir** `MOT_DE_PASSE_TABLEAU`
     (≥ 10 caractères) et `RESEAU_BOITIER_MOT_DE_PASSE` (8 à 63 caractères), la puissance et le coefficient
     de température du panneau, et `MODE_SIMULATION`.
  2. Compiler et téléverser :
     `arduino-cli compile --fqbn esp32:esp32:esp32 firmware/suivi-solaire` puis
     `arduino-cli upload -p COMx --fqbn esp32:esp32:esp32 firmware/suivi-solaire`
     (ou l'Arduino IDE).
  3. Moniteur série à 115200 bauds : il affiche l'adresse à ouvrir sur le téléphone.
- Tests des calculs : `g++ -std=c++17 -o test tests/test_solaire.cpp && ./test` (lancés par GitHub à chaque envoi :
  onglet « Actions » du dépôt).
- Simulation Wokwi : non essayée (Wokwi ne propose pas d'INA219 ; le mode simulation du programme
  remplace les capteurs).

### Le banc complet (version 2, écrite le 28/12/2026, jamais essayée sur une carte)

Dossier `firmware/suivi-banc/`. La version 1 reste utile pour débuter avec un seul panneau (étapes 0 et 1).

**Ce qu'il fait, dans l'ordre d'une journée :**

1. **Chaque seconde :** tension, courant et puissance des 4 panneaux, soleil (cellule de référence), batterie.
2. **Chaque minute :** chaque panneau est mis en court-circuit 200 ms, l'un après l'autre, pour mesurer son Isc. Une ligne part sur la carte SD.
3. **De 10 h à 14 h, si G > 600 W/m² :** les minutes claires sont gardées. À 14 h, le programme en prend la **médiane** : un nuage ne la fausse pas.
4. **À 14 h :** perte due à la poussière (P2 par rapport à P1), gain du refroidissement (P3), perte de P1 depuis son dernier nettoyage.
5. **Si P1 a perdu plus de 3 % deux jours clairs de suite :** la brosse passe dès que le soleil suffit, au plus une fois par jour. Trois mesures
   avant, trois après : le **gain du nettoyage** est calculé, et refusé si la lumière a changé de plus de 1 %.

| Fichier | Rôle |
|---|---|
| `suivi-banc.ino` | Boucle principale, carte SD, page web, passage de brosse |
| `analyse.h` | Tous les calculs : éclairement, Isc normalisé, médianes, pertes, gain, intervalle de nettoyage |
| `decision.h` | Quand nettoyer ; économie de batterie |
| `brosse.h` | Les états de la brosse et ses arrêts de sécurité |
| `capteurs.h` | INA219, BME280 et horloge DS3231, lus directement |
| `simulation.h` | Un banc inventé (soleil, nuages, chaleur, poussière), pour tout essayer sans matériel |
| `page.h`, `securite.h`, `config.exemple.h` | Tableau de bord, mots de passe, réglages |
| `tests/test_banc.cpp` | 65 vérifications, dont une campagne simulée de 90 jours |

**Sécurités de la brosse** (surveillée 100 fois par seconde par une tâche à part : une page web lente ne retarde pas l'arrêt)

| Situation | Ce que fait le programme |
|---|---|
| Chariot bloqué, courroie cassée | Moteur coupé après 25 s, alarme |
| Chariot qui ne démarre pas (arrêt d'urgence enclenché) | Alarme après 3 s |
| Fin de course débranché | Moteur coupé, alarme |
| Courant coupé pendant un passage | Au redémarrage, la brosse **ne bouge pas seule** : une personne la range avec le bouton |
| Batterie faible (< 12,8 V pendant 10 min) | Pas de brosse, Wi-Fi coupé ; les mesures continuent. Retour au-dessus de 13,1 V |

> **Câblage à respecter :** fins de course à contact **normalement fermé**, entre la broche et la masse, avec le rappel de 10 kΩ vers 3,3 V. Un fil
> coupé se lit alors comme une butée atteinte, et le moteur s'arrête.

**Fichiers sur la carte SD** (téléchargeables depuis la page ; case vide = capteur muet, jamais un faux zéro)

| Fichier | Contenu |
|---|---|
| `2027-01-31.csv` (un par jour) | `date_heure;U1;I1;P1;Isc1;T1;…;U4;I4;P4;Isc4;T4;Iref;G;Tair;HR;Ubat;brosse`, une ligne par minute |
| `jours.csv` | Le bilan de chaque jour, avec les facteurs k et kP pour l'intercalibration (E6) |
| `energie.csv` | Wh et Wh/Wc de chaque panneau, par jour (E15) |
| `nettoyages.csv`, `alarmes.csv` | Chaque passage et son gain ; chaque alarme |

**Mise en route :**

1. Copier `config.exemple.h` en `config.h`, changer les deux mots de passe, laisser `MODE_SIMULATION true`.
2. Compiler et envoyer (Arduino IDE : *Outils → Partition Scheme → Minimal SPIFFS*) :
   `arduino-cli compile --fqbn esp32:esp32:esp32:PartitionScheme=min_spiffs firmware/suivi-banc`, puis `upload -p COMx` avec le même `--fqbn`.
3. Ouvrir la page : une journée passe en 72 secondes, et la brosse simulée travaille au bout de quelques jours.
4. Avec le matériel : `MODE_SIMULATION false`, recopier les adresses des sondes affichées au démarrage, puis faire E3 à E9.
5. Après E6 et E8 : recopier les facteurs dans `FACTEURS_ISC`, `FACTEURS_PUISSANCE` et `ISC_REF_STC`.
6. **Seulement après E11 et E12 réussis :** `NETTOYAGE_AUTOMATIQUE true`.

**Vérifié le 28/12/2026 :** Compilation ESP32 (carte 4.0.0, Minimal SPIFFS) réussie sur les serveurs de GitHub : vrai banc 1 142 778 octets (58 %), simulation 1 143 470 octets (58 %). Tests réussis : sur 90 jours simulés avec des
nuages, le programme retrouve la perte due à la poussière à 0,03 point près et déclenche 7 nettoyages. **C'est une simulation :** elle prouve les
calculs, pas les capteurs ni la brosse.

**Limites :** la cellule de référence se salit aussi (l'essuyer chaque semaine) ; le gain de P3 n'a de sens qu'avec un kP mesuré avant la pose du
dissipateur ; un jour de pluie n'est pas reconnu : après une pluie, appuyer sur « Nettoyé à la main » si les panneaux sont propres.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet ; chaque étape est finie quand son essai passe. Durées : **estimations**,
à ajuster avec l'équipe (délais réels : **À compléter**).

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Compiler le programme repris, tests sur PC, mode simulation sur une vraie carte | E0, E1, E2 | 1 semaine | Un ESP32 |
| 1 | Un panneau réel au soleil (montage du programme d'origine) | E3, E4, E5 | 2 semaines | Matériel reçu |
| 2 | 4 panneaux, adresses I2C, plaque à souder ; programme `suivi-banc` (déjà écrit) | E6, E9 | 3 semaines | Étape 1 |
| 3 | Cellule de référence + MOSFET Isc (calculs déjà testés) | E7, E8 | 2 semaines | Étape 2 |
| 4 | Alimentation autonome, boîtier IP65 | E10 | 2 semaines | Étape 2 |
| 5 | Châssis, dissipateur de P3, brosse motorisée | E11, E12 | 4 semaines | Étapes 3 et 4 |
| 6 | Déclenchement automatique | E13 | 1 semaine | Étape 5 |
| 7 | Validation du protocole par les encadrants, installation sur le toit | Protocole signé ; E17 (1re inspection) | 2 semaines | Autorisation du toit |
| 8 | Campagne de 12 mois, rapports mensuels, publication des données | E14, E15, E16 | 12 mois | Étape 7 |

Jalons : prototype intérieur complet (fin de l'étape 6, ≈ 4 mois estimés après réception du matériel) ;
début de la campagne ; bilan à 6 mois ; bilan final et publication à 12 mois.

## 12. Essais

Fiches détaillées : [`docs/essais.md`](docs/essais.md).

| N° | Essai | Résultat attendu | Statut |
|---|---|---|---|
| E0 | Compilation du programme d'origine | Compile sans erreur | **Réussi** le 19/12/2026 (81 % de la flash, 19 % de la RAM) |
| E1 | Tests des calculs | « Tous les tests passent. » | **Réussi** le 28/12/2026, exécutés en C++ sur les serveurs de GitHub |
| E2 | Mode simulation sur carte | Page et courbe simulée | À faire |
| E3 | Étalonnage INA219 | ≤ 1 % | À faire |
| E4 | Sondes DS18B20 | ≤ 1 °C | À faire |
| E5 | Un panneau, une journée | Courbe en cloche, énergie cohérente | À faire |
| E6 | Intercalibration 7 jours | Facteurs stables à ± 0,5 % | À faire |
| E7 | Isc par MOSFET | ± 2 % | À faire |
| E8 | Cellule de référence | ± 5 % (si pyranomètre) | À faire |
| E9 | Carte SD et coupures | 72 h sans perte | À faire |
| E10 | Autonomie | Batterie > 20 % sur 7 jours | À faire |
| E11 | Brosse à vide | 20 allers-retours, arrêt sur blocage ≤ 25 s | À faire |
| E12 | Efficacité de la brosse | ≥ 80 % du nettoyage manuel | À faire |
| E13 | Déclenchement automatique | Conforme aux règles | À faire |
| E14 | Refroidissement passif | Gain mesuré | À faire |
| E15 | Technologies | Wh/Wc sur 30 jours | À faire |
| E16 | Campagne 12 mois | ≥ 95 % de jours complets | À faire |
| E17 | Tenue sur le toit | Inspections sans défaut | À faire |

Le protocole de mesure (E6 à E16) est **écrit avant les essais** et sera relu par les encadrants.

## 13. Sécurité

Risque global : **modéré** (très basse tension, mais travail sur un toit, pièces chaudes et pièces en
mouvement). Aucun essai sur le toit sans l'accord et l'encadrement prévus (Dr Fathi Farah Fadoul,
Mme Hamda Abdi Atteyeh) et sans l'autorisation de l'université.

| Risque | Protection prévue | Règle pendant les essais |
|---|---|---|
| **Chute depuis le toit** | Accès autorisé uniquement, jamais seul (au moins 2 personnes), banc installé loin du bord ou derrière un garde-corps | Pas de montée sur le toit par vent fort ou sans accord des encadrants |
| **Chute ou envol du banc** (vent ≈ 345 N en rafale) | Lest ≈ 100 kg (estimation) ou fixation approuvée ; inspection mensuelle (E17) | Vérifier le lest après chaque tempête de sable |
| **Brûlures** : résistances de charge et dissipateur (≈ 70 °C et plus), panneaux à ≈ 70 °C, boîtier au soleil | Dissipateur sous grille de protection, à l'ombre, loin de tout ce qui brûle | Ne pas toucher pendant le fonctionnement ; gants ; travailler tôt le matin |
| **Panneau qui produit dès qu'il est éclairé** | — | Câbler les panneaux **face contre le sol ou couverts** ; respecter + / − ; découvrir à la fin |
| **Court-circuit de la batterie** (LiFePO4 : courants très élevés possibles) | Fusibles au plus près de la batterie, BMS intégré, bornes protégées | Retirer le fusible général avant toute intervention dans le boîtier |
| **Batterie et chaleur** | LiFePO4 (pas de LiPo, pas de plomb ouvert), boîtier blanc à l'ombre ; mode économie si trop chaud | Ne pas charger au-dessus de ≈ 45 °C (fiche de la batterie) |
| **Pincement par la brosse** (moteur, courroie) | Interrupteur d'arrêt d'urgence qui coupe le 12 V du moteur ; arrêt sur fin de course ou délai de 25 s ; capot sur le moteur et la poulie | Couper l'arrêt d'urgence avant de toucher au chariot |
| **Rayures du verre** (perte permanente) | Brosse souple, à sec, faible appui | Contrôler l'état du verre de P1 chaque mois |
| **Accès au tableau de bord** par d'autres personnes du réseau | Mots de passe obligatoires (refus de compiler sinon), Digest, commandes protégées, pas d'OTA (voir `securite.h`) | Mots de passe différents pour chaque boîtier, jamais publiés ; réseau invité si possible |

Tout reste en très basse tension continue (≤ 23 V) : **pas de 220 V** sur le banc (sauf l'option bloc
secteur, branché dans une prise protégée par un disjoncteur différentiel).

## 14. Coût, énergie et impact

- **Coût de fabrication estimé :** ≈ 510 $ ≈ 90 600 FDJ (≈ 590 $ ≈ 104 000 FDJ avec marge). Réel : **À compléter**.
- **Coût d'utilisation :** le banc s'alimente lui-même (≈ 17 à 24 Wh/jour, ≈ 9 kWh/an fournis par son
  panneau) : **0 FDJ d'électricité**. Si on le branchait au secteur : 9 kWh × 50 FDJ ≈ 450 FDJ/an (estimation).
- **Énergie produite par les panneaux étudiés :** ≈ 0,3 kWh/jour pour les 4 (estimation), dissipée en
  chaleur dans les résistances (version 1-2). Une version 3 pourrait l'utiliser (batterie, éclairage).
- **Service rendu :** des données mesurées à Djibouti, publiques, pour :
  - les **installateurs** : perte réelle à prévoir, intervalle de nettoyage (exemple d'un toit de 3 kWc :
    T* ≈ 32 jours avec les hypothèses de `docs/calculs.md` ; chaque point d'encrassement mesuré change ce résultat) ;
  - les **décideurs** : production réelle à attendre des centrales solaires ;
  - les **particuliers** : faut-il nettoyer, refroidir, choisir mono ou poly ?
- **À grande échelle (illustration, estimation) :** pour 10 MWc de panneaux à Djibouti produisant
  ≈ 44 000 kWh/jour, éviter 3 % de perte moyenne due à la poussière représente ≈ 1 300 kWh/jour, soit
  ≈ 66 000 FDJ/jour (à 50 FDJ/kWh) ou ≈ 24 millions de FDJ par an. Ce chiffre n'est qu'un ordre de grandeur :
  le banc doit mesurer la vraie perte.

## 15. Entretien et durabilité

| Contrainte | Mesure prise | Entretien |
|---|---|---|
| Chaleur | Boîtier blanc à l'ombre, PETG, LiFePO4, carte SD « endurance », composants électroniques prévus jusqu'à 85 °C | Relever la température du boîtier (journal) |
| Poussière | Boîtier IP65, presse-étoupes par le dessous, membrane respirante, fins de course IP67 | Nettoyer la cellule de référence **chaque semaine** ; dépoussiérer les rails chaque mois |
| Air salin | Visserie inox A4, câbles UV, cartes vernies (vernis de tropicalisation) si possible | Inspecter la corrosion chaque mois (E17) |
| Soleil (UV) | Câbles et colliers résistants aux UV ; capot sur le moteur | Remplacer les colliers abîmés |
| Pièces d'usure | Brosse (rechange prévue), courroie, roues en V, pile CR2032 de l'horloge | Contrôle mensuel ; brosse à changer si les poils s'écrasent |
| Données | Carte SD, copie mensuelle sur ordinateur | Copier les CSV chaque mois, vérifier qu'aucun jour ne manque |
| Dérive des capteurs | Intercalibration au départ | Refaire une intercalibration courte (tous propres, 2 jours) tous les 3 mois |

## 16. Résultats et conclusion

**À compléter** : aucun essai n'a encore été fait avec du matériel.

- Ce qui existe : le programme d'un panneau (repris, compilation : voir E0), la conception complète du banc
  (ce dossier), le protocole de mesure (fiches E0 à E17).
- Ce qui sera comparé : les estimations de `docs/calculs.md` (perte due à la chaleur ≈ 13 à 19 % à midi,
  gain du refroidissement ≈ 1 à 3 %, encrassement 0,1 à 1 %/jour) aux mesures de la campagne.
- Améliorations prévues : charge électronique MPPT ou traceur de courbe I-V (version 3) ; INA226 pour de
  plus gros panneaux ; envoi des données sur internet ; panneau couche mince ; pyranomètre.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| Avant 2026-12 | Programme `suivi-solaire` (un panneau) écrit et publié dans le dépôt `Engineering-Project` |
| 19/12/2026 | Dossier U-09 créé : reprise du programme et des tests, conception complète du banc (4 panneaux, Isc, brosse, alimentation autonome), nomenclature, calculs, plan de réalisation et fiches d'essais ; essai E0 de compilation |
| 19/12/2026 (2e relecture) | Code re-comparé au dépôt d'origine (identique hormis 2 adaptations) ; calculs refaits : autonomie avec 10 Ah corrigée (≈ 4,3 jours), budget avec marge arrondi à ≈ 104 000 FDJ ; notes sur les broches GPIO5/GPIO14 ; expériences du README d'origine ajoutées ; nouvelle compilation non terminée (voir E0) |
| 28/12/2026 | Programme du banc complet écrit (`firmware/suivi-banc/`) : Isc, bilan du jour, brosse, carte SD, page. Compilation ESP32 (carte 4.0.0, Minimal SPIFFS) réussie sur les serveurs de GitHub : vrai banc 1 142 778 octets (58 %), simulation 1 143 470 octets (58 %). Tests réussis. Jamais essayé sur une carte |
| À compléter | Validation du projet par les encadrants, autorisation du toit, commande du matériel |

## 18. Références et licences

- **Programme repris :** dépôt GitHub public `hamdiahmedmoussa/Engineering-Project`, branche
  `claude/projets-ingenierie`, dossiers `suivi-solaire/` et `commun/` (fichier `SECURITE.md` pour le modèle
  de menace des boîtiers Wi-Fi). Licence du dépôt d'origine : **aucun fichier de licence** trouvé par
  l'API GitHub le 19/12/2026 (sans licence, le code reste « tous droits réservés » par défaut) : demander
  l'accord écrit de l'auteur du dépôt et une licence libre (**À compléter**).
- **Bibliothèques Arduino :** Adafruit INA219 et Adafruit BusIO (licence BSD), OneWire (licence de type MIT),
  DallasTemperature (LGPL 2.1), cœur ESP32 d'Espressif (LGPL 2.1 / Apache 2.0). À vérifier dans chaque bibliothèque.
- **Fiches techniques :** Texas Instruments INA219 ; Analog Devices (Maxim) DS18B20 et DS3231 ; Bosch BME280 ;
  Texas Instruments DRV8871 ; Infineon IRLZ44N ; fiches des panneaux achetés (**À compléter**).
- **Normes et méthodes :** IEC 61724-1 (surveillance des performances photovoltaïques, mesure de
  l'encrassement « soiling ratio ») ; modèle NOCT de la température des cellules.
- **Contexte Djibouti :** Africa Energy Portal (prix du kWh, 2022) ; Trésor français, fiche Djibouti
  (importations d'électricité) ; Global Solar Atlas / PVGIS (ensoleillement, à consulter pour le site exact).
- **Données produites par le banc :** prévues sous licence ouverte **CC BY 4.0** (à confirmer avec les
  encadrants et le coordinateur), publiées au format CSV avec une description des colonnes.
