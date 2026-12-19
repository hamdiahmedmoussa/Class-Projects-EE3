# Calculs et dimensionnement (E-09)

**Toutes les valeurs de ce document sont des estimations.** Elles servent à choisir le matériel et à
savoir quoi attendre des essais. Chaque valeur importante est reprise dans une fiche d'essai
(`essais.md`) pour être comparée à la mesure. Un écart de plus de 30 % doit être expliqué avant de
passer à l'étape suivante.

Constantes utilisées : g = 9,81 m/s² ; eau de mer ρ = 1 025 kg/m³ (eau douce du bassin : 1 000 kg/m³) ;
cuivre ρ_Cu = 0,0172 Ω·mm²/m à 20 °C, coefficient de température 0,393 %/°C ; masse volumique du
cuivre 8,96 g/cm³ ; NdFeB ≈ 7,5 g/cm³ ; acier ≈ 7,85 g/cm³.

---

## 1. Combien d'énergie porte une vague ?

### 1.1 Formules

Énergie d'une vague régulière de hauteur H (crête à creux), par m² de surface : `E = ρ g H² / 8`.
Cette énergie avance à la **vitesse de groupe** `c_g`. En eau profonde (profondeur > longueur d'onde / 2) :

- longueur d'onde `L = g T² / (2π)` ≈ 1,56 · T² (m) ;
- vitesse de groupe `c_g = g T / (4π)` ≈ 0,78 · T (m/s) ;
- **flux d'énergie par mètre de front de vague** : `P = E · c_g = ρ g² H² T / (32 π)`.

Avec ρ = 1 025 kg/m³ : `P ≈ 0,98 · H² · T` kW/m (H en m, T en s). Eau douce : `≈ 0,96 · H² · T` kW/m.

Pour une **mer réelle** (vagues de hauteurs différentes), on utilise la hauteur significative Hs
(moyenne du tiers des plus hautes vagues) et la période d'énergie Te : `P ≈ 0,49 · Hs² · Te` kW/m.

### 1.2 Ordres de grandeur

| Situation | H ou Hs | T ou Te | Puissance par mètre de front |
|---|---|---|---|
| Bassin, petite vague (eau douce) | 0,04 m | 0,8 s | ≈ 1,2 W/m |
| Bassin, vague moyenne | 0,07 m | 1,0 s | ≈ 4,7 W/m |
| Bassin, grande vague | 0,10 m | 1,2 s | ≈ 11,5 W/m |
| Mer très calme (régulière, hypothèse) | 0,2 m | 2,5 s | ≈ 0,10 kW/m |
| Mer calme (régulière, hypothèse) | 0,3 m | 3 s | ≈ 0,26 kW/m |
| Mer agitée (irrégulière, hypothèse) | Hs 1 m | Te 5 s | ≈ 2,5 kW/m |
| Comparaison : côte atlantique européenne (moyenne annuelle, ordre de grandeur publié) | — | — | 30 à 70 kW/m |

Les lignes « mer » sont des **hypothèses de travail** : les vraies valeurs du golfe de Tadjourah viendront
de l'essai E0 (données Copernicus / ERA5) et des mesures de E9.

### 1.3 Le bassin n'est pas tout à fait en « eau profonde »

Profondeur du bassin h = 0,5 m. Relation de dispersion : `ω² = g k tanh(k h)` (k = 2π/L, ω = 2π/T).

| T | L (résolue) | k·h | Régime | Erreur de la formule « eau profonde » sur P |
|---|---|---|---|---|
| 0,8 s | ≈ 1,00 m | ≈ 3,1 | Profonde | négligeable |
| 1,0 s | ≈ 1,51 m | ≈ 2,1 | Presque profonde | < 3 % |
| 1,2 s | ≈ 2,05 m | ≈ 1,5 | Intermédiaire | < 5 % |

On garde donc la formule simple. **Raideur** : la vague déferle si H/L > 1/7 ≈ 0,14 ; nos vagues
(H ≤ 0,10 m, L ≥ 1 m) restent sous 0,10. Le canal de 3 m ne contient que 1,5 à 3 longueurs d'onde :
**5 m serait mieux** si la place le permet (moins de réflexions).

### 1.4 Ce qu'un petit flotteur peut capter

Un flotteur qui ne bouge que verticalement (pilonnement) ne peut capter au mieux que l'énergie d'une
largeur de front `λ / (2π)` (théorie de Falnes), quelle que soit sa taille, et seulement s'il est accordé.

- Bassin, T = 1 s : λ/2π ≈ 0,24 m → maximum théorique ≈ 4,7 × 0,24 ≈ **1,1 W**.
- En pratique (flotteur non accordé, freinage pas optimal) : 20 à 50 % de ce maximum, soit
  **≈ 0,2 à 0,5 W** ; on retient **0,1 à 0,5 W** comme fourchette attendue en E7.

---

## 2. Le générateur linéaire

### 2.1 Translateur (aimants)

- 16 aimants annulaires NdFeB **N42**, Ø 20 × Ø 6,5 × 10 mm, aimantés selon l'axe, nickelés.
- 17 entretoises en acier doux Ø 20 × 5 mm, percées à 6,5 mm (une à chaque bout).
- Montage **en opposition** : N contre N, puis S contre S… L'entretoise entre deux pôles identiques
  renvoie le flux vers l'extérieur (radialement), avec un pôle N puis S tous les 15 mm.

| Grandeur | Calcul | Valeur |
|---|---|---|
| Pas polaire τ | 10 + 5 mm | **15 mm** (période du champ 2τ = 30 mm) |
| Longueur | 16 × 10 + 17 × 5 | **245 mm** |
| Masse d'un aimant | π/4 × (20² − 6,5²) × 10 mm³ × 7,5 g/cm³ | ≈ 21 g |
| Masse d'une entretoise | π/4 × (20² − 6,5²) × 5 × 7,85 | ≈ 11 g |
| Masse totale (avec tige M6 0,35 m et écrous) | 16 × 21 + 17 × 11 + ≈ 75 | **≈ 0,6 kg** |

Champ radial moyen dans la zone des bobines (rayon 12,5 à 22,5 mm) : **B_moy ≈ 0,25 T** (fourchette
0,15 à 0,35 T). C'est l'hypothèse la plus incertaine du projet : elle sera mesurée en E1/E2 (par la
tension, ou avec une sonde à effet Hall si le fablab en a une).

Forces de répulsion pendant l'empilage : plusieurs dizaines de newtons, parfois plus de 100 N entre deux
aimants N42 de cette taille rapprochés à quelques millimètres → **étau + gabarit obligatoires**.

### 2.2 Stator (bobines)

| Grandeur | Hypothèse / calcul | Valeur |
|---|---|---|
| Nombre de bobines | Stator de 6 τ | **6** (longueur 90 mm) |
| Largeur d'une bobine | τ − joue de 3 mm | 12 mm |
| Rayons intérieur / extérieur | Sur tube PVC Ø 25 + carcasse | 12,5 / 22,5 mm (épaisseur 10 mm) |
| Section de bobinage | 12 × 10 | 120 mm² |
| Fil | Cuivre émaillé Ø 0,40 mm, section 0,126 mm² | — |
| Spires (taux de remplissage 0,5, bobinage à la main) | 0,5 × 120 / 0,126 ≈ 477 | **≈ 450 spires** retenues |
| Longueur moyenne d'une spire `l` | π × 35 mm | 0,110 m |
| Longueur de fil par bobine | 450 × 0,110 | ≈ 50 m |
| Résistance d'une bobine (20 °C) | 0,0172 × 50 / 0,126 | **≈ 6,8 Ω** |
| Résistance des 6 bobines en série + câble | 6 × 6,8 + ≈ 1 Ω (20 m de 1 mm² aller-retour ≈ 0,7 Ω) | **R_int ≈ 42 Ω** |
| À 40 °C (bobine au soleil) | × (1 + 0,00393 × 20) | ≈ 45 Ω |
| Fil nécessaire | 6 × 50 m = 300 m × 1,13 g/m | ≈ 340 g → acheter **500 g** |

Les bobines voisines voient des pôles opposés : elles sont **bobinées en sens alternés** (ou bobinées
dans le même sens et raccordées « fin avec fin » une sur deux), pour que leurs tensions s'additionnent.

### 2.3 Constante du générateur

Pour une bobine : `e = N · B_moy · l · v`. Pour 6 bobines en série :

`K = 6 × 450 × 0,25 T × 0,110 m ≈ 74 V/(m/s)` (fourchette **40 à 100** selon B réel).

Fréquence électrique : `f = v / (2τ)` → à 0,22 m/s, f ≈ 7 Hz. La tension est une sinusoïde « rapide »
(quelques Hz) dont l'amplitude suit la vitesse lente du flotteur : elle s'annule deux fois par vague
(en haut et en bas).

### 2.4 Course

- **Pleine tension** tant que les 245 mm d'aimants recouvrent les 90 mm de bobines :
  (245 − 90) / 2 ≈ **± 77 mm** → on retient ± 75 mm.
- **Course mécanique ± 200 mm** (tige plus longue, butées élastiques) : au-delà de ± 75 mm, une partie des
  bobines ne voit plus d'aimants et la tension baisse, sans dommage. Utile en mer où les vagues de
  0,3 m donnent ± 150 mm. Comme la vitesse est maximale au milieu de la course, c'est là que se
  produit l'essentiel de l'énergie.

### 2.5 Puissance, courant et force

Avec la charge adaptée `R_L = R_int` :

- `P_max = K² · v_eff² / (4 R_int)` ;
- courant efficace `I = K v_eff / (2 R_int)` ;
- force de freinage maximale `F = K² v_max / (2 R_int)`.

| Cas | A (m) | T (s) | v_max (m/s) | v_eff (m/s) | E à vide eff. (V) | P sur 42 Ω (W) | I eff (A) | F max (N) |
|---|---|---|---|---|---|---|---|---|
| Banc ± 25 mm à 0,5 Hz | 0,025 | 2,0 | 0,079 | 0,056 | 4,1 | 0,10 | 0,05 | 5 |
| Banc ± 50 mm à 0,7 Hz | 0,050 | 1,43 | 0,22 | 0,156 | 11,5 | **0,79** | 0,14 | 14 |
| Banc ± 50 mm à 1 Hz | 0,050 | 1,0 | 0,31 | 0,22 | 16,4 | 1,6 | 0,20 | 20 |
| Bassin H 7 cm, T 1 s (flotteur qui suivrait parfaitement) | 0,035 | 1,0 | 0,22 | 0,156 | 11,5 | 0,79 (plafond) | 0,14 | 14 |
| Mer H 0,3 m, T 3 s | 0,15 | 3,0 | 0,31 | 0,22 | 16,4 | 1,6 (plafond) | 0,20 | 20 |

En bassin et en mer, le flotteur **ne suit pas parfaitement** la vague (il est freiné par le
générateur) : la puissance réelle sera plus faible que ce plafond. Fourchettes retenues : bassin
**0,1 à 0,5 W**, mer calme **0,5 à 1,5 W**.

**Courbe P(R) attendue au banc (± 50 mm, 0,7 Hz, E_eff = 11,5 V, R_int = 42 Ω)** :
`P = E² R / (R_int + R)²`

| R (Ω) | 10 | 22 | 47 | 100 | 220 |
|---|---|---|---|---|---|
| P (W) | 0,49 | 0,71 | 0,78 | 0,66 | 0,42 |

Le maximum est large : entre 22 et 100 Ω on garde plus de 80 % du maximum. C'est ce que E3 doit retrouver.

### 2.6 Échauffement du fil

Courant ≤ 0,3 A dans un fil de 0,126 mm² : densité ≤ 2,4 A/mm² (acceptable sans refroidissement).
Pertes Joule dans le stator ≈ égales à la puissance utile au maximum (≈ 1 W) : échauffement négligeable
dans un stator plongé dans l'eau.

### 2.7 Tension maximale et protection

À 0,5 m/s (grosse vague ou mouvement à la main) : `E_crête = 74 × 0,5 ≈ 37 V`. À 1 m/s : 74 V crête.
→ **TVS bidirectionnelle SMBJ24CA** (tension de veille 24 V, claquage ≈ 26,7 V) entre les deux fils :
la tension reste sous ≈ 30 V aux faibles courants en jeu. Le montage reste en **très basse tension**
(< 50 V alternatif), et l'INA226 (36 V maximum) est protégé.

### 2.8 Redressement

Pont de 4 Schottky SS34 : 2 diodes conduisent à la fois, chute ≈ 2 × 0,35 V ≈ 0,7 V.
Avec une tension crête sur la charge de ≈ 8 V (banc, R = 42 Ω), la perte est ≈ 9 % ; elle devient
importante pour les petites vagues (tension crête < 3 V → perte > 20 %). Les mesures de puissance sont
donc faites **après le pont** (ce qui est réellement utilisable) ; la puissance avant le pont peut être
vérifiée à l'oscilloscope.

Condensateur de filtrage 1 000 µF : avec 42 Ω, `RC ≈ 0,04 s`, ondulation importante à 7-14 Hz ; c'est
sans importance pour une mesure de puissance moyenne (INA226 à 100 mesures/s puis moyenne sur 1 s).

---

## 3. Le flotteur

| Grandeur | Calcul | Valeur |
|---|---|---|
| Diamètre, hauteur | Tube PVC assainissement | Ø 250 × 300 mm |
| Section S | π × 0,125² | 0,0491 m² |
| Masse du corps (tube SN4 ≈ 6,8 kg/m × 0,3 m + 2 plaques PVC 5 mm) | 2,0 + 0,7 | ≈ 2,7 kg |
| Translateur + tige M8 A4 | 0,6 + 0,2 | ≈ 0,8 kg |
| Lest | pour atteindre ≈ 5 kg | ≈ 1,5 kg |
| **Masse totale m** | | **≈ 5 kg** |
| Tirant d'eau (eau de mer) | m / (ρ S) = 5 / (1 025 × 0,0491) | ≈ 0,10 m (bord libre ≈ 0,20 m) |
| Raideur hydrostatique k | ρ g S | ≈ 494 N/m (≈ 482 en eau douce) |
| Masse d'eau ajoutée (demi-disque, approximation) | ½ × (8/3) ρ r³ | ≈ 2,7 kg |
| **Période propre de pilonnement** | 2π √((m + m_a) / k) | **≈ 0,8 s** |
| Réserve de flottabilité (enfoncement de 0,20 m) | k × 0,20 | ≈ 99 N |

Lecture : le flotteur résonne vers 0,8 s. Pour les vagues du bassin (0,8 à 1,2 s), il est proche de la
résonance : bonne captation. En mer (3 s et plus), il est bien plus « rapide » que la vague : il la
suit comme un bouchon. La force du générateur (≤ 20 N) correspond à un enfoncement supplémentaire de
≈ 4 cm seulement : le flotteur peut la fournir.

Accorder le flotteur sur 3 s demanderait `m + m_a ≈ k (T/2π)² ≈ 494 × 0,23 ≈ 113 kg` : impossible à cette
échelle, d'où l'amélioration possible (plus grand flotteur, ressort négatif, commande active).

---

## 4. Canal à houle (bassin)

| Grandeur | Valeur estimée |
|---|---|
| Dimensions intérieures | 3,0 × 0,8 × 0,7 m (5 m si possible) |
| Profondeur d'eau | 0,5 m |
| Volume, masse d'eau | 1,2 m³ ≈ 1,2 t |
| Pression au sol | ≈ 1,2 t / 2,4 m² ≈ 500 kg/m² → **posé au sol uniquement** |
| Pression sur une paroi (hauteur d'eau 0,5 m) | Force ≈ ρ g h² / 2 × largeur ≈ 1 000 × 9,81 × 0,125 × 3 ≈ 3,7 kN sur une grande paroi → raidisseurs tous les 0,5 m |
| Puissance des vagues produites (H 7 cm, T 1 s, largeur 0,8 m) | ≈ 3,8 W |
| Puissance du moteur du batteur | Rendement du batteur et frottements estimés 10 à 20 % → **20 à 50 W** (moteur d'essuie-glace : convient) |
| Fréquence de la manivelle du batteur | 0,8 à 1,25 Hz (48 à 75 tr/min) |
| Course du volet | À régler aux essais : 2 à 10 cm en surface |

---

## 5. Banc à mouvement imposé

- Système bielle-manivelle : rayon r = 25, 35 ou 50 mm ; bielle 250 mm (≥ 5 r : mouvement presque
  sinusoïdal, écart < 10 %).
- Vitesse maximale du translateur `≈ 2π f r` : 50 mm à 1 Hz → 0,31 m/s.
- Moteur d'essuie-glace 12 V : ≈ 40-60 tr/min en petite vitesse (à mesurer), couple de plusieurs N·m.
  Couple demandé : F × r = (20 N de freinage + ≈ 6 N de poids du translateur + frottements) × 0,05 m
  ≈ 1,5 N·m → convient.
- **Rendement du générateur** : `η = P_électrique moyenne / P_mécanique moyenne`, avec
  `P_mécanique = moyenne(F × v)` (F du capteur de force, v calculée à partir de l'angle de la manivelle).
  Le poids du translateur s'annule sur un aller-retour. Estimation : avec la charge adaptée, la moitié de
  la puissance mécanique convertie part en chaleur dans les bobines → η ≤ 50 % (moins les frottements).

---

## 6. Démonstration : supercondensateur

- 2 supercondensateurs 2,7 V / 10 F en série → 5 F, limités à 5,1 V par la zener.
- Énergie stockée : `½ C V² = ½ × 5 × 5,1² ≈ 65 J ≈ 0,018 Wh`.
- Temps de charge à 0,3 W : ≈ 220 s ≈ 4 min (plus en réalité : la charge directe d'un condensateur
  n'est pas sur la charge adaptée).
- Énergie utilisable de 5,1 V à 3 V : ½ × 5 × (5,1² − 3²) ≈ 43 J → une DEL de 60 mW pendant ≈ 12 min.

---

## 7. Bilan de puissance et d'énergie

| Poste | Puissance | Remarque |
|---|---|---|
| Production au banc (± 50 mm, 0,7 Hz) | ≈ 0,8 W | Plafond calculé |
| Production en bassin | ≈ 0,1 à 0,5 W | Estimation |
| Production en mer calme | ≈ 0,5 à 1,5 W | Estimation |
| ESP32 + capteurs | ≈ 0,5 à 0,8 W (100-150 mA sous 5 V) | Alimentés par la batterie USB, **pas par le générateur** |
| Autonomie de la batterie 10 000 mAh (≈ 37 Wh, ≈ 30 Wh utiles) | ≈ 40 h | Suffit pour plusieurs séances |
| Moteur du banc | ≈ 30 W | Secteur via alimentation 12 V |
| Moteur du batteur | ≈ 50 W | Secteur via alimentation 12 V |

Le prototype produit **moins** que ce que consomme sa propre électronique de mesure : normal pour un
banc scientifique. Un système autonome devrait capter au moins quelques watts en continu.

---

## 8. Extrapolation à grande échelle (méthode)

1. Puissance moyenne de la ressource `P_res` (kW/m) : de E0 (données) et E9 (mesure locale).
2. Largeur de capture relative mesurée sur le prototype en bassin : `CWR = P_capté / (P_vague × D)`
   (D = diamètre du flotteur).
3. Capteur réel de diamètre D' : `P' ≈ P_res × CWR × D' × η_électrique`.
4. Énergie annuelle `= P' × 8 760 h`, valeur au prix local 0,28 USD/kWh (≈ 50 FDJ/kWh).

Exemple **illustratif** (à refaire avec les mesures) : P_res = 2 kW/m, CWR × η = 0,3, D' = 5 m →
P' ≈ 3 kW ≈ 26 MWh/an ≈ 7 400 USD/an ≈ 1,3 million FDJ/an.
