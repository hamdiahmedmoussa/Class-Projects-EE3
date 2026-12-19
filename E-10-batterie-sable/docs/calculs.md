# Dimensionnement et calculs (E-10, batterie de sable)

**Tous les résultats de cette page sont des estimations.** Ils reposent sur des valeurs de manuel (sable
sec, isolants, air) et seront remplacés par les **mesures** des essais (`essais.md`). Chaque fois qu'une
mesure arrive, on reprend le calcul concerné et on note l'écart dans la rubrique 16 du `README.md`.

Notations : `T` en °C (un écart de 1 °C = 1 K), `T_air` = air ambiant, pris à **35 °C** (journée à
Djibouti, à l'ombre). 1 kWh = 3,6 MJ. 1 USD ≈ 177,7 FDJ.

## 0. Hypothèses (valeurs à remplacer par les mesures)

| Grandeur | Valeur retenue | Fourchette | Remplacée par l'essai |
|---|---|---|---|
| Capacité thermique massique du sable sec `c` | 800 J/(kg·K) | 750-850 (elle augmente un peu avec la température) | E2 |
| Masse volumique apparente du sable sec `ρ` | 1 550 kg/m³ | 1 450-1 650 | E1 |
| Conductivité thermique du sable sec `k_s` | 0,3 W/(m·K) | 0,2-0,35 (plus élevée si le sable est humide) | E4, E6 (indirectement) |
| Inox (marmite) `c` | 500 J/(kg·K) | | — |
| Cuivre `c` | 385 J/(kg·K) | | — |
| Couverture AES 128 kg/m³ `k` (moyenne entre 300 °C et 150 °C) | 0,08 W/(m·K) | 0,06-0,10 | E7, E8 (via `UA`) |
| Laine de roche haute densité `k` (moyenne vers 100 °C) | 0,05 W/(m·K) | 0,04-0,06 | E7, E8 (via `UA`) |
| Air : `c_p` | 1 005 J/(kg·K) | 1 005-1 030 entre 35 et 300 °C | — |
| Air : masse volumique à 35 °C | 1,15 kg/m³ | | — |
| Kanthal A1 : résistivité | 1,45 µΩ·m (varie de moins de 5 % jusqu'à 800 °C) | | E3 |
| Coefficient d'échange paroi extérieure → air (convection naturelle + rayonnement) | 10 W/(m²·K) | 7-12 | E7 (thermomètre IR) |

## 1. Réservoir et chaleur stockée

**Marmite** : Ø intérieur 28 cm (`r = 0,14 m`), hauteur 30 cm.
Volume = π · r² · H = π × 0,14² × 0,30 ≈ 0,0185 m³ ≈ **18 L**.

**Sable** : on remplit ≈ 13 L (on garde ≈ 5 L en haut pour la spirale, les sorties et un matelas d'air
sous le couvercle).
- Hauteur de sable = 0,013 / (π × 0,14²) ≈ **0,21 m**.
- Masse = 0,013 × 1 550 ≈ **20 kg** (à peser, essai E5).

**Capacité thermique totale** `C = Σ m · c` :

| Élément | Masse | `c` | `m · c` |
|---|---|---|---|
| Sable | 20 kg | 800 | 16 000 J/K |
| Marmite inox | 3 kg | 500 | 1 500 J/K |
| Tube cuivre (4,2 m × ≈ 0,31 kg/m) | 1,3 kg | 385 | ≈ 500 J/K |
| Perles, fil, cage inox | ≈ 0,5 kg | ≈ 700 | ≈ 350 J/K |
| **Total** | | | **C ≈ 18 350 J/K ≈ 18 kJ/K** |

L'isolant chaud stocke aussi un peu de chaleur (environ 5 % de plus, négligé ici : il explique une partie
de l'écart qu'on mesurera).

**Chaleur stockée** `Q = C · (T − T_air)` avec C = 18 350 J/K (1 kWh = 3,6 MJ) :

| Température du sable | ΔT | Q | Q en kWh |
|---|---|---|---|
| 150 °C | 115 K | 2,1 MJ | **≈ 0,59 kWh** |
| 250 °C | 215 K | 3,9 MJ | **≈ 1,10 kWh** |
| 300 °C | 265 K | 4,9 MJ | **≈ 1,35 kWh** |
| 400 °C | 365 K | 6,7 MJ | **≈ 1,86 kWh** |

Comparaison : 20 kg d'eau chauffés de 35 à 95 °C stockent 20 × 4 186 × 60 ≈ 5,0 MJ ≈ 1,4 kWh. Le sable
fait aussi bien **grâce à sa température plus élevée**, sans pression ni ébullition.

## 2. Isolation et pertes

### 2.1 Paroi latérale (deux couches cylindriques en série)

Formule d'une couche cylindrique : `R = ln(r_ext / r_int) / (2π · k · H)`, avec H = 0,30 m.

| Couche | `r_int` → `r_ext` | `k` | `R` |
|---|---|---|---|
| AES 5 cm | 0,14 → 0,19 m | 0,08 | ln(1,357) / (2π × 0,08 × 0,30) = 0,305 / 0,151 ≈ **2,0 K/W** |
| Laine de roche 5 cm | 0,19 → 0,24 m | 0,05 | ln(1,263) / (2π × 0,05 × 0,30) = 0,234 / 0,094 ≈ **2,5 K/W** |
| **Total latéral** | | | **≈ 4,5 K/W** |

### 2.2 Fond et couvercle (couches planes)

Formule d'une couche plane : `R = e / (k · A)`. On prend une surface moyenne `A ≈ 0,10 m²` (entre la
surface de la marmite, 0,06 m², et celle de l'enveloppe, 0,18 m² : la chaleur s'étale en traversant).

| Couche | `e` | `k` | `R` |
|---|---|---|---|
| AES | 0,05 m | 0,08 | 0,05 / (0,08 × 0,10) ≈ 6,3 K/W |
| Laine de roche | 0,05 m | 0,05 | 0,05 / (0,05 × 0,10) = 10 K/W |
| **Fond seul** | | | ≈ 16,3 K/W |
| **Fond et couvercle** (en parallèle) | | | 16,3 / 2 ≈ **8,1 K/W** |

### 2.3 Coefficient de pertes global `UA`

Les trois chemins (côté, fond, couvercle) sont en parallèle : on additionne les conductances `1/R`.

- Sans ponts thermiques : 1/4,5 + 1/8,1 = 0,222 + 0,123 ≈ 0,345 W/K.
- Ponts thermiques (passages des 4 bouts de fil, des 2 bouts de tube, des 7 sondes, évent, joint du
  couvercle) : **+ 30 %** (hypothèse prudente ; le cuivre du tube conduit bien la chaleur vers l'extérieur).
- **`UA ≈ 0,345 × 1,3 ≈ 0,45 W/K`** (fourchette 0,3 à 0,7 W/K selon les vraies valeurs de `k` et la qualité
  de pose).

### 2.4 Pertes par heure

`P_pertes = UA · (T − T_air)` ; en une heure, l'énergie perdue en Wh vaut le même nombre que la puissance en W.

| Sable à | Pertes | Énergie perdue par heure | Part de la chaleur stockée perdue par heure |
|---|---|---|---|
| 150 °C | 0,45 × 115 ≈ 52 W | ≈ 52 Wh | ≈ 9 % |
| 250 °C | 0,45 × 215 ≈ 97 W | ≈ 97 Wh | ≈ 9 % |
| 300 °C | 0,45 × 265 ≈ **120 W** | ≈ **120 Wh** | ≈ 9 % |
| 400 °C | 0,45 × 365 ≈ 164 W | ≈ 164 Wh | ≈ 9 % |

La part perdue par heure est la même à toutes les températures : c'est `1/τ` (voir ci-dessous).

### 2.5 Constante de temps et refroidissement

Sans chauffe ni soutirage : `C · dT/dt = −UA · (T − T_air)`, d'où
`T(t) = T_air + (T_0 − T_air) · e^(−t/τ)` avec **`τ = C / UA = 18 350 / 0,45 ≈ 40 800 s ≈ 11,3 h`**.

| Temps après la fin de charge à 300 °C | T au cœur (estimation, modèle à une seule température) |
|---|---|
| 0 h | 300 °C |
| 3 h | 35 + 265 × e^(−3/11,3) ≈ **238 °C** |
| 6 h | 35 + 265 × e^(−6/11,3) ≈ 191 °C |
| 12 h | 35 + 265 × e^(−12/11,3) ≈ **127 °C** (arrondi à ≈ 125 °C dans le README) |
| 24 h | 35 + 265 × e^(−24/11,3) ≈ 67 °C |

**Comment la mesure donne `UA`** (essai E8) : on trace `ln(T − T_air)` en fonction du temps. Si le modèle
est bon, c'est une droite de pente `−1/τ`. Alors `UA = C / τ`. Comme `C` dépend de `c` (essai E2), on
vérifie `UA` d'une deuxième façon pendant les paliers de maintien (E6, E7) : en régime établi,
**puissance électrique moyenne = pertes**, donc `UA = P_moyenne / (T − T_air)`, sans avoir besoin de `C`.

Remarque : le sable conduit mal, donc le centre et le bord n'ont pas la même température. Le modèle à une
seule température est une approximation ; on l'applique à la **température moyenne** du sable (§6).

### 2.6 Température de la paroi extérieure

Surface extérieure de l'enveloppe (Ø 50 cm, hauteur ≈ 55 cm) : côté 2π × 0,25 × 0,55 ≈ 0,86 m², dessus et
dessous 2 × π × 0,25² ≈ 0,39 m², **total ≈ 1,25 m²**.
Échauffement de la paroi : `ΔT = P / (h · A) = 120 / (10 × 1,25) ≈ 10 K`, soit ≈ **45 °C** à l'ombre par
35 °C. **Au soleil**, la paroi peut dépasser 60 °C même à froid (tôle exposée à ≈ 1 000 W/m²) : la
peinture blanche ou aluminium limite cet effet, et l'exigence X8 se vérifie **à l'ombre**. Les points
chauds attendus sont les passages (tube, bornes) : protégés par des manchons et signalés.

### 2.7 Isolation renforcée (amélioration)

Laine de roche portée à 10 cm (total 15 cm) : côté ≈ 2,0 + ln(0,29/0,19)/(2π × 0,05 × 0,30) ≈ 2,0 + 4,5
= 6,5 K/W ; fond + couvercle ≈ (6,3 + 20) / 2 ≈ 13,1 K/W ; `UA ≈ (0,154 + 0,076) × 1,3 ≈ 0,30 W/K`, soit
**environ un tiers de pertes en moins** et `τ ≈ 17 h`. Enveloppe Ø ≈ 70 cm.

## 3. Chauffage

### 3.1 Pourquoi un fil réparti et pas une résistance au centre

Le temps pour que la chaleur traverse une épaisseur `L` de sable est de l'ordre de `L² / α`, avec la
diffusivité `α = k_s / (ρ · c) = 0,3 / (1 550 × 800) ≈ 2,4 × 10⁻⁷ m²/s` :
- `L` = 2,5 cm (écart entre deux anneaux de fil) : 0,025² / 2,4 × 10⁻⁷ ≈ 2 600 s ≈ **45 min** ;
- `L` = 14 cm (du centre à la paroi) : 0,14² / 2,4 × 10⁻⁷ ≈ 82 000 s ≈ **23 h**.

Avec **une seule résistance au centre** (Ø 2 cm, hauteur 21 cm, 300 W, soit ≈ 1 430 W/m), l'écart de
température entre la résistance et le sable à 14 cm serait, en régime établi, de l'ordre de
`q' · ln(r_2/r_1) / (2π · k_s) = 1 430 × ln(14/1) / (2π × 0,3) ≈ 2 000 K`. La résistance brûlerait bien avant
que le bord du sable chauffe. **D'où le fil réparti en 4 couches de 3 anneaux.**

### 3.2 Résistance d'un circuit

Section du fil Ø 1,2 mm : `S = π × (0,6 × 10⁻³)² ≈ 1,13 × 10⁻⁶ m²`.
Résistance linéique : `ρ / S = 1,45 × 10⁻⁶ / 1,13 × 10⁻⁶ ≈ 1,28 Ω/m`.

Une couche = 3 anneaux de rayons 2,5 ; 5,5 et 8,5 cm, plus les liaisons entre anneaux :
2π × (0,025 + 0,055 + 0,085) ≈ 1,04 m + ≈ 0,11 m de liaisons ≈ **1,15 m par couche**.
Un circuit = 2 couches ≈ **2,3 m** → `R ≈ 2,3 × 1,28 ≈ 2,95 Ω`.

**Queues froides** (sorties du fil vers les bornes, ≈ 15 cm de chaque côté) : le fil est replié en 3 brins
torsadés. Section × 3 → résistance par mètre ÷ 3 → avec le même courant, puissance par mètre ÷ 3
(`P' = R' · I²`) ; et comme la surface du faisceau est environ triplée, la puissance par cm² de fil est
÷ 9. Les queues froides restent donc bien moins chaudes que le fil chauffant. Elles ajoutent ≈ 2 × 0,15 × 1,28 / 3 ≈ 0,13 Ω (à inclure dans la
mesure de l'essai E3 : total ≈ 3,1 Ω avec les queues, à ajuster en coupant le fil).

### 3.3 Puissance avec l'alimentation de laboratoire 30 V / 10 A

Sans limitation : `I = U / R = 30 / 2,95 ≈ 10,2 A` → l'alimentation limite à **10 A**.
`P = R · I² = 2,95 × 10² ≈ 295 W` (tension aux bornes ≈ 29,5 V). La résistance du Kanthal A1 varie très
peu avec la température : la puissance reste quasi constante pendant toute la charge.
Pour la modélisation de la charge on prend **≈ 280 W utiles** (pertes dans les câbles, relais statique et
queues froides, hors du sable).

### 3.4 Puissance avec un panneau solaire en direct (sans régulateur)

Une résistance branchée sur un panneau fonctionne au point où la droite `I = U / R` croise la courbe I(U)
du panneau. La puissance est maximale si `R ≈ R_opt = U_mp / I_mp`.
- Panneau 60 cellules ≈ 330 Wc, `U_mp ≈ 32 V`, `I_mp ≈ 10,3 A` (exemple courant, **à relever sur
  l'étiquette**) : `R_opt ≈ 3,1 Ω`. Avec 2,95 Ω (+ queues + câbles ≈ 3,1 Ω), on est presque au point
  optimal : **≈ 90-95 % de la puissance maximale** en plein soleil, soit ≈ 270-300 W (estimation, à
  mesurer, essai E10).
- Panneau 72 cellules (`U_mp ≈ 37-40 V`, `I_mp ≈ 9-10 A`) : `R_opt ≈ 3,8-4,4 Ω`. Avec 2,95 Ω le panneau
  travaille côté « courant », loin de son point optimal (≈ 80 %). Allonger le circuit à ≈ 3,0-3,4 m de
  fil. **À décider quand le panneau sera connu.**
- **Attention, quand le soleil baisse** : le courant du panneau baisse proportionnellement au soleil, mais
  la résistance, elle, ne change pas : la tension tombe aussi (`U = R · I`) et la puissance `R · I²` baisse
  **comme le carré** du soleil, pas proportionnellement. Simulation (modèle de panneau à une diode, 60
  cellules, 330 Wc, résistance 3,1 Ω ; estimation) :

  | Soleil (% de 1 000 W/m²) | 100 % | 80 % | 60 % | 40 % | 20 % |
  |---|---|---|---|---|---|
  | Puissance sur la résistance | ≈ 294 W | ≈ 225 W | ≈ 129 W | ≈ 57 W | ≈ 14 W |
  | Puissance maximale du panneau | ≈ 296 W | ≈ 239 W | ≈ 180 W | ≈ 120 W | ≈ 59 W |

  Un régulateur MPPT éviterait cette perte, mais il est écarté (rubrique 5) : on accepte de perdre le matin
  et le soir, et on le **mesure** à l'essai E10.
- **Sécurité** : `U_co` d'un seul panneau ≈ 38-48 V, sous la limite de 60 V continu de la très basse
  tension. **Jamais deux panneaux en série.**

**Énergie solaire par jour** : un panneau de 330 Wc reçoit l'équivalent de ≈ 5,5-6 heures de plein soleil
par jour à Djibouti (≈ 5,5-6 kWh/m²/jour, à vérifier sur le Global Solar Atlas). Avec les pertes de
température des cellules (les panneaux perdent ≈ 0,4 %/°C au-dessus de 25 °C) et le fonctionnement sans
régulateur : ≈ 330 × 5,75 × 0,75 à 0,9 ≈ **1,4 à 1,7 kWh par jour au point de puissance maximale**
(estimation).

**Énergie réellement transmise à la résistance** (simulation simple : journée de 11 h, profil en demi-sinus,
5,75 kWh/m², température de cellule = air 35 °C + 31 K par kW/m², pertes `UA` = 0,45 W/K ; estimation) :

| Cas | Énergie à la résistance par jour | Température du sable en fin de journée |
|---|---|---|
| 1 panneau, résistance 3,1 Ω, 1er jour | ≈ 1,2-1,3 kWh (contre ≈ 1,75 kWh au point de puissance maximale) | **≈ 180-200 °C** (départ à 35 °C) |
| 1 panneau, plusieurs jours de suite | idem | plafond ≈ 215-220 °C (la nuit, le sable perd ≈ 130 °C) |
| 2 panneaux, un par circuit (jamais en série) | ≈ 2,6 kWh | ≈ 360 °C sans régulation : la consigne de 300 °C coupe |

**Conclusion** : avec **un seul** panneau de 330 Wc branché sur une résistance fixe, la batterie **n'atteint
pas 300 °C en une journée** (il faudrait ≈ 1,75 kWh à 280 W constants). Pour la démonstration solaire (E10) :
soit deux panneaux, soit un panneau complété par l'alimentation de laboratoire, soit plusieurs jours de
suite avec un seul panneau en acceptant ≈ 200-220 °C. Le résultat réel sera **mesuré**.

### 3.5 Charge du fil (vérification de sa température)

- Charge linéique : 300 W / 2,3 m ≈ **130 W/m**.
- Surface du fil : π × 1,2 × 10⁻³ × 2,3 ≈ 8,7 × 10⁻³ m² = 87 cm² → charge surfacique ≈ **3,5 W/cm²**.
- Le fil est dans une perle (air + céramique), elle-même dans le sable. L'écart sable → perle, sur
  ≈ 2,5 cm de sable autour de la perle (Ø ≈ 8 mm) : `130 × ln(25/4) / (2π × 0,3) ≈ 125 K`. S'y ajoute
  l'écart fil → perle (air et rayonnement dans le trou de la perle), mal connu.
- Estimation : fil **≈ 300-400 °C au-dessus du sable**, soit ≈ 600-800 °C quand le sable est à 300-400 °C.
  Le Kanthal A1 tient 1 400 °C : marge confortable. C'est ce que surveille T5 (sur une perle) et le
  thermostat REX-C100 (T7). Seuils : ESP32 à 700 °C sur T5, REX-C100 à 650 °C sur T7 (T7 est placé
  sur une perle de la couche 3, plus au cœur ; les deux réglages seront ajustés après l'essai E6 en
  regardant l'écart réel entre perles et sable). **Point de vigilance :** ces seuils sont proches de
  l'estimation du fil à 300 °C (≈ 600-700 °C) : un déclenchement **intempestif** est possible (sans
  danger : il faut réappuyer sur « marche »). On ne les relève qu'après mesure de l'écart perle / sable
  en E6, et jamais au-delà de ≈ 900 °C (les perles céramique tiennent ≥ 1 000 °C).

### 3.6 Durée de charge

Charge à puissance `P` constante, avec les pertes :
`C · dT/dt = P − UA · (T − T_air)` → `T(t) = T_air + (P / UA) · (1 − e^(−t/τ))`.
Durée pour atteindre `T` : **`t = τ · ln[ (P/UA) / (P/UA − (T − T_air)) ]`**.

Un circuit, `P ≈ 280 W`, `UA = 0,45 W/K` → `P/UA ≈ 622 K` (température maximale théorique au-dessus de
l'air si on chauffait sans fin, ≈ 657 °C) ; `τ = 11,3 h`.

| Cible | ΔT | Durée, 1 circuit (≈ 280 W) | Durée, 2 circuits (≈ 560 W = 2 × 280 W, `P/UA ≈ 1 244 K`) |
|---|---|---|---|
| 150 °C | 115 K | 11,3 × ln(622/507) ≈ **2,3 h** | ≈ 1,1 h |
| 250 °C | 215 K | 11,3 × ln(622/407) ≈ **4,8 h** | ≈ 2,1 h |
| 300 °C | 265 K | 11,3 × ln(622/357) ≈ **6,3 h** | ≈ 2,7 h |
| 400 °C | 365 K | 11,3 × ln(622/257) ≈ **10,0 h** | ≈ 3,9 h |

Attention : ce modèle suppose un sable de température uniforme. En réalité le sable près du fil sera plus
chaud que la moyenne, et le bord plus froid : on arrête la charge sur la consigne de **T1 (cœur)**, mais on
calcule l'énergie stockée avec la **température moyenne** (§6). La durée réelle sera un peu plus longue
(estimation : + 10 à 20 %).

**Énergie électrique d'une charge à 300 °C** (1 circuit) : ≈ 280 W × 6,3 h ≈ **1,75 kWh**, dont
≈ 1,35 kWh stockés et ≈ 0,4 kWh perdus pendant la charge.

## 4. Restitution par l'air

### 4.1 Tube et débit

- Tube cuivre Ø 12 × 1 mm : diamètre intérieur `D = 10,4 mm` (vérifier : certains tubes de 12 mm ont
  0,8 mm de paroi), section `S = π × 0,0052² ≈ 8,5 × 10⁻⁵ m²`.
- Spirale de 5 spires de rayon 11,5 cm : 5 × 2π × 0,115 ≈ 3,6 m dans le sable ; + 2 × 0,3 m de sorties
  → ≈ **4,2 m**.
- Débit nominal choisi : **0,75 L/s ≈ 2,7 m³/h** → vitesse à froid `v = 0,75 × 10⁻³ / 8,5 × 10⁻⁵ ≈
  8,8 m/s` ; débit massique `ṁ = 0,75 × 10⁻³ × 1,15 ≈ 0,86 g/s`.
- `ṁ · c_p ≈ 0,86 × 10⁻³ × 1 010 ≈ 0,87 W/K`.

### 4.2 Pertes de charge (choix de la soufflante)

Nombre de Reynolds à froid : `Re = ρ · v · D / μ = 1,15 × 8,8 × 0,0104 / 1,9 × 10⁻⁵ ≈ 5 500` →
écoulement turbulent. Coefficient de frottement (Blasius) `f = 0,316 · Re^(−0,25) ≈ 0,036`.
`ΔP = f · (L/D) · ρ · v² / 2 = 0,036 × (4,2 / 0,0104) × 1,15 × 8,8² / 2 ≈ 0,64 kPa` à froid.
L'air chaud est moins dense et va plus vite (à débit massique égal) : ≈ **0,7 à 0,9 kPa** avec les
coudes et les raccords (estimation). Un ventilateur de PC (≈ 20-50 Pa) ne fait rien passer : il faut une
**soufflante haute pression** (≈ 4 kPa à débit nul pour le type WS7040).

### 4.3 Échange de chaleur

- Côté air (Dittus-Boelter, air à ≈ 170 °C en moyenne, `μ ≈ 2,4 × 10⁻⁵`, `k_air ≈ 0,036`) :
  `Re = 4 · ṁ / (π · D · μ) ≈ 4 400`, `Nu = 0,023 · Re^0,8 · Pr^0,4 ≈ 0,023 × 820 × 0,87 ≈ 16`,
  `h = Nu · k_air / D ≈ 16 × 0,036 / 0,0104 ≈ 57 W/(m²·K)` (en régime de transition, valeur incertaine).
  Surface intérieure : π × 0,0104 × 3,6 ≈ 0,12 m² → `hA ≈ 6,8 W/K`.
- Côté sable (conduction du sable vers le tube, sur ≈ 3 cm autour du tube) :
  `R' = ln(30/6) / (2π × 0,3) ≈ 0,85 K·m/W` → pour 3,6 m : ≈ 0,24 K/W → conductance ≈ 4,2 W/K.
- Conductance totale : `1 / (1/6,8 + 1/4,2) ≈ 2,6 W/K`.
- **NTU** = 2,6 / 0,87 ≈ **3** → efficacité `ε = 1 − e^(−3) ≈ 0,95`.

### 4.4 Puissance restituée

`P_air = ε · ṁ · c_p · (T_sable − T_entrée)` :
- sable à 300 °C au contact du tube : 0,95 × 0,87 × 265 ≈ **220 W** ; air de sortie ≈ 35 + 0,95 × 265
  ≈ **285 °C** (d'où le risque de brûlure signalé en rubrique 13) ;
- la puissance **baisse** ensuite : le sable proche du tube se refroidit plus vite que la chaleur du centre
  n'arrive (diffusion lente, §3.1). Le tube est à r ≈ 11,5 cm, près de la paroi : il « voit » surtout la
  zone extérieure ;
- pour garder un air de sortie à une **consigne** (par exemple 180 °C), le programme augmente
  progressivement le débit (régulation PI, état `RESTITUTION`).

**Chaleur récupérable** : de 300 à 100 °C, `C × 200 K ≈ 3,7 MJ ≈ 1,0 kWh` au plus. Pendant la restitution
les pertes continuent (≈ 50-120 W) : la part réellement récupérée sera **mesurée** (essai E9) ;
estimation prudente 0,5-0,7 kWh.

### 4.5 Mesure du débit (étalonnage PWM → débit)

Méthode du sac (gratuite) : on enfile un sac poubelle de volume connu (par exemple 50 L, volume vérifié
avec un seau de 10 L) sur la sortie **froide** (réservoir froid) et on chronomètre le remplissage :
`débit = V / t`. On répète pour 4 ou 5 valeurs de PWM (20 à 100 %) et on trace la courbe. Le débit
massique à chaud se déduit en supposant que la soufflante, à vitesse donnée, pousse à peu près le même
débit **volumique d'air froid** (elle aspire l'air ambiant). Les pertes de charge plus fortes à chaud
réduisent un peu le débit : on vérifie au tachymètre que la vitesse de la soufflante ne chute pas.

## 5. Bilan énergétique d'un cycle (exemple, estimation)

| Poste | Formule | Valeur estimée |
|---|---|---|
| Électricité fournie (charge 35 → 300 °C) | mesurée par le PZEM-017 | ≈ 1,75 kWh |
| Chaleur stockée en fin de charge | `C · (T_moy − T_air)` | ≈ 1,35 kWh |
| Pertes pendant la charge | différence | ≈ 0,4 kWh |
| Pertes entre la fin de charge (16 h) et la restitution (19 h) | `C · (300 − 238)` | ≈ 0,3 kWh |
| Chaleur restituée de 19 h à ≈ 22 h | mesurée (`Σ P_air · Δt`) | ≈ 0,5-0,7 kWh |
| **Rendement global** chaleur utile / électricité | | **≈ 30-40 %** |

Le **bilan à vérifier à ± 15 %** (exigence X6) : `E_électrique = ΔQ_stockée + E_pertes + E_restituée`,
avec `E_pertes = Σ UA · (T_moy − T_air) · Δt` calculée avec le `UA` mesuré en E8.

## 6. Température moyenne du sable (pour l'énergie stockée)

Les thermocouples T1 (centre), T2 (r ≈ 7 cm) et T3 (r ≈ 12,5 cm) sont à mi-hauteur. Chacun représente un
anneau de sable ; on pondère par la **surface** (donc le volume) de cet anneau, rapportée au disque de
rayon 14 cm :

| Sonde | Anneau représenté | Fraction du volume |
|---|---|---|
| T1 | 0 à 3,5 cm | 3,5² / 14² ≈ **0,06** |
| T2 | 3,5 à 10 cm | (10² − 3,5²) / 14² ≈ **0,45** |
| T3 | 10 à 14 cm | (14² − 10²) / 14² ≈ **0,49** |

`T_moy,mi-hauteur = 0,06 · T1 + 0,45 · T2 + 0,49 · T3`.
Correction verticale par T4 (haut du sable, centre) : si T4 diffère beaucoup de T1, on prend
`T_moy ≈ T_moy,mi-hauteur + 0,25 · (T4 − T1)` (le haut représente environ un quart de la hauteur ;
coefficient à revoir après l'essai E6, en comparant avec un 2e thermocouple déplacé à la main entre deux
essais). **Énergie stockée** = `C · (T_moy − T_air)`.

## 7. Électronique et câbles

| Élément | Calcul | Résultat |
|---|---|---|
| Consommation de l'électronique | ESP32 ≈ 0,5 W + capteurs ≈ 0,2 W + soufflante 2-10 W + REX-C100 ≈ 3 W + bobine du contacteur 2-5 W | ≈ 10-20 W, négligeable devant 300 W |
| Chute de tension dans 2 × 5 m de câble 4 mm² à 10 A | `R = ρ_Cu · L / S = 0,0175 × 10 / 4 ≈ 0,044 Ω` → 0,44 V, 4,4 W | ≈ 1,5 % : acceptable |
| Câble silicone 2,5 mm² à 10 A | tenue en courant ≈ 25-30 A à l'air | marge large |
| Fusible gPV 15 A | 1,5 × courant nominal (10 A) ; inférieur au courant admissible du câble | correct |
| Relais statique 40 A à 10 A | chute ≈ 0,1-0,3 V (MOSFET) à 1,5 V (selon le modèle) → 1 à 15 W | dissipateur obligatoire ; mesurer sa température en E3 |
| Shunt 50 A / 75 mV à 10 A | 15 mV, 0,15 W | précision suffisante (≈ 1 %) |

## 8. Ce qui change à plus grande échelle

Pour un réservoir cubique de côté `a` : la chaleur stockée varie comme `a³`, les pertes comme `a²`.
Multiplier toutes les dimensions par 10 (avec la même épaisseur d'isolant) : stockage × 1 000, pertes
× 100 (environ), donc `τ` × 10 : ≈ 110 h, soit **plus de 4 jours**. Avec une isolation plus épaisse, le
gain est encore plus grand. C'est pourquoi les batteries de sable industrielles gardent leur chaleur des
semaines, et pourquoi le prototype, petit, perd ≈ 9 % par heure : **c'est normal et attendu**. La mesure de
`UA` et de `C` sur le prototype sert à **extrapoler** proprement.
