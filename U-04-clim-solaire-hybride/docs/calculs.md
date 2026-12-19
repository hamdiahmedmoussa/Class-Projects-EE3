# Calculs et dimensionnement (U-04)

Tous les résultats ci-dessous sont des **estimations** : ils servent à choisir le matériel et à savoir
quoi mesurer. Chaque hypothèse importante est vérifiée par un essai (indiqué entre parenthèses). Les
valeurs mesurées remplaceront les estimations dans le rapport.

## 1. Hypothèses générales

| Grandeur | Valeur retenue | Remarque |
|---|---|---|
| Air extérieur à l'ombre, après-midi de saison chaude | 38 °C | Pointes au-delà de 40 °C ; mesuré par le SHT31 extérieur |
| Air extérieur le soir (18 h-21 h) | 35 °C | À mesurer |
| Consigne de confort | 25 °C (pré-refroidissement : 23 °C ; soir : 26 °C) | |
| Irradiation journalière | 5,5 kWh/m²/jour (≈ 5,5 h équivalentes de plein soleil) | Ordre de grandeur, à vérifier sur Global Solar Atlas / PVGIS |
| Jour poussiéreux ou brumeux | ≈ 4 h équivalentes | Hypothèse prudente |
| Ratio de performance des panneaux (PR) | 0,75 | Chaleur (cellules à 60-70 °C, − 0,4 %/°C), poussière, câbles, régulateur |
| Prix du kWh | 0,28 USD ≈ 49,8 FDJ | Africa Energy Portal, 2022 ; 1 USD ≈ 177,7 FDJ |
| Chaleur latente de fusion de la glace | 334 kJ/kg = 92,8 Wh/kg | Valeur de cours |
| Chaleur massique de l'eau | 4,18 kJ/(kg·K) | |
| Chaleur massique du liquide à 25 % de glycol | ≈ 3,9 kJ/(kg·K) | Point de congélation ≈ −10 °C (à vérifier sur la fiche du produit) |
| Conductivité du XPS | 0,034 W/(m·K) | Fiche du fabricant à vérifier |

Rappel : 1 Wh = 3,6 kJ.

## 2. La pièce maquette

### Dimensions

- Intérieur : 60 × 40 × 40 cm, soit 0,096 m³ ≈ 96 L.
- Parois : XPS de 50 mm. Extérieur ≈ 70 × 50 × 50 cm.
- Surface intérieure : 2 × (0,6 × 0,4 + 0,6 × 0,4 + 0,4 × 0,4) = 1,28 m².
- Surface extérieure : 2 × (0,7 × 0,5 + 0,7 × 0,5 + 0,5 × 0,5) = 1,90 m².
- Surface moyenne retenue : A ≈ 1,55 m².

### Coefficient de déperdition

```
U = 1 / (R_si + e/λ + R_se) = 1 / (0,13 + 0,05/0,034 + 0,04) = 1 / (0,13 + 1,47 + 0,04) ≈ 0,61 W/(m²·K)
UA_parois = 0,61 × 1,55 ≈ 0,95 W/K
```

On ajoute ≈ 25 % pour les joints, le couvercle et les passages de tuyaux :

```
UA ≈ 1,2 W/K       (à mesurer en E3)
```

### Charge thermique

| Apport | Calcul | Valeur |
|---|---|---|
| Parois | 1,2 × (38 − 25) | ≈ 16 W |
| Charge intérieure simulée (« soleil par la fenêtre, occupants ») | Résistance 10 Ω en MLI | 5 W |
| Ventilateur dans la pièce (≈ 2 W, en marche ≈ 50 % du temps) | 2 × 0,5 | ≈ 1 W |
| **Total au plus chaud** | | **≈ 22 W** |

Résistance de charge : P = V²/R = 12² / 10 = 14,4 W au maximum (rapport cyclique 100 %). Pour 5 W :
rapport cyclique ≈ 5 / 14,4 ≈ 35 %. Avec la tension réelle de l'alimentation (12,0 à 12,5 V), recalculer
le rapport cyclique (le programme le fait à partir de la tension mesurée).

### Masse thermique et pré-refroidissement

On place 3 L d'eau en bouteilles dans la pièce pour imiter la masse des murs et des meubles :

```
C = m × c = 3 × 4,18 ≈ 12,5 kJ/K        (l'air : 0,096 m³ × 1,2 kg/m³ × 1,005 ≈ 0,12 kJ/K, négligeable)
Constante de temps τ = C / UA = 12 500 / 1,2 ≈ 10 400 s ≈ 2,9 h
```

Froid stocké en passant de 26 °C à 22 °C :

```
Q = C × ΔT = 12,5 × 4 = 50 kJ ≈ 14 Wh     → ≈ 14 / 22 ≈ 0,6 h ≈ 40 min de climatisation
```

À l'échelle de la maquette, le pré-refroidissement est donc un petit effet ; il est beaucoup plus fort
dans une vraie pièce en béton (section 6).

## 3. Le réservoir de froid (glace encapsulée)

### Contenu

- 4 bouteilles PET de 0,5 L remplies à 75 % : m_glace ≈ 4 × 0,375 ≈ **1,5 kg** d'eau qui gèle à 0 °C
  (on ne remplit pas plus : la glace prend ≈ 9 % de volume en plus).
- ≈ 5 kg de liquide (eau + ≈ 25 % de monopropylène glycol), qui reste liquide jusqu'à ≈ −10 °C et
  circule dans la boucle.

### Froid utilisable

| Partie | Calcul | Valeur |
|---|---|---|
| Fusion de la glace | 1,5 × 334 = 501 kJ | ≈ 139 Wh |
| Liquide réchauffé de −4 à +8 °C | 5 × 3,9 × 12 = 234 kJ | ≈ 65 Wh |
| **Total utilisable** | | **≈ 204 Wh** |

Au-dessus de ≈ 8-10 °C, le radiateur ne refroidit plus assez la pièce : on ne compte pas ce froid.

### Besoin du soir (18 h-21 h, compresseur arrêté)

| Besoin | Calcul | Valeur |
|---|---|---|
| Pièce | 22 W × 3 h | 66 Wh |
| Pertes de la glacière (UA ≈ 0,35 W/K, air à 35 °C, bac vers 2 °C) | 0,35 × 33 × 3 | ≈ 35 Wh |
| Pertes des tuyaux isolés (≈ 3 W quand la pompe tourne, ≈ 50 % du temps) | 1,5 × 3 | ≈ 4,5 Wh |
| Chaleur de la pompe dans le liquide (5 W, ≈ 50 % du temps) | 2,5 × 3 | 7,5 Wh |
| **Total** | | **≈ 113 Wh** |

Marge : 204 / 113 ≈ **1,8**. Autonomie théorique ≈ 204 / 38 W ≈ 5 h.

Cas défavorable : si le compresseur est interdit dès 16 h (plus de soleil), la glace doit tenir 5 h :
22 × 5 + 0,35 × 33 × 5 + 1,5 × 5 + 2,5 × 5 ≈ 188 Wh, soit une marge de 204 / 188 ≈ **1,1** seulement.
C'est pourquoi le compresseur peut tourner avec le soleil restant entre 16 h et 18 h (mode RESTITUTION,
README rubrique 10) et pourquoi E6 mesure la durée réelle. L'UA de la glacière (0,35 W/K) est
une hypothèse : à mesurer en E2 (vitesse de réchauffement du bac, glacière arrêtée).

### Froid à produire le jour (8 h-16 h, 8 h)

| Besoin | Calcul | Valeur |
|---|---|---|
| Pièce | 22 W × 8 h | 176 Wh |
| Regeler la glace (eau à ≈ 5 °C après la soirée) | 1,5 × (4,18 × 5 + 334) = 532 kJ | ≈ 148 Wh |
| Refroidir le liquide de +8 à −4 °C | 5 × 3,9 × 12 = 234 kJ | ≈ 65 Wh |
| Pertes de la glacière (bac vers −1 °C, air à 38 °C) | 0,35 × 39 × 8 | ≈ 109 Wh |
| Pertes des tuyaux | 1,5 × 8 | 12 Wh |
| Chaleur de la pompe | 2,5 × 8 | 20 Wh |
| **Total** | | **≈ 530 Wh de froid** |

Puissance frigorifique moyenne nécessaire : 530 / 8 ≈ **66 W**.

### Le compresseur peut-il suivre ?

Le COP d'un petit compresseur qui produit du froid à −10 °C (évaporateur) avec un air à 38 °C est
faible : on retient **COP ≈ 1,2 à 1,5** (à mesurer en E2).

```
P_électrique moyenne = 66 / 1,5 ≈ 44 W   à   66 / 1,2 ≈ 55 W
Énergie du compresseur ≈ 8 h × 50 W ≈ 400 Wh/jour
```

Une glacière à compresseur de 30-40 L consomme typiquement 40 à 60 W quand le compresseur tourne : il
tournera **presque en continu**. C'est la **limite principale de la maquette**. Si E2 montre que la
puissance frigorifique est trop faible : réduire la glace (1 kg), réduire la charge simulée (3 W), mettre
la glacière à l'ombre la plus fraîche possible et bien ventiler son condenseur, ou choisir une glacière
avec un compresseur plus gros (type BD50F).

### Mesure de la puissance froide fournie à la pièce (option)

```
P_froid = ṁ × c × (T_retour − T_aller)
```

Avec la pompe à pleine vitesse (≈ 4 L/min, soit ṁ ≈ 0,068 kg/s) et 22 W : ΔT = 22 / (0,068 × 3 900) ≈
0,08 °C, impossible à mesurer avec des DS18B20 (± 0,5 °C, ± 0,1 °C après inter-étalonnage). En réduisant
le débit à ≈ 0,4 L/min (MLI), ΔT ≈ 0,8 °C : mesure possible à ± 20 % environ. Le débitmètre YF-S401 est
donc une **option** ; la mesure principale reste électrique.

## 4. Bilan électrique de la maquette

### Consommation (jour de soleil, mode solaire)

| Charge | Calcul | Énergie/jour |
|---|---|---|
| Compresseur | ≈ 50 W × 8 h | ≈ 400 Wh |
| Pompe (5 W, ≈ 50 % du temps, 8 h-21 h) | 5 × 0,5 × 13 | ≈ 33 Wh |
| Ventilateur (2 W, ≈ 50 %, 8 h-21 h) | 2 × 0,5 × 13 | ≈ 13 Wh |
| ESP32, capteurs, écran, convertisseur 5 V | 1,5 W × 24 h | 36 Wh |
| **Total** | | **≈ 480 Wh/jour** |

La résistance de charge simulée est alimentée **à part** (alimentation 12 V réseau) : c'est une
« fausse chaleur » de la pièce, pas une consommation de la clim. Elle n'entre pas dans les bilans.

### Production des panneaux

```
E_PV = P_crête × heures équivalentes × PR
2 × 100 W : 200 × 5,5 × 0,75 ≈ 825 Wh/jour de soleil      (jour poussiéreux : 200 × 4 × 0,75 = 600 Wh)
1 × 100 W : ≈ 410 Wh/jour : insuffisant (< 480 Wh)        → 2 panneaux retenus
```

### Régulateur

```
I_max = P_crête / V_batterie = 200 / 13 ≈ 15,4 A     → MPPT 100/20 (20 A de charge) ; un 75/15 écrêterait un peu
Tension à vide : 2 panneaux 12 V en parallèle ≈ 22-23 V (un peu plus par matin frais) ≪ 100 V : OK
```

### Batterie tampon

- LiFePO4 12,8 V 20 Ah = 256 Wh ; 80 % utilisables ≈ 205 Wh.
- Besoin de la nuit (pompe et ventilateur le soir ≈ 10 Wh + électronique 16 h ≈ 24 Wh) ≈ 35 Wh.
- Passage nuageux de 2 h avec le compresseur : ≈ 100 Wh.
- Total ≈ 135 Wh < 205 Wh : la batterie suffit, sans servir à la climatisation du soir (c'est la glace qui
  la fait).
- Courant de démarrage du compresseur (démarrage progressif électronique) : quelques ampères, sans
  problème pour une batterie de 20 Ah (BMS courant ≥ 20 A).

### Alimentation réseau et diode

```
Réglage de l'alimentation : ≈ 13,3 V ; chute de la diode Schottky à 5 A ≈ 0,45 V → ≈ 12,85 V sur le bus
Batterie LiFePO4 : 13,3-13,6 V chargée, ≈ 12,8-12,9 V vers 10 % → le réseau prend le relais vers 10 %
(12,4 V = batterie presque vide, proche de la coupure du BMS : un réglage à 12,9 V, première version de
ce dossier, était trop bas. Valeurs de tension à relever en E7 : courbe plate, dépend des éléments.)
Pertes dans la diode : P = V_F × I = 0,45 × 5 ≈ 2,3 W (seulement quand le réseau fournit) → dissipateur
Puissance de l'alimentation : 12 V × 12,5 A = 150 W ≫ 60 W de charges : OK
```

Le réglage exact (13,3 V) sera ajusté en E7 selon la tension mesurée de la batterie à ≈ 10-15 %
(plage de la Mean Well LRS-150-12 : ≈ 10,2-13,8 V, à vérifier sur la fiche).

### Câbles (chute de tension)

```
ΔV = 2 × L × I × ρ / S      avec ρ_cuivre ≈ 0,0175 Ω·mm²/m
Glacière, 2 m, 5 A, 2,5 mm² : ΔV = 2 × 2 × 5 × 0,0175 / 2,5 ≈ 0,14 V (≈ 1 %) : OK
Panneaux → MPPT, 10 m, 15 A, 4 mm² : ΔV = 2 × 10 × 15 × 0,0175 / 4 ≈ 1,3 V (≈ 7 % de 18 V) → 6 mm² si > 5 m
```

### Fusibles

| Ligne | Courant normal | Fusible |
|---|---|---|
| Batterie | ≤ 20 A | 30 A (au plus près de la borne +) |
| Glacière | 4-6 A | 10 A |
| Pompe | ≈ 0,5 A | 3 A |
| Ventilateur | ≈ 0,2 A | 2 A |
| Convertisseur 5 V | ≈ 0,15 A (côté 12 V) | 2 A |
| Entrée 230 V de l'alimentation | ≈ 1 A à pleine charge (≈ 0,3 A ici) | 2 A **temporisé** (courant d'appel de l'alimentation au branchement) |

## 5. Comparaison avec la référence (réseau seul, sans glace)

En référence, la clim maquette tourne sur le réseau de 9 h à 21 h, avec un bac maintenu vers +5 °C
(pas de glace). Le COP est meilleur (évaporateur moins froid) : COP ≈ 1,8 (estimation).

| Poste | Calcul | Valeur |
|---|---|---|
| Pièce | 22 W × 12 h | 264 Wh |
| Pertes de la glacière (bac à +5 °C) | 0,35 × 33 × 12 | ≈ 139 Wh |
| Tuyaux + pompe | (1,5 + 2,5) × 12 | 48 Wh |
| Froid total | | ≈ 451 Wh |
| Compresseur | 451 / 1,8 | ≈ 250 Wh |
| Pompe + ventilateur + électronique | 3,5 × 12 + 36 | ≈ 78 Wh |
| **Total DC** | | **≈ 330 Wh** |
| **kWh achetés** (alimentation à ≈ 87 % de rendement) | 330 / 0,87 | **≈ 0,38 kWh/jour** |

Conclusion (estimation) :

- Le système solaire + glace consomme **plus** d'énergie au total (≈ 480 Wh contre ≈ 330 Wh, + 45 %).
- Mais il n'achète presque rien au réseau un jour de soleil : la réduction des kWh achetés vise ≥ 70 %
  (exigence X8), probablement plus.
- La part solaire (exigence X7, ≥ 80 %) se calcule ainsi :

```
Part solaire = 1 − E_réseau,DC / E_charges
```

Pour comparer des journées de températures différentes, on divise les kWh par les **degrés-heures** :

```
DH = Σ max(0 ; T_ext − 25 °C) × Δt     (en °C·h, Δt = 1 min = 1/60 h)
Indicateur = kWh achetés / DH   (kWh par °C·h)
```

## 6. Pièce réelle (phase 3)

### Charge de climatisation (exemple : 12 m², 4 × 3 × 2,7 m, dernier étage, 2 occupants)

| Apport | Hypothèse | Calcul | Valeur |
|---|---|---|---|
| Murs extérieurs (blocs de béton non isolés, U ≈ 2,5 W/(m²·K)) | 2 murs : 4 × 2,7 + 3 × 2,7 − 1,5 (fenêtre) = 17,4 m² | 2,5 × 17,4 × 13 | ≈ 565 W |
| Toit (dalle, U ≈ 3 W/(m²·K)) au soleil : température « soleil-air » ≈ 58 °C | 12 m² | 3 × 12 × (58 − 25) | ≈ 1 190 W |
| Fenêtre (simple vitrage, U ≈ 5,8) | 1,5 m² | 5,8 × 1,5 × 13 | ≈ 113 W |
| Soleil par la fenêtre | 1,5 m² × 0,6 × 300 W/m² | | ≈ 270 W |
| Infiltrations (0,5 volume/h, 32 m³) : chaleur sensible | 0,34 Wh/(m³·K) × 16 m³/h × 13 | | ≈ 71 W |
| Infiltrations : humidité (Δw ≈ 0,010 kg/kg) | 19 kg/h × 0,010 × 2 450 kJ/kg | | ≈ 130 W |
| 2 occupants (sensible + latent) | 2 × 130 W | | ≈ 260 W |
| Appareils, éclairage | | | ≈ 150 W |
| **Total au plus chaud** | | | **≈ 2,75 kW** |

- Pièce à un étage intermédiaire (pas de toit au soleil) : ≈ 1,6 kW.
- Choix : split inverter **9 000 BTU/h (≈ 2,6 kW)** pour un étage intermédiaire, **12 000 BTU/h
  (≈ 3,5 kW)** pour un dernier étage. À confirmer avec la pièce réelle du partenaire.
- 1 BTU/h = 0,293 W.

### Consommation de la clim

```
COP moyen d'un split inverter à Djibouti ≈ 3 (baisse au-delà de 35 °C dehors)
Froid moyen sur 12 h (9 h-21 h), cas du dernier étage (pointe 2,75 kW) ≈ 1,8 kW → P_élec ≈ 0,6 kW → E ≈ 7 kWh/jour     (à mesurer en R1)
Sur une année : ≈ 250 jours équivalents de pleine saison → ≈ 1 750 kWh/an
```

### Panneaux et onduleur

```
4 panneaux de 450 W = 1,8 kWc → E_PV ≈ 1,8 × 5,5 × 0,75 ≈ 7,4 kWh/jour de soleil
Besoin de la clim de 9 h à 17 h ≈ 8 h × 0,6 kW ≈ 4,8 kWh → couverts en grande partie par le soleil
Le soir (17 h-21 h) ≈ 2,4 kWh → réseau, petite batterie, ou pré-refroidissement + glace
Part solaire attendue ≈ 50 à 70 %
```

- Onduleur hybride 3 kW (MPPT intégré, priorité solaire, entrée réseau). Puissance de sortie ≥ 3 ×
  la puissance nominale de la clim pour le démarrage : un split inverter démarre en douceur (pas de
  pointe de courant comme un compresseur « tout ou rien »).
- Chaînes de panneaux : un panneau de 450 W a une tension à vide d'environ 49 V (fiche à lire). En 2
  séries de 2 : ≈ 98 V à vide (≈ 100 V par matin frais). L'entrée PV de l'onduleur doit l'accepter avec
  une marge (par ex. 145 V max) ; sinon 4 en série si l'entrée accepte ≥ 250 V. **À vérifier sur la fiche
  de l'onduleur retenu.**
- **Consommation à vide** d'un onduleur hybride : souvent 30 à 60 W (fiche à lire), soit jusqu'à
  1,4 kWh/jour s'il reste allumé 24 h. C'est presque 20 % de la clim ! Mode économie, ou onduleur arrêté
  la nuit (clim remise sur le réseau par l'inverseur).
- Batterie tampon LiFePO4 25,6 V 100 Ah ≈ 2,5 kWh (≈ 2 kWh utilisables), ou **pas de batterie** si
  l'onduleur sait fonctionner sans (**à vérifier sur la fiche : beaucoup d'onduleurs hybrides exigent une
  batterie**).

### Pré-refroidissement dans une vraie pièce

```
Masse de béton qui participe (murs intérieurs, dalle, sur quelques cm) ≈ 2 000 kg (hypothèse)
c_béton ≈ 0,88 kJ/(kg·K) ; abaisser de 2 °C : Q = 2 000 × 0,88 × 2 ≈ 3 500 kJ ≈ 1 kWh de froid
→ ≈ 0,3 kWh électriques de moins le soir (COP 3), soit ≈ 16 FDJ/jour (0,33 × 49,8), gratuitement
```

### Stockage de glace à l'échelle de la pièce (phase 4, étude)

```
Soirée : 3 h × 1,5 kW de froid ≈ 4,5 kWh = 16,2 MJ → glace : 16 200 / 334 ≈ 49 kg ; avec ≈ 30 % de pertes ≈ 65 kg
Fabriquer 65 kg de glace (eau à 30 °C) : 65 × (4,18 × 30 + 334) ≈ 29 800 kJ ≈ 8,3 kWh de froid
En 6 h de soleil : ≈ 1,4 kW de froid → groupe froid dédié (installé par un frigoriste)
Électricité : 8,3 / COP ≈ 2 → ≈ 4,1 kWh solaires, soit ≈ 1 kWc de panneaux en plus
Même soirée avec la clim sur le réseau : 4,5 / 3 ≈ 1,5 kWh achetés ≈ 75 FDJ/jour
```

Un congélateur coffre (≈ 100-150 W) est **bien trop petit** (≈ 0,2 kW de froid). Le stockage de glace à
l'échelle de la pièce n'est donc décidé qu'après les mesures de la maquette et de la phase 3, en le
comparant à une batterie de ≈ 2 kWh (prix, durée de vie au chaud).

## 7. Coûts et économies (formules)

```
Coût d'un kWh = 0,28 USD × 177,7 FDJ/USD ≈ 49,8 FDJ
Économie annuelle = (E_référence − E_achetée) par jour × jours × 49,8 FDJ
Temps de retour = investissement / économie nette annuelle
```

Pièce réelle (estimation) : 7 kWh/jour × 250 jours = 1 750 kWh/an ≈ 490 USD ≈ 87 100 FDJ ; avec 60 % de
solaire : ≈ 1 050 kWh/an économisés ≈ 294 USD ≈ 52 200 FDJ ; moins la consommation à vide de l'onduleur
la nuit (≈ 40 W × 12 h × 250 jours ≈ 120 kWh ≈ 34 USD) → **≈ 260 USD/an ≈ 46 200 FDJ/an**.
Investissement ≈ 1 940 USD → temps de retour ≈ 7,5 ans.

## 8. Précision des mesures

| Mesure | Capteur | Précision attendue | Vérification |
|---|---|---|---|
| Courant et puissance DC | INA226 + shunt 20 A / 75 mV (≈ 3,75 mΩ, ± 0,5 %) | ≈ ± 1 % + décalage (≈ 1 mA par pas) | E1, contre un multimètre |
| Énergie réseau | PZEM-004T v3 | ≈ ± 1 % (fabricant), ± 2 % visé | E1, contre une prise wattmètre |
| Température de l'air | SHT31 | ± 0,3 °C | E1, bain commun / thermomètre de référence |
| Température du liquide | DS18B20 | ± 0,5 °C ; ± 0,1 °C entre capteurs après inter-étalonnage | E1 |
| Masse de glace | Balance de cuisine | ± 1 g | E5 |
