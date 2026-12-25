# Dimensionnement et calculs

Toutes les valeurs de ce fichier sont des **estimations** : elles servent à choisir le matériel et à
fixer les seuils de départ. Elles seront remplacées par les mesures des essais (`essais.md`).
Notations : g = 9,81 m/s² ; dB = décibel ; dBm = puissance en décibels par rapport à 1 mW.

---

## 1. Détection du choc

### 1.1 Loi utile

La variation de vitesse pendant un choc est l'intégrale de l'accélération :

```
ΔV = ∫ a(t) dt     →  en numérique : ΔV ≈ Σ aᵢ · Δt     (Δt = 1/f_échantillonnage)
```

### 1.2 Ordres de grandeur

| Situation | Hypothèse | Calcul | Résultat |
|---|---|---|---|
| Choc à 30 km/h contre un obstacle | 8,3 m/s perdus en ≈ 0,1 s | a_moy = 8,3 / 0,1 = 83 m/s² | ≈ 8,5 g en moyenne, pics de 20 à 30 g ; **ΔV ≈ 8 m/s** |
| Choc à 50 km/h | 13,9 m/s en ≈ 0,1 s | a_moy = 139 m/s² | ≈ 14 g en moyenne, pics > 30 g → un capteur ± 16 g **sature** |
| Freinage d'urgence | a ≤ μ·g, μ ≈ 0,8 à 1 | sur 150 ms : ΔV = 9,81 × 0,15 | **≈ 1,5 m/s**, pic ≈ 1 g |
| Nid-de-poule / dos d'âne | Vertical 3 à 6 g pendant 10 à 30 ms ; horizontal ≈ 2 g pendant ≈ 20 ms | ΔV_h = 2 × 9,81 × 0,02 | **≈ 0,4 m/s** horizontal |
| Porte claquée, objet qui tombe sur le boîtier | Pic bref (quelques ms) | ΔV négligeable | < 0,2 m/s |

**Conclusion :** un seuil de **ΔV horizontale ≥ 2,5 m/s** (≈ 9 km/h) sur 150 ms, combiné à un pic
horizontal ≥ 4 g, laisse une marge d'environ ×6 sur le nid-de-poule et ×1,7 sur le freinage, tout en
détectant un choc dès ≈ 10-15 km/h. Ces seuils sont **à régler** avec T0, T7, T8 et T9.

### 1.3 Seuils initiaux (`detection.h`)

| Paramètre | Valeur initiale | Justification |
|---|---|---|
| Pré-déclenchement horizontal | 3 g | Au-dessus de tout freinage (≈ 1 g) |
| Pré-déclenchement total | 6 g | Rattrape un choc d'axe mal orienté |
| Fenêtre d'analyse | 150 ms | Durée typique d'un choc de véhicule (≈ 70 à 150 ms) |
| ΔV horizontale minimale | 2,5 m/s | Voir ci-dessus |
| Pic horizontal minimal | 4 g | 4 × l'adhérence maximale |
| Vitesse GPS avant choc | ≥ 20 km/h dans les 10 s précédentes, sauf si ΔV ≥ 4 m/s | Rejette une chute du boîtier à l'arrêt |
| Retournement | > 60° pendant > 3 s | — |
| Compte à rebours | 15 s | Compromis délai / annulation |
| Alerte sans arrêt du véhicule | ΔV ≥ 6 m/s | Choc très violent : on alerte même si le véhicule bouge encore |

### 1.4 Fréquence d'échantillonnage et résolution

- Un choc dure ≈ 100 ms ; pour mesurer correctement le pic et l'aire, il faut au moins ≈ 100 points par
  choc → **≥ 1 000 mesures/s**. L'ADXL375 fonctionne jusqu'à 3 200 Hz ; on choisit **800 à 1 600 Hz**.
- Résolution de l'ADXL375 : ≈ 49 mg par pas, étendue ± 200 g : largement suffisant pour un seuil de 3 g.
- La **FIFO** de 32 mesures de l'ADXL375 laisse 32 / 1 600 = 20 ms à l'ESP32 pour venir lire : aucune
  mesure perdue même pendant une émission radio.
- Débit SPI : 6 octets × 1 600 /s ≈ 10 ko/s : négligeable.

### 1.5 Erreur due au décalage du capteur

Le décalage du zéro de l'ADXL375 est grossier (capteur ± 200 g) : l'ordre de grandeur de quelques centaines de mg
est supposé ici, **valeur exacte à relever dans la fiche technique et à mesurer (T6)**.
Intégré sur 150 ms, un décalage de 0,4 g donne :

```
erreur ΔV = 0,4 × 9,81 × 0,15 ≈ 0,6 m/s      (24 % du seuil : trop)
```

**Correction :** juste avant l'événement, le véhicule roule « normalement » : on soustrait la
**moyenne de la seconde précédente** sur chaque axe (elle contient la gravité **et** le décalage). Il
reste l'erreur due à l'accélération réelle du véhicule pendant cette seconde (≤ 0,3 g en conduite
normale) : à mesurer pendant les roulages T9.

### 1.6 Où est l'horizontale ?

À l'arrêt, un accéléromètre ne mesure que la gravité : son vecteur (gx, gy, gz) donne la verticale. On utilise le
**MPU-6050** (zéro précis), pas l'ADXL375 : un zéro faux de 0,4 g donnerait atan(0,4) ≈ 22° d'erreur.
L'accélération horizontale est la partie de a perpendiculaire à g :

```
a_vert = (a · ĝ)        a_h = |a − a_vert · ĝ|        avec ĝ = g / |g|
```

La calibration (`calibrerVerticale()`) est refaite à chaque arrêt long et gardée en mémoire.

---

## 2. GPS

| Grandeur | Valeur (fiche technique NEO-6, typique) | Conséquence |
|---|---|---|
| Précision horizontale | ≈ 2,5 m (CEP) | Exigence X3 : ≤ 10 m à 95 % (marge) |
| Démarrage à froid | ≈ 27 à 30 s | GPS laissé allumé pendant toute la conduite |
| Démarrage à chaud | ≈ 1 s | Pile de sauvegarde conservée ; valable seulement si les données des satellites ont moins de ≈ 4 h, sinon ≈ 30 s |
| Consommation | ≈ 40 à 50 mA sous 3,3 V | Compté dans le bilan du véhicule |
| Résolution du message | entier en 10⁻⁷ degré | 10⁻⁷ × 111 km ≈ 1,1 cm : largement suffisant |

---

## 3. Portée radio

### 3.1 Hypothèses réglementaires (à confirmer pour Djibouti)

Hypothèse de conception : règles européennes de la bande 863-870 MHz (ETSI EN 300 220), sous-bande
868,0-868,6 MHz : **25 mW ERP** (14 dBm ERP ≈ 16,15 dBm PIRE) et **1 %** du temps d'émission.
(La sous-bande 869,4-869,65 MHz autorise 500 mW ERP et 10 % du temps en Europe : utile pour les bornes
**si** la réglementation de Djibouti le permet.)

### 3.2 Bilan de liaison

```
Affaiblissement admissible (dB) = PIRE (dBm) + G_réception (dBi) − pertes câble (dB) − sensibilité (dBm)
```

Sensibilité du SX1276 à 125 kHz (fiche technique, typique) : SF7 ≈ −123 dBm, SF9 ≈ −129 dBm,
**SF10 ≈ −132 dBm**, SF12 ≈ −136 à −137 dBm.

| Liaison | PIRE | G_r | Pertes | Sensibilité (SF10) | Admissible | Marge retenue | Pour la propagation |
|---|---|---|---|---|---|---|---|
| Borne → borne | 16 dBm (antenne 5 dBi, émission réduite à ≈ 12 dBm conduits) | 5 dBi | 1 dB | −132 dBm | **152 dB** | 15 dB | 137 dB |
| Véhicule (antenne dans l'habitacle) → borne | 16 dBm − 8 dB (carrosserie) | 5 dBi | 1 dB | −132 dBm | 144 dB | 15 dB | 129 dB |
| Véhicule (antenne de toit) → borne | 16 dBm | 5 dBi | 1 dB | −132 dBm | 152 dB | 15 dB | 137 dB |

La marge de 15 dB couvre les évanouissements, le relief, le vieillissement et l'incertitude sur les
antennes.

### 3.3 Espace libre (trop optimiste près du sol)

```
FSPL (dB) = 20·log10(d_km) + 20·log10(f_MHz) + 32,44  =  20·log10(d_km) + 91,2   à 868 MHz
```

Avec 137 dB : 20·log10(d) = 45,8 → d ≈ 195 km. **Irréaliste** : près du sol, il faut tenir compte de
la réflexion sur la route et de la courbure de la Terre.

### 3.4 Modèle à deux rayons (onde directe + onde réfléchie par le sol)

Au-delà de la distance de croisement d_c ≈ 4·h₁·h₂ / λ (λ = c/f = 0,345 m ; pour 3 m et 3 m :
d_c ≈ 104 m), l'affaiblissement devient :

```
PL (dB) ≈ 40·log10(d) − 20·log10(h₁) − 20·log10(h₂)        (d, h₁, h₂ en mètres)
```

| Liaison | h₁ | h₂ | Admissible | Calcul | Portée estimée |
|---|---|---|---|---|---|
| Borne → borne | 3 m | 3 m | 137 dB | 40·log d = 137 + 9,54 + 9,54 = 156,1 | **≈ 8,0 km** |
| Borne → borne, mâts de 6 m | 6 m | 6 m | 137 dB | 40·log d = 137 + 31,1 = 168,1 | ≈ 15,9 km (limité ensuite par l'horizon) |
| Voiture (antenne intérieure) → borne | 1,5 m | 3 m | 129 dB | 40·log d = 129 + 3,5 + 9,5 = 142,1 | **≈ 3,6 km** |
| Voiture (antenne de toit) → borne | 1,5 m | 3 m | 137 dB | 40·log d = 150,1 | ≈ 5,6 km |
| Camion (antenne en cabine, ≈ 4 m) → borne | 4 m | 3 m | 129 dB | 40·log d = 129 + 12,0 + 9,5 = 150,6 | ≈ 5,8 km |

**Décision :** espacement **prévu de 5 km** entre bornes (marge par rapport aux ≈ 8,0 km), soit
≤ 2,5 km entre un véhicule et la borne la plus proche (couvert même avec l'antenne intérieure).
**L'essai T3 décide** : si la portée mesurée à 95 % est plus faible, on rapproche les bornes, on monte
les antennes, ou on passe à SF11/SF12.

### 3.5 Horizon radio et zone de Fresnel

```
Horizon (k = 4/3) : d ≈ 4,12 · (√h₁ + √h₂)  km, h en m      → 3 m / 3 m : ≈ 14,3 km
Rayon de la 1re zone de Fresnel au milieu : r ≈ 17,32 · √(d_km / (4 · f_GHz))  m
   d = 5 km  → r ≈ 17,32 × √(5 / 3,47) ≈ 20,8 m
```

Avec des antennes à 3 m, la zone de Fresnel (≈ 21 m) touche largement le sol : c'est pour cela que
le modèle à deux rayons s'applique. **Conséquence pratique :** chaque mètre de hauteur compte ; placer
les bornes sur les points hauts (talus, collines) et éviter qu'une colline coupe la ligne de vue.

---

## 4. Temps d'émission et temps de parole autorisé

Formule de Semtech (note AN1200.13) :

```
T_sym = 2^SF / BW
T_préambule = (n_préambule + 4,25) · T_sym
n_charge = 8 + max( ceil( (8·PL − 4·SF + 28 + 16·CRC − 20·H) / (4·(SF − 2·DE)) ) · (CR + 4), 0 )
T_message = T_préambule + n_charge · T_sym
```

Hypothèses : PL = 32 octets, BW = 125 kHz, CR = 4/5 (CR = 1), CRC = 1, en-tête explicite (H = 0),
préambule de 8 symboles, DE = 1 seulement pour SF11 et SF12.

| SF | T_sym | Symboles de charge | Temps d'émission |
|---|---|---|---|
| 7 | 1,024 ms | 8 + ceil(272/28) × 5 = 58 | ≈ 72 ms |
| **10** | 8,192 ms | 8 + ceil(260/40) × 5 = 43 | **(12,25 + 43) × 8,192 ≈ 453 ms** |
| 12 | 32,77 ms | 8 + ceil(252/40) × 5 = 43 | ≈ 1 810 ms |

**Règle du 1 % :** 36 s d'émission par heure → ≈ 80 messages de 0,45 s par heure et par appareil
(SF10). Une alerte répétée 3 fois par saut consomme ≈ 1,4 s. Les messages d'état des bornes
(toutes les 6 h) relayés par une chaîne de 20 bornes : 20 × 0,45 s / 6 h ≈ 1,5 s par heure : acceptable.

---

## 5. Délai entre le choc et la réception

| Étape | Durée estimée |
|---|---|
| Fenêtre d'analyse | 0,15 s |
| Compte à rebours d'annulation | 15 s |
| Premier envoi par le véhicule | 0,45 s |
| Par saut : délai aléatoire moyen 0,5 s + émission 0,45 s + traitement ≈ 0,05 s | ≈ 1 s |
| Passerelle : envoi du SMS par le module 4G + acheminement par l'opérateur | ≈ 5 à 15 s (variable, à mesurer) |

```
2 relais (3 sauts) : 0,15 + 15 + 0,45 + 3 × 1 + 10 ≈ 29 s
Pire cas raisonnable (≈ 3 s par saut au lieu de 1 s, SMS lent de 15 s) :
   0,15 + 15 + 0,45 + 3 × 3 + 15 ≈ 40 s     (marge restante jusqu'aux 60 s de l'exigence X7 : ≈ 20 s)
```

Objectif X7 : **≤ 60 s dans 90 % des essais**. Mesure (T11) : heure GPS du choc enregistrée par le
boîtier, heure de réception notée par la passerelle (journal série horodaté) et heure d'arrivée du SMS
sur le téléphone de test.

---

## 6. Énergie d'une borne relais

### 6.1 Consommation

| Poste | Courant sous 3,3 V | Temps | Remarque |
|---|---|---|---|
| SX1276 en réception continue | ≈ 10,8 à 12 mA | 24 h | Fiche technique |
| ESP32 en sommeil léger | ≈ 0,8 mA | ≈ 24 h | Réveil par DIO0 |
| ESP32 éveillé (traitement d'un message) | ≈ 40 mA | quelques s/jour | Négligeable |
| Émission (14 dBm ≈ 45 mA, 20 dBm ≈ 120 mA) | — | ≈ 10 à 60 s/jour | ≈ 0,3 à 2 mAh/jour |
| Convertisseur 3,3 V (repos) | ≈ 0,03 mA | 24 h | — |
| **Total moyen** | **≈ 13 mA** | | |

```
P = 3,3 V × 0,013 A ≈ 43 mW      E = 43 mW × 24 h ≈ 1,03 Wh/jour
Côté batterie (rendement 90 %) : ≈ 1,15 Wh/jour
Valeur de conception (marge ×1,7 : messages, LED, ESP32 éveillé plus longtemps) : 2 Wh/jour
```

### 6.2 Batterie

```
LiFePO4 3,2 V × 6 Ah = 19,2 Wh ; utilisable 80 % → ≈ 15,4 Wh
Autonomie sans soleil = 15,4 / 2 ≈ 7,7 jours           (exigence X10 : ≥ 5 jours)
```

### 6.3 Panneau

Hypothèses : ensoleillement de Djibouti ≈ 5,5 à 6 kWh/m²/jour (ordre de grandeur, à vérifier sur
Global Solar Atlas) → on prend **5 h équivalentes plein soleil** ; coefficient global **0,55**
(chaleur : ≈ −0,4 %/°C × 40 °C au-dessus de 25 °C ≈ −16 % ; poussière ≈ −15 % ; chargeur sans MPPT et
rendement de charge ≈ −20 %).

```
P_panneau minimale = 2 Wh / (5 h × 0,55) ≈ 0,73 W        → choix : 3 W (≈ ×4)
Énergie produite par jour avec 3 W : 3 × 5 × 0,55 ≈ 8,25 Wh
Excédent ≈ 6,25 Wh/jour → batterie vide rechargée en ≈ 15,4 / 6,25 ≈ 2,5 jours
Courant de charge max : 3 W / 6 V ≈ 0,5 A ≈ 0,08 C pour une batterie de 6 Ah (limite usuelle LiFePO4 : ≈ 0,5 C à 1 C) : sans danger
Attention : la tension à vide d'un panneau « 6 V » est plus haute (≈ 7 à 8 V) : elle doit rester sous la limite d'entrée du chargeur
```

### 6.4 Température

Un boîtier fermé en plein soleil peut dépasser 60 °C à l'intérieur (ordre de grandeur, **à mesurer**
avec T13). Une LiFePO4 ne doit pas être chargée au-dessus d'environ 45 °C (vérifier la fiche
technique de la cellule achetée). D'où : boîtier blanc, pare-soleil, batterie à l'ombre, aérateur à
membrane, et coupure de la charge au-dessus de 45 °C. La perte de charge aux heures chaudes est
comprise dans la marge du panneau.

---

## 7. Boîtier véhicule

### 7.1 Consommation

| Poste | Courant sous 3,3 V |
|---|---|
| ESP32 (80 MHz, Wi-Fi coupé) | ≈ 30 à 40 mA |
| GPS NEO-6M | ≈ 45 mA |
| SX1276 en réception | ≈ 11 mA |
| ADXL375 + MPU-6050 | ≈ 5 mA |
| LED, divers | ≈ 5 mA |
| **Total** | **≈ 100 à 120 mA → ≈ 0,4 W** |

```
Côté 5,3 V (abaisseur-élévateur ≈ 90 %) : 0,4 / 0,9 ≈ 0,45 W ; côté 12 V (LM2596 ≈ 85 %) : 0,45 / 0,85 ≈ 0,52 W
→ ≈ 0,52 / 12 ≈ 45 mA sous 12 V ; ≈ 22 mA sous 24 V
Valeur de conception : 0,7 W (marge ×1,35 : LED, buzzer, supercondensateur en charge) → ≈ 60 mA sous 12 V, ≈ 30 mA sous 24 V
```

Moteur coupé : après 10 min, mise en veille (GPS en veille, ESP32 en sommeil, réveil par
l'accéléromètre) pour ne pas vider la batterie du véhicule (60 mA × 24 h ≈ 1,4 Ah/jour sinon).

### 7.2 Supercondensateur (coupure pendant l'accident)

```
E_utile = ½ · C · (V₁² − V₂²) = ½ × 10 F × (5,0² − 2,0²) = 105 J
(V₁ ≈ 5,0 V après la diode ; V₂ ≈ 2,0 V : tension minimale d'entrée de l'abaisseur-élévateur, à vérifier)
Avec un rendement de 85 % : ≈ 89 J
Autonomie à 0,4 W : 89 / 0,4 ≈ 220 s ≈ 3,7 min          (exigence X9 : ≥ 150 s, marge ×1,5 seulement : la capacité baisse avec l'âge et la chaleur ;
coupure du GPS après l'envoi possible pour gagner du temps)
Pointe d'émission (120 mA à 20 dBm pendant 0,45 s) : couverte sans difficulté
Charge par 4,7 Ω : constante de temps τ = R·C ≈ 47 s → charge à 99 % en ≈ 5τ ≈ 4 min
Courant d'appel au démarrage : 5,3 V / 4,7 Ω ≈ 1,1 A (≤ limite du LM2596) ; résistance 2 W
```

### 7.3 Protection de l'entrée

- Fusible 1 A (courant normal ≈ 60 mA + charge du supercondensateur ≈ 1,1 A pendant quelques secondes
  côté 5,3 V, soit ≈ 1,1 × 5,3 / (12 × 0,85) ≈ 0,6 A côté 12 V) : prendre un fusible **temporisé**.
- Diode TVS SMBJ36A : protège des surtensions du réseau 24 V des camions (début de conduction vers 40 V,
  tension d'écrêtage ≈ 58 V pour une forte pointe) ; LM2596HV jusqu'à 60 V : **marge faible** en cas de
  « load dump » violent, à confirmer sur les fiches techniques.
- Diode Schottky SS34 (3 A, 40 V) : protège d'une inversion de polarité.
- Pont diviseur 100 kΩ / 10 kΩ pour mesurer l'entrée : 36 V → 3,27 V sur l'ADC (limite 3,3 V) ;
  ajouter une diode Zener 3,3 V de protection sur la broche.

---

## 8. Passerelle

| Poste | Consommation moyenne estimée |
|---|---|
| ESP32 + SX1276 en réception | ≈ 25 mA sous 3,3 V |
| Module 4G inscrit au réseau, au repos | ≈ 15 à 25 mA sous 4 V (selon le module, à mesurer) |
| **Total** | **≈ 0,17 à 0,2 W ≈ 4 à 5 Wh/jour** |

- Sur secteur : 0,2 W × 8 760 h ≈ 1,75 kWh/an ≈ 0,49 $ ≈ 87 FDJ/an (à 0,28 $/kWh).
- En version solaire : panneau ≥ 4,5 / (5 × 0,55) ≈ 1,6 W → **5 W** ; batterie LiFePO4 3,2 V 12 Ah
  (≈ 31 Wh utilisables) → ≈ 6 jours sans soleil.
- Pointes du module 4G ≈ 2 A : alimentation dimensionnée ≥ 2,5 A + condensateur 1 000 µF.

---

## 9. Chariot d'essai de choc (T7)

Pour reproduire un ΔV donné, le chariot est lâché d'une rampe. Sans frottement, la vitesse en bas vaut
`v = √(2·g·h)` donc `h = v² / (2g)` ; le frottement oblige à monter un peu plus haut (réglage par essais).

| ΔV visé (vitesse à l'impact) | Hauteur sans frottement |
|---|---|
| 1 m/s | ≈ 5 cm |
| 2,5 m/s | ≈ 32 cm |
| 4 m/s | ≈ 82 cm |

**Point important :** pour que la règle « ΔV ≥ 2,5 m/s **et** pic ≥ 4 g » puisse se déclencher, la butée doit
arrêter le chariot **assez vite**. Accélération moyenne ≈ ΔV / durée d'arrêt : pour 2,5 m/s, un arrêt en 50 ms
donne ≈ 50 m/s² ≈ 5,1 g (pic plus élevé), un arrêt en 100 ms seulement ≈ 2,5 g : **pas de déclenchement
malgré un ΔV suffisant**. Distance d'arrêt ≈ ΔV × durée / 2 ≈ 6 cm pour 50 ms. La mousse est donc choisie
assez ferme ; un rebond augmente le ΔV (jusqu'à (1 + e) × v). Un vrai choc de voiture à 10-15 km/h dure
de l'ordre de quelques dizaines de ms : à vérifier avec les enregistrements publics (T0).

---

## 10. À vérifier par les essais

| Valeur estimée | Essai qui la remplace |
|---|---|
| Seuils de détection (2,5 m/s, 4 g, 150 ms) | T0, T7, T8, T9 |
| Portée borne-borne ≈ 8,0 km (3 m) | T3 |
| Portée véhicule-borne ≈ 3,6 km | T4 |
| Délai ≈ 30 s | T11 |
| Consommation borne ≈ 13 mA / 2 Wh par jour | T12 |
| Température dans la borne | T13 |
| Autonomie du supercondensateur ≈ 3,7 min | T14 |
