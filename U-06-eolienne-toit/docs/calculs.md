# Calculs de l'éolienne de toit (U-06)

Tous les résultats sont des **estimations** : ils seront remplacés par les mesures (essais E2 à E14).
Quand une mesure s'écarte de plus de 30 % d'une estimation, chercher pourquoi avant de continuer.

Notations : v vitesse du vent (m/s), ρ masse volumique de l'air (kg/m³), A surface balayée (m²),
ω vitesse angulaire (rad/s), n vitesse de rotation (tr/min), avec ω = 2π · n / 60.

## 1. Hypothèses

| Grandeur | Valeur retenue | Justification |
|---|---|---|
| Masse volumique de l'air (production) | ρ = 1,15 kg/m³ | ρ = p / (R · T) = 101 325 / (287 × 308) ≈ 1,15 à 35 °C au niveau de la mer |
| Masse volumique de l'air (efforts) | ρ = 1,2 kg/m³ | Cas défavorable (air plus frais, donc plus dense) |
| Rotor | Savonius 2 étages, D = 1,0 m, H = 1,0 m (2 × 0,5 m), décalés de 90° | Choix de conception (README, rubrique 5) |
| Surface balayée | A = D × H = 1,0 m² | — |
| Coefficient de puissance | Cp = 0,15 (variante 0,20) | Ordre de grandeur de la revue d'Akwa et al. (2012) : 0,15 à 0,25 pour un Savonius classique ; prudence pour un rotor artisanal. Toujours Cp ≤ 0,593 (limite de Betz) |
| Vitesse spécifique au meilleur point | λ = 0,8 | Valeur courante pour un Savonius (0,7 à 1,0) |
| Rendement de la courroie | 0,90 | Courroie crantée, petites poulies |
| Rendement du générateur | 0,75 | Petit générateur à aimants, en charge partielle |
| Rendement pont de diodes + régulateur | 0,85 | Chutes de tension des diodes à ≈ 13 V |
| Rendement électrique total | η = 0,90 × 0,75 × 0,85 ≈ **0,57** | À mesurer en E4 et E7 |
| Distribution du vent | Weibull k = 2 (Rayleigh), variantes k = 1,5 et 2,5 | Pas encore de mesure ; E2 donnera k et c |
| Vent moyen à hauteur du rotor | 4 scénarios : 3 (défavorable), 4, 5, 6 m/s | **Inconnu** : c'est l'objet de la campagne E2. Aucun chiffre de site n'est retenu avant mesure (Global Wind Atlas : À compléter) ; sur un toit de ville, 3 à 5 m/s est l'hypothèse prudente |
| Vent de démarrage de la charge | 3,5 m/s | Dépend du générateur et du rapport (section 4) |
| Puissance plafonnée | 85 W au-delà de 12 m/s | Limite du régulateur, vitesse du rotor maîtrisée |
| Freinage | Au-delà de 15 m/s (moyenne 10 min) | Seuil du frein (README, rubrique 10) |
| Vent de survie | 40 m/s (144 km/h), rotor freiné | Hypothèse prudente, **à comparer aux rafales records de Djibouti** (Météo Djibouti : À compléter) |

## 2. Puissance et courbe de puissance

```
P_vent = ½ · ρ · A · v³
P_rotor = Cp · P_vent
P_électrique = η · P_rotor = ½ · 1,15 · 1,0 · 0,15 · 0,57 · v³ ≈ 0,049 · v³   (W)
```

| v (m/s) | P_vent (W) | P_rotor (W) | P_électrique (W) | Rotor (tr/min) | Générateur, rapport 1:6 (tr/min) |
|---|---|---|---|---|---|
| 3 | 16 | 2,3 | 1,3 (pas de charge) | 46 | 275 |
| 3,5 | 25 | 3,7 | 2,1 | 53 | 321 |
| 4 | 37 | 5,5 | 3,2 | 61 | 367 |
| 5 | 72 | 10,8 | 6,2 | 76 | 458 |
| 6 | 124 | 18,6 | 10,7 | 92 | 550 |
| 7 | 197 | 29,6 | 17,0 | 107 | 642 |
| 8 | 294 | 44,2 | 25,3 | 122 | 733 |
| 9 | 419 | 62,9 | 36,1 | 138 | 825 |
| 10 | 575 | 86,2 | **49,5** | 153 | 917 |
| 11 | 765 | 114,8 | 65,9 | 168 | 1 008 |
| 12 | 994 | 149,0 | **85,5** | 183 | 1 100 |
| 13 à 15 | — | — | plafonnée ≈ 85 | 199 à 229 | 1 190 à 1 375 |
| > 15 (moyenne 10 min) | — | — | 0 (frein serré) | rotor freiné, lent | — |

**Contrôle avec la limite de Betz** (P_max = 0,593 · P_vent) : à 10 m/s, P_vent = ½ · 1,15 · 1 · 10³ = 575 W,
Betz ≈ 341 W, notre rotor (Cp = 0,15) ≈ 86 W, soit ≈ 25 % de la limite théorique : cohérent avec un
rotor à traînée. Tout Cp mesuré > 0,3 doit faire chercher une erreur de mesure (vent, ρ, surface).

Vitesse du rotor : ω = λ · v / R = 0,8 · v / 0,5 = 1,6 · v rad/s, soit n = 60 · ω / (2π) ≈ **15,3 · v**
tr/min.

Couple sur l'arbre du rotor : T = P_rotor / ω. À 12 m/s : T = 149 / 19,2 ≈ **7,8 N·m** ; côté générateur
(rapport 6, rendement 0,9) : ≈ 7,8 × 0,9 / 6 ≈ **1,2 N·m**.

## 3. Énergie produite sur l'année

### Loi de Weibull

La fréquence des vitesses de vent suit en général une loi de Weibull :

```
f(v) = (k / c) · (v / c)^(k−1) · exp(−(v / c)^k)
c = v_moyen / Γ(1 + 1/k)            (pour k = 2 : c ≈ 1,128 · v_moyen)
P_moyenne = ∫ P_électrique(v) · f(v) dv       (intégrale calculée numériquement, pas de 0,01 m/s)
E_an = P_moyenne × 8 760 h
```

Remarque utile : pour k = 2, la moyenne de v³ vaut ≈ 1,91 × v_moyen³. Le vent « moyen » sous-estime
donc beaucoup l'énergie : il faut **toujours** calculer avec la distribution, jamais avec la moyenne seule.

### Résultats (Cp = 0,15, k = 2)

| Vent moyen | Puissance électrique moyenne | Énergie par jour | Énergie par an | Temps de production (v entre 3,5 et 15 m/s) | Temps freiné |
|---|---|---|---|---|---|
| 3 m/s (défavorable) | ≈ 2,1 W | ≈ 51 Wh | ≈ 19 kWh | ≈ 34 % | ≈ 0 % |
| 4 m/s | ≈ 5,7 W | ≈ 137 Wh | ≈ 50 kWh | ≈ 55 % | ≈ 0 % |
| 5 m/s | ≈ 11,1 W | ≈ 268 Wh | ≈ 98 kWh | ≈ 68 % | ≈ 0,1 % |
| 6 m/s | ≈ 17,6 W | ≈ 422 Wh | ≈ 154 kWh | ≈ 76 % | ≈ 0,7 % |

### Sensibilité (énergie par an en kWh)

| Vent moyen | k = 1,5, Cp 0,15 | k = 1,5, Cp 0,20 | k = 2, Cp 0,15 | k = 2, Cp 0,20 | k = 2,5, Cp 0,15 | k = 2,5, Cp 0,20 |
|---|---|---|---|---|---|---|
| 4 m/s | 67 | 89 | **50** | 66 | 41 | 54 |
| 5 m/s | 111 | 148 | **98** | 130 | 83 | 111 |
| 6 m/s | 150 | 200 | **154** | 205 | 142 | 190 |

### Vitesses de vent réalistes : part du temps au-dessus d'un seuil (Rayleigh, k = 2)

| Vent moyen | > 3,5 m/s | > 8 m/s | > 10 m/s | > 12 m/s | > 15 m/s |
|---|---|---|---|---|---|
| 3 m/s | 34 % | 0,4 % | 0,02 % | ≈ 0 | ≈ 0 |
| 4 m/s | 55 % | 4,3 % | 0,7 % | 0,09 % | ≈ 0 |
| 5 m/s | 68 % | 13 % | 4,3 % | 1,1 % | 0,09 % |
| 6 m/s | 76 % | 25 % | 11 % | 4,3 % | 0,7 % |

Lecture : les valeurs « de catalogue » (50 W à 10 m/s, 85 W à 12 m/s) ne sont atteintes que quelques
% du temps, voire jamais sur un toit peu venté ; la production vient surtout des vents de 4 à 8 m/s.
Conséquences : (1) E10 ne pourra remplir l'intervalle 10 m/s (≥ 30 min) que si le site est assez venté,
sinon compléter par E8 et par la maquette ; (2) le frein par vent fort (15 m/s en moyenne 10 min) se
déclenche rarement : il faut prévoir de le **tester volontairement** (seuil abaissé en E8) ; (3) les
rafales du Khamsin (été) ne suivent pas une loi de Rayleigh : à relever en E2. Ce sont des
estimations de distribution, pas des mesures de Djibouti.

Conclusion : l'incertitude vient d'abord du **vent moyen** (facteur 3 entre 4 et 6 m/s, facteur ≈ 8 entre 3 et 6 m/s), puis du Cp.
D'où l'ordre du plan : **mesurer le vent d'abord**.

### Effet du toit

Sur un toit, le vent est **ralenti et turbulent** près de la surface, surtout près du bord face au vent
(zone de décollement). Règles appliquées : rotor le plus haut possible (bas du rotor à ≈ 1,2 m au-dessus
du toit), plutôt au centre du toit, loin des obstacles (cages d'escalier, réservoirs, antennes). Si
possible, la station E2 mesure à **deux hauteurs** (≈ 1 m et ≈ 2,5 m) pour voir l'effet du toit.

Turbulence : intensité I = σ_v / v_moyen sur 10 min (σ_v : écart-type des vitesses à 1 s). Au-delà de
≈ 0,25, la production réelle sera inférieure à la courbe « vent régulier ».

## 4. Transmission et générateur

### Tension nécessaire pour charger

Pour que le courant passe vers la batterie, la tension redressée doit dépasser :

```
U_nécessaire ≈ U_batterie + 2 × 0,9 V (notre pont) + 0,5 V (diode Schottky) + 2 × 0,9 V (pont interne du régulateur, s'il existe)
             ≈ 13,2 + 1,8 + 0,5 + 1,8 ≈ 17 V
```

### Choix du rapport de la courroie

Le générateur donne une tension à vide redressée U = Ke · n_gén (Ke en V par tr/min, **mesuré en E4**).
Au vent de démarrage (3,5 m/s), le rotor tourne à n_rotor ≈ 53 tr/min. Il faut :

```
Ke · i · n_rotor ≥ 17 V     →     i ≥ 17 / (Ke × 53)
```

| Ke mesuré (V/(tr/min), redressé à vide) | Rapport i nécessaire | Remarque |
|---|---|---|
| 0,02 (générateur « 12 V à 600 tr/min ») | 16 | Trop grand pour une courroie à un étage : changer de générateur ou passer en 24 V |
| 0,04 | 8 | Possible (poulies 120/15 ou 2 étages) |
| **0,053** | **6** | Rapport prévu (90/15 dents) |
| 0,08 (générateur « 24 V basse vitesse ») | 4 | Poulies 60/15 |

Attention, un rapport trop grand charge trop le rotor par vent faible : il ralentit sous son meilleur λ
et le Cp baisse. Le bon rapport se vérifie en E8 et E10 (λ mesuré ≈ 0,7 à 0,9 en charge).

Tension à vide en survitesse : avec Ke = 0,053 et n_gén = 1 375 tr/min, U ≈ 73 V. C'est pourquoi :
frein à 40 V, diode d'écrêtage TVS 5KP48A (écrêtage ≈ 77 V), INA228 (85 V max), MOSFET 100 V, pont
1 600 V. **La tension maximale d'entrée du régulateur hybride doit être vérifiée** (À compléter).

### Courroie HTD 5M

```
Diamètre primitif = nombre de dents × pas / π
90 dents : 90 × 5 / π ≈ 143,2 mm ; 15 dents : 15 × 5 / π ≈ 23,9 mm
Longueur ≈ 2·C + π·(D + d)/2 + (D − d)² / (4·C)
Avec un entraxe C = 200 mm : L ≈ 400 + 262,5 + 17,8 ≈ 680 mm  →  courroie 680-5M-15 (136 dents)
```

Le générateur est monté sur des **trous oblongs** pour tendre la courroie (entraxe réglable ± 10 mm).
Effort utile dans la courroie à 12 m/s : F = T_gén / r = 1,2 / 0,012 ≈ 100 N : très en dessous de la
capacité d'une courroie HTD 5M de 15 mm (vérifier avec le tableau du fabricant ; 15 dents est près du
minimum conseillé, 18 dents serait plus confortable).

## 5. Frein électrique

- Couple du rotor à l'arrêt (le plus défavorable pour un Savonius) : T₀ = ½ · ρ · A · R · Cq₀ · v², avec
  un coefficient de couple au démarrage Cq₀ ≈ 0,3 (estimation). À 20 m/s : T₀ ≈ ½ × 1,15 × 1 × 0,5 × 0,3 ×
  400 ≈ **35 N·m** sur le rotor, ≈ 5,8 N·m côté générateur.
- Un générateur de 200 W à ≈ 600 tr/min a un couple nominal ≈ 200 / 63 ≈ 3,2 N·m. En court-circuit, son
  couple de freinage dépend de la vitesse (maximal quand la réactance des bobines égale leur résistance)
  et **peut être plus faible que 5,8 N·m à basse vitesse** : le rotor freiné risque de **continuer à
  tourner lentement**. Ce n'est pas dangereux tant que la vitesse reste faible, mais il faut la **mesurer
  en E5 (banc) et E12 (vent réel)**. Si le rotor freiné dépasse ≈ 60 tr/min par vent fort : ajouter un
  frein mécanique commandé ou basculer le mât avant les tempêtes.
- Courant de court-circuit : I_cc = E / Z (E tension interne, Z impédance d'une phase), **mesuré en E4**.
  Pertes dans le pont pendant le freinage : ≈ 2 × 0,9 V × I_cc (≈ 36 W pour 20 A) → pont sur radiateur.
  Pertes dans le MOSFET IRFB4110 (R_DS(on) ≈ 4 mΩ) : ≈ 0,004 × 20² ≈ 1,6 W.
- Énergie cinétique du rotor (moment d'inertie estimé J ≈ 2,2 kg·m², section 6) :
  E = ½ · J · ω². À 250 tr/min (26 rad/s) : ≈ 750 J. À 150 tr/min : ≈ 270 J.

## 6. Mécanique

### Masses (estimations)

| Pièce | Calcul | Masse |
|---|---|---|
| Godet (×4) | Diamètre d ≈ 0,54 m (D = 2d − e avec e = 0,15 d) ; arc π·d/2 ≈ 0,85 m × 0,5 m × 2,7 kg/m² (alu 1 mm) | ≈ 1,15 kg, soit 4,6 kg |
| Flasque (×3) | Disque Ø 1,1 m : 0,95 m² × 4,05 kg/m² (alu 1,5 mm) | ≈ 3,85 kg, soit 11,5 kg |
| Équerres, rivets, raidisseurs | — | ≈ 2 kg |
| Arbre plein Ø 40 mm, 1,6 m | 9,9 kg/m | ≈ 15,8 kg |
| **Rotor + arbre** | | **≈ 34 kg** |
| Générateur, poulies, paliers, platine | — | ≈ 10 à 15 kg |
| Mât 88,9 × 4, 1,8 m | 8,4 kg/m | ≈ 15 kg |

Moment d'inertie du rotor : flasques ½ · m · r² = 3 × ½ × 3,85 × 0,55² ≈ 1,75 kg·m² ; godets ≈ 4,6 ×
0,3² ≈ 0,4 kg·m² ; total **J ≈ 2,2 kg·m²**.

### Rotation : vitesse en périphérie

Vitesse en bout de flasque (R = 0,55 m) : v = ω · R. À 183 tr/min : ≈ 10,5 m/s ; à 250 tr/min :
≈ 14,4 m/s (≈ 52 km/h). Le rotor est **lent** (un Darrieus de même taille irait à ≈ 40 m/s en bout de pale),
mais ≈ 750 J et 34 kg en rotation justifient la zone d'exclusion de 5 m (README, rubrique 13).

### Effort centrifuge sur un godet

F = m · ω² · r_g, avec m = 1,15 kg et r_g ≈ 0,25 m (centre de gravité du godet).

| Vitesse | ω (rad/s) | F par godet |
|---|---|---|
| 183 tr/min (12 m/s) | 19,2 | ≈ 106 N |
| 250 tr/min (seuil du frein) | 26,2 | ≈ 197 N |
| 382 tr/min (survitesse sans frein) | 40 | ≈ 460 N |

Chaque godet est riveté aux flasques par ≈ 2 × 12 rivets alu Ø 4,8 mm (résistance au cisaillement de
l'ordre de 1 kN chacun, fiche du fabricant à vérifier) : marge très confortable.

### Effort du vent de survie (rotor freiné)

```
F = ½ · ρ · A · Ct · v² = ½ × 1,2 × 1,0 × 1,5 × 40² ≈ 1 440 N
```

Ct = 1,5 : coefficient de poussée prudent pour un Savonius arrêté (godet creux face au vent).

### Arbre en porte-à-faux

L'effort s'applique au milieu du rotor, à ≈ 0,55 m au-dessus du palier haut :
M = 1 440 × 0,55 ≈ 792 N·m. Arbre plein Ø 40 mm : module W = π · d³ / 32 ≈ 6 283 mm³ →
σ = M / W ≈ **126 MPa**. Acier C45 (limite ≈ 340 MPa) ou inox 304 (≈ 210 MPa) : coefficient de sécurité
≈ 2,7 ou 1,7. **Inox 304 un peu juste** : préférer C45 galvanisé, ou inox à Ø 45 mm. Charge radiale sur le
palier haut (paliers espacés de 0,3 m) : ≈ 792 / 0,3 + 1 440 ≈ 4,1 kN : bien en dessous de la charge
de base d'un roulement UC208 (≈ 29 kN dynamique, fiche du fabricant à vérifier).

### Mât

> **Point ouvert (hauteurs) :** le dossier dit à la fois « mât 88,9 × 4 de 1,8 m », « haubans à 1,2 m » et « bas du
> rotor à 1,2 m du toit ». Si la tête de mât (paliers) est au sommet du tube, le bas du rotor est plus haut
> que 1,2 m. Avec un centre de rotor à ≈ 2,4 m, les efforts passent à M ≈ 3 500 N·m (≈ 160 MPa, coefficient
> ≈ 1,5 pour le tube 88,9 × 4) et ≈ 3,7 kN par hauban (coefficient ≈ 3,5). **Un plan coté de la tête de mât
> est à faire avant de commander le tube** ; les valeurs ci-dessous valent pour un centre à 1,75 m.

Bas du rotor à 1,2 m du pied du mât, centre du rotor à ≈ 1,75 m. Moment au pied (mât encastré, sans
haubans) :

```
M ≈ 1 440 × 1,75 + traînée du mât (≈ 120 N à 0,6 m) ≈ 2 600 N·m
```

| Tube | Module W (cm³) | Contrainte (MPa) | Coefficient (S235) |
|---|---|---|---|
| 60,3 × 4 | 9,3 | ≈ 278 | < 1 : **refusé** |
| 76,1 × 4 | 15,5 | ≈ 168 | 1,4 : insuffisant |
| **88,9 × 4** | **21,7** | **≈ 120** | **≈ 2** : retenu |

(W = π · (D⁴ − d⁴) / (32 · D).)

### Haubans (solution retenue)

Avec un pied articulé (charnière) et 3 haubans fixés à 1,2 m, ancrés à 1,5 m du pied (angle ≈ 39° avec
l'horizontale) :

```
Effort horizontal au point d'attache : H ≈ (1 440 × 1,75 + 74) / 1,2 ≈ 2 160 N
Tension du hauban le plus chargé : T ≈ H / cos(39°) ≈ 2 770 N  (≈ 3,2 kN si le vent arrive entre deux haubans)
Arrachement vertical à l'ancrage : ≈ 1,7 à 2 kN
```

Câble inox 7 × 19 Ø 5 mm (charge de rupture ≈ 13 kN selon les fabricants) : coefficient ≈ 4 (13 / 3,2 ; ≈ 4,7 avec 2,8 kN). Tendeurs et
manilles inox de capacité ≥ 5 kN. Chaque ancrage doit tenir **≥ 4 kN en arrachement** avec un coefficient
de 2 : type et implantation (dalle béton, acrotère) à **valider par une personne qualifiée** (E9).

Variante sans haubans (mât encastré sur platine) : 4 ancrages M12 espacés de 0,3 m ; traction sur les
2 ancrages côté vent ≈ 2 600 / 0,3 ≈ 8,7 kN, soit ≈ 4,3 kN chacun : possible dans une dalle saine, mais
plus exigeant pour la dalle. Le **lest seul** demanderait ≈ 500 kg (base de 1,5 m, coefficient 1,5) :
refusé.

## 7. Batterie, énergie de nuit et réduction de batterie

### Démonstrateur

| Poste | Valeur estimée |
|---|---|
| Charge prioritaire | 2 lampes LED 12 V × 5 W × 5 h = 50 Wh/jour |
| Charge secondaire | Ventilateur 12 V × 10 W × 10 h = 100 Wh/jour |
| Électronique (ESP32, capteurs, frein) | ≈ 0,5 W × 24 h ≈ 12 Wh/jour |
| Total | ≈ 160 Wh/jour |
| Panneau 100 W | ≈ 100 W × 5 h équivalentes × 0,75 ≈ 375 Wh/jour de soleil (estimation, poussière comprise) |
| Batterie LiFePO4 12,8 V 50 Ah | 640 Wh ; utilisable à 80 % : 512 Wh ≈ 3 jours de charges |

### Énergie de nuit

```
E_nuit = Σ (P_éolien · Δt)   pour les instants entre le coucher et le lever du soleil
```

Le coucher est calculé (algorithme simplifié de la NOAA, latitude ≈ 11,6° N) et contrôlé par le courant du
panneau (< 50 mA = nuit). Si le vent était le même jour et nuit, la nuit (≈ 11 à 13 h à Djibouti) donnerait
≈ 50 % de l'énergie : ≈ 68 Wh à 4 m/s, 134 Wh à 5 m/s, 211 Wh à 6 m/s par nuit. **Le profil horaire réel
(brise de mer, Khamsin) est inconnu : à mesurer en E2.**

### Réduction de la batterie (méthode, à appliquer avec les mesures)

Pour un ménage avec un besoin de nuit E_besoin et N jours d'autonomie :

```
C_batterie (Wh) = E_besoin × N / (profondeur de décharge × rendement)
Avec éolienne : C'_batterie = (E_besoin − E_éolien_nuit,garanti) × N / (profondeur × rendement)
```

E_éolien_nuit,garanti n'est **pas** la moyenne : c'est l'énergie dépassée 80 % des nuits (« P80 », lue sur
la distribution des nuits mesurées en E11). Exemple fictif : besoin 1,5 kWh, P80 = 0,05 kWh → batterie
réduite de ≈ 3 % seulement ; avec P80 = 0,3 kWh → ≈ 20 %. Le chiffre réel sortira des mesures.

## 8. Mesures

| Mesure | Capteur | Conversion | Précision visée |
|---|---|---|---|
| Vent | Anémomètre à coupelles SEN-15901 | v (m/s) = 0,667 × f (Hz) (fiche : 2,4 km/h par contact par seconde) ; corrigé par E1 : v = a · f + b | ± 0,5 m/s |
| Rafale | Même capteur | Moyenne glissante sur 3 s (pratique de l'OMM) | — |
| Direction | Girouette SEN-15901 | 16 positions (8 résistances + combinaisons), pont 10 kΩ sur 3,3 V, table des tensions | ± 22,5° |
| Rotor | Hall A3144 + 1 aimant | n = 60 / période (s) | ± 1 % |
| Éolien | INA228, côté +, shunt 15 mΩ (carte Adafruit) | Courant ≤ 10 A ; tension ≤ 85 V ; énergie intégrée par la puce | ± 1 % |
| Solaire, batterie | INA226 + shunt 20 A / 75 mV (shunt R100 de la carte retiré) | LSB courant ≈ 1 mA | ± 1 % après étalonnage au multimètre |
| Coefficient de puissance mesuré | — | Cp_mesuré = P_électrique / (η_mesuré · ½ · ρ · A · v³), avec η_mesuré en E4 et E7, ρ calculé à partir de la température | — |

**Variante si le régulateur n'accepte pas de continu sur l'entrée éolienne :** mesurer côté alternatif
avec deux pinces ou deux capteurs de courant (méthode des deux wattmètres), ou mesurer la puissance
redressée vers une **charge résistive de test** pendant les essais de courbe de puissance. À décider après
E7.

## 9. Consommation propre

| Élément | Consommation estimée |
|---|---|
| ESP32 (Wi-Fi coupé la plupart du temps, réveil pour l'envoi) | ≈ 50 à 80 mA sous 5 V ≈ 0,3 W |
| Convertisseur 12 → 5 V (rendement ≈ 85 %) | ≈ 0,05 W |
| Capteurs (INA × 3, DS3231, DS18B20, Hall, OLED éteint la nuit) | ≈ 0,05 W |
| Commande du frein (LED de l'optocoupleur ≈ 8 mA sous 3,3 V, résistance de grille 12 V / 10 kΩ) | ≈ 0,04 W |
| Régulateur hybride (à vide) | ≈ 0,1 à 0,3 W (fiche : À compléter) |
| **Total** | **≈ 0,5 à 0,8 W ≈ 12 à 19 Wh/jour** |

C'est **3 à 9 %** de la production estimée : non négligeable pour une si petite éolienne. Objectif
X11 : ≤ 0,6 W (mesuré en E7).

## 10. Coût de l'énergie produite

```
Valeur annuelle = E_an × 0,28 USD/kWh  (≈ 49,8 FDJ/kWh)
Temps de retour simple = coût de fabrication / valeur annuelle
```

| Vent moyen | E_an | Valeur | Retour simple pour ≈ 1 600 USD |
|---|---|---|---|
| 4 m/s | ≈ 50 kWh | ≈ 14 USD/an | > 100 ans |
| 5 m/s | ≈ 98 kWh | ≈ 27 USD/an | ≈ 58 ans |
| 6 m/s | ≈ 154 kWh | ≈ 43 USD/an | ≈ 37 ans |

Pour comparaison, un panneau de 100 W (≈ 60-80 USD) produit ≈ 0,375 kWh par jour de soleil (section 7), soit
≈ 137 kWh/an. Le projet doit donc se juger sur ses **mesures** et sur la **production de nuit**, pas sur sa
rentabilité (README, rubrique 14).
