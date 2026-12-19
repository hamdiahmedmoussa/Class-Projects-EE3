# Calculs et dimensionnement (E-05)

**Toutes les valeurs de ce document sont des estimations** tant que les essais (`essais.md`) ne les ont
pas confirmées. Chaque section donne les hypothèses, la formule, le calcul et le résultat. Les calculs
numériques (couplage, puissances) ont été faits avec un petit script Python (méthode décrite aux § 4, 6
et 8) et **refaits le 19/12/2026** pour ce dossier ; ils sont à refaire avec les valeurs mesurées de L, R
et k. Convention : `V1 = (√2/π) · U_bus` est la valeur efficace du fondamental du signal carré d'un
demi-pont (0 à U_bus) ; la puissance reçue est `P = Vdc² / R_dc`.

## 1. Hypothèses de départ

| Hypothèse | Valeur | Commentaire |
|---|---|---|
| Fréquence de travail | f = 100 kHz, ω = 2πf ≈ 6,28 × 10⁵ rad/s | Ajustée ensuite à la résonance mesurée |
| Bobine (piste et véhicule identiques) | Spirale plate, N = 15 spires, Ø intérieur 40 mm, Ø extérieur 70 mm | Fil de Litz 0,1 mm × 60 brins, ≈ 1 mm par spire |
| Distance nominale bobine-bobine | 10 mm | 0,5 mm (support) + 2 mm (acrylique) + ≈ 6,5 mm (garde au sol) + 1 mm (support du récepteur) |
| Pas des bobines de la piste | 80 mm | 8 bobines → 640 mm équipés sur 1 200 mm |
| Qualité des bobines | Q ≈ 50 | Prudent pour du Litz à 100 kHz (valeur à mesurer en T0) |
| Bus continu de la piste | 15 V (6 V pour les premiers essais) | Alimentation de laboratoire limitée à 3 A |
| Chute d'une diode Schottky SS34 | ≈ 0,45 V | 2 diodes conduisent à la fois dans le pont |
| Pertes fixes de l'onduleur | ≈ 0,3 W | Drivers, commutation, temps mort (estimation) |
| Supercondensateurs | 2 × 25 F en série = 12,5 F, 5,2 V max utilisé (5,4 V nominal) | Équilibrage obligatoire |
| Masse du véhicule | ≈ 250 g | À peser |

## 2. Inductance d'une bobine plate (formule de Wheeler)

Pour une spirale plate (dimensions en pouces, résultat en µH) :

```
L = r² · N² / (8r + 11w)
```

- r = rayon moyen = (20 + 35)/2 = 27,5 mm = 1,083 in ;
- w = largeur de l'enroulement = 35 − 20 = 15 mm = 0,591 in ;
- N = 15.

```
L = 1,083² × 15² / (8 × 1,083 + 11 × 0,591) = 1,173 × 225 / (8,66 + 6,50) = 263,9 / 15,16 ≈ 17,4 µH
```

Réactance à 100 kHz : `X = ωL = 6,283 × 10⁵ × 17,4 × 10⁻⁶ ≈ 10,9 Ω`.

La formule de Wheeler est précise à quelques pour cent pour une spirale régulière ; l'enroulement à la
main sera moins régulier : **mesurer L sur chaque bobine** (essai T0) et recalculer les condensateurs.

## 3. Effet de peau, résistance et qualité Q

Profondeur de peau dans le cuivre :

```
δ = √(ρ / (π · f · μ0)) = √(1,72 × 10⁻⁸ / (π × 10⁵ × 1,257 × 10⁻⁶)) ≈ 0,21 mm
```

Un fil plein de 1 mm aurait donc sa partie centrale presque inutile à 100 kHz. Le **fil de Litz** est
fait de brins isolés de 0,1 mm (< 2δ) : tout le cuivre travaille.

- Section : 60 × π × (0,05 mm)² ≈ 0,47 mm².
- Longueur par bobine : 15 spires × π × 55 mm ≈ 2,6 m (+ 0,4 m de sorties).
- Résistance en continu : `R = ρ·l/S = 1,72 × 10⁻⁸ × 2,6 / 0,47 × 10⁻⁶ ≈ 0,095 Ω`.
- En alternatif, avec les effets de proximité entre spires, on suppose **R ≈ 0,22 Ω** (≈ 2,3 × la résistance continue, hypothèse prudente).
- Qualité : `Q = ωL / R ≈ 10,9 / 0,22 ≈ 50`.
- Densité de courant à 1,9 A : 1,9 / 0,47 ≈ 4 A/mm² : acceptable pour une bobine plate allumée par
  intermittence (à vérifier par l'essai d'échauffement T5).

## 4. Couplage k selon la distance et le décalage

### Méthode

L'inductance mutuelle entre deux bobines est calculée par la **formule de Neumann** :

```
M = (μ0 / 4π) · ∮∮ (dl1 · dl2) / |r1 − r2|
```

Chaque bobine est remplacée par 15 cercles concentriques (rayons de 20,5 à 34,5 mm), chaque cercle
découpé en 40 segments ; on somme sur toutes les paires de segments. Puis `k = M / L`, avec L = 17,4 µH.

Ce modèle « filaire » ignore l'épaisseur du fil : il **surestime k**, probablement de 10 à 20 %.

### Résultats (bobines face à face, centrées)

| Distance (mm) | 3 | 5 | 10 | 15 | 20 | 30 |
|---|---|---|---|---|---|---|
| M (µH) | 13,3 | 11,4 | 8,1 | 5,9 | 4,4 | 2,6 |
| k estimé | 0,77 | 0,66 | 0,46 | 0,34 | 0,25 | 0,15 |

### Résultats (distance 10 mm, décalage latéral)

| Décalage (mm) | 0 | 10 | 20 | 30 | 40 | 50 |
|---|---|---|---|---|---|---|
| M (µH) | 8,1 | 7,0 | 4,9 | 2,7 | 0,8 | −0,3 |
| k estimé | 0,46 | 0,40 | 0,28 | 0,15 | 0,05 | ≈ 0 (s'inverse) |

À 5 mm de distance : k ≈ 0,66 centré, 0,35 à 20 mm de décalage, 0,04 à 40 mm.

**À retenir :** k est divisé par deux environ dès que le décalage atteint 20 mm (≈ 0,3 fois le diamètre
extérieur), et devient nul vers 45 mm. Entre deux bobines de la piste (décalage de 40 mm par rapport à
chacune), le récepteur ne reçoit presque rien.

## 5. Rendement maximal entre deux bobines

Pour deux bobines compensées à la résonance, le rendement maximal (avec la charge optimale) est :

```
η_max = k²Q1Q2 / (1 + √(1 + k²Q1Q2))²
```

Avec Q1 = Q2 = 50 :

| k | 0,66 | 0,46 | 0,34 | 0,25 | 0,15 | 0,05 |
|---|---|---|---|---|---|---|
| k²Q² | 1 089 | 529 | 289 | 156 | 56 | 6,3 |
| η_max bobine → bobine | ≈ 94 % | ≈ 92 % | ≈ 89 % | ≈ 85 % | ≈ 77 % | ≈ 46 % |

C'est un **plafond** : il ne compte ni l'onduleur, ni le pont de diodes, ni le module CC/CV.

## 6. Pourquoi pas la compensation série-série (SS) sur la piste

Montage SS : un condensateur en série avec chaque bobine. À la résonance, avec une source de tension
fondamentale V1, une charge équivalente RL et R la résistance des bobines :

```
I1 = V1 · (R + RL) / (R(R + RL) + (ωM)²)        I2 = V1 · ωM / (R(R + RL) + (ωM)²)
```

Quand k (donc ωM) diminue, **I1 augmente**. Sans récepteur (M = 0) : `I1 = V1 / R`.

Calcul pour un bus de 12 V en demi-pont (V1 = (√2/π) × 12 ≈ 5,4 V efficaces), RL ≈ 8,1 Ω
(10 Ω en continu derrière le pont), condensateur série de 150 nF (Xc ≈ 10,6 Ω) :

| k | I1 (A eff.) | Tension sur C1 (V eff.) | P entrée (W) |
|---|---|---|---|
| 0,60 | 1,0 | 11 | 5 |
| 0,45 | 1,7 | 18 | 9 |
| 0,30 | 3,6 | 38 | 19 |
| 0,15 | 10 | 106 | 54 |
| 0,05 | 21 | 225 | 115 |
| 0 (pas de véhicule) | **25** | **≈ 260** | 133 |

Sur une piste segmentée, le récepteur passe forcément par des zones de faible couplage (entre deux
bobines) : la bobine encore allumée partirait en surintensité. **SS est refusée pour la piste** et
utilisée seulement à 6 V, courant limité à 1 A, pour la comparaison de l'essai T10.

## 7. Réseau LCC retenu (côté piste)

### Principe

```
 demi-pont ── Lf ──┬── C1 ── L1
                   Cf
                   ┴
```

Réglages :

```
ω² · Lf · Cf = 1                         (Lf et Cf résonnent à f0)
ωL1 − 1/(ωC1) = ωLf                      (la branche C1-L1 « vaut » Lf à f0)
```

Conséquence : le courant de la bobine de la piste vaut `I1 = V1 / (ωLf)`, **indépendant du véhicule**.

### Valeurs

On choisit ωLf ≈ 3,5 Ω pour obtenir I1 ≈ 1,9 A avec un bus de 15 V :

- `Lf = 3,52 / ω ≈ 5,6 µH` (valeur normalisée) ;
- `Cf = 1 / (ω² · Lf) = 1 / ((6,283 × 10⁵)² × 5,6 × 10⁻⁶) ≈ 452 nF` → 470 nF (2 × 220 nF + 33 nF,
  à ajuster) ;
- `1/(ωC1) = 10,93 − 3,52 = 7,41 Ω` → `C1 ≈ 215 nF` → 220 nF (2 × 100 nF + 22 nF) ;
- V1 = (√2/π) × 15 ≈ 6,75 V efficaces (fondamental du signal carré du demi-pont, condensateur de
  liaison inclus dans C1) ;
- `I1 = 6,75 / 3,52 ≈ 1,9 A` efficaces.

### Inductance Lf sur tore T106-2

AL ≈ 13,5 nH/spire² (Micrometals, matériau 2) :

```
N = √(L / AL) = √(5,6 × 10⁻⁶ / 13,5 × 10⁻⁹) ≈ 20 spires
```

Bobiner 22 spires, mesurer, puis retirer des spires jusqu'à 5,6 µH. Le matériau 2 (poudre de fer) a peu
de pertes à 100 kHz et ne sature pas à 2-3 A.

### Contraintes sur les composants (bus 15 V)

| Composant | Grandeur | Valeur estimée | Choix |
|---|---|---|---|
| Bobine L1 | Tension `ωL1 · I1` | ≈ 21 V eff. (30 V crête) | Isolation du Litz suffisante |
| C1 | Tension `I1 / (ωC1)` ; courant | ≈ 14 V eff. ; 1,9 A | Film ≥ 250 V, **2-3 en parallèle** pour partager le courant (vérifier le courant admissible à 100 kHz sur la fiche) |
| Cf | Tension ≈ V1 | ≈ 7 V eff. | Film ≥ 250 V |
| Lf | Courant d'entrée (alternatif, dans Lf et les MOSFET ; le courant moyen du bus vaut `P_entrée / 15 V` ≈ 1,2 A) | ≤ 2,6 A eff. (k = 0,66) | Litz, tore T106-2 |
| Pertes de L1 allumée à vide | `R · I1²` | ≈ 0,22 × 1,9² ≈ 0,8 W | Une seule bobine allumée, extinction après 0,5 s |
| MOSFET IRFZ44N | Conduction `Rds · I²` | < 0,1 W | Pas de radiateur prévu (vérifier < 60 °C en T5) |

### Alimentation des drivers (correction du 19/12/2026)

L'IR2184 demande **VCC = 10 à 20 V**. Il ne peut donc pas être alimenté par un bus de 6 V (premiers
essais) : les drivers sont alimentés par une source **12 V séparée** (2ᵉ sortie de l'alimentation de
laboratoire ou module abaisseur), qui sert aussi à charger le condensateur de bootstrap. À 12 V de
tension de grille, l'IRFZ44N (VGS(th) 2-4 V) est bien saturé. Le bus de puissance peut alors valoir 6 V
puis 15 V sans toucher au circuit de commande.

### Commutation douce

À f0 exacte, l'entrée du réseau LCC est purement résistive. Pour que les MOSFET commutent à tension
nulle (moins de pertes, moins de parasites), on travaille **légèrement au-dessus de la résonance**
(f ≈ 1,02 à 1,05 × f0) ou avec un Lf légèrement plus grand : à l'oscilloscope, le courant doit être un peu
**en retard** sur la tension du point milieu.

Temps mort de l'IR2184 ≈ 0,4 µs, soit 8 % d'une demi-période de 5 µs : acceptable.

### Résolution de fréquence de l'ESP32

Horloge du LEDC 80 MHz : à 100 kHz, une période vaut 800 coups d'horloge (résolution ≈ 9,6 bits), le
rapport cyclique de 50 % est exact. Le réglage de la fréquence se fait par pas de l'ordre de 0,1 kHz
(à vérifier avec l'oscilloscope).

## 8. Côté véhicule : condensateur C2, redressement, tension reçue

### C2

```
C2 = 1 / (ω² · L2) = 1 / ((6,283 × 10⁵)² × 17,4 × 10⁻⁶) ≈ 146 nF → 150 nF (100 + 47 nF)
f0 = 1 / (2π √(17,4 µH × 150 nF)) ≈ 98,5 kHz
```

### Source vue par le véhicule

Avec le réseau LCC, la bobine du véhicule voit une **source de tension** `V2 = ωM · I1 = k · ωL · I1`.
À travers le pont de diodes et le condensateur de filtrage, une charge continue R_dc équivaut à une
résistance alternative `R_ac = 8/π² · R_dc ≈ 0,81 · R_dc`.

```
I2 = V2 / (R2 + R_ac)        P_ac = I2² · R_ac        Vdc ≈ (π / (2√2)) · I2 · R_ac − 2 × 0,45 V
```

### Résultats (bus 15 V, I1 ≈ 1,9 A, Q = 50, pertes fixes de l'onduleur 0,3 W)

Charge continue équivalente R_dc = 14 Ω (le module CC/CV qui tire ≈ 6 W sous ≈ 9 V). Modèle : pertes
de la bobine de piste `R·I1²`, pertes de la bobine du véhicule `R·I2²`, pertes fixes de l'onduleur 0,3 W,
chute de 0,9 V dans le pont de diodes. `P reçue = Vdc² / R_dc`, `η = P reçue / P entrée`.

| k (distance, centré) | P entrée (W) | Vdc (V) | P reçue DC (W) | η DC-DC |
|---|---|---|---|---|
| 0,66 (5 mm) | ≈ 17 | ≈ 14,0 | ≈ 14 | ≈ 81 % |
| 0,52 (≈ 8 mm) | ≈ 11 | ≈ 10,9 | ≈ 8,4 | ≈ 76 % |
| 0,46 (10 mm) | ≈ 9,0 | ≈ 9,5 | ≈ 6,5 | ≈ 72 % |
| 0,34 (15 mm) | ≈ 5,4 | ≈ 6,8 | ≈ 3,3 | ≈ 61 % |
| 0,25 (20 mm) | ≈ 3,4 | ≈ 4,8 | ≈ 1,6 | ≈ 47 % |
| 0,15 (30 mm) | ≈ 1,9 | ≈ 2,5 | ≈ 0,4 | ≈ 23 % |
| 0 (pas de véhicule) | ≈ 1,1 | 0 | 0 | 0 |

Si `k` est surestimé de 15 % (voir § 4), à 10 mm : `k = 0,39` → P reçue ≈ 4,5 W, η ≈ 67 %.

Ces rendements sont des **plafonds du modèle** (pas de pertes de commutation détaillées, Q supposé, pas
de pertes du module CC/CV, qui valent encore ≈ 10 à 15 %). On attend en pratique **50 à 65 %** à 10 mm :
c'est l'exigence X3 (≥ 50 %).

Le module CC/CV limité à 5,2 V × 1 A ≈ 5,2 W en sortie (≈ 6 W en entrée) plafonne la puissance reçue :
à 10 mm, **≈ 4,5 à 6 W** selon que `k` est surestimé ou non (6,5 W calculés sans plafond).

### Courant d'entrée maximal

À 5 mm (k ≈ 0,66) et charge de 14 Ω : P entrée ≈ 17 W, donc courant **moyen du bus** ≈ 17 / 15 ≈ 1,2 A
(le courant alternatif de 2,6 A eff. ne circule que dans Lf et les MOSFET : *erreur corrigée, le dossier
confondait les deux*). L'INA219 (3,2 A max) et le fusible de 3 A conviennent largement ; on garde la règle
« ne pas descendre sous 6 mm de distance à 15 V » par prudence (MOSFET, Lf).

### Tension à vide (véhicule arrêté, supercondensateurs pleins)

La distance minimale mécanique est ≈ 8 mm (k ≈ 0,55 au plus). Tension crête à vide :

```
V2 crête = k · ωL · I1 · √2 = 0,55 × 10,9 × 1,9 × 1,414 ≈ 16 V
```

D'où : diode TVS **SMBJ20A** (claquage ≈ 22 V, ne conduit pas en fonctionnement normal), condensateur
35 V, module CC/CV accepté jusqu'à 35-40 V, INA219 (bus ≤ 26 V). La piste éteint la bobine quand le
véhicule annonce 5,2 V.

### Seuil de recharge

Le module CC/CV a besoin d'environ 1,5 V de marge au-dessus de sa sortie : à 5,2 V de consigne, il lui
faut Vdc ≳ 6,7 V, soit **k ≳ 0,34** (modèle ci-dessus). À 10 mm de distance, cela correspond à un décalage d'environ
**± 15 mm** ; si `k` est surestimé de 15 %, il faut `k` calculé ≳ 0,40 et le décalage admis tombe à
environ **± 10 mm**. Quand les supercondensateurs sont peu chargés (3 V par exemple), le module laisse passer du
courant dès que Vdc dépasse ≈ 4 V : la zone utile s'élargit.

## 9. Supercondensateurs : énergie et temps de charge

- Capacité série : `C = 25 / 2 = 12,5 F`.
- Énergie utile entre 5,2 V (consigne) et 2,0 V (tension minimale de l'élévateur MT3608) :

```
E = ½ · C · (V_max² − V_min²) = 0,5 × 12,5 × (27,04 − 4,0) ≈ 144 J
```

- Temps de charge à courant constant de 1 A (sortie du module, sans compter la consommation du véhicule
  pendant la charge) :

```
t = C · ΔV / I = 12,5 × (5,2 − 2,0) / 1 ≈ 40 s
```

- Mesure de la capacité réelle (essai T6) : même formule à l'envers, `C = I · t / ΔV`.

## 10. Consommation et autonomie du véhicule

| Poste | Hypothèse | Puissance |
|---|---|---|
| ESP32-C3 en émission ESP-NOW + INA219 | ≈ 70 mA sous 5 V | ≈ 0,35 W |
| 2 moteurs N20 sous 5 V, à 0,3 m/s | ≈ 0,12 A chacun (à mesurer) | ≈ 1,2 W |
| DRV8833 (pertes de conduction) | ≈ 0,05 W | ≈ 0,05 W |
| Rendement de l'élévateur MT3608 | ≈ 85 % | — |
| **Total pris aux supercondensateurs** | (0,35 + 1,2 + 0,05) / 0,85 | **≈ 1,9 W** |

Résistance au roulement (vérification) : `P = Crr · m · g · v = 0,03 × 0,25 × 9,81 × 0,3 ≈ 0,02 W` :
négligeable ; ce sont les pertes du moteur et de l'électronique qui comptent.

Autonomie : `144 J / 1,9 W ≈ 76 s`, soit ≈ 23 m à 0,3 m/s (≈ 19 passages de 1,2 m sans recharge).

Vitesse maximale (vérification) : roue Ø 34 mm à 300 tr/min sous 6 V →
`v = π × 0,034 × 300/60 ≈ 0,53 m/s` ; un peu moins sous 5 V et en charge.

## 11. Bilan d'énergie d'un passage

Puissance reçue selon la position le long de la piste (distance 10 mm, R_dc 14 Ω, modèle du § 8). Le
récepteur est à l'écart `x` du centre de la bobine allumée, de 0 à 40 mm (il change de bobine à 40 mm) :

| Écart au centre de la bobine (mm) | 0 | 10 | 20 | 30 | 40 |
|---|---|---|---|---|---|
| k (modèle filaire) | 0,46 | 0,40 | 0,28 | 0,15 | 0,05 |
| P reçue DC (W), modèle filaire | ≈ 6,5 | ≈ 4,9 | ≈ 2,1 | ≈ 0,5 | ≈ 0 |
| P reçue DC (W), `k × 0,85` | ≈ 4,5 | ≈ 3,4 | ≈ 1,4 | ≈ 0,3 | 0 |

Puissance moyenne sur un pas de 80 mm (méthode des trapèzes, de 0 à 40 mm ; le profil est symétrique) :

```
modèle filaire : P_moy ≈ (6,5/2 + 4,9 + 2,1 + 0,5 + 0/2) × 10 / 40 ≈ 2,7 W
k × 0,85       : P_moy ≈ (4,5/2 + 3,4 + 1,4 + 0,3 + 0/2) × 10 / 40 ≈ 1,8 W
```

Avec le cas prudent (**P_moy ≈ 1,8 W** sur la partie équipée) :

| | Calcul | Résultat estimé |
|---|---|---|
| Énergie reçue sur les 8 bobines à v = 0,3 m/s | 1,8 W × 0,64 m / 0,3 m/s | ≈ 3,9 J |
| Énergie consommée sur 1,2 m à 0,3 m/s | 1,9 W × 1,2 m / 0,3 m/s | ≈ 7,6 J |
| Rapport reçu / consommé | 3,9 / 7,6 | ≈ 0,5 |

(avec le modèle filaire non corrigé : ≈ 5,8 J reçus, rapport ≈ 0,75.)

Si la consommation du véhicule ne dépend presque pas de la vitesse (électronique et pertes à vide des
moteurs), le rapport ne dépend pas non plus de la vitesse : `(1,8 × 0,64) / (1,9 × 1,2) ≈ 0,5`. Pour un
bilan nul avec des bobines identiques au même pas, il faudrait une part équipée de `1,9 / 1,8 ≈ 105 %`
(cas prudent) ou `1,9 / 2,7 ≈ 70 %` (modèle filaire) : **la piste entièrement équipée ne suffirait pas**
dans le cas prudent. Il faut donc un meilleur couplage moyen (bobines rectangulaires, ferrite, deux
bobines allumées ensemble). Ce calcul suppose aussi une charge constante de 14 Ω : quand `Vdc` passe sous
≈ 6,7 V, le module CC/CV ne charge plus (supercondensateurs pleins de 5,2 V) : le bilan réel peut être
**plus faible** ; avec des supercondensateurs à 3,5 V, il peut être meilleur. **C'est l'hypothèse que
l'essai T9 doit confirmer ou infirmer.**

Rendement dynamique d'un passage :

```
η_dyn = E_reçue / E_entrée = ∫ P_reçue dt / ∫ P_entrée dt
```

Il sera **plus faible** que le rendement statique centré, car la bobine allumée consomme ses pertes à vide
(≈ 1,1 W) même quand le récepteur est loin de son centre. Rapport des moyennes du modèle : ≈ 58 % (modèle
filaire), ≈ 51 % (`k × 0,85`) ; estimation grossière : **≈ 40 à 55 %**.

## 12. Commutation : contraintes de temps

- À 0,5 m/s (vitesse maximale), le véhicule parcourt un pas de 80 mm en 160 ms.
- L'interruption du capteur Hall et la bascule des broches SD prennent quelques microsecondes : la
  contrainte de 5 ms (exigence X8) est très large.
- Extinction de sécurité : si aucun nouveau capteur ne se déclenche en 0,5 s (soit un véhicule à moins de
  0,16 m/s, ou arrêté), la bobine s'éteint, sauf en mode statique explicitement demandé. En mode
  dynamique à 0,1 m/s (800 ms par pas), ce délai doit être porté à ≈ 1 s ou remplacé par le test « pas de
  puissance reçue » (télémétrie) : à régler pendant l'essai T7.

## 13. Champ magnétique et exposition

Champ au centre d'une bobine (approximation d'une spire de rayon moyen 27,5 mm, courant crête
1,9 × √2 ≈ 2,7 A) :

```
B ≈ μ0 · N · I / (2r) = 1,257 × 10⁻⁶ × 15 × 2,7 / (2 × 0,0275) ≈ 0,9 mT (crête)
```

Sur l'axe, loin de la bobine (z ≫ r) : `B ≈ μ0 · N · I · r² / (2 z³)` :

| Distance z | 10 cm | 20 cm |
|---|---|---|
| B crête estimé | ≈ 19 µT | ≈ 2,4 µT |

Le niveau de référence ICNIRP 2010 pour le public, de 3 kHz à 10 MHz, est de 27 µT (valeur **efficace**).
Les valeurs ci-dessus sont des valeurs de crête : 19 µT crête à 10 cm = 13,5 µT efficaces, soit la moitié
du niveau de référence ; le niveau de 27 µT efficaces (38 µT crête) est atteint vers 8 cm de la bobine
(calcul sur l'axe, approximation de bobine ponctuelle, peu précise si près). On garde 10 cm comme règle
simple (valeurs à confirmer avec un appareil de mesure si possible). D'où la règle : mains à plus de 10 cm des bobines actives, pas de porteur d'implant
électronique à proximité.

## 14. Coût de l'énergie des essais

```
100 h × 10 W = 1 kWh ;  1 kWh × 0,28 USD/kWh ≈ 0,28 USD ≈ 50 FDJ   (0,28 × 177,7 ≈ 49,8)
```

(prix de 2022, Africa Energy Portal ; 1 USD ≈ 177,7 FDJ).

## 15. À recalculer après les mesures

| Valeur mesurée | Ce qu'il faut recalculer |
|---|---|
| L de chaque bobine (T0) | C1, C2, Cf, f0 |
| Q (T0) | η_max, pertes à vide, échauffement |
| k mesuré (T3, T4) | Puissances, seuil de recharge, bilan d'un passage |
| Consommation réelle du véhicule (T8) | Autonomie, bilan d'un passage, part de piste à équiper |
