# Calculs de la main

Ces calculs sont des **estimations** pour dimensionner la main. Les hypothèses sont notées ; les essais
(voir `essais.md`) donneront les vraies valeurs, à reporter ici.

## 1. Fluidité

| Grandeur | Calcul | Valeur |
|---|---|---|
| Fréquence de mise à jour | 1 / 20 ms | 50 Hz |
| Pas par mise à jour (vitesse = 2 %) | 2 % × 180° | 3,6° |
| Temps ouvert → fermé | 100 % / 2 % × 20 ms | 1 s |
| Résolution du PCA9685 à 50 Hz | 20 ms / 4096 | 4,9 µs |
| Résolution en angle | 4,9 µs / 2000 µs × 180° | ≈ 0,44° |

À 50 mises à jour par seconde, l'œil ne voit pas les pas : le mouvement paraît continu.
Le bruit de l'ADC de l'ESP32 (quelques %) est éliminé par le lissage et la zone morte de 2 %.

## 2. Force dans un fil

Hypothèses : servo à 6 V, 15 kg·cm au blocage ; en usage continu on garde environ 40 % → **6 kg·cm**.
Rayon de la poulie r = 1,5 cm (**à mesurer** sur la poulie réelle).

T = C / r = 6 kg·cm / 1,5 cm = 4 kgf ≈ **40 N** dans le fil.

### Course du fil

Course = π × r pour un demi-tour (180°) = π × 15 mm ≈ **47 mm**.
Un doigt d'adulte demande environ 40 mm de fil pour se fermer : la course est suffisante.
Si la course mesurée est trop courte, prendre une poulie plus grande (plus de course, moins de force).

## 3. Force au bout d'un doigt

- Pertes : frottement du fil dans les canaux + élastique de retour → on garde environ 50 % → T ≈ 20 N.
- Bras de levier : le fil passe à environ 7 mm de l'axe d'une articulation, alors que le bout du doigt
  est à environ 80 mm de l'articulation de la base.

F ≈ 20 N × 7 / 80 ≈ 1,8 N, soit environ **2 à 3 N par doigt** en appui du bout seul.

## 4. Charge que la main peut tenir

| Prise | Estimation | Raison |
|---|---|---|
| Enveloppante (bouteille) | 300 à 500 g | 4 doigts + pouce entourent l'objet ; la paume porte une partie du poids |
| Pince pouce-index | 100 à 200 g | Seulement 2 doigts, tenue par frottement |
| Suspendue aux doigts recourbés | jusqu'à ~1 kg | La structure des doigts porte l'essentiel du poids |

La limite vient du frottement et du faible bras de levier du fil, pas du servo.
Passer aux 2 fils par doigt (sans élastique) augmente la force disponible.

## 5. Courant consommé

| Situation | Courant estimé (5 servos) |
|---|---|
| Au repos, sans forcer | < 0,5 A |
| Les 5 doigts en mouvement | 2 à 4 A |
| Les 5 servos bloqués en butée | > 10 A : l'alimentation 6 A ne suit pas |

D'où l'importance de la calibration : aucun servo ne doit forcer en butée.
Valeurs à confirmer à l'essai E2 (multimètre en série sur le + de l'alimentation).

## 6. Commande par caméra (ajouté le 19/12/2026)

Code : `logiciel/bras-gestes/` et `firmware/bras_gestes/` (voir README, sections 3.2, 4, 10.4 et 10.5).
Toutes les valeurs ci-dessous sont des **estimations** ; les essais C4 à C6 donneront les vraies.

### 6.1 Retard main → robot (budget de temps, en mouvement)

| Étape | Calcul / hypothèse | Retard estimé |
|---|---|---|
| Image de la webcam | 30 images/s → 1 / 30 s ; en moyenne une demi-image d'attente + l'exposition | ≈ 20 à 35 ms |
| Détection MediaPipe sur un ordinateur portable | Hypothèse (dépend de l'ordinateur et de la carte graphique) | ≈ 15 à 40 ms |
| Filtre One Euro en mouvement | À 300 °/s : f_c ≈ 1,2 + 0,03 × 300 ≈ 10 Hz → constante de temps τ = 1 / (2π f_c) ≈ 16 ms | ≈ 15 à 30 ms |
| Boucle d'envoi de la page | Envoi au plus toutes les 20 ms | ≈ 0 à 20 ms |
| Liaison USB | Ligne de ≈ 30 caractères × 10 bits / 115 200 bauds ≈ 2,6 ms | ≈ 3 ms |
| ESP32 | Pas de 10 ms | ≈ 0 à 10 ms |
| Servo | Rejoindre une petite variation d'angle | ≈ 10 à 30 ms |
| **Total** | Somme des bornes basses et hautes : 20+15+15+0+3+0+10 ≈ 63 ms ; 35+40+30+20+3+10+30 ≈ 168 ms | **≈ 65 à 170 ms**, valeur probable ≈ 90 à 150 ms (les pires cas ne s'additionnent pas souvent) ; objectif proposé : ≤ 200 ms |

**Au repos**, le filtre est volontairement lent (f_c = 1,2 Hz → τ ≈ 0,13 s) : c'est ce qui supprime les
tremblements. Le retard perçu sur un petit mouvement lent peut donc être plus grand ; c'est normal.

**Mesure (essai C5)** : filmer la main et le robot dans la même image avec un téléphone (60 images/s,
ou mode ralenti à 120-240 images/s), faire un geste brusque, compter les images entre le début du
mouvement de la main et celui du robot. Retard = nombre d'images / fréquence de la vidéo.
Précision : ± 1 image, soit ± 17 ms à 60 images/s, ± 4 ms à 240 images/s.

### 6.2 Vitesse limitée

- Page et ESP32 : **300 °/s** au plus (ESP32 : 3° toutes les 10 ms).
- Doigt de tendu (20°) à fermé (160°) : 140° / 300 °/s ≈ **0,47 s** au minimum.
- Base de 10° à 170° : 160° / 300 °/s ≈ **0,53 s**.
- Un MG996R fait ≈ 0,15 à 0,2 s pour 60° (valeur vendeur), soit ≈ 300 à 400 °/s : la limite de 300 °/s
  est proche de sa vitesse à vide. Avec la main au bout du bras, le servo sera plus lent : à mesurer.

### 6.3 Loi d'impulsion et écart entre les deux programmes

Résolution du PCA9685 à 50 Hz : 20 ms / 4096 ≈ 4,9 µs par pas.

| | `main_robotique_pca9685` | `bras_gestes` |
|---|---|---|
| Loi | t = 500 + angle / 180 × 2000 µs | t = 500 + angle / 180 × 1900 µs |
| µs par degré | ≈ 11,1 | ≈ 10,6 |
| Résolution en angle | 4,9 / 11,1 ≈ 0,44° | 4,9 / 10,6 ≈ 0,46° |

Sur un servo réglé pour 500-2500 µs (fiche des servos diymore), un angle demandé θ par `bras_gestes`
donne en réalité θ' = θ × 1900 / 2000 = 0,95 θ. Erreur = 0,05 θ : ≈ 4,5° à 90°, ≈ **9° à 180°**.
C'est une des raisons du plan d'harmonisation (README, section 10.5). La calibration fil attaché compense
cette erreur pour les doigts, mais pas pour le bras si les limites sont recopiées d'un programme à l'autre.

**Corrigé le 19/12/2026 :** `bras_gestes` utilise maintenant t = 500 + angle / 180 × 2000 µs (`US_MIN`,
`US_MAX` dans `limites.h`), comme `main_robotique_pca9685`. L'écart est nul entre les deux programmes ; il
reste à vérifier la course réelle des servos à l'essai E1.

### 6.4 Courant des 9 servos

| Situation | Estimation |
|---|---|
| Repos, aucun servo ne force | < 1 A |
| Mouvement normal (quelques servos à la fois) | ≈ 2 à 4 A |
| Pic : 3 MG996R qui démarrent ensemble avec la charge du bras | jusqu'à ≈ 2,5 A chacun au blocage (valeur vendeur) → ≈ 7,5 A pour les trois |
| Les 9 servos bloqués | > 10 A |

D'où le choix d'une alimentation **6 V / 10 A** pour le bras complet (la 6 V / 6 A reste suffisante pour
la main seule si aucun servo ne force) et du condensateur de 1000 µF sur le bornier. À mesurer à l'essai
E2 (5 servos) puis lors de l'essai C2 (9 servos).

## 7. Couple du bras complet (ajouté le 19/12/2026)

Toutes les valeurs sont des **estimations** : longueurs et masses à mesurer sur les pièces InMoov
imprimées. On calcule le couple **statique** (bras immobile, position la plus défavorable : horizontal).
Formule : C = m × d (en kg·cm, avec m en kg et d en cm) ; 1 kg·cm ≈ 0,098 N·m.

| Hypothèse | Valeur retenue |
|---|---|
| Main + avant-bras (cahier des charges) | m₁ = 0,9 kg |
| Centre de gravité main + avant-bras, depuis l'axe du coude | d₁ ≈ 18 cm |
| Longueur du bras (épaule → coude) | L ≈ 25 cm |
| Masse du bras (pièces + servo du coude) | m₂ ≈ 0,4 kg, centre à ≈ 12,5 cm de l'épaule |

| Articulation | Calcul | Couple à tenir |
|---|---|---|
| Coude | 0,9 × 18 | ≈ **16 kg·cm** (≈ 1,6 N·m) |
| Épaule (bras horizontal) | 0,9 × (25 + 18) + 0,4 × 12,5 = 38,7 + 5 | ≈ **44 kg·cm** (≈ 4,3 N·m) |
| Base (axe vertical) | Le poids ne crée presque pas de couple sur cet axe ; seule l'inertie compte au démarrage | Faible |
| Poignet (rotation) | La main tourne sur son axe : couple faible | Servo diymore 15 kg·cm suffisant |

**Comparaison avec un MG996R** : ≈ 9,4 kg·cm à 4,8 V et ≈ 11 kg·cm à 6 V **au blocage** (valeurs vendeur).
Avec la même règle qu'au §2 (≈ 40 % en usage continu), il reste ≈ 4 à 4,5 kg·cm : **4 fois trop peu pour
le coude, 10 fois trop peu pour l'épaule**. Le MG996R convient pour la base, pour des essais à vide du bras
(sans la main) et pour l'essai C2 (9 servos sans rien d'attaché).

**Pistes pour les phases 3 et 4** (à choisir par l'équipe) :
- servo plus fort (≈ 35 kg·cm et plus au blocage) **et** réduction par engrenages ou poulies (par exemple
  1:3 : 35 × 0,4 × 3 ≈ 42 kg·cm en continu, mais 3 fois moins vite) ;
- contrepoids ou ressort qui compense le poids du bras (le servo ne fournit plus que la différence) ;
- motoréducteur avec capteur de position (vis sans fin et potentiomètre), comme le bras InMoov ;
- alléger la main (remplissage d'impression plus faible, servos des doigts plus légers).

À vérifier : peser la main + avant-bras imprimés et mesurer d₁ (point d'équilibre sur une règle), puis
refaire ce calcul avec les vraies valeurs.

