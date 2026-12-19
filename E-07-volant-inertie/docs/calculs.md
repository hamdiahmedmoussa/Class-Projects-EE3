# Calculs et dimensionnement (E-07)

Tous les résultats sont des **estimations**. Ils seront remplacés par les valeurs mesurées au fur et à
mesure des essais (colonne « Mesuré » à remplir). Une valeur mesurée qui s'écarte de plus de 30 % de
l'estimation doit être expliquée avant l'essai suivant.

## 1. Hypothèses

| Symbole | Grandeur | Valeur retenue | Origine |
|---|---|---|---|
| ρ | Masse volumique de l'acier | 7 850 kg/m³ | Valeur courante |
| R, e | Rayon et épaisseur du disque | 0,100 m ; 0,020 m | Choix (rubrique 5) |
| ν | Coefficient de Poisson de l'acier | 0,3 | Valeur courante |
| Re | Limite élastique S235 | ≥ 235 MPa | Norme EN 10025 |
| n | Vitesse de service | 3 000 tr/min | Choix |
| KV | Constante de vitesse du moteur | 190 tr/min/V | Fiche du moteur 6354 (à mesurer en E1) |
| U_alim | Tension de l'alimentation | 24 V | Mean Well LRS-150-24 |
| V_d | Chute de tension dans le pont triphasé (2 diodes) + D2 | ≈ 2,0 V | Diodes silicium ≈ 0,8 V, Schottky ≈ 0,4 V |
| U_min | Tension minimale d'entrée du LTC3780 utilisée | ≈ 6 V | Module « 5-32 V », marge prise |
| η_conv | Rendement du convertisseur buck-boost | ≈ 0,88 | Ordre de grandeur pour ce type de module |
| P_aux | Consommation des auxiliaires sur le 12 V (bobine K1 ≈ 1,8 W, ZS-X11H et capteurs) | ≈ 2,5 W | Estimation (ESP32 alimenté par l'USB pendant les mesures) |
| C_roul | Couple de frottement des 2 paliers | ≈ 0,006 N·m | Ordre de grandeur pour des roulements 20 mm avec joints, faible charge |
| C_fer | Couple de pertes du moteur tournant à vide (fer, roulements du moteur) | ≈ 0,013 N·m (≈ 4 W à 3 000 tr/min) | Estimation : **valeur la plus incertaine**, mesurée en E5 |
| ν_air | Viscosité cinématique de l'air à ≈ 35 °C | 1,6 × 10⁻⁵ m²/s | Tables |

## 2. Disque : masse, inertie, énergie

```
m = ρ π R² e = 7 850 × π × 0,1² × 0,02 ≈ 4,93 kg
J = ½ m R² = 0,5 × 4,93 × 0,01 ≈ 0,0247 kg·m²
ω = 2π n / 60 = 2π × 3 000 / 60 ≈ 314 rad/s
E = ½ J ω² = 0,5 × 0,0247 × 314² ≈ 1 217 J ≈ 0,34 Wh
v_bord = ω R ≈ 31,4 m/s
```

L'arbre (Ø 20 × 250 mm, ≈ 0,6 kg, rayon 10 mm), les bagues et l'accouplement ajoutent moins de 1 % à `J`
(l'inertie dépend du carré du rayon). Le rotor du moteur 6354 ajoute ≈ 1 à 2 % (à vérifier en E6).

| Vitesse (tr/min) | ω (rad/s) | Énergie (J) | Part de l'énergie à 3 000 tr/min |
|---|---|---|---|
| 1 000 | 105 | 135 | 11 % |
| 1 500 | 157 | 304 | 25 % |
| 2 000 | 209 | 541 | 44 % |
| 3 000 | 314 | 1 217 | 100 % |
| 4 560 (maximum physique) | 478 | 2 812 | 231 % |

| Mesuré | Valeur |
|---|---|
| Masse du disque (E0) | À compléter |
| J calculé avec les cotes réelles (E0) | À compléter |

## 3. Résistance du disque

Disque plein en rotation, contrainte maximale au centre :

```
σ_centre = (3 + ν)/8 × ρ ω² R² = 0,4125 × 7 850 × 314² × 0,01 ≈ 3,2 MPa
```

Avec un alésage central petit devant R, la contrainte tangentielle au bord du trou est environ le
double : **σ ≈ 6,4 MPa** à 3 000 tr/min. À la vitesse maximale physique (4 560 tr/min), elle vaut
≈ 6,4 × (4 560/3 000)² ≈ **15 MPa**.

Vérification avec la formule exacte d'un disque percé (alésage `a` = 10 mm, rayon extérieur `b` = 100 mm) :
`σ_t(a) = (3 + ν)/4 × ρ ω² [b² + (1 − ν)/(3 + ν) a²]` ≈ 6,41 MPa à 3 000 tr/min et ≈ 14,8 MPa à 4 560 tr/min :
la formule simplifiée (« deux fois le centre ») est bonne.

Cas défavorable « anneau mince » (toute la masse au rayon extérieur) : `σ = ρ ω² R² = ρ v²` =
7 850 × 31,4² ≈ **7,7 MPa** à 3 000 tr/min (≈ 18 MPa à 4 560 tr/min). C'est la contrainte tangentielle qui
s'exerce dans une jante ; notre disque plein est légèrement moins sollicité.

Rainure de clavette : une entaille multiplie la contrainte locale par un coefficient `K_t` ≈ 2 à 3
(ordre de grandeur) : ≈ 13 à 19 MPa à 3 000 tr/min, ≈ 30 à 45 MPa à 4 560 tr/min, toujours très inférieur à 235 MPa.

Marge par rapport à la limite élastique : 235 / 15 ≈ **16** dans le pire cas (≈ 37 en service). Le disque
lui-même n'est donc pas le point faible : ce sont la **fixation sur l'arbre** (clavette, bagues), le
**balourd** et les défauts de matière (d'où l'acier laminé contrôlé, et le refus de la fonte).

Vitesse de bord à laquelle un disque plat en acier atteindrait la limite élastique (ordre de grandeur) :
au bord de l'alésage, `σ = (3 + ν)/4 × ρ v²`, donc `v = √(4 Re / ((3 + ν) ρ))` ≈ √(4 × 235·10⁶ / (3,3 × 7 850)) ≈ 190 m/s, soit
≈ 18 200 tr/min pour R = 0,1 m. Nous restons à 31 m/s.

**Vitesse d'éclatement (estimation idéale, sans défaut)** :

| Critère | Contrainte | Vitesse du bord | Vitesse de rotation (R = 0,1 m) | Rapport à 3 000 tr/min |
|---|---|---|---|---|
| Début de déformation permanente (`Re` = 235 MPa) | 235 MPa | ≈ 190 m/s | ≈ 18 200 tr/min | ≈ 6 |
| Rupture (`Rm` ≥ 360 MPa, S235) | 360 MPa | ≈ 236 m/s | ≈ 22 500 tr/min | ≈ 7,5 |
| Anneau mince, `σ = ρ v²` = `Re` | 235 MPa | ≈ 173 m/s | ≈ 16 500 tr/min | ≈ 5,5 |

Énergie stockée à 18 200 tr/min : 1 217 × (18 200 / 3 000)² ≈ 45 kJ. Dans la réalité, un défaut de matière,
une soudure ou une entaille feraient éclater le disque bien plus bas : c'est la raison du contrôle de l'acier,
du refus de la fonte et de la limite de vitesse. Avec le maximum physique (4 560 tr/min), la marge sur la
vitesse reste ≈ 4.

## 4. Arbre, roulements, vitesse critique

- Arbre acier Ø 20 mm, entraxe des paliers ≈ 120 mm (épaisseur des plaques + anneau de 80 mm), disque au
  milieu. Moment quadratique `I = π d⁴ / 64 ≈ 7,85 × 10⁻⁹ m⁴`.
- Flèche sous le poids du disque (cas défavorable : arbre horizontal, 150 mm) :
  `δ = F L³ / (48 E I) = 48,4 × 0,15³ / (48 × 2,1·10¹¹ × 7,85·10⁻⁹) ≈ 2 µm`.
- Première vitesse critique (formule de Rayleigh simplifiée) : `ω_c = √(g/δ) ≈ 2 180 rad/s ≈ 20 800 tr/min`,
  soit ≈ 7 fois la vitesse de service. Pas de résonance de l'arbre attendue ; le banc peut cependant avoir
  ses propres résonances (pieds, table) : à rechercher en E3.
- Couple transmis : au plus ≈ 0,3 N·m (accélération et frein) : clavette 6 × 6 et accouplement très largement suffisants.
- Paliers UCF204 : charge radiale = force de balourd (≈ 9 N pour 1 g à 90 mm) + jeu ; charge axiale = poids
  du disque (≈ 50 N) sur le palier bas ; durée de vie sans objet à ces charges. Vitesse limite ≈ 5 000 tr/min
  (lubrification à la graisse, à vérifier sur le catalogue du fabricant choisi).

## 5. Équilibrage

Qualité visée **G6.3** (ISO 21940-11) :

```
e_adm = G / ω = 6,3 mm/s / 314 rad/s ≈ 0,020 mm
U_adm = m × e_adm = 4 930 g × 0,020 mm ≈ 99 g·mm  → ≈ 1,1 g à 90 mm du centre
Force de balourd à 3 000 tr/min : F = U ω² = 99·10⁻⁶ kg·m × 314² ≈ 9,8 N
```

Un balourd de 10 g à 90 mm donnerait ≈ 89 N, tournant à 50 Hz : vibrations nettes. Correction par
perçage au point lourd : un trou Ø 8 mm de profondeur `p` dans l'acier enlève ≈ 0,39 g par mm de
profondeur (`π × 4² × 1 × 7,85·10⁻³`).

| Mesuré | Valeur |
|---|---|
| Balourd initial estimé (E2) | À compléter |
| Masse enlevée et position (E2) | À compléter |

## 6. Moteur et générateur

```
K_e = K_t = 60 / (2π × KV) = 60 / (2π × 190) ≈ 0,050 V·s/rad   (≈ 5,3 V pour 1 000 tr/min)
f.é.m. à 3 000 tr/min ≈ 0,050 × 314 ≈ 15,8 V
Tension redressée sur le bus ≈ 15,8 − 2,0 ≈ 13,8 V
Vitesse maximale à vide sous 24 V ≈ 24 × 190 ≈ 4 560 tr/min (en pratique un peu moins)
Vitesse minimale utile (bus à 6 V) : (6 + 2,0) / 0,0503 ≈ 159 rad/s ≈ 1 520 tr/min (estimation retenue)
Énergie récupérable 3 000 → 1 520 tr/min : 1 − (1 520/3 000)² ≈ 74 % ≈ 905 J (il reste ≈ 26 % ≈ 310 J)
```

`K_e` réel à mesurer en E1 (tension à vide redressée ou crête entre phases, à vitesse connue au tachymètre).

## 7. Pertes et ralentissement

Couple de pertes modélisé : `C_pertes(ω) = C_roul + C_fer + C_air(ω)`.

Frottement de l'air (disque libre, deux faces, régime laminaire, von Kármán) :

```
Re = ω R² / ν_air = 314 × 0,01 / 1,6·10⁻⁵ ≈ 2,0 × 10⁵   (laminaire : < ≈ 3 × 10⁵)
C_M = 3,87 / √Re ≈ 0,0087
C_air = ½ ρ_air ω² R⁵ C_M = 0,5 × 1,2 × 314² × 10⁻⁵ × 0,0087 ≈ 0,0052 N·m   (≈ 1,6 W)
```

À 3 000 tr/min : `C_pertes ≈ 0,006 + 0,013 + 0,005 ≈ 0,024 N·m`, soit **≈ 7,5 W**.

Simulation numérique de `J dω/dt = − C_pertes(ω)` (pas de 0,05 s) :

| Résultat (estimation) | Valeur |
|---|---|
| Temps pour perdre la moitié de l'énergie (3 000 → 2 120 tr/min) | ≈ 100 s |
| Temps jusqu'à l'arrêt | ≈ 6 min |
| Perte au départ | ≈ 7,5 W / 1 217 J ≈ 0,6 % de l'énergie par seconde |
| Perte par heure | **100 %** (le disque est arrêté bien avant une heure) |

Méthode de mesure (E5) : à partir de la courbe n(t), `C_pertes = − J × dω/dt` (pente calculée sur des
fenêtres de 5 s), `P = C_pertes × ω`. Les pertes du moteur seul sont mesurées à part
(puissance absorbée par le moteur nu, sans disque, moins les pertes cuivre) : la différence donne les
pertes du disque et des paliers.

**« Perte de vitesse par heure »** (mesure promise par le dossier) : comme le volant s'arrête en quelques
minutes, on donnera la courbe complète et la perte exprimée en % de vitesse et d'énergie **par minute**
au départ, puis ramenée à l'heure (100 % pour ce banc), à comparer avec l'autodécharge horaire de la batterie.

| Mesuré | Valeur |
|---|---|
| Temps de demi-énergie, moteur accouplé (E5) | À compléter |
| Temps d'arrêt, moteur accouplé (E5) | À compléter |
| Pertes à 3 000 tr/min, total / moteur seul (E5) | À compléter |

## 8. Décharge pendant une coupure

Modèle : la charge 12 V demande `P_12 = P_utile + P_aux` ; le bus fournit `P_12 / η_conv` sous la tension
`U_bus = K_e ω − V_d` ; le moteur fournit donc `K_e ω × I_bus` (pertes des diodes incluses) ; on ajoute le
couple de pertes du § 7. Simulation jusqu'à `U_bus = 6 V` :

| Charge utile | P_12 totale | Durée de maintien (estimation) | Énergie rendue au 12 V | Vitesse finale |
|---|---|---|---|---|
| 0 W (auxiliaires seuls) | 2,5 W | ≈ 100 s | ≈ 255 J | ≈ 1 520 tr/min |
| **5 W** | 7,5 W | **≈ 57 s** | ≈ 430 J | ≈ 1 520 tr/min |
| **10 W** | 12,5 W | **≈ 40 s** | ≈ 500 J | ≈ 1 520 tr/min |

Plus la charge est forte, plus la part d'énergie qui lui revient est grande (les frottements ont moins
de temps pour agir). Exigences retenues avec une marge : ≥ 45 s à 5 W, ≥ 30 s à 10 W.

Bilan à 5 W utiles (recalculé le 19/12/2026) : 1 217 J stockés ≈ 286 J (lampe) + 143 J (auxiliaires) +
≈ 100 J (diodes) + ≈ 60 J (convertisseur) + ≈ 316 J (frottements) + ≈ 312 J (restent dans le disque) ≈ 1 217 J.

| Mesuré | Valeur |
|---|---|
| Durée à 5 W (E7) | À compléter |
| Durée à 10 W (E7) | À compléter |
| Creux de tension sur le 12 V à la coupure (E7) | À compléter |

## 9. Charge du volant

Accélération de 0 à 3 000 tr/min en ≈ 90 s :

```
α = 314 / 90 ≈ 3,5 rad/s²
C_accél = J α ≈ 0,086 N·m ; avec les pertes : ≈ 0,11 N·m en fin de charge
I_moteur ≈ C / K_t ≈ 0,11 / 0,050 ≈ 2,2 A
P_méca en fin de charge ≈ 0,11 × 314 ≈ 35 W ; côté alimentation ≈ 45 W (rendement ≈ 80 %)
Énergie mécanique à fournir ≈ 1 217 J + frottements pendant la charge (≈ 315 J) ≈ 1,53 kJ
Énergie prise au réseau ≈ 1,53 kJ / 0,8 (moteur + contrôleur, hypothèse) ≈ 1,9 kJ ≈ 0,53 Wh
```

L'alimentation 24 V 6,5 A (150 W) suffit largement ; limite logicielle du courant fixée à 5 A.
Maintien à 3 000 tr/min : ≈ 7,5 W / 0,8 ≈ 9,4 W pris au réseau.

**Rendement aller-retour attendu** : énergie rendue à la lampe (≈ 286 J) / énergie prise au réseau
(≈ 1,9 kJ) ≈ 15 % pour la lampe seule ; ≈ 23 % en comptant aussi les auxiliaires (≈ 430 J). Fourchette
annoncée : ≈ 20 % (15 à 25 %) pour l'ensemble de la sortie 12 V. (Une version précédente donnait 25 à 35 %,
en oubliant le rendement du moteur et du contrôleur à la charge.)

## 10. Frein électrique

Résistance `R_f = 2,2 Ω` sur le nœud G (après le pont redresseur) :

```
I_0 = (15,8 − 1,6) / 2,2 ≈ 6,4 A ;  P_0 ≈ 6,4² × 2,2 ≈ 92 W
Constante de temps électrique : τ ≈ J R / K_e² ≈ 0,0247 × 2,25 / 0,050² ≈ 22 s (plus les pertes)
3 000 → 300 tr/min : ≈ 62 s, arrêt complet en ≈ 100 s (simulation) ; énergie : ≈ 880 J dans la
résistance, ≈ 180 J dans les diodes du pont, ≈ 160 J en frottements
Pire cas (4 560 tr/min) : I_0 ≈ (24 − 1,6) / 2,2 ≈ 10 A, énergie ≤ 2,8 kJ ; résistance à boîtier aluminium (≈ 0,1 kg,
c ≈ 900 J/(kg·K)) : échauffement ≈ + 30 °C sans compter la plaque de refroidissement
```

Le relais K1 (contacts 40 A) et les câbles 2,5 mm² supportent ce courant. Le frein est volontairement
doux : un frein trop fort (court-circuit des phases) ferait chauffer le moteur et provoquerait un
à-coup sur la clavette.

## 11. Carter (ordre de grandeur, non vérifié par un essai)

- Énergie à absorber si le disque se libère de l'arbre et heurte l'anneau : au plus l'**énergie cinétique
  stockée**, soit ≈ 1,2 kJ à 3 000 tr/min (≈ 2,8 kJ à 4 560 tr/min), à laquelle s'ajoute celle du petit rotor du
  moteur si l'accouplement transmet un à-coup (≈ 1 à 2 %). Le centre du disque ne se déplace pas à 31 m/s : seul
  le bord a cette vitesse, et l'énergie ne peut que se convertir (rotation → choc, frottement, déformation). *(Une
  première version de ce calcul ajoutait à tort une énergie de translation de 2,4 kJ, soit 3,6 kJ : c'était
  compter l'énergie deux fois ; corrigé le 19/12/2026.)* Pour comparaison, si le disque se brisait en 4 quarts
  (cas improbable : vitesse d'éclatement ≈ 6 fois la vitesse de service), chaque quart (≈ 1,2 kg), dont le centre
  de masse se déplace à ≈ 19 m/s, porterait ≈ 220 J de translation en plus de sa rotation : ordre de grandeur,
  à ne pas prendre pour une valeur précise.
- Anneau en tube d'acier de 6,3 mm, serré entre deux plaques d'acier de 8 et 10 mm par 4 tiges M12
  classe 8.8 : les fabricants de meuleuses et de machines-outils utilisent des carters d'acier de
  quelques millimètres pour des meules de plus haute énergie. On estime que l'anneau se déformerait sans
  être percé, **mais ce n'est pas démontré** : d'où la distance de sécurité, personne dans le plan du
  disque, et la montée progressive en vitesse.

## 12. Énergie et coût

- Prix de l'électricité : ≈ 0,28 USD/kWh (Africa Energy Portal, 2022) ≈ 50 FDJ/kWh (1 USD ≈ 177,7 FDJ).
- Maintien permanent à 3 000 tr/min : ≈ 9,4 W × 8 760 h ≈ 82 kWh/an ≈ 23 USD ≈ 4 100 FDJ par an.
- Une charge : ≈ 1,9 kJ ≈ 0,0005 kWh ≈ 0,03 FDJ.

## 13. Batterie de comparaison

- 4 cellules 18650 en série, ≈ 2,5 Ah chacune : ≈ 14,8 V × 2,5 Ah ≈ 37 Wh, soit ≈ 110 fois l'énergie du volant.
- Masse des cellules ≈ 4 × 47 g ≈ 0,19 kg → ≈ 190 Wh/kg (cellules) contre ≈ 0,07 Wh/kg (disque seul).
- Autodécharge : quelques % par mois pour les cellules, plus la consommation du BMS (souvent quelques
  dizaines de µA) : ≈ 0,1 %/h au plus (estimation, mesurée en E8 sur 7 jours).
- Durée théorique à 7,5 W (5 W + auxiliaires) : 37 Wh × 0,88 / 7,5 W ≈ 4 h 20 min.
  Pour l'essai, on arrête la décharge après 10 min (comparaison du temps de réponse et de la tension).
