# Calculs et dimensionnement (E-03)

**Toutes les valeurs de ce fichier sont des estimations** tant qu'un essai ne les a pas confirmées
(le numéro de l'essai qui vérifie chaque valeur est indiqué). Les formules sont données pour qu'on puisse
refaire le calcul avec les vraies valeurs mesurées.

Sommaire :

1. [Le signal à capter](#1-le-signal-à-capter)
2. [Chaîne d'amplification faite maison](#2-chaîne-damplification-faite-maison)
3. [Échantillonnage et conversion](#3-échantillonnage-et-conversion)
4. [Traitement numérique](#4-traitement-numérique)
5. [Budget du délai de réaction](#5-budget-du-délai-de-réaction)
6. [Mécanique : course des tendons et force de serrage](#6-mécanique--course-des-tendons-et-force-de-serrage)
7. [Alimentation et autonomie](#7-alimentation-et-autonomie)
8. [Mesure de la force (cylindre dynamométrique)](#8-mesure-de-la-force-cylindre-dynamométrique)
9. [Combien de répétitions pour mesurer un taux de réussite ?](#9-combien-de-répétitions-pour-mesurer-un-taux-de-réussite-)
10. [Énergie et coût d'utilisation](#10-énergie-et-coût-dutilisation)

---

## 1. Le signal à capter

L'électromyogramme de surface (EMG) est la somme des petits courants électriques des fibres musculaires
qui se contractent, recueillie à travers la peau.

| Grandeur | Ordre de grandeur (littérature) | Conséquence pour la conception |
|---|---|---|
| Amplitude crête à crête | ≈ 0,05 à 5 mV (rarement jusqu'à 10 mV) | Il faut un gain total de l'ordre de **1 000** |
| Bande utile | ≈ 20 à 450-500 Hz, l'essentiel de l'énergie entre 50 et 150 Hz | Filtre passe-bande **20-450 Hz** |
| Tension continue entre électrodes (polarisation) | Jusqu'à ± 300 mV dans le pire cas (valeur de tolérance des normes d'électrodes), souvent < 50 mV avec du gel Ag/AgCl | Le 1ᵉʳ étage doit avoir un **petit gain** pour ne pas saturer |
| Parasite du secteur | 50 Hz à Djibouti (réseau 220 V / 50 Hz) et ses harmoniques (150 Hz…), en **mode commun** | Amplificateur d'instrumentation (fort taux de réjection du mode commun) + filtre numérique à 50 Hz |
| Artefacts de mouvement | < 10-20 Hz (câbles qui bougent, électrode qui glisse) | Passe-haut à 20 Hz, câbles courts et fixés |

### Gain nécessaire

On veut qu'un signal fort (≈ 3 mV crête à crête) occupe une bonne partie de la plage de l'ADC sans
saturer. Plage utile de l'ADC de l'ESP32 (atténuation 11 dB, partie la plus linéaire) : ≈ 0,15 à 2,45 V,
soit ≈ 2,3 V.

```
G ≈ 2,3 V / 3 mV ≈ 770      →  on vise G_total ≈ 1 000, réglable de ≈ 500 à ≈ 2 000
```

Avec G = 1 000, un signal faible de 0,1 mV donne 0,1 V : encore bien au-dessus du bruit de l'ADC (§3).

---

## 2. Chaîne d'amplification faite maison

Le dossier promet une partie « amplification et filtrage ». Les capteurs du commerce (MyoWare 2.0 ou
équivalent) font ce travail tout seuls ; un **canal fait maison** est quand même construit pour comprendre
et mesurer chaque étage (essais E0 et E3).

```
électrodes ─ R 220 kΩ ─┐
                       ├─ AD623 (G = 5) ─ passe-haut 20 Hz ─ ampli ×201 ─ passe-bas 450 Hz ─► ADC ESP32
électrodes ─ R 220 kΩ ─┘        ▲              (Sallen-Key)    (non inverseur)   (Sallen-Key)
référence ── R 220 kΩ ── V_ref ≈ 1,3 V (pont diviseur + suiveur)
Alimentation : LDO 3,3 V dédié (MCP1700-3302) sur la batterie du brassard. Jamais le secteur.
```

### 2.1 Tension de référence (masse virtuelle)

Le montage est alimenté en 3,3 V (une seule tension). Le signal doit osciller autour d'une tension
milieu, choisie au centre de la plage linéaire de l'ADC (0,15-2,45 V → ≈ 1,3 V) :

```
V_ref = 3,3 V × R2 / (R1 + R2) = 3,3 × 10 k / (15 k + 10 k) = 1,32 V
```

Pont 15 kΩ / 10 kΩ, découplé par 10 µF, puis **suiveur** (un ampli du MCP6004) pour fournir du courant
sans que la tension bouge. L'électrode de référence (sur le coude) est reliée à V_ref (à travers 220 kΩ).

### 2.2 Premier étage : amplificateur d'instrumentation AD623

Formule du gain (fiche technique AD623) : `G = 1 + 100 kΩ / R_G`.

```
R_G = 24,9 kΩ (1 %)  →  G1 = 1 + 100 / 24,9 = 5,0
```

Pourquoi un gain de seulement 5 ? À cause de la tension continue entre électrodes (§1). La sortie peut
s'écarter de V_ref d'environ 1,1 V de chaque côté avant de sortir de la plage linéaire :

```
tension continue tolérée ≈ 1,1 V / G1 = 1,1 / 5 ≈ ± 220 mV      (avec G1 = 10 : seulement ± 110 mV)
```

L'AD623 existe en boîtier DIP-8 (facile à souder sur plaque à pastilles) et fonctionne en alimentation
unique à partir de 3 V : à 3,3 V on est **proche de la limite basse**, à vérifier en E0. Solution de
secours : INA333 (fonctionne dès 1,8 V, mais en boîtier CMS, il faut un adaptateur).

### 2.3 Résistances en série dans les fils d'électrodes (sécurité)

Une résistance de **220 kΩ** dans chaque fil d'électrode limite le courant qui pourrait traverser la peau
en cas de panne (court-circuit d'un composant vers le + 3,3 V) :

```
pire cas : 3,3 V → 220 kΩ → corps → 220 kΩ (référence) → masse
I_max = 3,3 V / 440 kΩ ≈ 7,5 µA
```

Ordre de grandeur de comparaison : la norme des appareils électromédicaux (IEC 60601-1) limite le courant
continu qui traverse le patient à environ **10 µA** (valeur à vérifier dans la norme). **Notre prototype
n'est pas un appareil médical certifié** ; ce calcul montre seulement qu'une panne ne ferait passer qu'un
courant très faible, et la batterie limite de toute façon la tension à quelques volts.

Prix à payer : le bruit thermique des résistances. Densité de bruit d'une résistance : `e_n = √(4 k T R)`.

```
k = 1,38×10⁻²³ J/K, T = 310 K (peau), R = 220 kΩ
e_n = √(4 × 1,38e-23 × 310 × 220e3) ≈ 61 nV/√Hz par résistance
deux résistances (entrées + et −) : 61 × √2 ≈ 86 nV/√Hz
bruit sur la bande 20-450 Hz : 86 nV × √430 ≈ 1,8 µV efficaces
```

1,8 µV est faible devant un EMG de 50 à 5 000 µV : acceptable. L'impédance d'entrée de l'AD623
(≈ GΩ) est très grande devant 220 kΩ, le gain n'est pas modifié.

### 2.4 Filtre passe-haut 20 Hz (Sallen-Key, gain 1, Butterworth)

Il enlève la tension continue (polarisation des électrodes) et les artefacts de mouvement.

Montage : entrée → C → nœud A → C → entrée + du suiveur ; R1 du nœud A vers la **sortie** ; R2 de
l'entrée + vers V_ref. Avec deux condensateurs égaux :

```
f0 = 1 / (2π C √(R1 R2))          Q = ½ √(R2 / R1)
Butterworth (Q = 0,707) → R2 = 2 R1
```

Choix : C = 100 nF (film), R1 = 56 kΩ, R2 = 110 kΩ

```
f0 = 1 / (2π × 100e-9 × √(56e3 × 110e3)) ≈ 20,3 Hz        Q = ½ √(110/56) ≈ 0,70
```

### 2.5 Étage de gain (non inverseur)

```
G2 = 1 + Rf / Rg ,  Rg = 1 kΩ ,  Rf = 10 kΩ + ajustable 200 kΩ  →  G2 réglable de 11 à 211
Valeur de départ : Rf ≈ 200 kΩ → G2 ≈ 201
```

Gain total : `G = G1 × G2 ≈ 5 × 201 ≈ 1 000` (réglable de ≈ 55 à ≈ 1 050 ; avec Rf = 10 k + 390 k, on irait
jusqu'à ≈ 2 000).

Bande passante de cet étage avec un MCP6004 (produit gain-bande ≈ 1 MHz) : `1 MHz / 201 ≈ 5 kHz`,
largement au-dessus de 450 Hz.

### 2.6 Filtre passe-bas 450 Hz (Sallen-Key, gain 1)

Il limite la bande avant l'échantillonnage (filtre anti-repliement, §3).

Montage : R → R → entrée + du suiveur ; C1 du milieu des deux R vers la **sortie** ; C2 de l'entrée +
vers V_ref.

```
f0 = 1 / (2π R √(C1 C2))          Q = √(C1 C2) / (2 C2)
Butterworth : C1 = 2 C2
```

Choix : C2 = 10 nF, C1 = 22 nF (valeur normalisée proche de 20 nF), R = 24 kΩ

```
f0 = 1 / (2π × 24e3 × √(22e-9 × 10e-9)) ≈ 447 Hz           Q = √(22e-9 × 10e-9) / (2 × 10e-9) ≈ 0,74
```

### 2.7 Résumé des composants d'un canal

| Repère | Valeur | Rôle |
|---|---|---|
| R série × 3 | 220 kΩ 1 % | Limitation du courant (2 entrées + référence) |
| U1 | AD623AN (DIP-8) | Amplificateur d'instrumentation, G1 = 5 |
| R_G | 24,9 kΩ 1 % | Fixe G1 |
| U2 | MCP6004 (DIP-14, 4 amplis rail à rail) | V_ref, passe-haut, gain, passe-bas |
| Pont V_ref | 15 kΩ + 10 kΩ, 10 µF | V_ref ≈ 1,32 V |
| Passe-haut | 2 × 100 nF film, 56 kΩ, 110 kΩ | f0 ≈ 20 Hz |
| Gain | 1 kΩ, 10 kΩ + ajustable 200 kΩ | G2 ≈ 11 à 211 |
| Passe-bas | 2 × 24 kΩ, 22 nF, 10 nF | f0 ≈ 447 Hz |
| Régulateur | MCP1700-3302 + 2 × 1 µF | 3,3 V propre, séparé de celui de l'ESP32 |
| Découplage | 100 nF au pied de chaque circuit intégré | Stabilité |

Ces valeurs sont **calculées**, pas encore mesurées : l'essai E0 (sur fantôme) mesure le gain et la bande
réels.

---

## 3. Échantillonnage et conversion

### Fréquence d'échantillonnage

Théorème de Shannon : il faut échantillonner à plus de deux fois la plus haute fréquence présente. Le
passe-bas du 2ᵉ ordre n'atténue pas brutalement au-dessus de 450 Hz :

| Fréquence | Atténuation d'un Butterworth d'ordre 2 à 450 Hz : `20 log(1/√(1 + (f/450)⁴))` |
|---|---|
| 500 Hz | ≈ − 4 dB |
| 1 000 Hz | ≈ − 14 dB |
| 1 550 Hz | ≈ − 21,5 dB |

À 1 000 Hz d'échantillonnage, un parasite à 550 Hz (seulement − 5 dB) se replierait à 450 Hz, dans la
bande utile. **Choix : fs = 2 000 Hz par canal.** Ce qui se replierait dans la bande (> 1 550 Hz) est
atténué d'au moins ≈ 21 dB, et l'EMG n'a presque pas d'énergie à ces fréquences.

Débit : `3 canaux × 2 000 éch./s = 6 000 éch./s` : très en dessous des capacités de l'ADC de l'ESP32.
Lecture par le mode continu de l'ADC (fonction `analogContinuous()` des versions récentes du cœur
Arduino-ESP32, détails à vérifier dans sa documentation), **pas** par `analogRead()` dans une interruption.

### Résolution

```
ADC 12 bits, plage ≈ 3,3 V (atténuation 11 dB)  →  1 pas ≈ 3,3 / 4096 ≈ 0,8 mV
ramené à l'entrée (G = 1 000) : 0,8 µV par pas
```

Le bruit réel de l'ADC de l'ESP32 est de plusieurs pas (≈ 2 à 5 µV ramenés à l'entrée, estimation) :
suffisant pour l'EMG (50 µV et plus). L'ADC de l'ESP32 n'est pas parfaitement linéaire près de 0 V et
au-dessus de ≈ 2,5 V : c'est pourquoi V_ref est placé à 1,3 V. Utiliser la lecture calibrée en mV
(`analogReadMilliVolts()` ou la calibration de l'ADC).

**Matériel à éviter :** ADS1115 (convertisseur externe 16 bits) : 860 échantillons/s au maximum, **au
total** pour toutes les voies : trop lent pour l'EMG brut.

### Débit radio (mode entraînement)

En mode entraînement, le brassard envoie ses données à la main par ESP-NOW, qui les transmet au PC par USB :

```
signal brut : 6 000 éch./s × 2 octets = 12 000 octets/s ≈ 96 kbit/s   (≈ 50 paquets de 240 octets par s)
caractéristiques seulement : 20 fenêtres/s × (12 × 4 octets) ≈ 1 000 octets/s
```

ESP-NOW transporte au plus 250 octets par paquet (version classique) et quelques centaines de kbit/s en
pratique : le brut passe, mais **les caractéristiques suffisent** pour entraîner le classifieur.

---

## 4. Traitement numérique

### 4.1 Filtres numériques (biquads)

Les capteurs du commerce ont leurs propres filtres ; on ajoute dans le brassard, pour tous les canaux :

**Passe-haut 20 Hz** (Butterworth, ordre 2), formules du « Audio EQ Cookbook » (R. Bristow-Johnson) :

```
ω0 = 2π f0 / fs ,  α = sin(ω0) / (2Q)
b0 = (1 + cos ω0)/2 , b1 = −(1 + cos ω0) , b2 = (1 + cos ω0)/2
a0 = 1 + α , a1 = −2 cos ω0 , a2 = 1 − α          (tout diviser par a0)
y[n] = b0 x[n] + b1 x[n−1] + b2 x[n−2] − a1 y[n−1] − a2 y[n−2]
```

f0 = 20 Hz, fs = 2 000 Hz, Q = 0,707 → b0 = 0,95654 ; b1 = −1,91309 ; b2 = 0,95654 ; a1 = −1,91120 ;
a2 = 0,91498.

**Coupe-bande 50 Hz** (réseau électrique de Djibouti) :

```
b0 = 1 , b1 = −2 cos ω0 , b2 = 1 , a0 = 1 + α , a1 = −2 cos ω0 , a2 = 1 − α   (tout diviser par a0)
```

f0 = 50 Hz, fs = 2 000 Hz, Q = 30 (bande coupée ≈ 1,7 Hz) → b0 = 0,99740 ; b1 = −1,97024 ; b2 = 0,99740 ;
a1 = −1,97024 ; a2 = 0,99480. Un 2ᵉ coupe-bande à 150 Hz (3ᵉ harmonique) est prévu si E2 montre qu'il est
utile.

Ces coefficients se recalculent dans le programme à partir de f0, fs et Q (fonction `calculerBiquad()`),
pour qu'un changement de fs ne casse rien.

### 4.2 Fenêtres

```
fenêtre = 200 ms = 400 échantillons par canal ; pas = 50 ms (100 échantillons)  →  une décision toutes les 50 ms
```

200 ms est un compromis classique en commande myoélectrique : plus long = décision plus fiable mais plus
lente (voir §5).

### 4.3 Caractéristiques calculées sur chaque fenêtre (par canal)

Les quatre caractéristiques « de Hudgins » (Hudgins et al., 1993), très utilisées et peu coûteuses en calcul :

| Nom | Formule | Ce qu'elle mesure |
|---|---|---|
| MAV (valeur absolue moyenne) | `MAV = (1/N) Σ |xᵢ|` | La force de la contraction |
| WL (longueur de la courbe) | `WL = Σ |xᵢ − xᵢ₋₁|` | Amplitude et fréquence ensemble |
| ZC (passages par zéro) | nombre de i tels que `xᵢ · xᵢ₊₁ < 0` et `|xᵢ − xᵢ₊₁| ≥ s` | Fréquence du signal |
| SSC (changements de pente) | nombre de i tels que `(xᵢ − xᵢ₋₁)(xᵢ − xᵢ₊₁) ≥ s` | Fréquence du signal |

Le seuil `s` évite de compter le bruit (valeur de départ : 3 fois l'écart-type mesuré au repos, à régler
en E9). On ajoute la **RMS** `√((1/N) Σ xᵢ²)` pour l'affichage et pour le contrôle de la qualité du contact.

3 canaux × 4 caractéristiques = **vecteur de 12 nombres** par fenêtre.

### 4.4 Classifieur : analyse discriminante linéaire (LDA)

Entraîné sur le PC (Python, scikit-learn), exécuté sur l'ESP32. Pour chaque geste k :

```
zⱼ = (xⱼ − moyenneⱼ) / écart-typeⱼ                  (normalisation, j = 1 à 12)
g_k = Σⱼ w_kj zⱼ + b_k                              (un score par geste)
geste reconnu = celui dont le score g_k est le plus grand
```

Les nombres `moyenne`, `écart-type`, `w` et `b` sont exportés du PC vers un fichier `modele_lda.h`.

Coût de calcul par décision : `5 gestes × 12 = 60` multiplications : négligeable. Coût des
caractéristiques : ≈ 3 × 400 × quelques opérations ≈ 5 000 opérations toutes les 50 ms : négligeable
pour un ESP32 à 240 MHz.

Mémoire : 3 canaux × 400 échantillons × 4 octets (float) ≈ 4,8 ko pour le tampon circulaire : négligeable.

### 4.5 Post-traitement

- **Seuil de repos** : si la MAV totale reste sous `seuil_repos` (≈ 2 à 3 fois la MAV au repos), la
  décision est « repos » sans consulter le classifieur.
- **Vote majoritaire** sur les 3 dernières décisions (150 ms) : supprime les erreurs isolées.
- **Intensité** (pour doser la force) : `I = MAV / MAV_max`, où `MAV_max` est mesurée pendant une
  contraction volontaire maximale lors de la calibration ; bornée entre 0 et 1.

### 4.6 Contrôle de la qualité du contact des électrodes (point de vigilance du dossier)

À chaque fenêtre, le brassard signale un mauvais contact si :

| Symptôme | Critère de départ (à régler en E2) | Cause probable |
|---|---|---|
| Saturation | plus de 1 % des échantillons à moins de 50 mV des bornes de l'ADC | électrode décollée, tension continue trop forte |
| Trop de 50 Hz | puissance à 50 Hz (algorithme de Goertzel sur le signal **avant** le coupe-bande) > 30 % de la puissance totale | électrode mal collée, peau sèche, câble non fixé |
| Bruit au repos trop fort | RMS au repos > 2 fois la valeur notée à la calibration | gel sec, électrode qui a glissé (sueur) |

Le brassard allume alors une LED et la main reçoit un indicateur « contact douteux » : elle **garde sa
position** au lieu d'obéir à des décisions peu fiables.

---

## 5. Budget du délai de réaction

Définition retenue : temps entre le **début de la contraction** (visible sur le signal brut) et le **début du
mouvement des doigts**.

| Étape | Délai estimé | Remarque |
|---|---|---|
| Remplissage de la fenêtre jusqu'à ce que l'activité domine | ≈ 100 ms | la moitié d'une fenêtre de 200 ms |
| Attente de la prochaine décision | 0 à 50 ms (moyenne 25) | pas de 50 ms |
| Vote majoritaire (2 sur 3) | + 50 ms | il faut 2 décisions concordantes |
| Calcul (caractéristiques + LDA) | < 2 ms | négligeable |
| ESP-NOW brassard → main | ≈ 1 à 5 ms | |
| Mise à jour du servo (période PWM 20 ms) | 0 à 20 ms | |
| Démarrage mécanique (jeu, élasticité du fil) | ≈ 20 à 50 ms | à mesurer |
| **Total estimé** | **≈ 170 à 280 ms** (≈ 220 ms en moyenne) | objectif : **≤ 300 ms** (essai E11) |

Calcul du total : minimum ≈ 100 + 0 + 50 + 0 + 1 + 0 + 20 ≈ 171 ms ; maximum ≈ 100 + 50 + 50 + 2 + 5 + 20 + 50
≈ 277 ms ; valeurs moyennes ≈ 100 + 25 + 50 + 1 + 3 + 10 + 35 ≈ 224 ms (estimations).

Repère : en commande myoélectrique, on cite souvent un délai optimal de l'ordre de 100 à 125 ms et un
délai encore acceptable jusqu'à environ 300 ms (Farrell et Weir, 2007). Pour descendre, on peut raccourcir
la fenêtre (150 ms) ou supprimer le vote ; on perd alors un peu de taux de réussite (à mesurer, E10/E11).

Temps de fermeture complète : un servo de la classe 15 kg·cm met ≈ 0,15 à 0,2 s pour 60° (fiche à
vérifier), soit ≈ 0,4 à 0,6 s pour les ≈ 160° de course calculés au §6, plus le ralentissement voulu par
le programme : **objectif ≤ 1 s** (E11).

---

## 6. Mécanique : course des tendons et force de serrage

### 6.1 Course du tendon et rotation du servo

Pour plier une articulation d'un angle θ (en radians), un tendon qui passe à une distance r de l'axe doit
raccourcir de `Δl = r × θ`.

Hypothèses (main de taille adulte, de type InMoov) : bras de levier r ≈ 6 mm à chaque articulation ;
flexion maximale ≈ 90° (métacarpo-phalangienne), 100° (interphalangienne proximale), 80° (distale).

```
Δl ≈ 6 mm × (1,57 + 1,75 + 1,40) rad ≈ 6 × 4,71 ≈ 28 mm
Poulie de rayon r_p = 10 mm  →  rotation du servo = Δl / r_p = 2,8 rad ≈ 161°   (< 180° : OK)
```

Si la course mesurée en E4 dépasse 180°, on agrandit la poulie (r_p = 12 mm → ≈ 134°), au prix d'une force
un peu plus faible.

### 6.2 Force dans le tendon

Servo de la classe « 15 kg·cm à 6 V » (couple de blocage annoncé, à vérifier en E5 ; les fiches des servos
bon marché sont souvent optimistes).

```
couple de blocage τ ≈ 15 kgf·cm ≈ 1,47 N·m
on n'utilise en continu que ≈ 40 % du blocage (échauffement) : τ_utile ≈ 0,59 N·m
tension du tendon T = τ_utile / r_p = 0,59 / 0,010 ≈ 59 N
```

### 6.3 Pertes par frottement dans le doigt (formule du cabestan)

Un fil qui glisse sur une surface courbe perd de la tension : `T_sortie = T_entrée × e^(−μ θ)`.

```
μ ≈ 0,15 à 0,2 (fil tressé dans un canal en PETG), angle total d'enroulement θ ≈ π rad (180°)
e^(−0,2 × π) ≈ 0,53  →  T au doigt ≈ 59 × 0,53 ≈ 31 N
```

### 6.4 Force au bout des doigts

Pour un doigt, approximation par l'articulation de la base : `F ≈ T × r / L`, avec L la distance entre
l'articulation et le point de contact.

| Prise | L estimé | Force par doigt (40 % du blocage) | Force totale estimée |
|---|---|---|---|
| Pince pouce-index (contact au bout) | ≈ 70 mm | 31 × 6 / 70 ≈ **2,7 N** | ≈ 2,7 N entre les deux doigts |
| Prise globale (objet contre la paume, contact près de la base) | ≈ 40 mm | 31 × 6 / 40 ≈ 4,6 N | 5 doigts ≈ **23 N** |

Au blocage (100 %), ces valeurs sont ≈ 2,5 fois plus grandes (pince ≈ 7 N), mais le servo chauffe et
consomme ≈ 1,5 à 2,5 A : seulement par instants.

### 6.5 Force nécessaire pour tenir un objet

Objet tenu entre le pouce d'un côté et les doigts de l'autre, frottement des deux côtés :

```
2 μ N ≥ m g    →    N ≥ m g / (2 μ)
bouteille de 0,5 L : m g ≈ 0,5 × 9,81 ≈ 4,9 N ; μ ≈ 0,5 (bouts de doigts en TPU)
N ≥ 4,9 / (2 × 0,5) ≈ 4,9 N      avec un coefficient de sécurité de 2 : ≈ 10 N
```

La prise globale estimée (≈ 23 N) suffit avec de la marge. **Sans bouts de doigts souples** (PETG nu,
μ ≈ 0,2 à 0,3), il faudrait ≈ 16 à 25 N : d'où les embouts en TPU.

Comparaison : une main humaine serre ≈ 300 à 500 N ; les mains myoélectriques du commerce, de quelques
dizaines à plus de 100 N (ordre de grandeur). Notre main est un **démonstrateur** : l'objectif est de
tenir les objets légers du quotidien et de **doser** la force, pas d'égaler une vraie main.

### 6.6 Objectifs retenus (à vérifier en E5 et E7)

- Prise globale sur un cylindre de Ø 50 mm : **≥ 15 N**.
- Pince pouce-index : **≥ 3 N**.
- Tenir une bouteille de 0,5 L pendant 30 s sans glisser.
- Trois niveaux de force distincts (faible ≈ 3 N, moyen ≈ 8 N, fort ≥ 15 N) commandés par l'intensité de la
  contraction.

### 6.7 Masse estimée

| Élément | Masse estimée |
|---|---|
| 5 servos (≈ 55-60 g chacun) | ≈ 290 g |
| Pièces imprimées PETG (main + avant-bras, remplissage 30-40 %) | ≈ 300 à 400 g |
| Électronique de la main (ESP32, PCA9685, INA219, câbles) | ≈ 50 g |
| Visserie, fil, embouts TPU | ≈ 30 g |
| **Total** | **≈ 670 à 770 g** (objectif ≤ 800 g) |

Attention : le projet E-02 retient ≈ 0,9 kg pour une main + avant-bras InMoov du même type (estimation de
E-02). Notre fourchette est donc peut-être **optimiste** ; seule la pesée E4 tranchera. Si la masse dépasse
800 g : remplissage 20 % sur l'avant-bras, avant-bras raccourci, ou solution à 3 servos (README rubrique 5).

Une vraie prothèse de main pèse en général ≈ 400 à 600 g : on n'y arrive pas avec des servos de modélisme
(voir les améliorations, README rubrique 16).

---

## 7. Alimentation et autonomie

### 7.1 La main (alimentation 6 V du secteur, isolée de l'utilisateur)

| Consommateur | Courant estimé |
|---|---|
| Servo au repos | ≈ 10 mA chacun |
| Servo en mouvement sans charge | ≈ 150 à 300 mA chacun |
| Servo bloqué (serre fort) | ≈ 1,5 à 2,5 A chacun (pointe) |
| ESP32 + PCA9685 + INA219 | ≈ 150 mA (sous 5 V, par le régulateur de la carte ou l'USB) |

Cas normal : 5 servos en mouvement ≈ 1,5 A ; serrage avec 5 doigts en appui à 40 % ≈ 5 × 0,8 ≈ 4 A
(estimation). **Pire cas théorique** : 5 servos bloqués ≈ 12 A : à empêcher par le programme (limite de
courant mesurée par l'INA219, §7.2, et arrêt du serrage au contact grâce aux capteurs FSR).

Choix : alimentation **6 V / 6 A** (36 W, comme E-02), fusible **5 A** temporisé sur le +, condensateur
1 000 µF / 16 V au bornier du PCA9685.

### 7.2 Mesure du courant des servos (INA219)

Le module INA219 est livré avec un shunt de 0,1 Ω : plage ≈ ± 3,2 A (tension de shunt maximale ± 320 mV),
trop juste pour les pointes. On le remplace par un shunt de **0,01 Ω** :

```
I_max = 0,32 V / 0,01 Ω = 32 A
résolution : 10 µV (pas de la tension de shunt) / 0,01 Ω = 1 mA
puissance dans le shunt à 5 A : P = R I² = 0,01 × 25 = 0,25 W  →  shunt 1 W
```

Le courant sert à trois choses : la sécurité (limite logicielle, valeur de départ 4 A), une **estimation
indirecte de la force** (le couple d'un moteur est à peu près proportionnel à son courant, à étalonner en
E5) et le bilan d'énergie.

### 7.3 Le brassard (sur batterie uniquement)

| Consommateur | Courant estimé sous 5 V |
|---|---|
| ESP32 avec ESP-NOW actif | ≈ 100 à 150 mA |
| 2 capteurs MyoWare 2.0 + canal fait maison | ≈ 5 à 10 mA |
| LED, divers | ≈ 5 mA |
| **Total** | **≈ 110 à 165 mA → ≈ 0,8 W** |

Batterie externe USB de 10 000 mAh (cellules de 3,7 V, soit ≈ 37 Wh ; rendement de la conversion vers 5 V
≈ 85 %) :

```
autonomie ≈ 37 Wh × 0,85 / 0,8 W ≈ 39 h          (objectif : ≥ 8 h, une journée d'essais)
```

Attention : certaines batteries externes **s'éteignent seules** quand le courant est faible (souvent sous
≈ 50 à 100 mA). L'ESP32 consomme plus, mais à vérifier en E2.

---

## 8. Mesure de la force (cylindre dynamométrique)

Un cylindre de Ø 50 mm coupé en deux demi-coques ; une cellule de charge en barre (5 kg) relie les deux
moitiés à l'intérieur. La main serre le cylindre, la cellule mesure la force qui rapproche les deux moitiés.

```
cellule 5 kg : 49 N à pleine échelle, sensibilité ≈ 1 mV/V → 5 mV à pleine échelle sous 5 V
HX711 (gain 128, 24 bits) : bien au-delà du besoin ; la résolution réelle est limitée par le bruit,
≈ 0,01 à 0,05 N après moyenne (estimation)
étalonnage : masses connues (100 g, 500 g, 1 kg, 2 kg) → F = k × (lecture − zéro)
```

Limite : la force mesurée dépend de l'endroit où les doigts appuient sur les coques. On garde toujours la
même position du cylindre dans la main (repère imprimé) pour comparer les essais entre eux.

Pour la pince, deux capteurs **FSR 402** (bout du pouce et de l'index) donnent une mesure moins précise
(± 10 à 25 % après étalonnage, selon le fabricant et la façon d'appuyer) mais utilisable **pendant** la
saisie pour la régulation de la force. Ils sont étalonnés sur la balance (E5).

---

## 9. Combien de répétitions pour mesurer un taux de réussite ?

Un taux mesuré sur n essais a une incertitude. Intervalle de confiance à 95 % (approximation normale) :

```
± 1,96 × √(p (1 − p) / n)
```

| Taux vrai p | n essais | Incertitude |
|---|---|---|
| 90 % | 50 | ± 8 points |
| 80 % | 100 | ± 8 points |
| 95 % | 40 | ± 7 points |

D'où les nombres de répétitions des fiches d'essais : **au moins 40 commandes** pour l'ouverture/fermeture
(E6) et **20 par geste** (100 au total) pour la reconnaissance en ligne (E10). Annoncer le résultat avec
son incertitude (exemple : « 86 % ± 7 % sur 100 essais »).

---

## 10. Énergie et coût d'utilisation

Hypothèse d'usage pendant le projet : 2 h d'essais par jour, 100 jours.

```
puissance moyenne en essai : main ≈ 3 W (servos en mouvement et en maintien) + brassard ≈ 0,8 W ≈ 3,8 W
énergie ≈ 3,8 W × 2 h × 100 j ≈ 760 Wh ≈ 0,76 kWh
coût ≈ 0,76 kWh × 0,28 USD/kWh ≈ 0,21 USD ≈ 38 FDJ
```

Prix du kWh : ≈ 28 cents de dollar à Djibouti en 2022 (Africa Energy Portal) ; 1 USD ≈ 177,7 FDJ. Le coût
de l'énergie est **négligeable** : ce qui compte, c'est le coût du matériel et la possibilité de **réparer
sur place** (pièces imprimées).

Pour un usage réel d'une main myoélectrique (≈ 16 h par jour, ≈ 1 W en moyenne, estimation) :
`1 W × 16 h × 365 ≈ 5,8 kWh/an ≈ 1,6 USD/an ≈ 290 FDJ/an`.
