# Calculs et dimensionnement (E-01)

**Toutes les valeurs de ce fichier sont des estimations.** Elles servent à choisir le matériel et à
savoir quoi attendre des essais. Chaque fois qu'un essai donne une vraie valeur, l'écrire à côté de
l'estimation (colonne « mesuré ») et expliquer l'écart.

Constantes utilisées :

| Grandeur | Valeur |
|---|---|
| μ0 (perméabilité du vide) | 4π × 10⁻⁷ ≈ 1,257 × 10⁻⁶ H/m |
| Conductivité du cuivre (Cu-ETP, 20 °C) | σ ≈ 5,8 × 10⁷ S/m |
| Conductivité de l'aluminium 1050 (20 °C) | σ ≈ 3,5 × 10⁷ S/m |
| Alliages d'aluminium 6061 / 5083 | σ ≈ 2,5 × 10⁷ / ≈ 1,7 × 10⁷ S/m (à éviter pour la plaque) |
| Coefficient de température (Cu, Al) | ≈ +0,4 % de résistivité par °C |
| Aimant N42 | rémanence Br ≈ 1,3 T ; masse volumique ≈ 7,5 g/cm³ ; température maximale ≈ 80 °C |
| PETG | ≈ 1,27 g/cm³ ; résistance en traction ≈ 45-50 MPa (pièce massive), bien moins entre couches |
| Aluminium 6061-T6 | ≈ 2,7 g/cm³ ; limite élastique ≈ 275 MPa |

---

## 1. Géométrie du rotor (hypothèses de départ)

| Grandeur | Valeur | Commentaire |
|---|---|---|
| Aimants | 8 blocs N42 20 × 10 × 5 mm, aimantés dans l'épaisseur | 20 mm dans le sens du rayon, 10 mm dans le sens de la rotation |
| Rayon moyen des aimants | r = 40 mm | aimants de r = 30 à 50 mm |
| Disque | Ø 100 mm, épaisseur 7 mm (5 mm d'aimant + 0,8 mm de fond + marge) | PETG 100 % |
| Frette | tube aluminium, épaisseur 3 mm, hauteur 8 mm, Ø extérieur ≈ 106 mm | |
| Circonférence au rayon moyen | 2π × 40 ≈ 251 mm | |
| Pas polaire τ | 251 / 8 ≈ 31,4 mm | |
| Longueur d'onde λ (une paire de pôles) | 2τ ≈ 63 mm | |
| Nombre d'onde k = 2π/λ | ≈ 100 m⁻¹ | |
| Entrefer magnétique g | g = h + 0,8 mm | h = hauteur entre le dessous du rotor et la plaque |

## 2. Fréquence et profondeur de pénétration

La plaque voit passer `p = 4` paires de pôles par tour :

```
f = p × N / 60          (N en tr/min)
δ = 1 / √(π · f · μ0 · σ)
```

| N (tr/min) | f (Hz) | δ cuivre | δ aluminium 1050 |
|---|---|---|---|
| 2 000 | 133 | ≈ 5,7 mm | ≈ 7,4 mm |
| 5 000 | 333 | ≈ 3,6 mm | ≈ 4,7 mm |
| 6 000 | 400 | ≈ 3,3 mm | ≈ 4,3 mm |

Conclusion : une plaque de **3 mm** est du même ordre que δ, donc toute son épaisseur travaille et le
modèle « plaque mince » reste raisonnable. Une plaque de 6 mm n'apporterait pas le double : au-delà de
≈ δ, le métal supplémentaire sert peu.

## 3. Modèle de portance et de traînée (Reitz, plaque mince)

```
w   = 2 / (μ0 · σ · d)                     vitesse caractéristique
F_L = F_0 · v² / (v² + w²)                 portance
F_D = F_0 · v · w / (v² + w²)              traînée
P   = F_D · v = F_L · w                    puissance dissipée dans la plaque
v   = 2π · N / 60 · r                      vitesse des aimants
```

| Plaque (d = 3 mm) | w à 20 °C | w à 40 °C |
|---|---|---|
| Cuivre | 2 / (1,257e-6 × 5,8e7 × 0,003) ≈ **9,2 m/s** | ≈ 9,9 m/s |
| Aluminium 1050 | 2 / (1,257e-6 × 3,5e7 × 0,003) ≈ **15,2 m/s** | ≈ 16,4 m/s |
| Aluminium 6061 (pour comparaison) | ≈ 21 m/s | ≈ 23 m/s |

### Part de la portance maximale selon la vitesse

| N (tr/min) | v (m/s) | F_L/F_0 cuivre | F_D/F_L cuivre | F_L/F_0 alu | F_D/F_L alu |
|---|---|---|---|---|---|
| 1 000 | 4,2 | 0,17 | 2,2 | 0,07 | 3,6 |
| 2 000 | 8,4 | 0,46 | 1,1 | 0,23 | 1,8 |
| 3 000 | 12,6 | 0,66 | 0,73 | 0,41 | 1,2 |
| 4 000 | 16,8 | 0,77 | 0,55 | 0,55 | 0,91 |
| 5 000 | 20,9 | 0,84 | 0,44 | 0,66 | 0,73 |
| 6 000 | 25,1 | 0,88 | 0,37 | 0,73 | 0,60 |

C'est la **courbe théorique** à superposer à la courbe mesurée en E3 (en divisant les mesures par la
portance obtenue à 6 000 tr/min pour comparer les formes).

### Conséquence importante : la puissance pour porter un poids ne dépend pas de la vitesse

Dans ce modèle, `P = F_D · v = F_L · w` est **exact** (pas seulement pour `v ≫ w`). Pour porter un poids
donné `m·g`, la plaque dissipe donc `m·g·w` watts, à n'importe quelle vitesse. Tourner plus vite augmente
la portance disponible (ou permet de lever plus haut, donc avec un `F_0` plus faible) mais ne réduit
pas cette puissance. Pour la réduire il faut **diminuer w** : meilleur conducteur (cuivre) ou
plaque plus épaisse (jusqu'à ≈ δ).

## 4. Estimation de F_0 (portance maximale d'un rotor)

### Champ sous les aimants

Pour des aimants alternés aimantés verticalement, le terme principal (fondamental) du champ à la
surface des aimants vaut environ :

```
B_s ≈ (Br / 2) × (4/π) × sin(π·a / λ) × (1 − e^(−k·e))
```

avec `a` = largeur d'un aimant dans le sens de la rotation (10 mm) et `e` = épaisseur (5 mm).

```
B_s ≈ 0,65 × 1,27 × sin(0,5) × (1 − e^(−0,5)) ≈ 0,65 × 1,27 × 0,48 × 0,39 ≈ 0,156 T
```

Le champ décroît ensuite comme `e^(−k·z)` : il est divisé par e (≈ 2,7) tous les 1/k = 10 mm.

### Pression magnétique sur une plaque parfaite

Avec une plaque parfaitement conductrice à la distance `g`, le champ tangent double et la pression
moyenne vaut :

```
p = B_s² · e^(−2·k·g) / μ0
```

À h = 3 mm (g ≈ 3,8 mm) : `e^(−2 × 100 × 0,0038) ≈ 0,47`

```
p ≈ 0,156² × 0,47 / 1,257e-6 ≈ 9 000 Pa
Surface de l'anneau d'aimants : 0,020 m × 0,251 m ≈ 5,0 × 10⁻³ m²
F_0 idéal ≈ 9 000 × 5,0e-3 ≈ 45 N
```

Ce calcul suppose une bande d'aimants infiniment large ; ici l'anneau ne fait que 20 mm de large pour
une longueur d'onde de 63 mm, et le champ « fuit » par les bords. On retient :

| Hauteur h | F_0 idéal | **F_0 réaliste (estimation)** |
|---|---|---|
| 3 mm | ≈ 45 N | **≈ 15 à 30 N** |
| 5 mm | ≈ 30 N | ≈ 10 à 20 N |
| 8 mm | ≈ 17 N | ≈ 6 à 11 N |
| 20 mm | ≈ 1,5 N | ≈ 0,5 à 1 N |

### Portance attendue à 3 mm

| | 5 000 tr/min | 6 000 tr/min |
|---|---|---|
| Cuivre (× 0,84 / × 0,88) | ≈ 13 à 25 N | ≈ 13 à 26 N |
| Aluminium (× 0,66 / × 0,73) | ≈ 10 à 20 N | ≈ 11 à 22 N |

Besoin : ≈ 6 N par rotor (paragraphe 6). **Même la fourchette basse sur aluminium laisse une marge.**
Si E3 donne moins de 6 N à 3 mm, les leviers sont, dans l'ordre : fer arrière, aimants plus larges
(20 × 15 × 5), disposition Halbach, plaque en cuivre.

### Améliorations possibles du champ (à mesurer en E5)

- **Fer arrière** (disque d'acier de 1,5 mm sur le dos des aimants) : en théorie l'aimant « se voit » deux
  fois plus épais, `(1 − e^(−2ke)) / (1 − e^(−ke)) ≈ 1,6`, donc champ × 1,6 et force jusqu'à × 2,5.
  En pratique moins (acier saturé, fuites). Inconvénients : + ≈ 100 g par rotor, attire les outils.
- **Halbach** (16 aimants, l'aimantation tourne de 90° d'un aimant à l'autre) : champ concentré du côté
  de la plaque, presque nul côté moteur. Gain attendu important mais à mesurer ; montage délicat.

### Masse portée et hauteur d'équilibre (estimations)

Un rotor qui donne une portance `F_L` porte une masse `m = F_L / g` (g = 9,81 m/s²). Avec `F_0` à 3 mm
de 15 à 30 N et le facteur de vitesse du paragraphe 3 :

| Plaque, vitesse, hauteur 3 mm | Portance par rotor | Masse portée par 2 rotors | Charge utile (planche = 1,145 kg) | Masse avec marge 1,5 |
|---|---|---|---|---|
| Aluminium, 5 000 tr/min | ≈ 10 à 20 N | ≈ 2,0 à 4,0 kg | ≈ 0,9 à 2,9 kg | ≈ 1,3 à 2,7 kg |
| Aluminium, 6 000 tr/min | ≈ 11 à 22 N | ≈ 2,2 à 4,5 kg | ≈ 1,1 à 3,3 kg | ≈ 1,5 à 3,0 kg |
| Cuivre, 5 000 tr/min | ≈ 13 à 25 N | ≈ 2,6 à 5,1 kg | ≈ 1,4 à 4,0 kg | ≈ 1,7 à 3,4 kg |

- La planche (≈ 1,15 kg, soit ≈ 5,6 N par rotor) est donc **plus légère que la capacité** : elle ne se
  pose pas à 3 mm mais **plus haut**, là où la portance égale le poids.
- **Hauteur d'équilibre** : `F(h) = F(3 mm) · e^(−2·k·(h − 3 mm))`, donc `h = 3 mm + ln(F(3 mm) / P_rotor) / (2k)`.
  Pour 5,6 N par rotor sur aluminium à 5 000 tr/min : **h ≈ 6 à 9 mm** ; sur cuivre : ≈ 7 à 10 mm.
  Avec une charge utile qui porte à 9 N par rotor : h ≈ 3,5 à 7 mm sur aluminium.
- Chaque kilogramme de plus coûte `m·g·w` ≈ 9,8 × 15,2 ≈ **150 W** de plus sur aluminium (≈ 90 W sur cuivre)
  dans la plaque : la charge utile est limitée par la **puissance et la chaleur** avant de l'être par la portance.
- À vérifier en E3 (portance sur la balance) puis E6 (hauteur réelle de la planche guidée).

### Force entre deux aimants (pour la sécurité de la manipulation)

Ordre de grandeur de la force d'adhérence d'un bloc N42 20 × 10 × 5 mm (face polaire 20 × 10 mm = 2 × 10⁻⁴ m²,
champ de contact ≈ 0,4 à 0,5 T) :

```
F ≈ B² · A / (2 · μ0) ≈ 0,45² × 2e-4 / (2 × 1,257e-6) ≈ 16 N      (≈ 1,6 kg, fourchette ≈ 10 à 25 N)
```

C'est assez pour pincer un doigt et pour qu'un aimant éclate en se collant à un autre ; elle chute
vite avec la distance (quelques millimètres suffisent à la diviser par 3 à 5). D'où les cales en bois
et la règle « un aimant à la fois » (rubrique 13 du README). Valeur à confirmer au dynamomètre.

### Théorème d'Earnshaw : pourquoi cette lévitation est possible

**Énoncé (en termes simples) :** avec des aimants permanents et du fer seuls, dans des champs
**statiques**, un objet ne peut pas rester en équilibre **stable** dans les trois directions (Earnshaw,
1842, appliqué au magnétisme). Mathématiquement, l'énergie d'un aimant dans un champ statique n'a pas de
minimum isolé en dehors des matériaux : le champ `B` vérifie `∇²(B²) ≥ 0`, donc `B²` n'a pas de maximum
local, et un aimant (qui cherche un champ plus fort) finit toujours par s'échapper dans une direction.
Un aimant posé sur un autre aimant « tient » en hauteur mais bascule ou glisse sur le côté.

**Les échappatoires connues :** matériaux diamagnétiques (graphite, bismuth, supraconducteurs),
asservissement actif (capteur + électroaimant), effet gyroscopique (toupie « Levitron »), et
**courants induits dans un conducteur en mouvement relatif** : c'est le cas de ce projet.

**Pourquoi le projet n'est pas interdit :**

1. Le théorème suppose des champs **statiques** et sans courant induit. Ici le rotor **tourne** : la plaque
   voit un champ variable, des courants de Foucault y circulent et la plaque dissipe de la puissance
   (`P = F_L · w`, ≈ 100 à 170 W). Le système est **dissipatif** et alimenté en énergie par le moteur :
   Earnshaw ne s'y applique pas (c'est la même raison pour laquelle les maglev à induction lévitent).
2. **Stabilité verticale** : la portance décroît quand la hauteur augmente (`F ∝ e^(−2·k·g)`). Si la planche
   descend, la force augmente ; si elle monte, elle diminue : raideur `k_z = 2·k·F ≈ 1 200 N/m` par rotor
   (paragraphe « Raideur verticale »). Cet équilibre existe **seulement tant que le rotor tourne** assez vite.
3. **Stabilité en roulis et tangage** : assurée par la distance entre les points d'appui (paragraphe 9),
   à condition que le centre de gravité soit bas.
4. **Ce qui n'est PAS stabilisé :** le **déplacement horizontal**. Au-dessus d'une plaque uniforme, la force
   horizontale est nulle : la planche est en équilibre **indifférent** et dérive au moindre choc. Près d'un bord, la
   portance chute et la planche peut s'incliner. Le **lacet** (rotation sur place) n'a pas de raideur non plus, et
   les couples des deux rotors ne s'annulent que si les vitesses sont égales. D'où les **butées de l'arène**
   et la **régulation du lacet** par gyroscope (phase 4) : on ne compte pas sur la physique pour ces trois mouvements.
5. **En dessous d'une vitesse minimale**, le modèle donne `F_L < F_D` (v < w ≈ 9 à 15 m/s, soit
   2 200 à 3 600 tr/min) : la plaque freine plus qu'elle ne porte, et la planche retombe en frottant. La lévitation
   n'existe qu'au-dessus de cette vitesse : **elle n'est pas passive**, d'où la coupure de sécurité (la planche
   se pose quand le rotor ralentit).

Conclusion : le projet ne viole pas Earnshaw, mais la stabilité complète n'est **pas garantie** : verticale et
roulis oui (estimation), horizontale et lacet non. À observer en E6 et E7.

### Raideur verticale et oscillations

```
F ∝ e^(−2·k·g)   →   raideur  k_z = −dF/dg = 2·k·F
```

À 6 N par rotor : `k_z ≈ 2 × 100 × 6 ≈ 1 200 N/m` par rotor, soit ≈ 2 400 N/m pour la planche.
Fréquence propre verticale : `f = (1/2π) √(2 400 / 1,14) ≈ 7 Hz`. La lévitation par courants de Foucault
est **très peu amortie** : la planche peut « rebondir » à ≈ 7 Hz. À observer en E6 (vidéo au ralenti) ;
remèdes possibles : patins en mousse sous le châssis, amortissement actif par la vitesse des rotors.

## 5. Démarrage : pourquoi ne pas démarrer posé sur la plaque

La traînée est **maximale** quand `v = w` et vaut alors `F_0 / 2`. Pour le cuivre, cela arrive vers
2 200 tr/min. Si le rotor démarre posé sur la plaque (g ≈ 1 mm, F_0 ≈ 30 à 60 N) :

```
F_D max ≈ 15 à 30 N   →   couple ≈ 30 N × 0,04 m ≈ 1,2 N·m
Courant moteur (Kt ≈ 0,0136 N·m/A pour 700 KV) ≈ 90 A    →   impossible
```

À h = 20 mm, F_0 ≈ 1 N et le couple au pic tombe à ≈ 0,02 N·m : sans problème.

**Décision :** sur le banc comme sur la planche, le rotor démarre **loin de la plaque (≥ 20 mm)**,
atteint sa vitesse, puis on **remonte la plaque** avec l'élévateur de laboratoire (ou on abaisse la
planche dans ses guides). À l'arrêt, faire l'inverse : éloigner la plaque avant de ralentir.

## 6. Bilan de masse de la planche

| Élément | Masse estimée |
|---|---|
| 2 rotors complets (disque 70 g + aimants 60 g + frette 22 g + couvercle 32 g) | 370 g |
| 2 moteurs 2814 / 3508 | 200 g |
| LiPo 3S 2 200 mAh | 185 g |
| 2 ESC 40 A | 70 g |
| Châssis (PETG ou contreplaqué 5 mm, 300 × 140 mm) | 150 g |
| Anneaux de protection des rotors | 80 g |
| ESP32, capteurs, régulateur 5 V | 40 g |
| Câbles, XT60, fusible | 50 g |
| **Total** | **≈ 1 145 g** (exigence ≤ 1 200 g) |

Poids : ≈ 11,2 N, soit ≈ 5,6 N par rotor ; on dimensionne pour **6 N par rotor**, objectif **9 N** (marge 1,5).

## 7. Puissance, couple et choix du moteur

### Puissance dissipée (P = F_L × w)

| | Un rotor sur banc, 6 N | Planche, 11,2 N |
|---|---|---|
| Cuivre 3 mm (w ≈ 9,2 m/s) | ≈ 55 W | ≈ 103 W |
| Aluminium 3 mm (w ≈ 15,2 m/s) | ≈ 91 W | ≈ 170 W |

À 40 °C ambiant, ajouter ≈ 8 %.

### Puissance électrique

Rendement moteur + ESC ≈ 75 % (estimation pour un moteur de drone à mi-charge), plus ≈ 10 W de pertes
diverses (air brassé par les rotors, roulements, électronique) :

| | Planche sur cuivre | Planche sur aluminium |
|---|---|---|
| Puissance électrique | 103 / 0,75 + 10 ≈ **147 W (≈ 150 W)** | 170 / 0,75 + 10 ≈ **237 W (≈ 240 W)** |
| Courant à 11,1 V | ≈ 13 A | ≈ 21 A |

### Couple et courant d'un moteur (à 5 000 tr/min, ω ≈ 524 rad/s)

| | Cuivre, 6 N | Aluminium, 6 N | Aluminium, 9 N |
|---|---|---|---|
| Couple τ = P / ω | ≈ 0,11 N·m | ≈ 0,17 N·m | ≈ 0,26 N·m |
| Courant moteur, 700 KV (Kt = 60 / (2π × 700) ≈ 0,0136 N·m/A) | ≈ 8 A | ≈ 13 A | ≈ 19 A |
| Même chose avec un 2212 920 KV (Kt ≈ 0,0104) | ≈ 10 A | ≈ 16 A | ≈ 25 A |

Le 2212 serait à sa limite (≈ 15-20 A) : on choisit un **2814 ou 3508 de 600 à 800 KV** (≈ 25-30 A
en pointe) et des **ESC 40 A**.

### Vitesses possibles avec une batterie 3S

| Tension | Vitesse à vide d'un 700 KV |
|---|---|
| 9,9 V (batterie vide) | ≈ 6 900 tr/min |
| 11,1 V (nominale) | ≈ 7 800 tr/min |
| 12,6 V (pleine) | ≈ **8 800 tr/min** : vitesse maximale physiquement possible |

En charge, 5 000 à 6 000 tr/min restent atteignables. La **limite logicielle est 6 000 tr/min**, mais le
rotor doit **résister à 8 800 tr/min** (panne de logiciel, ESC mal calibré).

## 8. Résistance mécanique du rotor

### Force centrifuge sur un aimant

```
F = m · ω² · r        m = 7,5 g, r = 0,040 m
```

| N (tr/min) | ω (rad/s) | Accélération | Force par aimant |
|---|---|---|---|
| 5 000 | 524 | ≈ 11 000 m/s² (≈ 1 100 g) | ≈ 82 N |
| 6 000 | 628 | ≈ 15 800 m/s² | ≈ 118 N (≈ 12 kg) |
| 8 800 | 922 | ≈ 34 000 m/s² | ≈ 255 N (≈ 26 kg) |

Une colle seule (même époxy) sur une petite surface ne tient pas sûrement ces forces : il faut une
**pièce qui entoure** les aimants, la **frette**.

### Contrainte dans la frette

Les 8 aimants poussent vers l'extérieur ; la frette travaille en traction :

```
tension de la frette  T = n · F / (2π)
contrainte            σ = T / S + ρ · v²          (S = section, v = vitesse de la frette)
```

Frette 3 × 8 mm (S = 24 mm²), rayon moyen 51,5 mm :

| N (tr/min) | T | σ aluminium | σ PETG |
|---|---|---|---|
| 6 000 | ≈ 150 N | ≈ 6,3 + 2,8 ≈ **9 MPa** | ≈ 6,3 + 1,3 ≈ **8 MPa** |
| 8 800 | ≈ 325 N | ≈ 13,5 + 6,1 ≈ **20 MPa** | ≈ 13,5 + 2,9 ≈ **16 MPa** |

- Aluminium 6061 (≈ 275 MPa) : marge > 10 à 8 800 tr/min. **Retenu.**
- PETG imprimé : ≈ 20-30 MPa entre couches, moins à 50 °C → marge ≈ 1,5 seulement. **Refusé** pour la
  frette. Le disque PETG ne sert qu'à positionner les aimants.

### Énergie d'un aimant éjecté

```
E = ½ · m · v²         (v = ω · r)
```

| N (tr/min) | v | E |
|---|---|---|
| 6 000 | ≈ 25 m/s | ≈ 2,4 J |
| 8 800 | ≈ 37 m/s | ≈ 5 J |

C'est l'énergie d'un projectile capable de blesser gravement un œil : d'où le **carter en polycarbonate
de 4 mm** et les lunettes (rubrique 13 du README).

### Équilibrage

Un balourd de 1 g à 50 mm crée à 6 000 tr/min une force tournante de `0,001 × 628² × 0,05 ≈ 20 N`.
Les aimants doivent être de même masse (les peser au 0,1 g, tolérance ± 0,1 g) et placés
symétriquement ; le rotor est équilibré statiquement (rubrique 9 et `fabrication.md`).

## 9. Stabilité de la planche en roulis

Deux rotors côte à côte forment un appui sur deux « disques ». Autour de l'axe qui passe par les deux
centres de rotor (roulis), seule la largeur de chaque disque retient la planche :

```
raideur en roulis d'un disque     k_θ ≈ k_z · r² / 2 = 1 200 × 0,04² / 2 ≈ 0,96 N·m/rad
deux disques                      ≈ 1,9 N·m/rad
couple qui fait basculer          m · g · h_G   (h_G = hauteur du centre de gravité au-dessus des aimants)
```

Avec h_G = 30 mm : `11,2 × 0,03 ≈ 0,34 N·m/rad` < 1,9 → **stable, marge ≈ 5,6**. Avec h_G = 150 mm
(une batterie posée haut), la planche basculerait. Règle : **batterie et électronique le plus bas
possible**, entre les rotors. En tangage (rotors écartés de 150 mm), la raideur est ≈ 15 N·m/rad : aucun
problème. Une version à 4 rotors serait plus stable dans tous les sens.

Bords de la plaque : quand un rotor dépasse le bord, sa portance chute. Garder ≥ 50 mm de marge (butées
de l'arène).

## 10. Couple de lacet et régulation

Chaque rotor exerce sur la planche un couple égal à son couple moteur (≈ 0,1 à 0,17 N·m). Avec deux
rotors en sens inverse, il reste la **différence**. Un écart de 5 % de vitesse ou de hauteur laisse
≈ 0,01 N·m, assez pour faire tourner lentement une planche presque sans frottement. D'où le gyroscope
(MPU-6050) et un correcteur qui ajuste l'écart de vitesse entre les rotors (phase 4).

## 11. Échauffement

| Montage | Puissance dans la plaque | Masse de la plaque | Échauffement moyen |
|---|---|---|---|
| Banc, cuivre 250 × 250 × 3 mm, 6 N | ≈ 55 W | ≈ 1,7 kg (c ≈ 385 J/kg·K) | ≈ 5 °C par minute |
| Banc, aluminium 250 × 250 × 3 mm, 6 N | ≈ 91 W | ≈ 0,5 kg (c ≈ 900 J/kg·K) | ≈ 12 °C par minute |
| Arène, aluminium 500 × 500 × 3 mm, planche | ≈ 170 W | ≈ 2,0 kg | ≈ 6 °C par minute |

La chaleur se concentre sous l'anneau des aimants : **localement plus chaud** que la moyenne. Paliers de
mesure courts (10 s), pauses de refroidissement, arrêt si la plaque dépasse 60 °C. En chauffant, la
plaque conduit moins bien : `w` augmente, la portance baisse et la puissance monte (à voir en E4).

## 12. Batterie et autonomie

| | Cuivre | Aluminium |
|---|---|---|
| Courant moyen | ≈ 13 A | ≈ 21 A |
| Régime de décharge (2,2 Ah) | ≈ 6 C | ≈ 10 C (LiPo 30C : large marge) |
| Capacité utilisée (80 %) | 1,76 Ah | 1,76 Ah |
| **Autonomie** (1,76 Ah ÷ courant) | **≈ 8 min** | **≈ 5 min** |

Coupure logicielle à 3,5 V par élément (10,5 V) ; ne jamais descendre sous 3,3 V.

## 13. Capteurs et mesure

| Mesure | Capteur | Calcul / réglage |
|---|---|---|
| Courant | INA226 + shunt 50 A / 75 mV (R = 1,5 mΩ) | Plage du INA226 ± 81,92 mV ; pas du courant ≈ 2,5 µV / 1,5 mΩ ≈ 1,7 mA ; perte dans le shunt à 25 A : ≈ 0,9 W |
| Tension | INA226 (entrée bus jusqu'à 36 V) | pas 1,25 mV |
| Vitesse | TCRT5000 + repère blanc (1 par tour) | 6 000 tr/min = 100 Hz : très facile ; vérifier avec le tachymètre laser |
| Portance | Balance 5 kg / 1 g ou capteur 5 kg + HX711 | Plaque 250 × 250 : cuivre ≈ 1,7 kg + portance ≤ 3 kg → < 5 kg |
| Traînée (option) | Fil horizontal entre la plaque et un dynamomètre 5 N | `τ = F_fil × bras` ; `P_méca = τ · ω`, à comparer à la puissance électrique |
| Hauteur | Cales d'épaisseur (banc), VL6180X (planche) | VL6180X : 0-100 mm, pas 1 mm ; viser une pastille mate (le métal brillant fausse la mesure) |

Le fil horizontal empêche aussi la plaque de **tourner sur la balance** (le rotor l'entraîne avec un
couple de 0,1 à 0,2 N·m) sans fausser la mesure verticale.

## 14. Récapitulatif des estimations à vérifier

| Grandeur | Estimation | Essai | Mesuré |
|---|---|---|---|
| F_0 à 3 mm (un rotor) | 15 à 30 N | E3 | |
| Portance à 3 mm, 5 000 tr/min, aluminium | 10 à 20 N | E3 | |
| w aluminium 3 mm | ≈ 15 m/s | E3 (forme de la courbe) | |
| w cuivre 3 mm | ≈ 9 m/s | E5 | |
| Puissance électrique banc, aluminium, 6 N | ≈ 130 W | E3 | |
| Échauffement plaque alu banc | ≈ 12 °C/min | E4 | |
| Masse de la planche | ≈ 1,15 kg | Pesée | |
| Hauteur de lévitation de la planche | ≥ 3 mm | E6 | |
| Autonomie sur aluminium | ≈ 5 min | E7 | |
