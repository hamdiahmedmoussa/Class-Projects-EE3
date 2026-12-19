# E-07 · Le volant d'inertie

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (projets d'exploration scientifique).

> **Question posée :** peut-on stocker de l'électricité dans un mouvement de rotation ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important :** ce projet fait tourner un disque d'acier de ≈ 5 kg à 3 000 tr/min (bord du disque à
> ≈ 31 m/s, énergie ≈ 1,2 kJ). **Aucun essai en rotation sans carter de protection fermé et sans la
> présence d'un encadrant** (rubrique 13). La vitesse est limitée par le logiciel **et** par la tension
> d'alimentation.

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
| Code | **E-07** |
| Titre | Le volant d'inertie |
| Catégorie | II : projets d'exploration scientifique |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Bonne** : mécanique simple à réaliser |
| Points de vigilance (dossier) | **Carter de protection** et **vitesse maximale limitée** |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 500 USD ≈ 88 900 FDJ ; ≈ 575 USD ≈ 102 200 FDJ avec 15 % d'imprévus, **frais de port et de douane non compris** (rubrique 7) |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Électronique et programme sur table, moteur seul **sans disque** | À faire |
| 2 | Disque usiné et équilibré, banc assemblé, rotation lente (≤ 1 500 tr/min) sous carter | À faire |
| 3 | Montée à 3 000 tr/min, arrêts d'urgence, mesure des pertes (courbe de ralentissement) | À faire |
| 4 | Coupure simulée : maintien d'une charge de 5 W et 10 W, temps de réponse | À faire |
| 5 | Comparaison avec une batterie sur le même banc, rapport chiffré, démonstration | À faire |

## 2. Problème et contexte

### Ce que le projet cherche à montrer

On stocke d'habitude l'électricité dans une **batterie**, c'est-à-dire sous forme **chimique**. Un volant
d'inertie la stocke sous forme **mécanique** : l'énergie est dans le mouvement d'un disque lourd qui
tourne vite, `E = ½ J ω²`. Le projet transforme cette formule du cours de mécanique en une démonstration
**mesurée** : on « charge » le disque avec un moteur, on coupe le courant, et le même moteur, devenu
**générateur**, maintient l'alimentation d'une lampe pendant la coupure.

Pour qui : les étudiants (cours de mécanique, de machines électriques et d'électronique de puissance),
les journées portes ouvertes, et toute personne qui se demande comment stocker l'énergie sans batterie.

### Pourquoi à Djibouti

- C'est un projet **pédagogique** (catégorie II), mais il touche un vrai problème du pays : le
  **stockage** de l'énergie. Le dossier de présentation rappelle que l'électricité est chère (≈ 28 cents
  de dollar le kWh en 2022, source Africa Energy Portal, contre ≈ 5 cents en Éthiopie), que le pays
  dépend de l'électricité importée et qu'il faut « stocker sans dépendre de batteries qui souffrent de la
  chaleur ».
- Une batterie au lithium ou au plomb vieillit beaucoup plus vite quand il fait chaud (règle courante :
  durée de vie divisée par ≈ 2 pour chaque dizaine de degrés au-dessus de 25 °C ; ordre de grandeur, à
  vérifier sur la fiche du fabricant). Un volant d'inertie ne contient aucun produit chimique : il
  supporte des centaines de milliers de cycles et la chaleur ne l'use presque pas.
- Les volants d'inertie servent déjà à **passer les coupures brèves** (onduleurs de centres de données,
  hôpitaux) et à **stabiliser des réseaux** qui reçoivent de l'éolien ou du solaire, comme le parc du
  Ghoubet (60 MW, 2023). Le projet montre aussi leurs limites : peu d'énergie pour leur masse et des pertes
  qui vident le volant en quelques minutes à quelques heures.
- Le climat compte dans la conception : chaleur (pièces imprimées en **PETG**, pas en PLA ; graisse des
  roulements), **poussière** (carter fermé, roulements protégés) et **air salin** (acier peint ou huilé,
  visserie zinguée ou inox, bornes de batterie).

### Ce qui existe déjà

| Existant | Principe | Ce qu'on en retient |
|---|---|---|
| Onduleurs à volant d'inertie (par exemple les UPS « flywheel » de centres de données) | Volant en acier à 7 000-8 000 tr/min, sous vide partiel, palier magnétique ; maintient la charge ≈ 15-30 s le temps qu'un groupe électrogène démarre | Même usage que notre démonstration : **couvrir une coupure brève** |
| Volants de régulation de réseau (Beacon Power, États-Unis) | Rotors en composite à ≈ 16 000 tr/min sous vide | Montrent que le vide et les paliers magnétiques sont la clé pour réduire les pertes |
| KERS en Formule 1 (2009) et bus hybrides | Volant qui récupère l'énergie au freinage | Restitution très rapide (forte puissance), peu d'énergie |
| Volant d'un moteur thermique, tour de potier | Volant qui lisse la rotation | Le principe le plus ancien ; même formule `E = ½ J ω²` |
| Projets d'étudiants (« flywheel energy storage » sur les sites de partage) | Disque sur moteur de perceuse ou brushless | Rarement mesurés ; notre apport est la **mesure** et la **comparaison avec une batterie sur le même banc** |

**Apport du projet :** un banc sûr (carter en acier, frein électrique, vitesse limitée) qui mesure
l'énergie stockée, la courbe de ralentissement (pertes), la durée de maintien d'une charge pendant une
coupure et le temps de réponse, puis compare ces trois grandeurs avec celles d'une petite batterie
branchée au même endroit.

## 3. Objectif et cahier des charges

**Objectif :** stocker ≈ 1,2 kJ dans un disque d'acier tournant à 3 000 tr/min et maintenir sans
interruption une alimentation de 12 V pendant une coupure simulée, puis comparer sur le même banc le volant
et une batterie (énergie stockée, pertes par heure, temps de réponse).

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| V1 | Énergie stockée à la vitesse de service | ≈ 1,2 kJ (0,34 Wh) à 3 000 tr/min (calcul) ; mesure à ± 20 % du calcul | E0, E6 |
| V2 | Vitesse de service | **≤ 3 000 tr/min** (limite logicielle, arrêt à 3 150) ; vitesse maximale physique ≈ 4 560 tr/min (fixée par la tension 24 V) | E1, E4 |
| V3 | Maintien d'une charge utile de **5 W** pendant une coupure | ≥ 45 s (estimation ≈ 57 s) avec le 12 V ≥ 11,4 V | E7 |
| V4 | Maintien d'une charge utile de **10 W** | ≥ 30 s (estimation ≈ 40 s) | E7 |
| V5 | Temps de réponse à la coupure | Aucune interruption du 12 V : creux < 0,6 V (5 %), retour stable en < 10 ms (oscilloscope) | E7 |
| V6 | Pertes (ralentissement sans charge) | Courbe mesurée de 3 000 tr/min à l'arrêt ; perte de vitesse et d'énergie exprimée en % par minute et par heure (estimation : moitié de l'énergie perdue en ≈ 100 s, arrêt en ≈ 6 min) | E5 |
| V7 | Temps de charge 0 → 3 000 tr/min | ≤ 2 min, courant d'alimentation ≤ 5 A | E4 |
| V8 | Rendement aller-retour (énergie rendue à la charge / énergie prise au réseau) | Mesuré ; estimation ≈ 20 % (15 à 25 %) | E6, E7 |
| V9 | Équilibrage du disque | Balourd résiduel ≤ 1 g à 90 mm du centre (qualité G6.3) | E2 |
| V10 | Vibrations | Amplitude mesurée à chaque palier de vitesse ; seuil d'arrêt automatique fixé en E3 | E3, E4 |
| V11 | Températures | Roulements < 60 °C, moteur < 70 °C, résistance de freinage < 120 °C | E4 |
| V12 | Arrêts de sécurité | Commande moteur coupée en < 100 ms ; frein électrique : 3 000 → 300 tr/min en ≤ 90 s (estimation ≈ 62 s) | E4 |
| V13 | Comparaison batterie | Les 3 grandeurs (énergie, pertes par heure, temps de réponse) mesurées avec la même charge et le même convertisseur | E8 |

**Contraintes :**

- Budget : à compléter (le dossier indique une marge suffisante pour au moins onze projets).
- Taille et masse : banc ≈ 350 × 350 × 300 mm, ≈ 30 kg (deux personnes pour le porter).
- Climat : chaleur, poussière, sel (rubrique 15).
- Sécurité : carter en acier fermé, vitesse limitée, encadrant présent (rubrique 13).
- Délai : à compléter.

## 4. Principe de fonctionnement

### En une image

```
   « réseau » 24 V ──►  moteur  ──►  disque qui tourne  ──►  (coupure !)  ──►  générateur ──► lampe 12 V
     (électricité)     (charge)     (énergie cinétique)                       (décharge)    (maintenue)
```

### Étape par étape

1. **Charge :** l'alimentation 24 V (qui joue le rôle du réseau) fait tourner le moteur brushless, qui
   accélère le disque jusqu'à 3 000 tr/min. L'énergie électrique devient de l'énergie cinétique.
2. **Attente :** le moteur fournit juste ce qu'il faut pour compenser les frottements (roulements, air,
   pertes du moteur) : ≈ 7,5 W de pertes, soit ≈ 9,4 W pris au réseau (estimation).
3. **Coupure :** l'alimentation disparaît. Le disque continue de tourner tout seul et entraîne le moteur.
   Un moteur à aimants permanents qui tourne produit une tension (force électromotrice) proportionnelle
   à sa vitesse : il devient **générateur** sans aucune commutation.
4. **Restitution :** cette tension est redressée (pont de diodes) puis remise à 12 V fixe par un
   convertisseur abaisseur-élévateur (buck-boost), car elle baisse quand le disque ralentit. La lampe
   reste allumée.
5. **Fin :** quand la vitesse tombe vers ≈ 1 520 tr/min, la tension du bus devient trop faible pour le
   convertisseur (≈ 6 V) : la lampe s'éteint. Il reste ≈ 26 % de l'énergie (≈ 310 J) dans le disque, qui s'arrête
   ensuite par frottement ou par le frein électrique.

### Les formules utiles

- **Moment d'inertie** d'un disque plein de masse `m` et de rayon `R` : `J = ½ m R²`.
- **Énergie cinétique** : `E = ½ J ω²`, avec `ω = 2π n / 60` (n en tr/min, ω en rad/s).
  L'énergie croît comme le **carré** de la vitesse : à mi-vitesse, il ne reste qu'un quart de l'énergie.
- **Énergie récupérable** entre `ω_max` et `ω_min` : `ΔE = ½ J (ω_max² − ω_min²)`.
- **Moteur à aimants** : force électromotrice `e = K_e ω`, couple `C = K_t I`, avec
  `K_e = K_t = 60 / (2π × KV)` (KV en tr/min par volt). Pour le moteur choisi (190 KV) :
  `K_e ≈ 0,050 V·s/rad`, soit ≈ 15,8 V à 3 000 tr/min.
- **Ralentissement :** `J dω/dt = − C_pertes(ω) − C_charge(ω)`. Sans charge, la pente de la courbe de
  vitesse donne directement le couple de pertes : `C_pertes = − J dω/dt`, et la puissance perdue
  `P = C_pertes × ω`.
- **Force centrifuge et contrainte.** Pour un anneau mince (le cas le plus simple) : `σ = ρ ω² r²` = `ρ v²`.
  Pour un disque plein : `σ_centre = (3 + ν)/8 × ρ ω² R²` ; avec un alésage central, la contrainte au bord du
  trou est environ deux fois plus forte (`≈ (3 + ν)/4 × ρ ω² R²`). La contrainte ne dépend **pas de la masse**,
  seulement de la vitesse du bord `v = ω R` et du matériau.
- **Vitesse d'éclatement** : vitesse du bord pour laquelle la contrainte atteint la limite du matériau.
  Pour un disque percé : `v = √(4 Re / ((3 + ν) ρ))` (début de déformation permanente, `Re`) ; la rupture
  (`Rm`) vient un peu plus haut.
- **Énergie par unité de masse** : `E/m = K σ/ρ` (`K` ≈ 0,6 pour un disque plat) : c'est la résistance
  du matériau, pas sa masse, qui limite l'énergie qu'on peut stocker.

### Schéma bloc

```
 Prise 230 V ─► Alimentation 24 V ─► S1 « réseau » ─► D1 ─►┬─ BUS 24 V (2 × 2 200 µF)
 (multiprise                                              │      │                    │
  à interrupteur)                     INA226 (V, I, Wh) ──┘      │                    ▼
                                                                 ▼            Convertisseur buck-boost
                                                    Contrôleur BLDC ZS-X11H      LTC3780 → 12 V
                                                     │  ▲ (PWM, EN)               │
                                                     ▼  │                         ▼  INA219
                                    Moteur brushless 190 KV ◄─ ESP32 ◄─ capteurs  Charge 12 V : lampe 5 W
                                     (capteurs Hall)              (vitesse,       ou résistance 10 W
                                          │                        vibrations,    + auxiliaires
                                   accouplement                    températures)
                                          │
                                   Disque acier Ø 200 × 20 mm (dans le carter)

 Mode générateur : phases du moteur ─► pont redresseur triphasé ─► nœud G ─► D2 ─► BUS
 Frein : relais K1 (repos = fermé) + résistance 2,2 Ω 100 W sur le nœud G
 Comparaison : batterie 4S Li-ion ─► fusible ─► S3 ─► D3 ─► BUS
```

## 5. Choix de conception

| Question | Options étudiées | Critères | Option retenue et pourquoi |
|---|---|---|---|
| Matériau du disque | Acier S235, fonte (disque de musculation, disque de frein), aluminium, PETG imprimé, béton | Résistance connue, densité, coût, usinabilité, sécurité | **Acier S235 (ou S275) découpé puis tourné** : résistance connue (≥ 235 MPa), dense (7 850 kg/m³), facile à usiner localement. La fonte est fragile et de qualité inconnue ; le plastique trop léger et il ramollit à la chaleur |
| Dimensions | Ø 150 × 20, **Ø 200 × 20**, Ø 300 × 20 mm | Énergie, masse, encombrement du carter | **Ø 200 × 20 mm, ≈ 4,9 kg** : ≈ 1,2 kJ à 3 000 tr/min, contrainte ≈ 6 MPa (marge ≈ 37), carter compact. Ø 300 mm donnerait 6,2 kJ mais 11 kg et un carter bien plus lourd : amélioration future |
| Vitesse de service | 1 500, **3 000**, 6 000 tr/min | Énergie, sécurité, roulements, tension du moteur | **3 000 tr/min** : énergie suffisante pour une démonstration de ≈ 1 min, vitesse de bord ≈ 31 m/s, roulements standard. On commence à 1 500 |
| Axe | Horizontal (paliers à semelle), **vertical** | Carter simple, sécurité si le disque se libère | **Vertical** : le carter est un simple anneau d'acier serré entre deux plaques ; un disque qui se libérerait resterait à plat dans l'anneau |
| Roulements | Roulements 6204 dans des logements usinés, **paliers à bride UCF204** | Simplicité, alignement, prix | **2 paliers UCF204** (Ø 20 mm) : se fixent avec 4 vis, rotule d'alignement intégrée, ≈ 7 USD pièce, vitesse limite ≈ 5 000 tr/min (graisse) |
| Machine électrique | Moteur à courant continu à balais (type MY1016 24 V 250 W), **moteur brushless à capteurs Hall** | Pertes à vide, réversibilité, prix | **Brushless 6354, 190 KV, à capteurs Hall** : pas de balais, donc moins de pertes à vide et pas d'usure. Le MY1016 a été écarté : ≈ 30 W perdus à vide (estimation, courant à vide ≈ 1,5 A), qui videraient le volant en ≈ 40 s |
| Contrôleur | Contrôleur de drone (ESC sans capteur), VESC, **ZS-X11H** | Démarrage d'une forte inertie, prix, simplicité | **ZS-X11H** (6-60 V, ≈ 400 W, entrées Hall) : démarre sans à-coup grâce aux capteurs Hall, se commande par PWM, ≈ 12 USD. Un ESC de drone décroche avec un disque lourd ; le VESC (≈ 80-100 USD) reste l'amélioration possible |
| Mode générateur | Freinage régénératif commandé, **redressement passif** | Simplicité, temps de réponse, sûreté | **Pont redresseur triphasé passif** : aucune commutation, donc aucune attente ; la tension apparaît d'elle-même dès que le bus descend sous la force électromotrice |
| Remise à 12 V | Régulateur linéaire, abaisseur seul, **abaisseur-élévateur** | Plage de tension d'entrée | **LTC3780** (entrée ≈ 5-32 V, sortie 12 V, ≈ 80 W) : accepte 24 V en marche normale et descend jusqu'à ≈ 6 V en fin de décharge |
| Architecture d'alimentation | Basculement par relais quand la coupure est détectée, **charge toujours alimentée par le convertisseur** (« en ligne ») | Temps de réponse | **En ligne** : la charge 12 V est toujours alimentée par le convertisseur, qui prend son énergie sur le bus. À la coupure, seule la source du bus change : pas de relais à attendre |
| Freinage | Frein mécanique, court-circuit des phases, **résistance de freinage** | Sûreté, chaleur dans le moteur | **Résistance 2,2 Ω 100 W** branchée par un relais **fermé au repos** : si le courant de commande disparaît (bouton d'arrêt, programme planté), le frein agit tout seul. Le court-circuit des phases ferait chauffer le moteur |
| Batterie de comparaison | Plomb 12 V, **Li-ion 4S (4 × 18650)**, supercondensateurs | Tension compatible avec le bus, sécurité, prix | **4S 18650 avec BMS** (12-16,8 V) : se branche sur le même bus par une diode. Les supercondensateurs sont une extension possible |
| Mesure de vitesse | Capteurs Hall du moteur, **capteur optique TCRT5000**, tachymètre laser | Simplicité, fiabilité | **TCRT5000** sur une marque blanche (repère sur fond noir mat), vérifié au **tachymètre laser** ; les signaux Hall du moteur servent de secours |

**Écarté (pour ne pas reposer la question) :**

- **Disque de musculation en fonte, disque de frein de voiture** : fonte fragile, défauts internes
  invisibles, équilibrage inconnu ; un éclat de fonte à 30 m/s est très dangereux.
- **Disque imprimé en PLA ou PETG**, même lesté : trop léger, résistance faible, fluage à la chaleur.
- **Enceinte sous vide** : réduirait les pertes dans l'air (≈ 1,6 W sur ≈ 7,5 W estimés), mais demande
  une pompe, des joints tournants et un carter étanche : amélioration future.
- **Vitesse > 4 000 tr/min** : roulements, équilibrage et carter plus exigeants, pour un projet de démonstration.
- **Raccordement au vrai réseau 230 V** (onduleur) : hors sujet et dangereux ; la coupure est simulée côté 24 V.

## 6. Dimensionnement et calculs

Détail complet, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Résumé :

| Grandeur | Valeur estimée |
|---|---|
| Disque | Acier, ρ = 7 850 kg/m³, Ø 200 × 20 mm, m ≈ 4,93 kg |
| Moment d'inertie `J = ½ m R²` | ≈ 0,0247 kg·m² (+ ≈ 1 % pour l'arbre, les bagues et l'accouplement) |
| Vitesse de service | 3 000 tr/min, ω ≈ 314 rad/s, bord du disque à ≈ 31 m/s |
| Énergie stockée | ≈ **1 217 J ≈ 0,34 Wh** |
| Énergie récupérable de 3 000 à 1 520 tr/min | ≈ 74 % ≈ 905 J (avant pertes) |
| Contrainte maximale (bord de l'alésage) | ≈ 6,4 MPa à 3 000 tr/min ; ≈ 15 MPa à 4 560 tr/min ; limite élastique ≥ 235 MPa : **marge ≥ 16** (≈ 37 en service). Anneau mince de même rayon (`ρ ω² R²`, cas défavorable) : ≈ 7,7 MPa à 3 000 tr/min |
| Vitesse d'éclatement (début de déformation permanente) | ≈ 190 m/s ≈ **18 200 tr/min** (rupture, `Rm` ≥ 360 MPa : ≈ 22 500 tr/min), soit ≈ 6 fois la vitesse de service et ≈ 4 fois le maximum physique ; énergie stockée à cette vitesse ≈ 45 kJ. Valeurs idéales : sans défaut, sans entaille de clavette |
| Vitesse maximale physique | ≈ 24 V × 190 KV ≈ **4 560 tr/min** à vide (≈ 2,8 kJ) : le carter est prévu pour ce cas (tenue **non démontrée**, § 11 de `docs/calculs.md`) |
| Couple de pertes estimé à 3 000 tr/min | ≈ 0,024 N·m (roulements ≈ 0,006 ; pertes fer du moteur ≈ 0,013 ; air ≈ 0,005) → **≈ 7,5 W** |
| Ralentissement sans charge (estimation) | moitié de l'énergie perdue en ≈ 100 s, arrêt en ≈ 6 min : la perte « par heure » est de 100 % |
| Charge utile 5 W (+ ≈ 2,5 W d'auxiliaires) | maintien ≈ **57 s** |
| Charge utile 10 W (+ ≈ 2,5 W) | maintien ≈ **40 s** |
| Courant d'accélération (0 → 3 000 tr/min en 90 s) | ≈ 2,2 A côté moteur ; puissance prise au réseau ≈ 21 W en moyenne, ≈ 45 W en fin de charge ; énergie prise ≈ 1,9 kJ ≈ 0,53 Wh |
| Frein 2,2 Ω | courant initial ≈ 6,4 A, puissance initiale ≈ 92 W, 3 000 → 300 tr/min en ≈ 62 s (arrêt en ≈ 100 s) ; énergie absorbée ≤ 2,8 kJ (échauffement ≈ + 30 °C) |
| Arbre Ø 20 mm, entraxe 120 mm | flèche ≈ 1 µm, vitesse critique ≈ 20 000 tr/min (≫ 3 000) |
| Équilibrage | Qualité G6.3 : balourd admissible ≈ 99 g·mm, soit **≈ 1,1 g à 90 mm** ; force correspondante ≈ 9 N à 3 000 tr/min |

**Bilan d'énergie d'une décharge à 5 W utiles (estimation) :** sur 1 217 J stockés, ≈ 280 J (5 W × 57 s)
arrivent à la lampe, ≈ 145 J aux auxiliaires, ≈ 160 J sont perdus dans les diodes (≈ 100 J) et le
convertisseur (≈ 60 J), ≈ 315 J dans les frottements, et ≈ 310 J restent dans le disque à la fin. C'est le cœur de la conclusion
scientifique attendue : **un petit volant restitue vite, mais perd beaucoup**.

## 7. Matériel (nomenclature)

Nomenclature complète, caractéristiques et matériel refusé : [`docs/materiel.md`](docs/materiel.md).
Prix = **estimations** de vente en ligne, en dollars US, hors port et douane ; fournisseurs à Djibouti :
à compléter. Rien n'est commandé : tout est « À commander », sauf ce que le fablab prêtera (à compléter).

| Groupe | Contenu principal | Prix estimé |
|---|---|---|
| Électronique et puissance | ESP32, moteur brushless 6354 190 KV à capteurs Hall, contrôleur ZS-X11H, alimentation Mean Well LRS-150-24, convertisseur LTC3780, pont redresseur triphasé, 3 diodes Schottky MBR3045, relais de frein, résistance 2,2 Ω 100 W, INA226, INA219, TCRT5000, 3 × DS18B20, MPU-6050, bouton d'arrêt d'urgence, interrupteurs, fusibles, charges | ≈ 240 USD |
| Batterie de comparaison | 4 cellules 18650 de marque, BMS 4S, chargeur 16,8 V, support, sac ignifugé | ≈ 50 USD |
| Mécanique | Disque acier usiné, arbre Ø 20 mm, clavette, bagues d'arrêt, 2 paliers UCF204, accouplement à mâchoires 8 × 20 mm, plaques d'acier 10 et 8 mm, anneau en tube Ø 273 × 6,3 mm, tiges M12, pieds antivibratoires, hublot polycarbonate, visserie, lunettes | ≈ 210 USD |
| **Total** | | **≈ 500 USD ≈ 88 900 FDJ** ; ≈ 575 USD ≈ 102 200 FDJ avec 15 % d'imprévus |
| Outillage (à emprunter si possible) | Tachymètre laser, oscilloscope, multimètre, pince ampèremétrique DC, comparateur à cadran, tour (atelier), perceuse à colonne, poste à souder (option) | ≈ 65 USD si le tachymètre, la pince et le comparateur doivent être achetés |

Budget réel : **à compléter** (factures). Matériel refusé : voir [`docs/materiel.md`](docs/materiel.md#matériel-à-éviter-et-pourquoi).

## 8. Alimentation et câblage

### Sources d'énergie

| Source | Tension | Rôle |
|---|---|---|
| Alimentation Mean Well **LRS-150-24** (24 V, 6,5 A, 150 W) | 24 V | Le « réseau » : charge du volant, alimentation normale du bus |
| Volant (moteur en générateur, via le pont redresseur) | ≈ 14 V à 3 000 tr/min, puis décroissante | Source de secours pendant la coupure |
| Batterie 4S Li-ion (essai E8 seulement) | 12 à 16,8 V | Source de secours à comparer |
| Ordinateur portable **sur batterie** (USB) | 5 V | Alimente l'ESP32 et les capteurs pendant les mesures : l'enregistrement ne dépend pas de la coupure simulée |

### Chaîne de puissance (dans l'ordre)

1. Prise 230 V → multiprise à interrupteur et fusible → alimentation 24 V (dans un boîtier fermé ;
   branchement côté 230 V vérifié par l'encadrant). **Aucun câblage 230 V fait par l'équipe.**
2. 24 V → fusible F1 10 A → interrupteur **S1 « réseau »** (c'est lui qu'on ouvre pour simuler la
   coupure) → diode **D1** (MBR3045, empêche le volant de renvoyer du courant vers l'alimentation) →
   **INA226** → **BUS** (2 condensateurs de 2 200 µF 35 V).
3. BUS → interrupteur **S2 « bus moteur »** → contrôleur ZS-X11H → moteur (3 phases + 5 fils Hall).
4. Phases du moteur → **pont redresseur triphasé** → nœud **G** → diode **D2** → BUS.
5. Nœud G → relais **K1** (contact fermé au repos) → **résistance de freinage 2,2 Ω 100 W** → masse.
6. BUS → convertisseur **LTC3780** (réglé à 12,0 V) → fusible F2 3 A → **INA219** → charge 12 V
   (lampe LED 5 W, ou résistance 15 Ω 25 W ≈ 9,6 W) + bobine du relais K1.
7. Essai E8 seulement : batterie 4S → fusible F3 5 A → interrupteur **S3** → diode **D3** → BUS
   (volant arrêté et S2 ouvert).

### Protections

- **Bouton d'arrêt d'urgence** (coup de poing, 2 contacts fermés au repos) :
  contact A sur la ligne d'autorisation (EN) du ZS-X11H → le moteur n'est plus commandé ;
  contact B en série avec la bobine de K1 → la bobine retombe, **le frein agit**.
- **Frein à sécurité positive** : K1 est fermé au repos. Le frein est desserré seulement si l'ESP32 le
  commande **et** si le bouton d'arrêt n'est pas enfoncé. ESP32 débranché ou planté = frein serré.
- **D1** empêche le volant d'alimenter la sortie de l'alimentation ; **D2** empêche le bus d'alimenter la
  résistance de freinage (le frein ne charge donc jamais l'alimentation).
- **Vitesse maximale physique** : avec 24 V et 190 KV, le moteur ne peut pas dépasser ≈ 4 560 tr/min,
  même si le programme se trompe. Le disque et le carter sont vérifiés pour ce cas.
- Fusibles F1 (10 A, bus), F2 (3 A, 12 V), F3 (5 A, batterie) ; câbles 1,5 mm² pour le bus et les
  phases, 2,5 mm² pour la résistance de freinage.
- **Masse commune** : alimentation, bus, ZS-X11H, LTC3780, ESP32 et capteurs ont la même masse (point
  étoile sur le bornier du bus).
- Interrupteurs DC dimensionnés ≥ 10 A ; ne jamais ouvrir S2 quand le disque tourne vite sous charge
  (étincelle) : on ouvre S2 à l'arrêt ou en roue libre sans courant.

### Tableau des broches de l'ESP32 (prévu, à valider en E1)

| Broche | Branchée sur | Remarque |
|---|---|---|
| GPIO 21 / 22 | SDA / SCL du bus I²C | INA226 (0x40), INA219 (0x41, A0 ponté), MPU-6050 (0x68) |
| GPIO 34 | Tension de l'alimentation, **avant D1** (pont 100 kΩ / 12 kΩ) | Détection de la coupure ; 24 V → ≈ 2,6 V ; ADC1 |
| GPIO 35 | Tension du bus (pont 100 kΩ / 12 kΩ) | Mesure rapide, en plus de l'INA226 |
| GPIO 27 | Sortie numérique du TCRT5000 | Interruption sur front : 1 impulsion par tour |
| GPIO 25 | Consigne PWM vers le ZS-X11H, via un adaptateur de niveau 3,3 → 5 V | Niveau et fréquence acceptés par le module à vérifier à réception |
| GPIO 26 | Autorisation (EN) du ZS-X11H, via l'adaptateur de niveau et le **contact A** de l'arrêt d'urgence | Logique (active haute ou basse) à vérifier à réception |
| GPIO 32 | Transistor MOSFET logique IRLZ44N → bobine de K1 (diode de roue libre 1N4007) | Haut = frein desserré ; **résistance de 10 kΩ grille-masse obligatoire** (sinon grille flottante si l'ESP32 est débranché : le frein doit se serrer seul) |
| GPIO 33 | Image de l'état du bouton d'arrêt (pont diviseur sur la ligne de bobine) | Pour afficher la raison de l'arrêt |
| GPIO 4 | Bus 1-Wire des 3 DS18B20 (résistance de rappel 4,7 kΩ vers 3,3 V) | Roulement bas, roulement haut, moteur |
| GPIO 13 | DEL d'état + avertisseur sonore | Clignote quand le disque tourne |
| GPIO 14 | Entrée « signal Hall » du ZS-X11H (sortie SC), via un pont diviseur | Mesure de vitesse de secours |

**À ne jamais faire :** alimenter l'ESP32 à la fois par l'USB et par une alimentation 5 V externe ;
mettre plus de 3,3 V sur une broche de l'ESP32 ; brancher la batterie 4S quand le disque tourne.

## 9. Fabrication et mécanique

Étapes détaillées, cotes et réglages : [`docs/fabrication.md`](docs/fabrication.md).

```
          moteur 6354 (sur 3 entretoises)
              │ accouplement à mâchoires 8 × 20
   ═══════════╪═══════════  palier UCF204 haut, sur la plaque haute (acier 8 mm)
   ║ ┌────────┼────────┐ ║
   ║ │   ═════╪═════   │ ║  disque Ø 200 × 20 sur l'arbre Ø 20 (clavette + 2 bagues d'arrêt ; une 3ᵉ bague sur le palier haut porte le poids)
   ║ └────────┼────────┘ ║  anneau en tube d'acier Ø 273 × 6,3 mm, hauteur 80 mm (carter)
   ═══════════╪═══════════  plaque de base (acier 10 mm) ; palier UCF204 bas fixé dessous
              │
       pieds antivibratoires (hauteur ≥ 60 mm)        4 tiges M12 serrent les deux plaques sur l'anneau
```

| Pièce | Fabrication | Où |
|---|---|---|
| Disque Ø 200 × 20 mm | Découpe (laser, plasma ou jet d'eau) dans une tôle S235 de 20-22 mm, puis **tournage** des faces et du bord, alésage Ø 20 H7, rainure de clavette 6 mm | Atelier d'usinage (à compléter) |
| Arbre Ø 20 mm × 250 mm | Acier C45 rectifié, rainure de clavette, chanfreins | Atelier d'usinage |
| Plaques 350 × 350 mm (10 et 8 mm) | Découpe, perçage (4 trous M12, fixations des paliers, trou central Ø 30), centrage précis des deux plaques ensemble | Atelier / fablab |
| Anneau de carter | Tronçon de tube acier Ø 273 × 6,3 mm, hauteur 80 mm, faces dressées | Atelier (chute de tube) |
| Support moteur | Plaque d'aluminium 6 mm + 3 entretoises, ou pièce imprimée en **PETG** (100 % de remplissage) pour les essais lents seulement | Fablab |
| Support du TCRT5000 et passe-câbles | Impression 3D en **PETG** (le PLA ramollit à ≈ 55-60 °C, température atteinte dans un local fermé à Djibouti) | Fablab |

Ordre de montage (résumé) : contrôle du disque (cotes, pesée) → **équilibrage statique** → montage du disque
sur l'arbre → palier bas → anneau → plaque haute et palier haut → contrôle du faux-rond au comparateur →
moteur et accouplement (alignement) → capteurs → câblage → essais. Photos : `docs/photos/`.

## 10. Programme

**Aucun programme n'est encore écrit.** Il n'existe donc ni dossier `firmware/` ni test : rien n'a été
compilé, téléversé ni simulé (compilation ESP32 non vérifiée ici). Le code ne vient d'aucun dépôt existant
(pas de reprise du dépôt `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`) ; seule
l'**architecture** est reprise des projets voisins (E-02). Voici l'architecture prévue ; le code sera écrit à l'étape 1
du plan (rubrique 11), d'abord testé sur **Wokwi** (le moteur y est remplacé par une DEL dont la luminosité
suit la consigne, la vitesse par un générateur d'impulsions ou un potentiomètre, les tensions par des
potentiomètres, le relais K1 par une DEL).

### Un seul programme

| Programme | Carte | Rôle |
|---|---|---|
| `firmware/volant_banc/` (à écrire) | ESP32 du banc | Charge du volant (rampe), détection de la coupure, sécurités, frein, mesures, journal CSV |
| `logiciel/` (option) | PC | Script Python qui lit le CSV et trace les courbes (vitesse, énergie, tension 12 V) |

### Boucle principale (sans `delay()`, comme dans E-02)

- **interruption** à chaque passage de la marque : mesure de la période du tour (µs) ;
- toutes les **2 ms** : lire la tension de l'alimentation (GPIO 34) ; si elle tombe sous 20 V →
  **mode coupure** : consigne moteur à 0 en moins de 10 ms, horodatage de l'événement ;
- toutes les **10 ms** : vérifier les sécurités (survitesse, vibrations, bouton, températures, capteur de
  vitesse muet) ;
- toutes les **20 ms** : faire avancer la consigne vers la cible (rampe douce, courant limité) ;
- toutes les **100 ms** : lire INA226, INA219, MPU-6050 ; intégrer les énergies (Wh) ;
- toutes les **1 000 ms** : lire les températures ; écrire une ligne CSV (10 lignes par seconde en mode coupure).

### États du banc

`ARRET` (frein serré) → `CHARGE` (rampe vers la consigne) → `MAINTIEN` (vitesse stable) →
`COUPURE` (alimentation absente : moteur libre, le volant alimente le bus) → `ROUE_LIBRE` (essai de
ralentissement) → `FREINAGE` → `ARRET`. Tout défaut mène à `FREINAGE`, puis à `ARRET` avec réarmement
bloqué jusqu'à la commande `a`.

### Fonctions à écrire

| Fonction | Rôle |
|---|---|
| `isrTour()` | Interruption : enregistre la durée entre deux passages de la marque (filtre anti-rebond 2 ms) |
| `lireVitesse()` | Calcule les tr/min (moyenne sur 4 tours) ; 0 si aucun passage depuis 2 s |
| `energieCinetique(trMin)` | `E = ½ J ω²` avec `J` mesuré en E0 (constante `J_VOLANT`) |
| `ecrireConsigne(pourcent)` | **Seule** fonction qui parle au ZS-X11H ; borne la consigne à la limite de la phase en cours |
| `rampe()` | Fait avancer la consigne de quelques % par seconde au plus ; réduit si le courant dépasse 5 A |
| `autoriserMoteur(bool)` | Ligne EN du ZS-X11H |
| `commanderFrein(serrer)` | Bobine de K1 ; `serrer = true` coupe la bobine (sécurité positive) |
| `detecterCoupure()` | Surveille la tension avant D1 ; passe en `COUPURE` et horodate ; revient en `MAINTIEN` ou `ARRET` au retour du « réseau » selon le réglage |
| `lirePuissances()` | INA226 (bus : V, I, W, Wh pris au réseau) et INA219 (sortie 12 V : V, I, W, Wh rendus) |
| `lireVibrations()` | MPU-6050 : valeur efficace de l'accélération sur 100 ms |
| `lireTemperatures()` | DS18B20 : roulement bas, roulement haut, moteur |
| `verifierSecurite()` | Freine si : vitesse > 3 150 tr/min (ou > limite de la phase), vibrations > seuil fixé en E3, bouton d'arrêt, température > seuil, vitesse nulle alors que la consigne est > 20 % pendant 2 s, bus > 28 V |
| `arretUrgence(raison)` | Consigne 0, EN coupé, frein serré, raison affichée et écrite dans le CSV, réarmement bloqué |
| `essaiRalentissement()` | Coupe le moteur (S2 ouvert par l'opérateur), enregistre la vitesse chaque seconde jusqu'à l'arrêt |
| `traiterClavier()` | Commandes série : `a` armer, `d` démarrer la charge, `+`/`-` consigne (pas de 250 tr/min), `l` roue libre, `f` freiner, `t` tare des vibrations, `i` infos, `x` arrêt immédiat |
| `journalCSV()` | `temps_ms;etat;tr_min;E_J;V_alim;V_bus;I_bus;P_bus;Wh_bus;V_12;I_12;P_12;Wh_12;vib_g;T_roul_bas;T_roul_haut;T_moteur;raison` |

### Constantes de phase (limites de vitesse)

| Phase | Limite logicielle | Quand la lever |
|---|---|---|
| A (E1, sans disque) | 1 000 tr/min | E1 réussi |
| B (E3) | 1 500 tr/min | E3 réussi, accord de l'encadrant |
| C (E4 et suivants) | 3 000 tr/min (arrêt à 3 150) | E4 réussi |

La limite est une constante du programme, **modifiée seulement après un essai réussi** et notée dans le journal.

### Bibliothèques prévues (versions à noter au moment de l'écriture)

- Carte **esp32** (Espressif) pour l'IDE Arduino, PWM par **LEDC** intégré ;
- **INA226** (Rob Tillaart), **Adafruit INA219**, **Adafruit MPU6050**, **OneWire** + **DallasTemperature**.

Pas de mot de passe dans ce projet (pas de Wi-Fi). Si un envoi Wi-Fi est ajouté plus tard, les
identifiants iront dans un `config.h` **non publié** (ajouté au `.gitignore`).

**Compiler et téléverser :** IDE Arduino 2, carte « ESP32 Dev Module », port USB, moniteur série à
115 200 bauds. **Simuler :** Wokwi (fichier `diagram.json` à créer dans `firmware/volant_banc/`).

## 11. Plan de réalisation

Du plus simple au plus complet. **Une étape n'est terminée que si son essai passe.** Durées = estimations
pour une équipe disponible quelques heures par semaine ; dates réelles à compléter.

| Étape | Contenu | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Relecture des calculs et des règles de sécurité avec les encadrants ; choix du lieu d'essai ; commande du matériel | Validation écrite des encadrants (journal) | 1 à 2 semaines | — |
| 1 | Programme écrit et **simulé sur Wokwi** : états, rampe, détection de coupure, sécurités | **S0** | 2 semaines | — |
| 2 | Électronique sur table, **moteur seul sans disque** : commande, mesure de `K_e`, frein, arrêt d'urgence, convertisseur 12 V | **E1** | 2 semaines | ESP32, moteur, ZS-X11H, alimentation, LTC3780 |
| 3 | Disque usiné : contrôle des cotes, pesée, calcul de `J` | **E0** | 2 à 3 semaines (atelier) | Atelier d'usinage |
| 4 | **Équilibrage statique** du disque monté sur son arbre | **E2** | 1 semaine | E0 |
| 5 | Banc assemblé, carter fermé : rotation lente par paliers jusqu'à **1 500 tr/min** ; vibrations, températures, frein | **E3** | 2 semaines | E1, E2, carter |
| 6 | Montée par paliers jusqu'à **3 000 tr/min** ; temps de charge ; arrêts d'urgence à pleine vitesse | **E4** | 1 à 2 semaines | E3 + accord de l'encadrant |
| 7 | **Pertes** : courbes de ralentissement (3 fois) ; pertes du moteur seul mesurées à part | **E5** | 1 semaine | E4 |
| 8 | **Énergie stockée** et rendement : décharge dans la résistance de freinage | **E6** | 1 semaine | E4 |
| 9 | **Coupure simulée** : charge 5 W puis 10 W, durée de maintien, temps de réponse à l'oscilloscope | **E7** | 1 à 2 semaines | E4, E6 |
| 10 | **Comparaison avec la batterie** sur le même banc ; autodécharge sur 7 jours | **E8** | 2 semaines (dont 7 jours d'attente) | E7, batterie |
| 11 | Rapport chiffré, courbes, vidéo, démonstration devant les enseignants | Démonstration | 2 semaines | E7, E8 |

Jalons proposés : fin de l'étape 6 = **volant qui tourne en sécurité à 3 000 tr/min** ; fin de l'étape 9 =
**premier résultat promis** (la lampe reste allumée pendant la coupure). Dates des jalons : à compléter.

## 12. Essais

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| S0 | Simulation Wokwi du programme | Potentiomètres pour les tensions, générateur d'impulsions pour la vitesse, DEL pour le moteur et le frein | États, rampe, coupure et sécurités conformes | À faire |
| E0 | Contrôle du disque | Cotes au pied à coulisse, pesée, calcul de `J` | m ≈ 4,9 kg ± 3 %, cotes conformes, aucune fissure | À faire |
| E1 | Moteur seul, sans disque | Commande, sens, mesure de la force électromotrice à vitesse connue, frein, arrêt d'urgence, sortie 12 V | `K_e` ≈ 0,050 V·s/rad ± 15 % ; EN coupé < 100 ms ; 12 V stable | À faire |
| E2 | Équilibrage statique | Arbre sur deux règles horizontales (couteaux), repérage du point lourd, perçage de correction | Le disque reste immobile dans n'importe quelle position ; balourd ≤ 1 g à 90 mm | À faire |
| E3 | Rotation lente sous carter | Paliers de 250 tr/min jusqu'à 1 500, 2 min chacun ; vibrations, températures, frein à chaque palier | Vibrations faibles et sans résonance, roulements < 45 °C, freinage conforme | À faire |
| E4 | Montée à 3 000 tr/min et arrêts | Paliers jusqu'à 3 000 ; temps de charge ; arrêt d'urgence et frein depuis 3 000 | Charge ≤ 2 min, 3 000 → 300 tr/min en ≤ 90 s, températures sous les seuils | À faire |
| E5 | Pertes (ralentissement) | Roue libre depuis 3 000 tr/min, vitesse enregistrée chaque seconde jusqu'à l'arrêt ; pertes du moteur seul (sans disque) mesurées à part | Courbe complète ; couple et puissance de pertes calculés ; perte en %/min et %/h | À faire |
| E6 | Énergie stockée et rendement | Décharge dans la résistance de freinage avec mesure de V et I ; énergie de charge mesurée par l'INA226 | Énergie mesurée ≈ ½ J ω² ± 20 % (pertes comprises) | À faire |
| E7 | Coupure simulée | S1 ouvert à 3 000 tr/min, charge 5 W puis 10 W ; oscilloscope sur le 12 V ; durée jusqu'à 11,4 V | ≥ 45 s à 5 W, ≥ 30 s à 10 W, creux < 0,6 V | À faire |
| E8 | Comparaison batterie | Même charge, même convertisseur, batterie 4S sur le bus ; autodécharge mesurée sur 7 jours | Tableau volant / batterie : énergie, pertes par heure, temps de réponse | À faire |

Fiches détaillées à remplir : [`docs/essais.md`](docs/essais.md). **Aucun essai n'a été fait** (19/12/2026).

## 13. Sécurité

Ce projet présente un risque de **rotation rapide d'une masse lourde** : un disque de 5 kg à 31 m/s
contient ≈ 1,2 kJ (jusqu'à 2,8 kJ à la vitesse maximale physique), l'énergie d'un objet de 5 kg tombant
de ≈ 25 m. Les règles suivantes sont **obligatoires**, comme le demandent les points de vigilance du
dossier (carter de protection, vitesse maximale limitée).

### Ce qu'il faut avoir en tête (ordres de grandeur, estimations)

| Grandeur | Valeur | Ce que ça veut dire |
|---|---|---|
| Vitesse du bord à 3 000 tr/min | ≈ 31 m/s ≈ 113 km/h (≈ 48 m/s ≈ 172 km/h à 4 560 tr/min) | Un éclat de ce disque va plus vite qu'une voiture en ville |
| Énergie stockée | ≈ 1,2 kJ à 3 000 tr/min ; ≈ 2,8 kJ à 4 560 tr/min | Un objet de 5 kg tombant de ≈ 25 m (≈ 57 m au maximum physique) |
| Contrainte dans l'acier | ≈ 6,4 MPa (≈ 15 MPa au maximum) pour ≥ 235 MPa | Le disque lui-même est très loin de casser (rupture ≈ 22 500 tr/min) |
| Temps d'arrêt | ≈ 62 s avec le frein (3 000 → 300 tr/min), ≈ 6 min sans | Le danger **dure** après la coupure du moteur |
| Balourd admissible (G6.3) | ≈ 1,1 g à 90 mm → ≈ 10 N à 3 000 tr/min ; 10 g donneraient ≈ 89 N | Un disque mal équilibré fait vibrer tout le banc et fatigue les paliers |

- **Le vrai danger n'est donc pas l'éclatement du disque** (il faudrait ≈ 6 fois la vitesse de service), mais
  la **perte d'une fixation** (clavette, bague d'arrêt, vis de palier, tige M12), un **balourd** qui grandit,
  un **arbre qui plie** ou un **défaut de matière** (d'où le refus de la fonte). Si le disque se libère de
  l'arbre, son énergie ne dépasse pas l'énergie stockée (≈ 1,2 kJ) ; le carter doit l'absorber (calculs, § 11).
- **Le carter n'a pas été testé.** On suppose qu'un anneau d'acier de 6,3 mm serré entre deux plaques de
  8 et 10 mm retient ce disque, **sans l'avoir démontré** : c'est pourquoi les règles de distance, de
  position et de montée progressive en vitesse ci-dessous restent obligatoires, même avec le carter.
- **Si on ne peut pas être sûr, on ne monte pas en vitesse.** Un bruit nouveau, une vibration qui grandit,
  une odeur de chaud, un faux-rond qui a changé : arrêt immédiat (bouton), puis attendre l'arrêt complet.

### Confinement et zone de sécurité

1. **Carter fermé en permanence** pendant la rotation : anneau + 2 plaques + 4 tiges M12 serrées en croix ;
   hublot en polycarbonate **derrière** la plaque d'acier seulement pour viser le tachymètre ; capot sur
   l'accouplement. Aucune ouverture dans le plan du disque.
2. **Zone interdite** : personne dans le plan du disque (bande de ≈ 0,5 m de part et d'autre, tout autour du
   banc) ; pendant la montée en vitesse, tout le monde à ≥ 2 m, de préférence derrière un mur, une table
   lourde ou une cloison ; opérateur à l'ordinateur portable, **pas penché au-dessus** du banc.
3. **Local** : sol plan et dur, banc posé au sol ou sur une table très lourde et large (≈ 30 kg ne suffisent
   pas à retenir un banc qui « marche » : le fixer ou le caler), porte du local fermée pour que personne
   n'entre, éclairage suffisant. Le lieu doit être validé par l'encadrant (lieu : à compléter).
4. **Pas de chaleur ni de produits inflammables** près du banc ; extincteur ou seau de sable à portée.
5. **Matériaux** : acier uniquement pour le disque et le carter ; ni plastique ni fonte sur le trajet d'un
   éclat. Le polycarbonate du hublot (8 mm, 60 × 60 mm) est un point faible accepté : il est caché derrière
   la plaque haute et le trou est petit (Ø 20 mm).
6. **Frein et arrêt** : le frein se serre seul si le courant disparaît (K1 fermé au repos) ; **résistance
   10 kΩ entre grille et masse du MOSFET** pour que K1 retombe si l'ESP32 est débranché ; le bouton d'arrêt
   agit sans passer par le programme.

### Règles pendant la montée en vitesse

- Toujours monter **par paliers** (250 tr/min jusqu'à 1 500, puis 1 750, 2 000, 2 500, 3 000), 2 min par
  palier, en surveillant vibrations, bruit et températures. On ne saute pas de palier.
- **Jamais** au-delà de 3 000 tr/min (arrêt automatique à 3 150) ; le programme de phase A ou B ne doit pas
  être modifié pour « essayer un peu plus haut ».
- Une personne a la main sur le **bouton d'arrêt** pendant toute la montée.
- Ne pas laisser le banc tourner sans surveillance, ni à l'arrêt de la séance : le disque doit être arrêté
  (tachymètre à 0) et S2 ouvert avant que l'équipe parte.

### Encadrement

- **Tout essai avec le disque en rotation (E3 à E8) se fait en présence d'un encadrant**
  (Dr Fathi Farah Fadoul ou Mme Hamda Abdi Atteyeh) ou d'une personne qu'ils désignent, dans un lieu
  qu'ils ont validé (lieu : à compléter).
- Le passage à une vitesse plus haute (1 500, puis 3 000 tr/min) se fait seulement après l'essai
  précédent réussi **et** l'accord de l'encadrant, noté dans le journal.
- Chaque séance commence par la lecture de la fiche d'essai et de la liste de contrôle ci-dessous.

### Risques et protections

| Risque | Gravité | Protections |
|---|---|---|
| **Disque qui se libère de l'arbre** (clavette ou bague cassée) ou rupture du disque | Très grave | Disque en acier de résistance connue (contrainte ≈ 15 MPa au maximum physique contre ≥ 235 MPa : marge ≥ 16 sur la contrainte, soit ≈ 4 sur la vitesse) ; clavette + 2 bagues d'arrêt + frein filet ; **carter en acier fermé** (anneau 6,3 mm serré entre deux plaques de 8 et 10 mm) ; axe vertical (un disque libéré reste à plat) ; contrôle au comparateur avant chaque séance ; personne dans le **plan du disque** ; distance ≥ 2 m pendant la montée en vitesse |
| **Survitesse** | Grave | Limite logicielle par phase (1 000 / 1 500 / 3 000 tr/min) avec arrêt à + 5 % ; **limite physique** ≈ 4 560 tr/min fixée par la tension 24 V ; pas d'alimentation de plus de 24 V sur le banc |
| **Balourd, vibrations, résonance** | Grave (desserrage, rupture de l'arbre) | Équilibrage E2 avant toute rotation ; vitesse critique ≈ 20 000 tr/min ; arrêt automatique sur seuil de vibrations ; banc sur pieds antivibratoires, posé sur une table lourde ou au sol |
| Roulement qui chauffe ou se grippe | Moyen | Températures mesurées en continu, arrêt à 60 °C ; paliers neufs graissés ; vitesse limite des UCF204 (≈ 5 000 tr/min) jamais approchée |
| **Arbre et accouplement tournants** au-dessus du carter | Pincement, cheveux, vêtements | Capot en tôle ou en polycarbonate sur l'accouplement ; cheveux attachés, pas d'écharpe ni de manches amples, pas de bague |
| **Arrêt trop long** : le disque continue de tourner plusieurs minutes après la coupure | Moyen | Frein électrique à sécurité positive (K1 fermé au repos) ; **ne jamais ouvrir le carter ni toucher l'arbre avant l'arrêt complet** vérifié au tachymètre ; DEL d'état qui clignote tant que le disque tourne |
| Bouton d'arrêt d'urgence inefficace | Grave | Testé au début de chaque séance ; agit sans le programme (contacts directs sur EN et sur la bobine de K1) |
| **Électricité** (24 V, jusqu'à 6,5 A ; 230 V dans l'alimentation) | Moyen | Alimentation dans un boîtier fermé, 230 V branché par une personne qualifiée ; fusibles ; câbles dimensionnés ; pas de travail sur le câblage quand le disque tourne (le moteur produit une tension tant qu'il tourne) |
| Résistance de freinage chaude | Brûlure | Résistance à boîtier aluminium vissée sur une plaque d'aluminium, hors de portée, température mesurée en E4 |
| **Batterie Li-ion 4S** (essai E8) | Grave (incendie) | BMS 4S obligatoire ; cellules de marque connue (pas de cellules de récupération) ; charge avec le chargeur 16,8 V **dans un sac ignifugé**, sur une surface non combustible, **jamais sans surveillance**, jamais au soleil ; seau de sable à portée ; batterie débranchée en dehors de l'essai |
| Banc lourd (≈ 30 kg) | Dos, pieds | Porté à deux ; chaussures fermées |

### Liste de contrôle avant chaque essai en rotation

1. Encadrant présent, lunettes de protection portées par tous, personne dans le plan du disque.
2. Carter fermé : 4 tiges M12 serrées, plaque haute en place, capot de l'accouplement en place.
3. Disque et arbre contrôlés (pas de jeu, bagues serrées, faux-rond identique à la séance précédente).
4. Limite de vitesse du programme conforme à la phase autorisée (lue avec la commande `i`).
5. Bouton d'arrêt d'urgence testé moteur à l'arrêt : EN coupé et frein serré.
6. Tachymètre, extincteur (ou seau de sable) et trousse de secours à portée.
7. Après l'essai : attendre l'**arrêt complet** avant d'ouvrir quoi que ce soit.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 500 USD ≈ 88 900 FDJ (≈ 575 USD ≈ 102 200 FDJ avec imprévus), hors port, douane et outillage
(rubrique 7). Coût réel : à compléter.

### Coût d'utilisation (estimation)

- Une charge complète (0 → 3 000 tr/min) prend ≈ 1,9 kJ au réseau, soit ≈ 0,0005 kWh : **≈ 0,03 FDJ**.
- **Garder** le volant à 3 000 tr/min coûte ≈ 9,4 W en permanence (pertes ≈ 7,5 W et rendement du moteur
  ≈ 80 %), soit ≈ 82 kWh par an, ≈ 23 USD ≈ 4 100 FDJ par an au prix de 2022 (≈ 0,28 USD/kWh ≈ 50 FDJ/kWh).
  C'est la grande faiblesse d'un petit volant : il faut payer pour qu'il reste plein.
- Une campagne d'essais complète (≈ 30 h de fonctionnement à ≈ 30 W en moyenne) : ≈ 1 kWh ≈ 50 FDJ.

### Comparaison attendue avec la batterie (à confirmer par E8)

| Grandeur | Volant (estimation) | Batterie 4S 18650 (estimation) |
|---|---|---|
| Énergie stockée | ≈ 0,34 Wh pour ≈ 5 kg de disque (≈ 0,07 Wh/kg) | ≈ 37 Wh pour ≈ 0,2 kg de cellules (≈ 180 Wh/kg) |
| Pertes par heure | ≈ 100 % (vide en ≈ 6 minutes) | ≈ 0,1 %/h (autodécharge de quelques % par mois, plus la consommation du BMS) |
| Temps de réponse | Aucune interruption (convertisseur en ligne, source passive) | Aucune interruption (même montage) |
| Puissance possible | Élevée pour sa taille (limitée ici par le moteur, ≈ 100 W et plus) | Limitée par le courant admissible des cellules |
| Nombre de cycles | Pratiquement illimité (usure des roulements seulement) | ≈ 300 à 1 000 cycles, moins à la chaleur |
| Effet de la chaleur | Faible (graisse des roulements) | Vieillissement accéléré, risque d'emballement thermique |

### Service rendu et impact

- Le projet n'économise pas d'énergie : il **mesure** ce qu'un stockage mécanique peut faire. La
  conclusion attendue est utile pour Djibouti : un volant est fait pour **couvrir les coupures brèves**
  et **lisser des pics de puissance** (démarrage d'une pompe, variations d'une éolienne), pas pour
  stocker l'énergie solaire de la journée pour la nuit, où la batterie (ou le stockage par l'eau) reste
  préférable.
- À grande échelle : des volants industriels (sous vide, paliers magnétiques, rotors composites)
  pourraient aider à stabiliser un réseau qui reçoit de plus en plus d'éolien (Ghoubet) et de solaire,
  sans souffrir de la chaleur comme les batteries. Le banc permet de comprendre pourquoi le vide et les
  paliers magnétiques sont indispensables.
- Compétences formées : machines électriques (moteur et générateur), électronique de puissance,
  mesure d'énergie, équilibrage, sécurité des machines tournantes.

## 15. Entretien et durabilité

| Élément | Effet du climat de Djibouti | Entretien |
|---|---|---|
| Disque, plaques, anneau en acier | **Rouille** avec l'air salin et l'humidité de la côte | Peinture (sauf l'alésage) ou film d'huile ; contrôle de la rouille à chaque séance |
| Paliers UCF204 | Poussière, graisse qui s'épaissit ou se fluidifie avec la chaleur | Paliers étanches graissés à vie ; carter fermé ; écouter et mesurer la température ; remplacer si bruit ou jeu |
| Accouplement à mâchoires | Élastomère (araignée) qui durcit à la chaleur | Contrôle visuel tous les mois ; araignée de rechange |
| Moteur brushless | Poussière dans l'entrefer, roulements | Soufflage à l'air sec ; capteurs Hall à vérifier si le démarrage devient irrégulier |
| Électronique | Chaleur (≈ 40 °C l'été), poussière, sel sur les bornes | Boîtier IP54 ; diodes et convertisseur sur dissipateur ; bornes contrôlées et resserrées ; pas d'électronique en plein soleil |
| Pièces imprimées | Fluage au-dessus de ≈ 70-80 °C pour le PETG | PETG (jamais de PLA), loin de la résistance de freinage |
| Batterie 4S | Vieillit vite à la chaleur | Stockée à ≈ 3,8 V par cellule, au frais ; contrôle de la tension tous les mois |

Pièces d'usure : roulements, araignée de l'accouplement, ventilateur éventuel de l'alimentation.

## 16. Résultats et conclusion

**À compléter après les essais.** Aucun essai n'a été fait (19/12/2026).

À remplir :

- Énergie stockée mesurée contre ≈ 1,2 kJ calculé (E6).
- Courbe de ralentissement et pertes : total et part du moteur seul (E5).
- Durée de maintien à 5 W et 10 W, creux de tension mesuré (E7).
- Tableau final volant / batterie (E8).
- Écarts entre estimations et mesures, et leur explication.

Améliorations possibles déjà identifiées : enceinte sous **vide partiel** (supprime les pertes dans
l'air), disque plus grand ou en forme de **jante** (plus d'inertie pour la même masse), redressement
**synchrone** ou diodes Schottky pour réduire les pertes de conversion, contrôleur **VESC** (freinage
régénératif commandé et mesures intégrées), découplage du moteur pendant l'attente, supercondensateurs
comme troisième point de comparaison.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 2026 | Proposition du projet dans le dossier de présentation (catégorie II, faisabilité « bonne ») |
| 19/12/2026 | Dossier de conception rédigé (README + `docs/`) : principe, calculs, nomenclature, plan, sécurité, fiches d'essais. Rien de commandé, rien de fabriqué, aucun programme écrit |
| 19 décembre 2026 | Relu et corrigé : calculs refaits en Python (m, J, E, contraintes, simulation de décharge et de freinage) ; vitesse de fin de décharge 1 450 → **1 520 tr/min** (chute de 2,0 V cohérente), énergie restante 23 → 26 % ; bilan à 5 W corrigé (frottements ≈ 315 J, pas 440 J) ; durée à 5 W ≈ 57 s partout ; énergie de charge 1,5 → **1,9 kJ** (rendement moteur 80 % oublié) et rendement aller-retour 25-35 → ≈ 20 % ; énergie en cas de rupture du carter : 3,6 kJ (double comptage) → ≤ 1,2 kJ ; ajout de la contrainte `ρω²R²`, de la vitesse d'éclatement (≈ 18 200 tr/min) et d'une rubrique 13 détaillée (confinement, zones, règles) ; résistance 10 kΩ grille-masse de K1 ; 9 → 9,4 W de maintien ; tableau E6 recalculé ; origine du code précisée (aucun code) |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt.

## 18. Références et licences

- Formules de mécanique : moment d'inertie d'un disque, énergie cinétique de rotation, contraintes dans
  un disque tournant (`σ = (3 + ν)/8 ρ ω² R²`) : manuels classiques de résistance des matériaux
  (par exemple Timoshenko, *Strength of Materials*, partie II).
- Th. von Kármán (1921), écoulement autour d'un disque tournant : couple de frottement de l'air en
  régime laminaire (`C_M ≈ 3,87 / √Re` pour les deux faces), utilisé pour l'estimation des pertes.
- ISO 21940-11 (ex-ISO 1940-1) : qualités d'équilibrage des rotors rigides (G6.3).
- B. Bolund, H. Bernhoff, M. Leijon, « Flywheel energy and power storage systems », Renewable and
  Sustainable Energy Reviews 11 (2007) : état de l'art des volants d'inertie.
- Fiches techniques : Espressif **ESP32** ; Texas Instruments **INA226**, **INA219** ; Analog Devices
  **LTC3780** ; Mean Well **LRS-150-24** ; Maxim **DS18B20** ; TDK InvenSense **MPU-6050** ; Vishay
  **TCRT5000** ; paliers **UCF204** (catalogues des fabricants de roulements) ; diodes **MBR3045**.
- Prix de l'électricité : Africa Energy Portal (≈ 0,28 USD/kWh, 2022). Taux : 1 USD ≈ 177,7 FDJ (franc
  arrimé au dollar). Parc du Ghoubet : FMO et African Business (2023), cités par le dossier.
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027, fiche E-07.
- Licences : ce dossier ne réutilise aucun code ni aucun fichier 3D extérieur. Les bibliothèques Arduino
  prévues sont sous licences libres (MIT, BSD ou LGPL selon la bibliothèque) : à noter au moment de
  les installer. Licence du dépôt : à compléter par le coordinateur.
