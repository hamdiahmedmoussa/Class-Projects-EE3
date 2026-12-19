# Calculs et dimensionnement (E-08)

Tous les résultats de ce fichier sont des **estimations** (19/12/2026) : aucun essai n'a encore été fait.
Chaque hypothèse est écrite pour pouvoir la remplacer par la valeur mesurée (numéro d'essai indiqué).
Taux utilisé : 1 USD ≈ 177,7 FDJ.

## Sommaire

1. [Ressource solaire et position du soleil](#1-ressource-solaire-et-position-du-soleil)
2. [Concentrateur : puissance, tache, température](#2-concentrateur--puissance-tache-température)
3. [Bilan thermique de la tête chaude](#3-bilan-thermique-de-la-tête-chaude)
4. [Moteur : géométrie, Carnot, Schmidt, West, Beale](#4-moteur--géométrie-carnot-schmidt-west-beale)
5. [Étanchéité du piston moteur](#5-étanchéité-du-piston-moteur)
6. [Cinématique, volant et couple](#6-cinématique-volant-et-couple)
7. [Génératrice et charge électrique](#7-génératrice-et-charge-électrique)
8. [Refroidissement et chaleur rejetée](#8-refroidissement-et-chaleur-rejetée)
9. [Instruments : calorimètre, frein de Prony, pression, rayonnement](#9-instruments)
10. [Mécanique de la monture : vent, bras](#10-mécanique-de-la-monture--vent-bras)
11. [Bilan global et rendements](#11-bilan-global-et-rendements)

---

## 1. Ressource solaire et position du soleil

**Hypothèses :** latitude de Djibouti φ ≈ 11,6° N. Rayonnement direct (DNI) de calcul : **800 W/m²** par
ciel clair entre 9 h et 15 h ; cas défavorable **600 W/m²** (brume de chaleur ou poussière de l'été).
Valeurs à remplacer par la mesure de la mini-cellule (E3) et à comparer au Global Solar Atlas.

**Hauteur du soleil à midi :** `h = 90° − |φ − δ|`, δ = déclinaison du soleil (− 23,44° à + 23,44°).

| Date | δ | Hauteur à midi | Remarque |
|---|---|---|---|
| 21 décembre | − 23,44° | 90 − 35,0 = **55,0°** (au sud) | Parabole la plus inclinée |
| 21 mars / 23 septembre | 0° | 90 − 11,6 = **78,4°** (au sud) | |
| Fin avril et mi-août | ≈ + 11,6° | **90°** (zénith) | Parabole presque horizontale, moteur au-dessus |
| 21 juin | + 23,44° | 90 − 11,8 = **78,2°** (au nord) | |

Conséquence : la monture doit permettre une élévation de **≈ 20° à 90°** (matin et soir compris) et un
tour complet en azimut. Le moteur se trouve presque au-dessus de la parabole à midi : bras et fixations
dimensionnés pour toutes les orientations (§ 10).

**Vitesse apparente du soleil :** 360° en 24 h = **15° par heure = 0,25° par minute**.

---

## 2. Concentrateur : puissance, tache, température

### 2.1 Surface et puissance

**Hypothèses (à mesurer en E1) :** antenne offset ≈ 80 × 73 cm ; surface d'ouverture vue depuis le soleil
quand l'antenne est bien pointée : **A ≈ 0,45 m²**.

`P_sol = DNI × A = 800 × 0,45 = 360 W` (270 W à 600 W/m²).

| Facteur | Symbole | Valeur supposée | Justification |
|---|---|---|---|
| Part couverte de miroirs | τ_couv | 0,85 | Joints entre miroirs de 20 mm, bords non couverts |
| Réflectivité des miroirs en verre (argentés au dos) | ρ | 0,85 | Ordre de grandeur courant pour un miroir de verre ordinaire (double traversée du verre) |
| Propreté (poussière entre deux nettoyages) | s | 0,95 | À mesurer (E3 avant et après nettoyage) |
| Interception (part de la tache qui tombe sur le fond de 58 mm) | γ | 0,85 | Tache de 30-40 mm, défauts de collage, visée manuelle |
| **Rendement optique** | η_opt | 0,85 × 0,85 × 0,95 × 0,85 = **0,58** | |

`P_foyer = 360 × 0,58 ≈ 210 W` (≈ 160 W à 600 W/m²).

Avec une absorptivité de la peinture noire haute température α ≈ 0,92 : `P_abs ≈ 0,92 × 210 ≈ 193 W`.

### 2.2 Taille de la tache

Chaque miroir plat de côté a = 20 mm renvoie un faisceau de sa taille, élargi par :

- l'image du soleil : le soleil a un diamètre apparent de 0,53° = 0,0093 rad ; à une distance
  miroir-foyer d ≈ 0,6 à 0,75 m, cela ajoute `d × 0,0093 ≈ 6 à 7 mm` ;
- les défauts de collage : un miroir incliné de ± 0,5° renvoie le rayon dévié de ± 1° (le double) :
  `0,7 m × 0,0175 ≈ ± 12 mm` pour les plus mal collés.

Diamètre de la tache où arrive l'essentiel de la puissance : **≈ 30 à 40 mm**. Le fond de la tête chaude
(Ø 58 mm) laisse une marge de ≈ 10 mm de chaque côté.

### 2.3 Concentration et température au point focal

- Surface de la tache (Ø 35 mm) : `π/4 × 0,035² ≈ 9,6 × 10⁻⁴ m²`.
- Flux moyen : `210 / 9,6 × 10⁻⁴ ≈ 220 kW/m²`, soit **≈ 270 fois** le rayonnement direct
  (concentration géométrique `A / A_tache ≈ 470`).
- **Température d'équilibre** d'une cible noire mince, isolée à l'arrière, qui ne perd que par
  rayonnement : `ε σ T⁴ = α q` → `T⁴ = 0,92 × 2,2 × 10⁵ / (0,9 × 5,67 × 10⁻⁸) ≈ 3,97 × 10¹²` →
  **T ≈ 1 410 K ≈ 1 140 °C**. Avec la convection et la conduction, une cible réelle reste plus basse
  (≈ 700 à 1 000 °C). **Conclusions :** l'aluminium (660 °C), le laiton, l'étain, le PETG, le bois et le
  carton fondent ou brûlent au foyer ; le thermocouple de la cible doit être un **type K à gaine minérale
  Inconel** (≈ 1 100 °C) et le MAX31855 (jusqu'à 1 350 °C pour le type K) est nécessaire.

### 2.4 Dérive de la tache

Une parabole fixe voit le soleil tourner de Δθ = 0,25° par minute ; la tache se déplace de
`f × Δθ`, avec f la distance focale effective (≈ 0,6 m, à mesurer en E1) :

`0,6 × (0,25 × π/180) ≈ 2,6 mm par minute`.

Marge : (58 − 35) / 2 ≈ 11 mm → la tache commence à déborder après ≈ 4 min. **Recalage manuel toutes les
2 à 3 min** (E4). Le suivi automatique (bonus) devra tenir la visée à ± 0,3° environ.

---

## 3. Bilan thermique de la tête chaude

**Hypothèses :** fond de la tête chaude Ø 58 mm peint en noir (ε ≈ 0,9), à **450 °C (723 K)** ; air à
35 °C (308 K) ; tube inox 304 Ø 60 × 1 mm (k ≈ 16 W/m/K) ; zone isolante (entre la partie chauffée et le
serpentin froid) de **L = 50 mm** ; flancs de la partie chaude entourés de laine céramique.

| Poste | Formule | Calcul | Résultat |
|---|---|---|---|
| Surface du fond | `π/4 × D²` | π/4 × 0,058² | 2,64 × 10⁻³ m² |
| Absorbé | `α × P_foyer` | 0,92 × 210 | **≈ 193 W** |
| Rayonnement du fond | `ε σ A (T⁴ − T_a⁴)` | 0,9 × 5,67 × 10⁻⁸ × 2,64 × 10⁻³ × (723⁴ − 308⁴) | **≈ 36 W** |
| Convection (h = 10 à 20 W/m²/K selon le vent) | `h A (T − T_a)` | (10 à 20) × 2,64 × 10⁻³ × 415 | **≈ 11 à 22 W** |
| Conduction dans la paroi vers le froid (60 °C) | `k S ΔT / L`, S = π × D_moy × e | 16 × (π × 0,059 × 0,001) × 390 / 0,05 | **≈ 23 W** |
| Flancs isolés (estimation) | — | — | ≈ 10 W |
| **Chaleur entrant dans le gaz** | absorbé − pertes | 193 − (80 à 91) | **≈ 100 à 110 W** |

**Ce que montre ce bilan :**

- La paroi doit rester **mince** : avec 2 mm d'épaisseur et 30 mm de zone isolante, la conduction
  monterait à `16 × (π × 0,058 × 0,002) × 390 / 0,03 ≈ 76 W`, presque toute la chaleur utile.
- Une tête chaude plus chaude perd beaucoup plus (en T⁴) : à 550 °C, le rayonnement du fond passerait à
  ≈ 58 W. **450 °C est un bon compromis** ; la limite de service est fixée à 500 °C (sécurité, § 13 du README).
- **Contrainte de pression** dans la paroi (pression relative maximale ≈ 0,3 bar = 0,03 MPa) :
  `σ = p r / e = 0,03 × 29 / 1 ≈ 0,9 MPa`, négligeable même pour un inox chaud. Le risque est la
  **surchauffe**, pas la pression.

---

## 4. Moteur : géométrie, Carnot, Schmidt, West, Beale

### 4.1 Géométrie retenue (moteur gamma)

| Élément | Dimension | Volume |
|---|---|---|
| Piston moteur | Ø 40 mm, course 30 mm (manivelle 15 mm) ; section A_p = 12,57 cm² | V_p = **37,7 cm³** balayés |
| Cylindre du déplaceur (tête chaude) | Ø intérieur 58 mm | — |
| Déplaceur | Ø 55 mm, longueur 90 mm, course 30 mm | V_d = π/4 × 5,5² × 3 = **71,3 cm³** balayés |
| Jeu annulaire autour du déplaceur | 1,5 mm de jeu radial sur 90 mm | π × 0,0565 × 0,0015 × 0,09 ≈ **24 cm³** |
| Jeux aux deux fonds | 2 mm à chaque bout | 2 × π/4 × 5,8² × 0,2 ≈ **10,6 cm³** |
| Tube de liaison + prise de pression | Ø 6 mm intérieur, court | ≈ **3 cm³** |
| Volume mort du piston au point mort haut | 2 mm | 12,57 × 0,2 ≈ **2,5 cm³** |
| **Volumes morts totaux** | | **≈ 40 cm³** |

Rapport V_p / V_d = 0,53 (valeur courante pour un moteur gamma à air : 0,4 à 0,7).

**Taux de compression du volume total.** Dans un moteur gamma, le déplaceur ne change pas le volume
total ; seul le piston moteur le fait :
`r = (V_d + V_morts + V_p) / (V_d + V_morts) = (71,3 + 40 + 37,7) / (71,3 + 40) ≈ 1,34`.

Le jeu annulaire sert de passage au gaz et de **régénérateur rudimentaire** (la paroi du déplaceur stocke
un peu de chaleur à chaque passage). Un jeu trop faible freine le gaz ; trop fort, il ajoute du volume
mort. 1,5 mm est un compromis courant à essayer ; amélioration possible : laine d'acier inox dans le
passage (README § 16).

### 4.2 Rendement de Carnot

`η_C = 1 − T_f / T_c`. Températures du **gaz** (plus basses que la paroi) :

| Gaz chaud | Gaz froid | η_C |
|---|---|---|
| 350 °C (623 K) | 60 °C (333 K) | 1 − 333/623 = **46,5 %** |
| 400 °C (673 K) | 60 °C (333 K) | **50,5 %** |
| 350 °C (623 K) | 40 °C (313 K) | **49,8 %** (refroidissement meilleur, matin d'hiver) |

L'air ambiant de Djibouti (35-45 °C) limite le côté froid : passer de 40 °C à 60 °C côté froid fait
perdre ≈ 3 points de Carnot et, surtout, réduit l'écart de température qui fait tourner le moteur
(facteur `(T_c − T_f)/(T_c + T_f)` de la formule de West : 0,331 → 0,303, soit − 8 % de puissance).

### 4.3 Analyse isotherme de Schmidt (limite haute)

**Modèle :** gaz parfait, volumes chaud et froid à température constante, jeu annulaire à la
température moyenne logarithmique `T_r = (T_c − T_f) / ln(T_c / T_f)`, mouvements sinusoïdaux,
déplaceur en avance de 90° sur le piston moteur, masse de gaz choisie pour que la pression moyenne soit
101,3 kPa. Pression à chaque angle :
`p(θ) = m R / (V_c(θ)/T_c + V_r/T_r + V_f(θ)/T_f)` ; travail `W = ∮ p dV_p`.
(Calcul numérique sur 3 600 points par tour, script de l'équipe à ranger dans `logiciel/`.)

| Gaz chaud / froid | p min | p max | W idéal par cycle | P idéale à 8 tr/s (480 tr/min) |
|---|---|---|---|---|
| 300 °C / 50 °C | ≈ 80 kPa | ≈ 128 kPa | ≈ 0,89 J | ≈ 7,1 W |
| 350 °C / 60 °C | ≈ 79 kPa | ≈ 130 kPa | ≈ 0,97 J | ≈ 7,7 W |
| 400 °C / 60 °C | ≈ 78 kPa | ≈ 132 kPa | ≈ 1,08 J | ≈ 8,6 W |
| 450 °C / 60 °C | ≈ 77 kPa | ≈ 134 kPa | ≈ 1,18 J | ≈ 9,4 W |

Le modèle de Schmidt ignore les pertes (échanges de chaleur imparfaits, frottement du gaz, fuites,
régénération imparfaite) ; un petit moteur d'atelier en réalise en général **15 à 30 %** à l'arbre.
Ces pressions servent à choisir le capteur : **MPX4250AP** (20-250 kPa) ; le MPX5100AP (15-115 kPa)
saturerait. Le travail indiqué mesuré (E10) devrait se situer vers **0,15 à 0,4 J par cycle**.

### 4.4 Formules rapides de West et de Beale

- **West :** `P = F_W × p_moy × f × V_p × (T_c − T_f)/(T_c + T_f)`
  = 0,25 × 101 325 × 8 × 37,7 × 10⁻⁶ × (290/956) ≈ **2,3 W** (F_W = 0,25, bon moteur) ;
  ≈ 0,9 W avec F_W = 0,10 (moteur d'atelier peu optimisé).
- **Beale :** `P = B × p_moy × f × V_p` = 0,015 × 101 325 × 8 × 37,7 × 10⁻⁶ ≈ **0,46 W**
  (B ≈ 0,015 est donné pour des moteurs à paroi chaude vers 650 °C ; notre tête chaude plus froide le
  rend plutôt pessimiste… ou réaliste pour un premier moteur).

**Estimation retenue de la puissance à l'arbre : 0,5 à 2,3 W, valeur centrale ≈ 1,2 W à 480 tr/min.**
Rendement du moteur `P_arbre / Q_entrée ≈ 1,2 / 100 ≈ 1,2 %` (fourchette 0,5 à 2,3 %), à comparer aux
≈ 47 % de Carnot.

**La chaleur disponible suffit-elle ?** Oui : le moteur ne prend que ce que ses échanges permettent ;
avec ≈ 100 W disponibles, la tête chaude se stabilisera à la température où absorbé = pertes + chaleur
prise par le gaz. Si elle dépasse 500 °C, c'est que le moteur prend moins que prévu : défocaliser
partiellement (masquer une partie des miroirs).

---

## 5. Étanchéité du piston moteur

C'est le point dur annoncé par le dossier. Le piston n'a **ni joint ni huile** : l'étanchéité vient d'un
jeu très faible et d'une longueur de piston suffisante.

**Fuite d'air dans le jeu** (écoulement laminaire entre deux surfaces) :
`Q = π D h³ Δp / (12 μ L)`, avec D = 40 mm, h = jeu **radial**, L = 30 mm (longueur du piston),
μ = 1,9 × 10⁻⁵ Pa·s (air chaud), Δp ≈ 25 kPa (écart moyen avec le carter).

| Jeu diamétral | h radial | Fuite Q | Volume perdu par demi-cycle (1/16 s) | Part du volume balayé |
|---|---|---|---|---|
| 0,02 mm | 0,01 mm | ≈ 0,46 cm³/s | ≈ 0,03 cm³ | ≈ 0,1 % |
| 0,04 mm | 0,02 mm | ≈ 3,7 cm³/s | ≈ 0,23 cm³ | ≈ 0,6 % |
| 0,06 mm | 0,03 mm | ≈ 12,4 cm³/s | ≈ 0,78 cm³ | ≈ 2 % |
| 0,10 mm | 0,05 mm | ≈ 57 cm³/s | ≈ 3,6 cm³ | ≈ 10 % : trop |

La fuite varie comme **le cube du jeu** : doubler le jeu multiplie la fuite par 8. Cible : **jeu
diamétral 0,01 à 0,03 mm**, acceptable jusqu'à ≈ 0,05 mm.

**Essai de chute (E6).** Cylindre vertical, fond bouché ; le piston (graphite ρ ≈ 1,8 g/cm³,
Ø 40 × 30 mm ≈ 68 g, + axe ≈ 80 g) appuie sur l'air avec `Δp = m g / A = 0,08 × 9,81 / 1,257 × 10⁻³
≈ 625 Pa`. Temps pour descendre de 20 mm (25 cm³) :

| Jeu diamétral | Temps de descente estimé |
|---|---|
| 0,02 mm | ≈ 36 min |
| 0,04 mm | ≈ 4,5 min |
| 0,06 mm | ≈ 80 s |
| 0,10 mm | ≈ 17 s |

**Critère retenu : ≥ 60 s pour 20 mm** (jeu diamétral ≤ ≈ 0,06 mm). Le même piston, fond ouvert, doit
glisser **librement** sous son poids (pas de point dur sur toute la course).

**Dilatation.** Graphite (≈ 3 × 10⁻⁶ /K) dans de l'acier (≈ 12 × 10⁻⁶ /K) : si le cylindre chauffe de
30 °C, le jeu grandit de `40 × (12 − 3) × 10⁻⁶ × 30 ≈ 0,011 mm`. Le cylindre moteur doit donc rester
**froid** (côté refroidi, loin de la tête chaude), et l'ajustage se fait à la température d'usage. Une
fonte grise (≈ 10,5 × 10⁻⁶ /K) suit mieux l'acier : option si le graphite donne des jeux instables.

---

## 6. Cinématique, volant et couple

**Bielle-manivelle** (manivelle r = 15 mm, bielle L = 75 mm à confirmer au dessin) : position du piston
depuis le point mort haut
`x(θ) = r (1 − cos θ) + L − √(L² − r² sin² θ)` ; volume `V_p(θ) = A_p × x(θ)`. C'est la fonction
`angleVersVolume()` du programme (README § 10).

**Calage :** le maneton du déplaceur est **en avance de 90°** sur celui du piston moteur, dans le sens de
rotation. C'est ce calage qui impose le sens de marche : lancé dans le mauvais sens, le moteur s'arrête
aussitôt. S'il ne démarre pas, essayer d'abord de le lancer dans l'autre sens avant de chercher une
autre cause.

**Volant :** acier Ø 150 × 10 mm.
- Masse `m = π × 0,075² × 0,010 × 7 850 ≈ 1,39 kg` ; inertie `I = ½ m r² ≈ 3,9 × 10⁻³ kg·m²`.
- À 480 tr/min, ω = 50,3 rad/s ; énergie stockée `½ I ω² ≈ 4,9 J`.
- Fluctuation d'énergie dans un tour (compression puis détente) supposée ΔE ≈ 1 J (≈ le travail brut de
  Schmidt) → irrégularité `ΔE / (I ω²) ≈ 1 / 9,9 ≈ 0,10`, soit **± 5 %** de vitesse : acceptable.
  Un volant plus petit (Ø 120 mm, 0,9 kg) donnerait ± 12 % : utilisable mais le moteur calerait plus
  facilement au démarrage.

**Couple utile** : `C = P / ω = 1,2 / 50,3 ≈ 0,024 N·m`. C'est **très peu** : tout frottement compte
(roulements, tige du déplaceur, génératrice). Objectif de frottement total à froid (E8) ≤ 0,01 N·m.

---

## 7. Génératrice et charge électrique

**Hypothèses :** moteur CC à aimants 12-24 V, constante de tension `K_e ≈ 6 mV par tr/min` (exemple : un
moteur 24 V qui tourne ≈ 4 000 tr/min à vide), résistance interne `R_i ≈ 10 Ω`, courant à vide
`I₀ ≈ 30 mA` (valeurs **à mesurer en E12**). Courroie GT2 60 dents / 20 dents : rapport 3.

- Vitesse de la génératrice : 480 × 3 = **1 440 tr/min** → tension à vide `E = 6 × 1,44 ≈ 8,6 V`.
- Constante de couple (unités SI) : `K_t = K_e × 60 / (2π) = 0,006 × 9,55 ≈ 0,057 N·m/A`.
- **Frottement de la génératrice** : `C_f = K_t × I₀ ≈ 0,057 × 0,03 ≈ 1,7 mN·m`, ramené au
  vilebrequin × 3 ≈ **5 mN·m**, soit ≈ 20 % du couple du moteur. Critère de choix : courant à vide le plus
  faible possible ; si C_f ramené dépasse 30 % du couple moteur, changer de génératrice ou réduire le
  rapport.
- Puissance électrique : `P_élec ≈ P_arbre × η_courroie × η_gén ≈ 1,2 × 0,95 × 0,57 ≈ 0,65 W`
  (η_gén ≈ 0,5 à 0,6 à cette faible charge : frottement + pertes Joule). Fourchette : **0,3 à 1,3 W**.
- **Charge optimale** : pour une génératrice idéale, la puissance est maximale quand `R_charge = R_i`
  (`P_max = E² / (4 R_i)` ≈ 1,8 W ici). Mais le moteur Stirling ne peut pas fournir ce couple : en
  chargeant trop, il ralentit et cale. La meilleure charge se trouve **par l'essai** (E13 : balayage du
  rhéostat de 100 Ω vers 5 Ω en surveillant la vitesse). Ordre de grandeur : à 0,65 W sous 50 Ω,
  U ≈ 5,7 V et I ≈ 0,11 A.
- Diode Schottky 1N5819 : chute ≈ 0,3 V à 0,1 A → perte ≈ 0,03 W.

---

## 8. Refroidissement et chaleur rejetée

Chaleur à évacuer côté froid : `Q_f = Q_entrée − W ≈ 100 − 1 ≈ 100 W`.

- **Débit** de la pompe : 0,5 L/min = 0,0083 kg/s. Échauffement de l'eau entre l'entrée et la sortie :
  `ΔT = Q_f / (ṁ c) = 100 / (0,0083 × 4 186) ≈ 2,9 °C`. Mesurable avec deux DS18B20 appairées (E0) :
  résolution 0,0625 °C ; l'écart de justesse entre les deux sondes (jusqu'à ± 0,5 °C) est corrigé par
  l'appairage dans le même bain.
- **Bidon de 10 L** : échauffement `100 × 3 600 / (10 × 4 186) ≈ 8,6 °C par heure`. Avec de l'eau à
  35 °C au départ, la sortie reste < 50 °C pendant ≈ 1 h 30. Au-delà, changer l'eau. Bidon à l'ombre.
- **Serpentin** : tube cuivre Ø 6 mm, 6 spires sur Ø 60 mm ≈ 1,2 m. Contact sur la surface extérieure du
  tube inox (≈ 50 mm de haut) : avec la pâte thermique, l'écart paroi-eau attendu est de quelques degrés
  à 10 °C (à mesurer avec le thermocouple n°3).
- **Pompe** : ≈ 3 W (12 V, 0,25 A), soit plus que la production électrique. Elle est donc alimentée à
  part et comptée dans le bilan net (README § 14). Refroidissement passif possible plus tard
  (thermosiphon, grandes ailettes) : à étudier après E15.

---

## 9. Instruments

### 9.1 Calorimètre (puissance au foyer, E3)

Bloc d'aluminium 60 × 60 × 50 mm, face avant peinte en noir haute température (α ≈ 0,92), flancs isolés
par de la laine céramique, thermocouple au centre (trou Ø 2 mm, pâte thermique).

- Masse `m = 2 700 × 0,06 × 0,06 × 0,05 ≈ 0,486 kg` ; capacité `C = m c = 0,486 × 897 ≈ 436 J/K`.
- À 193 W absorbés : pente `dT/dt = 193 / 436 ≈ 0,44 °C/s` → 20 °C en ≈ 45 s.
- **Méthode :** partir d'un bloc un peu plus froid que l'air (eau fraîche puis séché), mesurer la pente
  entre T_air − 5 °C et T_air + 15 °C (les pertes s'annulent presque autour de T_air), puis
  `P_foyer = C × (dT/dt) / α`.
- La face du bloc (60 × 60) est plus grande que la tache : on mesure toute la puissance concentrée ; la
  part qui tomberait sur un fond de 58 mm s'en déduit avec la mesure de la tache (photo à travers un
  filtre teinte 10, cible graduée).

### 9.2 Frein de Prony (puissance à l'arbre, E11)

Ficelle passée sur une poulie de rayon r = 20 mm, retenue par deux pesons. `C = (F₁ − F₂) × r`,
`P = C × ω`. À 1,2 W et 50 rad/s : C ≈ 0,024 N·m → `F₁ − F₂ ≈ 1,2 N ≈ 122 g` : lisible avec des pesons au
gramme. Serrer progressivement, relever la vitesse à chaque palier → courbe puissance / vitesse.

### 9.3 Diagramme pression-volume (E10)

- MPX4250AP alimenté en 5 V : `U = 5 × (0,004 × p − 0,04)` (p en kPa), soit 0,2 V à 20 kPa et 4,8 V à
  250 kPa ; sensibilité 20 mV/kPa ; réponse ≈ 1 ms.
- Diviseur 10 kΩ / 18 kΩ (rapport 0,643) : 4,8 V → 3,09 V au plus sur l'ESP32 ; sensibilité 12,9 mV/kPa.
- ADC 12 bits de l'ESP32 (≈ 0,8 mV par pas, non linéaire près des extrêmes : étalonnage en E0) :
  **≈ 0,06 kPa par pas**, soit plusieurs centaines de pas pour une variation réelle de ± 15 à 25 kPa.
- Échantillonnage à 5 kHz : ≈ 625 points par cycle à 480 tr/min. Angle par l'AS5600 (sortie analogique,
  12 bits sur 360°) recalé à chaque passage de l'index Hall.
- Le tube entre la prise de pression et le capteur ajoute du volume mort et retarde le signal : le garder
  **≤ 50 mm**, Ø intérieur ≤ 2 mm (≈ 0,16 cm³).

### 9.4 Estimation du rayonnement direct

Mini-cellule photovoltaïque au fond d'un tube noir de longueur 10 fois son ouverture (demi-angle de vue
≈ 5,7°) : elle ne voit que le soleil et son voisinage. Son courant de court-circuit est proportionnel au
rayonnement : `DNI ≈ k × I_cc`. Le coefficient k est **à étalonner** (comparaison avec un instrument de
référence prêté, avec le banc photovoltaïque U-09 s'il dispose d'un pyranomètre, ou avec un modèle de ciel
clair) : à compléter. Incertitude attendue sans référence : ± 10 à 15 %.

---

## 10. Mécanique de la monture : vent, bras

**Prise au vent de la parabole :** `F = ½ ρ v² C_x A` avec ρ ≈ 1,15 kg/m³ (air chaud), C_x ≈ 1,4 (coupelle
concave face au vent), A ≈ 0,5 m².

| Vent | Force |
|---|---|
| 5 m/s (18 km/h) | ≈ 10 N |
| 10 m/s (36 km/h) | ≈ 40 N |
| 15 m/s (54 km/h) | ≈ 90 N |

Avec l'axe d'élévation à ≈ 1 m de haut et un pied de 0,8 m de large, le moment de renversement à
15 m/s vaut ≈ 90 N·m ; pour le tenir avec une marge de 2 : lest `≥ 2 × 90 / 0,4 ≈ 450 N ≈ 45 kg`
(sacs de sable, parpaings). **Essais seulement par vent ≤ 8 m/s** ; parabole rangée à plat ensuite.

**Bras porte-moteur** (tube acier carré 20 × 20 × 1,5 mm, porte-à-faux L ≈ 0,6 m, tête ≈ 2,5 kg) :

- Moment d'inertie de la section : `I = (20⁴ − 17⁴) / 12 ≈ 6 370 mm⁴` ; module `W = I / 10 ≈ 637 mm³`.
- Moment à l'encastrement : `24,5 N × 600 mm ≈ 14 700 N·mm` → contrainte `σ ≈ 23 MPa` (acier : 235 MPa) :
  large marge.
- Flèche : `δ = F L³ / (3 E I) = 24,5 × 600³ / (3 × 210 000 × 6 370) ≈ 1,3 mm`, et elle change quand la
  parabole s'incline : prévoir la **glissière de mise au point** et vérifier la tache à chaque
  changement d'élévation important. Une jambe de force réduit la flèche si besoin.

---

## 11. Bilan global et rendements

Pour DNI = 800 W/m², antenne de 0,45 m², tête chaude à 450 °C, moteur à 480 tr/min :

| Étape | Puissance | Rendement de l'étape |
|---|---|---|
| Rayonnement direct sur l'ouverture | ≈ 360 W | — |
| Au foyer | ≈ 210 W | optique ≈ 58 % |
| Absorbé par la tête chaude | ≈ 193 W | absorption ≈ 92 % |
| Entré dans le gaz | ≈ 100 W | tête chaude ≈ 52 % |
| Travail indiqué (cycle, mesuré par le diagramme p-V) | ≈ 1,5 à 3 W | cycle ≈ 2 % |
| Arbre | ≈ 1,2 W | mécanique ≈ 50-80 % |
| Électricité | **≈ 0,65 W** | courroie + génératrice ≈ 55 % |
| **Global soleil → électricité** | | **≈ 0,18 %** |

Puissance **nette** en comptant la pompe (≈ 3 W) : négative. Les auxiliaires de mesure (≈ 0,75 W) ne sont
pas comptés (instrument, pas système).

**Méthode de mesure de chaque rendement (E15)** : DNI par la mini-cellule ; P_foyer par le calorimètre
(même matinée) ; Q_entrée ≈ P_arbre + Q_f (chaleur rejetée mesurée dans l'eau) ; W indiqué par le
diagramme p-V ; P_arbre par le frein de Prony ; P_élec par l'INA219. Tableau final à remplir dans
`docs/essais.md` (fiche E15) et à comparer à ce tableau.
