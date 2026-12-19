# Calculs et dimensionnement · E-06 Le drone piloté par les doigts

Toutes les valeurs de ce fichier sont des **estimations** (ordres de grandeur tirés des fiches
techniques et des réglages du programme). Elles seront remplacées par les mesures des essais
(`docs/essais.md`) au fur et à mesure.

## 1. Hypothèses

| Grandeur | Valeur retenue | Origine |
|---|---|---|
| Fréquence de la webcam | 30 images/s (période 33 ms) | Webcam courante 640 × 480 (`useCamera.ts`) |
| Temps de calcul MediaPipe Hand Landmarker | ≈ 5-20 ms sur carte graphique, ≈ 20-60 ms sur processeur | Estimation, dépend du PC : **à mesurer** (essai S3) |
| Durée de confirmation d'un geste | 0,20 s (0,08 s pour le poing) | `stabiliser.ts` : `DUREE_CONFIRMATION`, `DUREE_CONFIRMATION_POING` |
| Délai « main perdue » avant atterrissage | 0,8 s | `stabiliser.ts` : `DELAI_MAIN_PERDUE` |
| Réactivité du drone simulé | k = 4 s⁻¹, soit une constante de temps τ = 1/k = 0,25 s | `simulateur.ts` : `VITESSE.reactivite` |
| Vitesses simulées | latérale 1,5 m/s, verticale 0,8 m/s, décollage 0,6 m/s, atterrissage 0,5 m/s | `simulateur.ts` : `VITESSE` |
| Pièce simulée | 6 m de large (± 3 m), plafond 2,5 m, décollage à 1 m | `simulateur.ts` : `PIECE` |
| Drone réel envisagé | Ryze/DJI Tello : ≈ 80 g, batterie 3,8 V 1100 mAh, ≈ 13 min de vol annoncées, 0-40 °C | Fiche du constructeur, **à vérifier** sur le modèle acheté |
| Liaison PC → drone | Wi-Fi, UDP, commande `rc` envoyée 20 fois par seconde (toutes les 50 ms) | Choix de conception (rubrique 10 du README) |
| Prix de l'électricité | ≈ 0,28 $/kWh (2022, Africa Energy Portal), 1 $ ≈ 177,7 FDJ | Dossier de présentation |

## 2. Reconnaissance d'un geste

### Doigt tendu ou plié

MediaPipe donne 21 points (x, y entre 0 et 1). Pour chaque doigt (sauf le pouce), on compare la
distance poignet → bout du doigt à la distance poignet → articulation du milieu (PIP) :

```
doigt tendu  si  d(poignet, bout) > 1,15 × d(poignet, PIP)
```

On compare des **distances** et pas des hauteurs : le test marche aussi quand la main est inclinée.
Le facteur 1,15 est une marge contre les doigts « à moitié pliés ». Il pourra être ajusté après
l'essai S1 (taux de gestes mal interprétés).

### Inclinaison → vitesse latérale

L'angle de la main est celui de la ligne poignet (point 0) → base du majeur (point 9) :

```
angle = −atan2(x9 − x0, y0 − y9)    (en degrés ; signe moins car l'image est en miroir)
```

Puis, avec une zone morte de 12° et la vitesse maximale à 40° :

```
si |angle| < 12°            v = 0
sinon                       v = signe(angle) × min(1, (|angle| − 12) / (40 − 12))
```

Exemple : main inclinée de 26° → v = (26 − 12) / 28 = 0,5, soit la moitié de la vitesse maximale
(0,75 m/s dans le simulateur). Ce cas est vérifié par un test automatique (`reconnaitre.test.ts`).

## 3. Temps de réponse geste → mouvement (le chiffre principal du projet)

### Bilan des retards dans le simulateur (estimation)

| Maillon | Retard estimé |
|---|---|
| Capture de l'image par la webcam (1 à 2 images) | 33-66 ms |
| Détection MediaPipe | 5-60 ms |
| Attente de l'image suivante pour commencer la confirmation | 0-33 ms |
| Confirmation du geste | 200 ms (80 ms pour le poing) |
| Simulation + affichage (écran à 60 Hz) | 17-35 ms |
| Début visible du mouvement : 10 % de la vitesse visée, t = −τ·ln(0,9) | ≈ 26 ms |
| **Total, geste ordinaire** | **≈ 0,28-0,42 s** |
| **Total, poing (atterrir)** | **≈ 0,16-0,30 s** |

Le plus gros retard est **voulu** : c'est la confirmation de 0,2 s, qui évite que le drone obéisse à une
image mal lue. Pour réduire le temps de réponse, on peut descendre à 0,15 s, mais le taux de gestes
mal interprétés risque de monter : c'est le compromis que les essais S1 et S3 doivent chiffrer.

Temps pour atteindre la vitesse demandée (réponse du premier ordre, τ = 0,25 s) :
63 % en 0,25 s, 95 % en 3τ = 0,75 s.

### Avec le vrai drone (estimation)

| Maillon supplémentaire | Retard estimé |
|---|---|
| Attente du prochain envoi (envoi toutes les 50 ms) | 0-50 ms |
| Navigateur → passerelle Python (WebSocket local) | < 5 ms |
| Wi-Fi UDP jusqu'au Tello | 5-30 ms |
| Réaction du drone (moteurs, inclinaison) | 100-300 ms |
| **Total geste → mouvement du vrai drone** | **≈ 0,4-0,8 s** |

**Objectifs retenus** (cahier des charges) : temps de réponse moyen < 0,5 s en simulation et
< 0,8 s avec le vrai drone ; poing → début de descente < 0,5 s.

### Comment le mesurer

On filme **en même temps** la main et l'écran (ou le drone) avec un téléphone au ralenti, puis on
compte les images entre le changement de geste et le début du mouvement :

| Mode du téléphone | Durée d'une image = résolution de la mesure |
|---|---|
| 30 images/s | 33 ms (trop grossier) |
| 120 images/s | 8,3 ms |
| 240 images/s | 4,2 ms (recommandé) |

```
temps de réponse = (nombre d'images entre geste et mouvement) / (images par seconde du téléphone)
```

On répète au moins 20 fois par geste et on note la moyenne, l'écart-type et le maximum (le maximum
compte pour la sécurité). En complément, la passerelle Python enregistrera l'heure de chaque
commande reçue (fichier CSV) : on sépare ainsi la part « vision » de la part « drone ».

## 4. Taux de gestes mal interprétés : combien d'essais faut-il ?

```
taux d'erreur estimé  p = erreurs / n
marge à 95 %          ± 1,96 × √( p (1 − p) / n )
```

Pour vérifier un taux d'environ 5 % avec une marge de ± 3 % :

```
n ≥ 1,96² × 0,05 × 0,95 / 0,03² ≈ 203 gestes par condition d'éclairage
```

**Protocole retenu** : 5 gestes × 50 essais = 250 gestes par condition (lumière du jour, néon,
contre-jour). Si aucune erreur n'est observée sur 250 essais, la « règle de trois » donne un taux
réel probablement inférieur à 3/250 ≈ 1,2 %.

On remplit un **tableau de confusion** (geste fait en ligne, geste reconnu en colonne) : il montre
quels gestes se confondent (par exemple « deux doigts » lu comme « index »).

## 5. Distances de sécurité

Pendant le temps de réponse L, le drone continue sur sa lancée ; puis sa vitesse décroît
exponentiellement (distance supplémentaire ≈ v × τ) :

```
distance d'arrêt ≈ v × L + v × τ
```

| Cas | v | L | τ | Distance d'arrêt (estimation) |
|---|---|---|---|---|
| Simulateur, pleine vitesse | 1,5 m/s | 0,3 s | 0,25 s | ≈ 0,83 m |
| Tello, commande `rc` limitée à 30 % (≈ 0,5 m/s, à mesurer) | 0,5 m/s | 0,6 s | ≈ 0,3 s | ≈ 0,45 m |
| Tello, commande `rc` à 60 % (hypothèse prudente : ≈ 1 m/s) | 1 m/s | 0,6 s | ≈ 0,3 s | ≈ 0,9 m |
| Tello, commande à 100 % (**interdit en salle**) | de ≈ 2 m/s à plusieurs m/s (le constructeur annonce jusqu'à 8 m/s en pointe) | 0,6 s | ≈ 0,3 s | ≥ 1,8 m, jusqu'à plus de 7 m |

**Attention :** la vitesse réelle du Tello pour une valeur `rc` donnée n'est pas connue (la ligne « 30 % ≈ 0,5 m/s »
est une hypothèse). Elle se **mesure** à l'essai D1 (mètre ruban et chronomètre : distance parcourue en 2 s à 30 %)
avant tout vol de geste ; si elle dépasse 0,5 m/s, réduire le pourcentage.

Conséquences pour les essais réels :
- vitesse limitée à **30 %** de la commande `rc` (réglage dans la passerelle) jusqu'à l'essai D5 ;
- opérateur et spectateurs à **au moins 2 m** de la zone de vol, derrière une ligne au sol ;
- zone de vol d'au moins **4 m × 4 m** au sol et 2,5 m de hauteur, murs à plus de 1 m de la trajectoire.

### Main perdue

Quand la main disparaît : au bout de 0,2 s le geste confirmé devient « aucun » → commande neutre
(le drone s'arrête et reste sur place) ; au bout de 0,8 s → atterrissage. À 0,5 m/s, la dérive avant
l'arrêt est d'environ 0,5 × (0,2 + 0,3) ≈ 0,25 m (estimation).

### Atterrissage

Durée d'un atterrissage simulé : altitude / 0,5 m/s, soit 2 s depuis 1 m et 5 s depuis le plafond (2,5 m).
Le Tello gère lui-même sa descente avec la commande `land`.

## 6. Champ de la caméra

Webcam typique de 70° de champ horizontal, main à 0,8 m :

```
largeur vue = 2 × 0,8 × tan(35°) ≈ 1,1 m
```

Une main d'adulte (≈ 0,19 m) occupe alors environ 1/6 de la largeur, soit ≈ 110 pixels sur 640 :
suffisant pour MediaPipe. Plus loin que ≈ 1,5 m, la main devient petite et les erreurs augmentent
(à vérifier pendant l'essai S1).

## 7. Énergie et autonomie

### Batterie du Tello (estimation)

```
énergie stockée  E = 3,8 V × 1,1 Ah ≈ 4,2 Wh
puissance moyenne en vol ≈ 4,2 Wh / (13/60 h) ≈ 19 W
```

Une séance d'essais typique de 2 h compte environ 20 à 30 min de vol réel, soit 2 à 3 batteries :
on prévoit **3 batteries** au total (celle du drone + 2 de rechange). Une recharge dure environ 1,5 h
(à vérifier avec le chargeur acheté).

### Coût de l'électricité

| Poste | Calcul | Coût estimé |
|---|---|---|
| Une recharge de batterie (rendement du chargeur ≈ 85 %) | 4,2 / 0,85 ≈ 4,9 Wh = 0,0049 kWh × 0,28 $ | ≈ 0,14 cent ≈ 0,24 FDJ |
| PC portable pendant une séance de 2 h (≈ 45 W) | 0,09 kWh × 0,28 $ | ≈ 2,5 cents ≈ 4,5 FDJ |
| 20 séances dans l'année | 20 × (0,09 kWh de PC + 3 × 0,0049 kWh de recharge ≈ 0,105 kWh) × 0,28 $ | ≈ 0,59 $ ≈ 104 FDJ |

Le coût d'utilisation est négligeable : le budget du projet est presque entièrement l'achat du matériel.

## 8. Énergie des hélices (ordre de grandeur, pour la sécurité)

Le Tello a 4 hélices d'environ 76 mm de diamètre (à vérifier sur la notice). Si une hélice tourne à environ
15 000 tr/min (**hypothèse illustrative**, valeur réelle non publiée par le constructeur à notre connaissance), la vitesse du bout de pale est

```
v = 2π × (n / 60) × r = 2π × (15 000 / 60) × 0,038 ≈ 60 m/s ≈ 215 km/h
```

Les hélices sont légères (quelques grammes), donc l'énergie est faible, mais cette vitesse suffit pour couper la
peau et blesser un œil. D'où les protège-hélices, les lunettes et la distance de 2 m (README, rubrique 13).
Le drone entier (≈ 80 g) à 1 m/s a une énergie cinétique ½ m v² = 0,5 × 0,08 × 1² = 0,04 J : un choc de la
coque est sans danger ; le danger vient des hélices et de la batterie.

## 9. Chaleur

- Le Tello est donné pour fonctionner entre 0 et 40 °C (à vérifier sur la notice) ; une batterie LiPo
  ne doit pas être chargée au-dessus d'environ 40-45 °C.
- À Djibouti, une salle non climatisée dépasse souvent 35 °C de mai à septembre : **charger et voler
  en salle climatisée**, laisser refroidir la batterie au moins 15 min après un vol avant de la recharger.
