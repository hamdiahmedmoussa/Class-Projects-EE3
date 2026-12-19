# Calculs et dimensionnement (U-01)

Tous les chiffres de ce fichier sont des **estimations** faites avant les essais. Chaque résultat
sera comparé aux mesures (voir [`essais.md`](essais.md)) et corrigé ici, avec la date de la correction.

## 0. Constantes et formules utiles

| Grandeur | Valeur utilisée | Remarque |
|---|---|---|
| Chaleur latente de vaporisation de l'eau, L | ≈ 2 400 kJ/kg (2,4 MJ par litre) | 2 406 kJ/kg à 40 °C, 2 382 kJ/kg à 50 °C : on arrondit à 2 400 |
| 1 kWh | 3,6 MJ | |
| Énergie minimale pour évaporer 1 L | 2,4 / 3,6 ≈ **0,67 kWh/L** | Si la chaleur n'est utilisée qu'une seule fois |
| Constante des gaz, R | 8,314 J/(mol·K) | |
| Constante de la vapeur d'eau, R_v | 461,5 J/(kg·K) | |
| Masse molaire de l'eau, M | 0,018 kg/mol | |
| Diffusivité vapeur d'eau / air, D (vers 60 °C) | ≈ 2,9 × 10⁻⁵ m²/s | Ordre de grandeur |
| Conductivité thermique de l'air, k_air | ≈ 0,028 W/(m·K) | |
| Salinité de l'eau de mer (golfe de Tadjourah) | ≈ 36 à 40 g/L | **À mesurer** au réfractomètre (essai M0) |
| Taux de change | 1 USD ≈ 177,7 FDJ | Franc de Djibouti arrimé au dollar |
| Prix de l'électricité (2022) | ≈ 0,28 USD/kWh ≈ 50 FDJ/kWh | Source : Africa Energy Portal |

**Pression de vapeur saturante** (formule de Tetens, précise à mieux que 1 % entre 0 et 90 °C) :

```
p_sat(T) = 0,6108 × exp( 17,27 × T / (T + 237,3) )      en kPa, T en °C
```

| T (°C) | 25 | 30 | 35 | 40 | 45 | 50 | 55 | 60 | 65 | 70 | 75 | 80 | 90 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| p_sat (kPa) | 3,17 | 4,24 | 5,62 | 7,38 | 9,58 | 12,3 | 15,8 | 19,9 | 25,0 | 31,2 | 38,7 | 47,5 | 70,5 |

À retenir : **la pression de vapeur double à peu près tous les 12 à 16 °C** (12 °C vers 25 °C, 14 °C vers 40 °C, 16 °C vers 60 °C ; de 40 à 75 °C elle est multipliée par 5). C'est ce qui fait marcher
les deux procédés : l'eau s'évapore du côté chaud et se condense du côté froid.

**Humidité absolue de l'air** (grammes d'eau par m³ d'air) :

```
ρ_v = HR × p_sat(T) / (R_v × (T + 273,15))
```

**Point de rosée** (température à laquelle l'air commence à déposer de l'eau) :

```
γ = ln(HR) + 17,27 × T / (237,3 + T)        T_rosée = 237,3 × γ / (17,27 − γ)
```

## 1. Ressource solaire à Djibouti

- Irradiation globale horizontale moyenne : **≈ 6 kWh/m² par jour** (ordre de grandeur donné par le
  Global Solar Atlas pour la région de Djibouti ; **à confirmer** par nos propres mesures, essai M0).
- Éclairement au midi solaire par ciel clair : **≈ 900 à 1 000 W/m²**.
- Latitude ≈ 11,6° N : un capteur fixe incliné d'environ **12 à 15° vers le sud** reçoit un peu plus
  que l'horizontale sur l'année, et la pente aide l'eau condensée à s'écouler.

Énergie solaire reçue par jour sur une surface A :

```
E_jour = H × A        (H en kWh/m²/jour)
```

Pour le prototype, **A = 0,25 m²** (absorbeur de 0,5 m × 0,5 m) :
E_jour ≈ 6 × 0,25 = **1,5 kWh/jour = 5,4 MJ/jour** (estimation).

## 2. Volet A — dessalement de l'eau de mer

### 2.1 Indicateurs mesurés

| Indicateur | Formule | Unité |
|---|---|---|
| Production | m = masse d'eau distillée recueillie | L/jour (1 kg ≈ 1 L) |
| Productivité | m / A | L/(m²·jour) |
| Rendement solaire-vapeur | η = m × L / (H × A) | % (peut dépasser 100 % en multi-étages) |
| Taux de réutilisation (GOR) | GOR = η_multi / η_1 étage | sans unité |
| Énergie solaire par litre | H × A / m | kWh_solaire/L |
| Énergie électrique par litre | E_élec / m | kWh_élec/L (capteurs, ventilateur) |
| Qualité | TDS du distillat | mg/L (ppm) |

Un rendement de **plus de 100 %** n'est pas une erreur : dans un distillateur à plusieurs étages, la même
énergie solaire évapore l'eau plusieurs fois, car la chaleur libérée par la condensation d'un étage
chauffe l'étage suivant. On compare toujours à l'énergie solaire reçue.

### 2.2 Distillateur simple (référence)

Le distillateur à un bac est la solution connue : le rendement d'un bon distillateur simple est de
**30 à 40 %** dans la littérature (ordre de grandeur).

Avec η = 35 % et A = 0,25 m² :

```
m = η × H × A / L = 0,35 × 5,4 MJ / 2,4 MJ/kg ≈ 0,79 L/jour        (≈ 3,2 L/m²/jour)
```

**Estimation : 0,6 à 0,9 L/jour** pour le distillateur de référence de 0,25 m².

### 2.3 Distillateur multi-étages à chaleur localisée

Principe (voir README, rubrique 4) : un empilement de plaques fines séparées par des lames d'air de
quelques millimètres. Sous chaque plaque, une mèche imbibée d'eau de mer s'évapore ; la vapeur traverse
la lame d'air et se condense sur la plaque du dessous, qui se réchauffe et fait évaporer la mèche suivante.
La dernière plaque est refroidie par un dissipateur (ou par le réservoir d'eau de mer).

**Hypothèses**

| Hypothèse | Valeur | Justification |
|---|---|---|
| Température de l'absorbeur à midi | ≈ 75 °C | Absorbeur noir sous vitre, sans stagnation (l'eau évacue la chaleur) |
| Température du dernier condenseur | ≈ 40 °C | Air ambiant 32-38 °C à midi ; c'est la limite imposée par le climat de Djibouti |
| Nombre d'étages N | 4 (puis 3 à 5 pour comparer) | Écart total 35 °C partagé en ~9 °C par étage |
| Lame d'air δ (entre la face de la mèche et la plaque du dessous) | 4 mm (3 à 5 mm) | Plus fin = plus de vapeur transportée, mais risque de contact mèche-plaque (eau salée dans le distillat) |
| Absorption solaire (vitre + peinture) | ≈ 80 % | Vitre ≈ 90 % × peinture noire ≈ 90 % |
| Pertes (bords, fond, conduction dans l'air) | 20 à 40 % de la chaleur de chaque étage | Prototype artisanal |

**Vapeur transportée dans une lame d'air** (diffusion, avec correction de Stefan) :

```
j = D × M × Δp_sat / (R × T_moy × δ) × 1 / (1 − p_moy / P_atm)
```

Écarts de 8,75 °C par étage, δ = 4 mm (calcul fait avec la formule de Tetens) :

| Étage | T chaude → T froide (°C) | Δp_sat (kPa) | Flux de vapeur possible (kg/m²/h) | Fuite de chaleur par l'air (W/m²) |
|---|---|---|---|---|
| 1 | 75 → 66 | 12,2 | ≈ 2,9 | ≈ 61 |
| 2 | 66 → 58 | 8,7 | ≈ 1,9 | ≈ 61 |
| 3 | 58 → 49 | 6,1 | ≈ 1,2 | ≈ 61 |
| 4 | 49 → 40 | 4,2 | ≈ 0,8 | ≈ 61 |

Sous 1 000 W/m² avec 80 % absorbés, chaque étage doit évacuer environ 800 W/m², soit
800 / 2 400 000 × 3 600 ≈ **1,2 kg/m²/h**. Les étages chauds en sont largement capables, les étages
froids un peu moins : en réalité, les températures s'ajustent d'elles-mêmes (l'écart augmente dans les
étages froids). **Conclusions :**

1. Au-delà de 4 à 5 étages, le gain devient faible dans le climat de Djibouti, parce que le
   dernier condenseur ne peut pas descendre beaucoup sous 40 °C à midi.
2. **Refroidir le dernier étage est essentiel** : poser la dernière plaque sur le réservoir d'eau de mer
   (qui se préchauffe au passage) ou sur un dissipateur à ailettes à l'ombre.
3. La fuite de chaleur par conduction dans l'air (≈ 60 W/m² par étage, soit ≈ 8 % de 800 W/m²) reste
   acceptable avec δ = 4 mm ; avec δ = 2 mm elle doublerait.

**Production estimée** (A = 0,25 m², E = 5,4 MJ/jour) :

| Cas | Rendement total η | Production (L/jour) | Productivité (L/m²/jour) |
|---|---|---|---|
| Pessimiste (pertes fortes, 3 étages efficaces) | ≈ 70 % | ≈ 1,6 | ≈ 6,3 |
| Probable pour un premier prototype | ≈ 100 % | ≈ 2,2 | ≈ 9 |
| Optimiste (proche des prototypes de laboratoire publiés) | ≈ 150 % | ≈ 3,4 | ≈ 13,5 |

Calcul pour le cas probable : m = 1,00 × 5,4 / 2,4 = 2,25 L/jour.

**Objectif retenu pour le cahier des charges : au moins 1,5 L/jour** pour 0,25 m² par jour clair
(c'est-à-dire au moins le double du distillateur simple), visé 2 à 3 L/jour. Un module de 0,5 m²
donnerait donc « quelques litres par jour », comme annoncé dans le dossier de présentation.

### 2.4 Débit d'alimentation et sel

L'eau de mer contient ≈ 38 g/L de sels. Si l'on évapore trop d'eau dans une mèche, le sel se dépose
(le gypse, sulfate de calcium, précipite dès que l'eau est concentrée environ 3 à 4 fois) et bouche la mèche.

Règle : **taux de conversion ≤ 50 %** (on évapore au plus la moitié de l'eau qui entre).

```
débit d'alimentation ≥ 2 × production
```

Pour 2,2 L/jour de distillat : alimentation **≥ 4,5 L/jour**, soit environ 0,5 L/h pendant les 9 heures
utiles, partagée entre les 4 mèches (≈ 0,12 L/h par mèche). La saumure rejetée (≈ 2,3 L/jour, ≈ 75 g/L)
est recueillie dans un bidon et diluée avant d'être rendue à la mer.

Débit par goutteur réglable sous charge constante (réservoir à niveau constant par robinet à flotteur) :
à régler et mesurer à l'essai A3 (éprouvette + chronomètre).

### 2.5 Salinité du distillat

- Eau de mer : ≈ 38 000 mg/L. Distillat visé : **< 50 mg/L** (TDS), soit plus de 99,8 % de sel retiré.
- Si le TDS du distillat dépasse 50 mg/L, c'est presque toujours **une fuite** (mèche qui touche la plaque
  du dessous, éclaboussure, gouttière mal séparée), pas l'évaporation elle-même.
- Calcul inverse utile : si le distillat mesure 500 mg/L, cela correspond à ≈ 500 / 38 000 ≈ **1,3 %
  d'eau de mer** mélangée au distillat.

## 3. Volet B — eau tirée de l'air (dessiccant)

### 3.1 Humidité disponible

| Situation (hypothèse, à mesurer) | T (°C) | HR | Humidité absolue (g/m³) | Point de rosée (°C) |
|---|---|---|---|---|
| Côte, nuit d'hiver | 25 | 75 % | ≈ 17,3 | ≈ 20 |
| Côte, nuit humide | 28 | 70 % | ≈ 19,0 | ≈ 22 |
| Côte, nuit d'été | 32 | 55 % | ≈ 18,6 | ≈ 22 |
| Intérieur du pays, nuit | 25 | 40 % | ≈ 9,2 | ≈ 10,5 |
| Intérieur du pays, nuit sèche | 30 | 30 % | ≈ 9,1 | ≈ 10,5 |

Les valeurs de température et d'humidité ci-dessus sont des **hypothèses** : les vraies valeurs seront
mesurées par la station de l'essai M0 (et comparées aux données NASA POWER, à vérifier).

Pourquoi un dessiccant ? Pour condenser directement l'eau de l'air, il faudrait refroidir une surface
sous le point de rosée (10 à 22 °C), ce qui demande un réfrigérateur et donc de l'électricité. Le dessiccant
« stocke » l'humidité la nuit, puis le soleil la ressort le jour sous forme d'une vapeur **beaucoup plus
concentrée**, qui se condense sur une surface à la température ambiante.

### 3.2 Condition de condensation (le point clé à Djibouti)

Le jour, le lit de dessiccant chauffé au soleil libère de la vapeur. Elle ne se condense sur le condenseur
que si sa pression dépasse p_sat(T_condenseur). Le lit doit donc pouvoir garder sa vapeur à une humidité
relative (vue à la température du lit) d'au moins :

```
HR_lit ≥ p_sat(T_condenseur) / p_sat(T_lit)
```

| T lit | T condenseur | HR minimale au lit |
|---|---|---|
| 75 °C | 40 °C | 7,4 / 38,7 ≈ **19 %** |
| 90 °C | 40 °C | 7,4 / 70,5 ≈ **10,5 %** |
| 80 °C | 35 °C | 5,6 / 47,5 ≈ **12 %** |

Conséquence : le dessiccant ne peut pas être « vidé » en dessous de l'humidité qu'il retient à 10-20 % d'HR.
Seule la différence entre la quantité absorbée la nuit et ce reste est récupérable. **Il faut un lit le plus
chaud possible et un condenseur le plus froid possible** (à l'ombre, ailettes, ou refroidi par une réserve
d'eau qui s'est rafraîchie la nuit).

### 3.3 Capacité des matériaux (ordres de grandeur, à mesurer à l'essai B1)

| Matériau | Eau retenue à 60-70 % HR | Eau retenue à 10-20 % HR | Différence utile | Remarque |
|---|---|---|---|---|
| Gel de silice type A (blanc) | ≈ 0,25 à 0,30 g/g | ≈ 0,05 à 0,10 g/g | **≈ 0,15 à 0,20 g/g** | Sans danger, réutilisable, peu efficace en air sec |
| Composite CaCl₂ / vermiculite (≈ 50 % de sel) | ≈ 1 g/g ou plus | ≈ 0,2 à 0,4 g/g | **≈ 0,4 à 0,6 g/g** | Absorbe même à 30-40 % HR (le CaCl₂ devient liquide dès ≈ 30 % HR), mais corrosif et risque de fuite de saumure |

Ces valeurs sont des **ordres de grandeur tirés de la littérature** ; elles dépendent du produit acheté.

### 3.4 Production estimée du prototype

Lit de **2 kg** de dessiccant sur **0,5 m²** (bacs grillagés, couche ≈ 6 mm pour le gel de silice,
masse volumique apparente ≈ 0,7 kg/L → 2 kg ≈ 2,9 L).

| | Gel de silice | CaCl₂ / vermiculite |
|---|---|---|
| Eau absorbée la nuit (2 kg × différence utile) | ≈ 0,30 à 0,40 kg | ≈ 0,8 à 1,2 kg |
| Fraction réellement condensée et recueillie | ≈ 50 % (hypothèse) | ≈ 50 % (hypothèse) |
| **Production estimée** | **≈ 0,15 à 0,20 L/jour** | **≈ 0,4 à 0,6 L/jour** |

Le volet B produit donc **beaucoup moins** que le volet A pour la même surface. Son intérêt est ailleurs :
il fonctionne **sans mer, sans puits**. L'objectif du projet est de le mesurer honnêtement et de comparer.

**Air à faire passer la nuit** (gel de silice, 0,35 kg à capter, air de la côte à 17 g/m³, on capte
environ la moitié de la vapeur qui traverse le lit) :

```
V_air ≈ 0,35 kg / (0,017 kg/m³ × 0,5) ≈ 41 m³ en 12 h ≈ 3,5 m³/h
```

C'est peu : la convection naturelle à travers un lit mince peut suffire. Un petit ventilateur de 12 V
(≈ 1,2 W) est prévu pour l'essai B3 afin de voir s'il accélère l'absorption.

### 3.5 Énergie de désorption

Il faut fournir la chaleur latente plus la chaleur de liaison au dessiccant (≈ 2,8 à 3 MJ/kg au total pour
le gel de silice), plus la chaleur pour réchauffer le lit :

```
Q ≈ 0,35 kg × 2,9 MJ/kg + 2 kg × 0,92 kJ/(kg·K) × 50 K ≈ 1,0 + 0,09 ≈ 1,1 MJ
```

Énergie solaire captée par 0,5 m² avec un capteur à 40 % de rendement : 0,4 × 0,5 × 21,6 MJ ≈ **4,3 MJ**.
L'énergie suffit largement : **la limite est la quantité d'eau que le matériau absorbe la nuit**, pas le soleil.

Énergie solaire par litre (gel de silice) : 0,5 m² × 6 kWh/m² / 0,18 L ≈ **17 kWh_solaire/L** (estimation),
contre ≈ 0,7 kWh_solaire/L pour le volet A en multi-étages. C'est l'ordre de grandeur qu'il faudra confirmer.

## 4. Post-traitement de l'eau

### 4.1 Désinfection UV-C

- Dose recommandée pour la désinfection de l'eau : **≈ 40 mJ/cm²** (valeur de référence des normes de
  désinfection UV, à vérifier sur la fiche du module acheté).
- Dose reçue : `dose (mJ/cm²) = éclairement UV (mW/cm²) × temps (s)`.
- Le fabricant d'un module LED UV-C « à passage » indique un **débit maximal** pour une dose donnée :
  il faut **ne jamais dépasser ce débit**. Le débit est imposé par la hauteur d'eau et une vanne, et mesuré
  (éprouvette + chronomètre) à l'essai T1.
- L'UV ne marche que sur une eau **limpide** : le filtre à sédiments passe avant.

### 4.2 Reminéralisation

Le distillat ne contient presque pas de sels (< 50 mg/L) : il est fade et agressif pour les tuyaux. Une
cartouche de calcite (carbonate de calcium) lui redonne du calcium et du bicarbonate. Ordre de grandeur
attendu : TDS remonté à **≈ 30 à 100 mg/L** selon le temps de contact (à mesurer, essai T1).

## 5. Bilan électrique de l'instrumentation

Le procédé lui-même n'utilise **pas d'électricité** (alimentation par gravité). Seuls les capteurs,
l'enregistrement, le ventilateur du volet B et l'UV-C consomment.

| Charge | Puissance | Durée par jour | Énergie par jour |
|---|---|---|---|
| ESP32 + capteurs (mesure toutes les minutes, Wi-Fi coupé) | ≈ 0,5 W | 24 h | ≈ 12 Wh |
| Ventilateur 12 V du volet B (nuit) | ≈ 1,2 W | 10 h | ≈ 12 Wh |
| Module UV-C (traitement par lots) | ≈ 3 à 5 W | ≈ 0,5 h | ≈ 2,5 Wh |
| **Total** | | | **≈ 27 Wh/jour** (estimation) |

**Panneau** : 10 W × ≈ 5,5 h équivalentes plein soleil × 0,7 (pertes, chaleur, poussière, régulateur PWM)
≈ **38 Wh/jour** > 27 Wh/jour. Marge ≈ 40 %.

**Batterie** : LiFePO4 12,8 V / 6 Ah ≈ 77 Wh ; en n'utilisant que 80 % → ≈ 61 Wh, soit **≈ 2 jours
d'autonomie** sans soleil. Pendant les premiers essais à l'université, une alimentation USB 5 V sur
secteur suffit.

**Énergie électrique par litre** (cas probable du volet A seul, sans ventilateur) :
≈ 15 Wh / 2,2 L ≈ **0,007 kWh_élec/L**, fournie par le petit panneau. À comparer avec l'osmose inverse
(≈ 3 à 4 kWh/m³, soit ≈ 0,003 à 0,004 kWh/L, ordre de grandeur des grandes usines) : l'osmose inverse
reste plus sobre en électricité, mais elle exige le réseau, des pompes haute pression et un entretien
spécialisé. Le distillateur solaire, lui, n'a besoin d'**aucune électricité pour produire l'eau**.

## 6. Coût de l'eau produite (estimation)

| | Volet A (module 0,25 m²) | Volet B (module 0,5 m², gel de silice) |
|---|---|---|
| Coût du matériel propre au module (voir `materiel.md`) | ≈ 281 USD (≈ 49 900 FDJ) | ≈ 106 USD (≈ 18 800 FDJ) |
| Production supposée | 2 L/jour × 300 jours × 5 ans = 3 000 L | 0,18 L/jour × 300 × 5 = 270 L |
| **Coût par litre** (matériel seul, sans main-d'œuvre ni entretien) | **≈ 0,09 USD/L ≈ 17 FDJ/L** | **≈ 0,39 USD/L ≈ 70 FDJ/L** |

Le module A du prototype comprend le distillateur simple de référence et du matériel d'essai : un module
produit en série coûterait moins cher. Prix de l'eau en bouteille et tarif de l'ONEAD à Djibouti pour
comparaison : **À compléter** (relevés à faire par l'équipe).

## 7. Marges et sécurité des calculs

- Températures : l'absorbeur peut atteindre **≈ 100 °C ou plus s'il sèche** (mèches vides, stagnation).
  Les matériaux proches de l'absorbeur doivent tenir 120 °C (pas de PETG, pas de polystyrène).
- Charge sur le cadre (estimation) : vitre trempée 4 mm ≈ 2 500 kg/m³ × 0,004 m = 10 kg/m², × 0,36 m²
  ≈ 3,6 kg ; 5 plaques inox 0,5 mm (≈ 7 950 kg/m³ × 0,0005 m ≈ 4 kg/m²) de 0,3 m² ≈ 5 × 0,3 × 4 ≈ 6 kg ;
  eau dans les mèches ≈ 0,5 kg. Total ≈ 10 kg, plus l'isolant et le cadre lui-même : le module pèse
  **≈ 13 à 15 kg** (à peser). Le cadre doit porter **≈ 15 kg** avec marge et résister au vent (lester ou
  fixer au sol). *(Correction du 19/12/2026 : la première version comptait 2,5 kg/m² pour le verre, au
  lieu de 10 kg/m².)*
- Batterie : fusible de **5 A** près de la batterie (courant de charge maximal ≈ 0,6 A et consommation
  < 0,5 A : le fusible ne protège que contre le court-circuit).
