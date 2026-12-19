# Calculs et dimensionnement (E-04)

Tous les résultats de ce fichier sont des **estimations** calculées avant toute fabrication
(décembre 2026). Ils servent à choisir le matériel et à savoir quoi mesurer. Chaque valeur sera
remplacée par la mesure correspondante (numéro d'essai indiqué) dès qu'elle existera.

Unités : mm, cm, m ; H (henry), F (farad), Hz. Les formules de Wheeler et de Medhurst sont écrites avec
les longueurs en **pouces** (1 pouce = 25,4 mm), comme dans les sources d'origine.

---

## 0. Hypothèses générales

| Hypothèse | Valeur retenue | Pourquoi |
|---|---|---|
| Réseau électrique à Djibouti | 220-230 V, 50 Hz | Valeur nominale ; à vérifier au multimètre dans la salle d'essai |
| Tension du bus continu (étape finale) | ≈ 311 V (220 V × √2) | Redressement double alternance + condensateur |
| Tension du bus (étape basse tension) | 24 puis 48 V | Alimentation de laboratoire limitée en courant |
| Topologie | **SSTC demi-pont** (bobine Tesla à semi-conducteurs), primaire non accordé, rétroaction prise sur la base du secondaire | Plus simple et plus sûre qu'une DRSSTC (voir README, rubrique 5) |
| Température ambiante | jusqu'à 40-45 °C | Été à Djibouti : refroidissement des transistors dimensionné pour cela |
| Air | humide et salin | Isolation du secondaire renforcée (vernis), distances d'isolement augmentées |

---

## 1. Bobine secondaire

### 1.1 Géométrie

| Grandeur | Valeur | Remarque |
|---|---|---|
| Tube support | PVC, diamètre extérieur **75 mm** | Tube d'évacuation courant ; à vérifier : PVC sec, sans charge métallique |
| Hauteur bobinée h | **300 mm** | Rapport h/D = 4 : valeur classique (entre 3 et 5) |
| Fil | cuivre émaillé **0,25 mm** (≈ AWG 30), diamètre avec émail ≈ 0,28 mm | |
| Nombre de spires N | 300 / 0,28 ≈ **1 070 spires** | Spires jointives |
| Longueur de fil | π × 0,0753 m × 1 070 ≈ **253 m** | Diamètre moyen = tube + 1 fil |
| Masse de cuivre | section 0,0491 mm² × 253 m × 8 960 kg/m³ ≈ **0,11 kg** | Une bobine de 250 g suffit, avec marge pour une erreur |
| Résistance en continu | 0,0172 Ω·mm²/m × 253 / 0,0491 ≈ **89 Ω** | À mesurer en E1 |

### 1.2 Inductance (formule de Wheeler, bobine à une couche)

`L (µH) = r² × N² / (9 r + 10 h)`   avec r = rayon et h = hauteur, en pouces.

- r = 37,6 mm = 1,481 pouce ; h = 300 mm = 11,81 pouces ; N = 1 070.
- r² × N² = 2,193 × 1 144 900 ≈ 2,51 × 10⁶
- 9 r + 10 h = 13,33 + 118,1 = 131,4
- **L₂ ≈ 19 100 µH ≈ 19 mH** (précision de la formule ≈ 1 % pour h > 0,8 r ; l'incertitude vient
  surtout du nombre réel de spires). À mesurer en E1 au pont LCR.

### 1.3 Capacité propre du secondaire (approximation de Medhurst)

`C_propre (pF) ≈ 0,29 h + 0,41 r + 1,94 × √(r³ / h)`   (h et r en pouces)

= 0,29 × 11,81 + 0,41 × 1,481 + 1,94 × √(3,25 / 11,81) = 3,42 + 0,61 + 1,02 ≈ **5 pF**

### 1.4 Capacité du « chapeau » (topload) en tore

Tore en gaine d'aluminium : diamètre de la gaine d₁ = 50 mm (2 pouces), diamètre extérieur du tore
d₂ = 150 mm (6 pouces). Formule empirique courante pour un tore isolé dans l'espace :

`C (pF) ≈ 2,8 × (1,2781 − d₁/d₂) × √(π² × (d₂ − d₁) × d₁ / 4)`   (pouces)

= 2,8 × (1,2781 − 0,333) × √(9,87 × 4 × 2 / 4) = 2,8 × 0,945 × 4,44 ≈ **12 pF** (tore isolé).

Posé sur la bobine, près du sol et du primaire, le tore « voit » moins d'espace libre : on compte
**≈ 75 %** de cette valeur, soit **≈ 9 pF effectifs** (hypothèse, à vérifier par la mesure de f₀).

### 1.5 Fréquence de résonance

`f₀ = 1 / (2π √(L₂ × C_totale))`

| Cas | C totale | f₀ estimée |
|---|---|---|
| Secondaire seul, sans topload | ≈ 5 pF | ≈ **515 kHz** |
| Avec topload, hypothèse basse | ≈ 12 pF | ≈ 330 kHz |
| **Avec topload, valeur retenue** | **≈ 14 pF** | **≈ 310 kHz** |
| Avec topload, hypothèse haute | ≈ 18 pF | ≈ 270 kHz |

Calcul de la valeur retenue : L₂ × C = 0,0191 × 14 × 10⁻¹² = 2,67 × 10⁻¹³ ; √ = 5,17 × 10⁻⁷ ;
2π × 5,17 × 10⁻⁷ = 3,25 × 10⁻⁶ ; f₀ ≈ 308 kHz.

**Contrôle grossier (quart d'onde)** : une bobine résonne à peu près quand son fil fait un quart de
longueur d'onde : f ≈ c / (4 × 253 m) ≈ 3 × 10⁸ / 1 012 ≈ **296 kHz**. Ce n'est qu'un ordre de grandeur
(la règle est imprécise pour une bobine), mais il confirme la zone 250-350 kHz.

> **Ce qu'on retient :** les transistors, le transformateur de grille et la rétroaction doivent
> fonctionner entre **250 et 550 kHz** (avec et sans topload). Mesure réelle : essai E2.

### 1.6 Facteur de qualité, temps de montée, impédance

- Effet de peau à 300 kHz : δ ≈ 66 / √f mm = 66 / 548 ≈ **0,12 mm**, presque égal au rayon du fil
  (0,125 mm). La résistance en haute fréquence est donc plus forte qu'en continu : on estime
  **R_HF ≈ 150 à 250 Ω** (effet de peau + effet de proximité des spires voisines).
- Réactance : ωL = 2π × 310 000 × 0,0191 ≈ **37 200 Ω**.
- Facteur de qualité à vide : `Q = ωL / R_HF` ≈ 37 200 / 200 ≈ **≈ 190** (plage 150-250).
  Mesure en E2 : `Q = f₀ / Δf` où Δf est la largeur de la courbe de résonance à −3 dB.
- Temps caractéristique de montée de la tension : `τ = 2Q / ω = Q / (π f₀)` ≈ 190 / (π × 310 000)
  ≈ **190 µs**. Une impulsion plus longue que 1 à 2 τ n'apporte presque plus rien et chauffe les
  transistors : c'est ce qui fixe la **durée d'impulsion maximale de 150 µs** (§ 4).
- Impédance caractéristique : `Z = √(L₂ / C)` = √(0,0191 / 14 × 10⁻¹²) ≈ **37 kΩ**. Pour 80 kV au
  sommet, le courant à la base du secondaire vaut ≈ 80 000 / 37 000 ≈ **2 A crête**. Cela sert à
  dimensionner le transformateur de courant de rétroaction (§ 5.3).

---

## 2. Bobine primaire

| Grandeur | Valeur | Remarque |
|---|---|---|
| Support | tube PVC Ø 110 mm (diamètre moyen des spires ≈ 114 mm) | Écart radial avec le secondaire ≈ 17 mm |
| Fil | câble souple silicone **2,5 mm²** (isolant haute température), Ø extérieur ≈ 4,2 mm | |
| Spires | **8 spires**, prises intermédiaires à 5, 6 et 7 spires | Moins de spires = plus de courant et de puissance |
| Pas | 6 mm → hauteur ≈ 48 mm | Placée au bas du secondaire |

**Inductance (Wheeler)** : r = 57 mm = 2,244 pouces, h = 1,89 pouce, N = 8 :
L₁ = 2,244² × 64 / (9 × 2,244 + 18,9) = 322 / 39,1 ≈ **8 µH** (≈ 5 µH avec 6 spires).

**Réactance à 310 kHz** : X₁ = 2π × 310 000 × 8,2 × 10⁻⁶ ≈ **16 Ω**.

**Couplage** : primaire court et plus large que le secondaire → coefficient de couplage estimé
**k ≈ 0,2 à 0,3**. Mutuelle : M = k √(L₁ L₂) ≈ 0,25 × √(8,2 × 10⁻⁶ × 0,0191) ≈ **0,1 mH**.

---

## 3. Étage de puissance (demi-pont)

### 3.1 Tension appliquée au primaire

Le demi-pont applique au primaire un signal carré de ± V_bus/2 (le point milieu est fait par deux
condensateurs). Le fondamental de ce carré a pour amplitude :

`V₁ (crête) = (4 / π) × V_bus / 2`

| Étape | V_bus | V₁ crête du fondamental | Courant magnétisant crête ≈ V₁ / X₁ (8 spires) |
|---|---|---|---|
| Basse tension | 24 V | 15 V | ≈ 1 A |
| Basse tension | 48 V | 31 V | ≈ 2 A |
| Secteur via variac (≈ 100 V eff.) | ≈ 141 V | 90 V | ≈ 6 A |
| Secteur plein (220 V) | ≈ 311 V | 198 V | **≈ 12 A** |

Sous charge (arcs), le courant réel est plus élevé (courant ramené du secondaire) : on retient
**10 à 20 A crête** au secteur plein, à mesurer en E7 avec un transformateur de courant sur le primaire.

### 3.2 Ordre de grandeur de la tension au sommet

Tension induite dans le secondaire : ωM I₁ ≈ 1,95 × 10⁶ × 0,1 × 10⁻³ × 12 ≈ **2,3 kV crête**.
À la résonance, sans pertes, elle serait multipliée par Q (≈ 190) : plusieurs centaines de kV. En
pratique, **dès que les arcs apparaissent, ils chargent la bobine, Q s'effondre et la tension
plafonne**. Ordre de grandeur attendu : **50 à 100 kV** au sommet. Cette valeur n'est **pas mesurable**
avec nos appareils (aucune sonde n'est prévue pour cela) : on mesure la longueur des arcs à la place.

### 3.3 Choix des transistors

| Critère | Besoin | IRFP460 (choix) |
|---|---|---|
| Tension | V_bus = 311 V + surtensions → ≥ 450 V | V_DS = 500 V |
| Courant | 10-20 A crête par rafales de ≤ 150 µs | I_D = 20 A (25 °C), 13 A (100 °C), 80 A en impulsion |
| Fréquence | 250-550 kHz | MOSFET : pas de « traînée » de courant comme un IGBT |
| Commande | grille 10-15 V | V_GS max ± 20 V |

Pour l'étape basse tension seule (≤ 48 V), un IRFP260N (200 V, 50 A) conviendrait aussi, mais on garde
les **mêmes IRFP460** pour toutes les étapes : le montage final est déjà testé à basse tension.

### 3.4 Pertes et refroidissement (estimation)

- R_DS(on) de l'IRFP460 : 0,27 Ω à 25 °C, ≈ 0,5 Ω à 100 °C.
- Pendant une rafale, courant efficace dans le primaire ≈ 15 A / √2 ≈ 10,6 A, partagé : chaque
  transistor conduit la moitié du temps → pertes par conduction ≈ 0,5 × 10,6² × 0,5 ≈ **28 W par
  transistor pendant la rafale**.
- Avec un rapport cyclique d'interruption de 10 % : ≈ **2,8 W moyens** par transistor, plus les pertes
  de commutation (faibles si la rétroaction commute près du zéro de courant ; on compte autant) :
  **≈ 5-6 W par transistor**.
- Température de jonction : T_j = T_amb + P × (R_th jonction-boîtier + boîtier-radiateur + radiateur-air)
  ≈ 45 + 6 × (0,45 + 0,5 + 2) ≈ **63 °C** avec un radiateur de 2 °C/W ventilé. Large marge
  (T_j max = 150 °C). Mesurer la température du radiateur en E9 (ne jamais toucher pendant le
  fonctionnement : mesure après coupure et décharge, ou thermomètre infrarouge à distance).

### 3.5 Bus continu (étape secteur)

| Élément | Valeur | Calcul |
|---|---|---|
| Pont redresseur | KBPC3510 (35 A, 1 000 V) | Large marge en tension et en courant d'appel |
| Condensateur de bus | 470 µF / 450 V | Énergie stockée : ½ C V² = ½ × 470 × 10⁻⁶ × 311² ≈ **23 J : mortel** |
| Chute de tension pendant une rafale | ΔV = I × t / C ≈ 3 A × 150 µs / 470 µF ≈ **1 V** | Négligeable |
| Condensateurs du point milieu | 2 × 1 µF / 630 V **polypropylène (MKP)** | Ils portent le courant HF du primaire : jamais d'électrochimique ici |
| Ondulation HF au point milieu | X_C (2 µF vus en parallèle) = 1 / (2π × 310 000 × 2 × 10⁻⁶) ≈ 0,26 Ω → ≈ 3 V pour 12 A | Acceptable |
| Découplage au plus près des transistors | 0,47 µF / 630 V MKP | |
| Résistance de décharge | 47 kΩ / 5 W en parallèle sur le bus | τ = R C = 47 000 × 470 × 10⁻⁶ ≈ 22 s ; passage de 311 V à 50 V en τ × ln(311/50) ≈ **40 s** ; puissance dissipée 311² / 47 000 ≈ 2 W |
| Limiteur de courant d'appel | thermistance CTN 10 Ω (type 10D-20) | Pic à la mise sous tension ≈ 311 / 10 ≈ 31 A (le pont supporte ≈ 400 A en pointe) |
| Fusible secteur | **4 A temporisé (T4A)**, à ajuster après E9 | Puissance moyenne ≤ 150 W → courant efficace ≲ 1,5 A, pointes de charge du condensateur |

> **Règle :** après chaque coupure, attendre **au moins 2 minutes** puis **vérifier au multimètre que le
> bus est sous 30 V** avant de toucher quoi que ce soit (rubrique 13 du README).

---

## 4. Interrupteur (modulation musicale)

La bobine ne fonctionne pas en continu : elle est allumée par **rafales** (« bursts »). Chaque rafale
produit un arc bref ; l'arc chauffe brusquement l'air, qui se dilate et fait un « clic ». Si les rafales
se répètent à la fréquence f, on entend une note de fréquence f. C'est le principe du haut-parleur à
plasma.

| Grandeur | Formule | Valeur limite retenue |
|---|---|---|
| Fréquence d'une note MIDI n | `f = 440 × 2^((n − 69) / 12)` | Notes 36 à 84 : **65 Hz à 1 047 Hz** |
| Durée d'une rafale T_on | réglable au potentiomètre | **≤ 150 µs** (logiciel), **≤ 200 µs** (limiteur matériel côté bobine) |
| Rapport cyclique | `D = T_on × f` (somme sur les notes jouées) | **≤ 10 %** (logiciel) |
| Réduction automatique | si T_on × f > 10 %, alors T_on = 0,10 / f | À 1 kHz : T_on ≤ 100 µs |
| Polyphonie | 2 notes au maximum, rafales séparées d'au moins 2 × T_on | |

Exemples : La 440 Hz avec T_on = 150 µs → D = 6,6 % ; Do 1 047 Hz → T_on ramené à 95 µs.

**Puissance moyenne** : `P_moy ≈ P_rafale × D`. Avec une puissance pendant la rafale estimée entre
**0,6 et 1,2 kW** (bus 311 V × 2 à 4 A moyens pendant la rafale), on obtient **≈ 30 à 120 W** pour
D = 5 à 10 %. **Valeur à mesurer en E9** avec un wattmètre sur la prise secteur.

---

## 5. Commande et rétroaction

### 5.1 Chaîne de commande (côté bobine)

```
fibre optique ─► récepteur TOSLINK ─► limiteur 74HC123 (≤ 200 µs)
                                                │
rétroaction (TC sur la base du secondaire) ─► 74HC14 ─► ET logique 74HC08 ─► UCC27425 ─► TCG ─► 2 × IRFP460
```

- **74HC123** : monostable qui coupe toute impulsion plus longue que 200 µs, même si l'interrupteur
  « plante » avec sa sortie active. Sans lumière dans la fibre, la sortie est à 0 : **fibre coupée =
  bobine arrêtée**.
- **UCC27425** : double driver de grille 4 A, une sortie inverseuse et une non inverseuse, alimenté en
  **12 V**.

### 5.2 Transformateur de commande de grille (TCG)

Tore ferrite TX25/15/10 (matériau N30, 3E25 ou équivalent ; section A_e ≈ 49 mm², A_L ≈ 5 µH),
**10 spires trifilaires** (fil torsadé de câble réseau), condensateur série de 1 µF film côté primaire.

- Volts-secondes sur une demi-période, au cas le plus défavorable (270 kHz, 12 V) :
  V × t = 12 × 1,85 µs ≈ 22 µV·s.
- Induction : `B = V t / (N A_e)` = 22 × 10⁻⁶ / (10 × 49 × 10⁻⁶) ≈ **0,045 T**, très en dessous de la
  saturation (≈ 0,35 T à 25 °C, ≈ 0,3 T à 100 °C). Marge large.
- Inductance magnétisante : 10² × 5 µH = 0,5 mH → courant magnétisant ≈ 22 µV·s / 0,5 mH ≈ 45 mA.
- Résonance du condensateur série avec cette inductance : 1 / (2π √(0,5 mH × 1 µF)) ≈ 7 kHz, bien
  en dessous de la fréquence de travail : pas de gêne.
- Côté grille : résistance série 5,6 Ω, résistance grille-source 10 kΩ, **deux zeners 16 V tête-bêche**
  (1N4745A) → V_GS limitée à ≈ ± 16,7 V (maximum du transistor : ± 20 V).

### 5.3 Transformateur de courant de rétroaction

Le fil qui relie le bas du secondaire à la terre traverse un tore (1 spire). Enroulement de mesure :
**50 spires**, résistance de charge 100 Ω, deux diodes Schottky 1N5819 vers 0 V et 5 V.

- Courant à la base estimé 0,5 à 2 A crête (§ 1.6) → 10 à 40 mA dans la résistance de 100 Ω →
  1 à 4 V, écrêté à 5 V : assez pour basculer le 74HC14.
- Au démarrage, le courant est faible : la bobine démarre sur le bruit capté. Si le démarrage est
  irrégulier (E6), ajouter une **antenne** (fil de 10-20 cm près du bas du secondaire) ou un petit
  oscillateur de démarrage réglé près de f₀.
- Le retard de la chaîne (74HC14 + 74HC08 + UCC27425 + TCG ≈ 50-100 ns) représente ≈ 2-3 % de la
  période à 310 kHz : acceptable. Une avance de phase (petit condensateur sur la résistance de charge)
  est prévue en option, réglée en E6.

---

## 6. Longueur des arcs attendue

- Formule empirique de Freau (établie pour les bobines à éclateur) : `L_arc (pouces) ≈ 1,7 × √P(W)`.
  Avec P_moy = 100 W : 1,7 × 10 = 17 pouces ≈ **43 cm**. Les bobines à semi-conducteurs sans primaire
  accordé (SSTC) font en général **nettement moins**. On prend cette valeur comme **plafond théorique**,
  pas comme objectif.
- **Objectif du cahier des charges : arc d'au moins 10 cm vers une cible reliée à la terre** à l'étape
  secteur (estimation prudente). À l'étape 48 V : petites aigrettes et tube néon allumé à distance.
- Distance de sécurité (rubrique 13) : au moins **3 m**, soit bien plus que 2 × la longueur maximale
  d'arc envisagée (2 × 43 cm).

---

## 7. Étape 1 : « slayer exciter » (démonstration basse tension)

Petit oscillateur à un transistor qui excite directement une mini bobine à sa résonance.

| Grandeur | Valeur |
|---|---|
| Secondaire | tube PVC Ø 32 mm, 150 mm bobinés, fil émaillé 0,2 mm (Ø avec émail ≈ 0,22 mm) → **≈ 680 spires** |
| Inductance (Wheeler) | r = 0,63 pouce, h = 5,9 pouces : 0,397 × 462 400 / (5,67 + 59) ≈ **2,8 mH** |
| Capacité | ≈ 2,4 pF (Medhurst) + ≈ 1 pF (petite sphère ou rien) ≈ 3,4 pF |
| f₀ | 1 / (2π √(2,8 × 10⁻³ × 3,4 × 10⁻¹²)) ≈ **1,6 MHz** |
| Primaire | 2 à 3 spires de fil 1 mm² |
| Transistor | BD139 (ou 2N2222 pour l'essai), résistance de base 22 kΩ (potentiomètre 47 kΩ en série avec 4,7 kΩ), LED en inverse entre base et émetteur (protection) |
| Alimentation | 9-12 V, ≈ 0,1-0,3 A |
| Effet attendu | tube néon qui s'allume à quelques cm, minuscules aigrettes au sommet |

---

## 8. Bilan d'énergie et coût d'utilisation

| Poste | Puissance (estimation) | Durée par séance | Énergie |
|---|---|---|---|
| Bobine en marche (D = 5-10 %) | 60 W moyens | 30 min cumulées | 0,03 kWh |
| Driver, ventilateur, veille | 15 W | 2 h | 0,03 kWh |
| **Total séance d'essai** | | | **≈ 0,06 kWh** |

Coût : 0,06 kWh × 0,28 USD/kWh ≈ **0,017 USD ≈ 3 FDJ** par séance (prix 2022, Africa Energy Portal).
L'électricité n'est donc pas un poste de coût ; le vrai coût est le matériel (≈ 300-550 USD, voir
`materiel.md`).

---

## 9. Ce qu'il faut vérifier en premier (tableau des écarts)

| Valeur estimée | Estimation | Essai | Mesure | Écart | Action si écart > 20 % |
|---|---|---|---|---|---|
| R_continu secondaire | 89 Ω | E1 | À compléter | | Compter les spires (erreur de bobinage ?) |
| L₂ | 19 mH | E1 | À compléter | | Recalculer f₀ avec la valeur mesurée |
| f₀ sans topload | 515 kHz | E2 | À compléter | | |
| f₀ avec topload | 310 kHz | E2 | À compléter | | Recalculer C effective ; vérifier que le TCG reste correct |
| Q à vide | ≈ 190 | E2 | À compléter | | Si Q < 80 : bobine humide ou vernis absent → sécher, vernir |
| f₀ de la slayer | 1,6 MHz | E3 | À compléter | | |
| Fréquence de fonctionnement SSTC | = f₀ ± 5 % | E6 | À compléter | | Vérifier la phase de la rétroaction |
| Courant primaire crête (311 V) | 10-20 A | E7 | À compléter | | Si > 25 A : plus de spires au primaire |
| Longueur d'arc | ≥ 10 cm | E8 | À compléter | | |
| Puissance moyenne (D = 10 %) | 30-120 W | E9 | À compléter | | |
| Température radiateur | < 60 °C | E9 | À compléter | | Plus gros radiateur, ventilation |
