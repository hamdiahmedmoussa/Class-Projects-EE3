# Le gant de commande

Le gant remplace les potentiomètres : la main robotique copie les mouvements des doigts de la
personne qui le porte. Il a son propre ESP32 et parle à la main **sans fil**, par ESP-NOW.

> **Statut :** conception et programmes écrits le 11/12/2026, **compilation vérifiée** (carte ESP32 4.0.0).
> Rien n'est encore acheté ni essayé sur le matériel.
> Toutes les valeurs ci-dessous sont des **estimations** tant que les essais G1 à G5 ne les ont pas confirmées.

## 1. Principe

```
 Gant                                              Main
 5 capteurs de flexion ──► ESP32 n° 2 ══(ESP-NOW, sans fil)══► ESP32 n° 1 ──► PCA9685 ──► 5 servos
   (un par doigt)          mesure, lisse,     50 paquets / s     touche g = mode gant
                           convertit en %
```

1. Un **capteur de flexion** est une bande souple dont la résistance **augmente quand on la plie**.
   Il est collé sur le dessus de chaque doigt du gant.
2. L'ESP32 du gant mesure les 5 capteurs 50 fois par seconde, lisse les mesures et les convertit
   en **pourcentage** : 0 % = doigt tendu, 100 % = doigt plié. C'est la même échelle que celle de la main.
3. Il envoie les 5 pourcentages dans un petit **paquet ESP-NOW** (9 octets).
4. L'ESP32 de la main reçoit le paquet et donne ces pourcentages comme cibles aux doigts. Le
   mouvement fluide et la calibration des servos de la main restent les mêmes qu'en mode manuel.

### Pourquoi ESP-NOW ?

| | ESP-NOW | Wi-Fi (box) | Bluetooth |
|---|---|---|---|
| Besoin d'une box ou d'un réseau | Non | Oui | Non |
| Délai | Quelques ms | Variable | Plus long |
| Appairage | Aucun (voir « groupe ») | Mot de passe | Appairage |
| Code | Court | Plus long | Plus long |

Le gant envoie à **l'adresse de diffusion** (« à tout le monde »). La main n'a donc pas besoin de
connaître l'adresse MAC du gant. Pour que deux binômes ne se mélangent pas dans la même salle,
chaque paquet porte un **numéro de groupe** (`GROUPE` en haut des deux programmes) : la main ignore
les paquets d'un autre groupe.

> **Ce gant sert aussi au robot [P-00](../../P-00-robot-hydrogene/README.md) :** avec un module radio UWB en plus, un geste fait venir le robot (`firmware/gant_robot/` de P-00).
> Si l'on change `PaquetGant` ici, le changer aussi là-bas.

## 2. Matériel

| Pièce | Qté | Remarque |
|---|---|---|
| ESP32 (même modèle que la main) | 1 | Le 2ᵉ ESP32 |
| Capteur de flexion **4,5"** (≈ 11 cm) | 4 | Index, majeur, annulaire, auriculaire |
| Capteur de flexion **2,2"** (≈ 5,6 cm) | 1 | Pouce (plus court) |
| Résistance **15 kΩ** | 4 | Ponts diviseurs des capteurs 4,5" |
| Résistance **47 kΩ** | 1 | Pont diviseur du capteur 2,2" |
| Gant de travail fin en tissu | 1 | Pas en caoutchouc : on doit pouvoir coudre dessus |
| Fil à coudre, fils souples, gaine thermo | — | Fixation et câblage |
| Petite plaque à trous (perfboard) | 1 | Pour souder les résistances, sur le poignet |
| Batterie externe USB (powerbank) | 1 | Alimente l'ESP32 du gant par son port USB |
| Bracelet ou velcro | 1 | Tient l'ESP32 et la batterie sur l'avant-bras |

Les capteurs de flexion coûtent cher (plus que les servos par unité) et se cassent si on les plie
au niveau des pattes. **Commander 1 capteur de rechange.**

## 3. Câblage

Chaque capteur forme un **pont diviseur** avec une résistance fixe :

```
 3V3 ───[ capteur de flexion ]───┬───[ résistance fixe ]─── GND
                                  │
                              broche ADC
```

| Doigt | Capteur | Résistance fixe | Broche ESP32 du gant |
|---|---|---|---|
| 0 Pouce | 2,2" | 47 kΩ | D32 |
| 1 Index | 4,5" | 15 kΩ | D33 |
| 2 Majeur | 4,5" | 15 kΩ | D34 |
| 3 Annulaire | 4,5" | 15 kΩ | D35 |
| 4 Auriculaire | 4,5" | 15 kΩ | VP (GPIO36) |

- Mêmes broches que les potentiomètres de la main : toutes sur l'**ADC1** (l'ADC2 ne marche pas quand
  le Wi-Fi, donc ESP-NOW, est actif).
- Alimenter les capteurs en **3V3**, jamais en 5 V (l'ADC accepte 3,3 V au maximum).
- Le **bouton BOOT** (GPIO0) et la **LED bleue** (GPIO2) de la carte sont utilisés : rien à câbler.

### Choix de la résistance fixe (estimation)

La tension mesurée varie le plus quand la résistance fixe vaut à peu près
**R = √(R tendu × R plié)**.

| Capteur | R tendu (fiche) | R plié (≈ 90°) | R conseillée | Calcul |
|---|---|---|---|---|
| 4,5" | ≈ 10 kΩ | ≈ 20 kΩ | **15 kΩ** | √(10 × 20) ≈ 14 kΩ |
| 2,2" | ≈ 25 kΩ | ≈ 70 kΩ | **47 kΩ** | √(25 × 70) ≈ 42 kΩ |

Tension sur la broche : **U = 3,3 × R / (R + R capteur)**. Pour un capteur 4,5" avec 15 kΩ :

- doigt tendu : 3,3 × 15 / (15 + 10) ≈ **1,98 V**
- doigt plié : 3,3 × 15 / (15 + 20) ≈ **1,41 V**
- écart ≈ 0,57 V, soit environ **700 points** sur les 4096 de l'ADC.

Un écart de 700 points donne une résolution bien plus fine que 1 % ; ce qui limite, c'est le bruit
de l'ADC (quelques dizaines de points), d'où la moyenne de 4 lectures et le lissage. Les valeurs des
capteurs varient d'un exemplaire à l'autre (± 30 % selon les fiches) : **la calibration corrige ça**,
la valeur exacte de la résistance n'est pas critique.

Courant dans un pont : 3,3 V / 25 kΩ ≈ 0,13 mA, négligeable.

## 4. Fabrication du gant

1. **Tester chaque capteur avant de le coudre** : multimètre en ohmmètre, mesurer tendu puis plié.
   Noter les valeurs dans `essais.md` (G1).
2. Placer chaque capteur sur le **dessus** du doigt, le côté imprimé vers l'extérieur, les pattes
   du côté de la paume de la main (au niveau des jointures), là où le gant plie le moins.
3. Le coudre dans une petite **poche en tissu** ou avec quelques points **de part et d'autre**, sans
   percer le capteur. Le capteur doit pouvoir **glisser** dans la longueur : quand on plie le doigt,
   le dessus du gant s'allonge.
4. **Renforcer les pattes** : gaine thermorétractable + un point de colle chaude. C'est l'endroit où
   les capteurs cassent.
5. Souder les fils souples aux pattes (ou utiliser des connecteurs Dupont femelles + gaine) et les
   amener vers le poignet.
6. Souder les 5 résistances sur la plaque à trous, au poignet, avec l'ESP32.
7. Fixer l'ESP32 et la batterie sur l'avant-bras (bracelet, velcro). Laisser des fils assez longs
   pour que la main bouge librement.

**Climat de Djibouti :** la sueur et la chaleur abîment les soudures et la colle. Gant en tissu
respirant, soudures protégées par de la gaine, et ranger le gant au sec.

## 5. Programmes

| Fichier | Carte | Rôle |
|---|---|---|
| [`firmware/gant_esp_now/`](../firmware/gant_esp_now/gant_esp_now.ino) | ESP32 du gant | Mesure, calibration, envoi ESP-NOW |
| [`firmware/main_robotique_pca9685/`](../firmware/main_robotique_pca9685/main_robotique_pca9685.ino) | ESP32 de la main | Touche **`g`** = mode gant (réception ESP-NOW) |

Aucune bibliothèque à installer en plus : `WiFi`, `esp_now` et `Preferences` sont fournies avec la
carte ESP32. Les deux programmes compilent sans erreur avec la **carte ESP32 4.0.0** (gestionnaire
de cartes de l'IDE Arduino). La fonction de réception ESP-NOW a changé de forme à la version 3 : le
programme de la main contient aussi l'ancienne forme pour la version 2, mais elle n'a pas été compilée.

**Le numéro `GROUPE` doit être le même dans les deux programmes.** La structure `PaquetGant` aussi :
si on la modifie d'un côté, la modifier de l'autre.

### Calibration du gant

Les capteurs ne donnent pas tous la même valeur, et ça change selon la main de la personne. On calibre
donc **à chaque fois qu'on met le gant** (la dernière calibration reste en mémoire) :

1. Mettre le gant, **main ouverte**.
2. Appuyer sur le bouton **BOOT** de l'ESP32 du gant (ou taper `c` dans le moniteur série).
3. La LED clignote vite pendant **5 secondes** : ouvrir et fermer la main **plusieurs fois**, à fond.
4. Le gant retient pour chaque doigt la valeur « ouverte » et la valeur « fermée ».
   Si un capteur a trop peu bougé, il le signale et **n'enregistre pas** : vérifier le câblage et recommencer.

Tant que le gant n'est pas calibré, il **n'envoie rien** : la main ne bouge pas. LED allumée fixe =
le gant envoie.

### Commandes

| Où | Touche | Action |
|---|---|---|
| Gant | `c` (ou bouton BOOT) | Calibration |
| Gant | `i` | Calibration, numéro de groupe, adresse MAC |
| Gant | `s` | Afficher / cacher les mesures en % (5 fois par seconde) |
| Main | `g` | Mode gant |
| Main | `i` | Calibration des servos + paquets du gant reçus et perdus |
| Main | `x` | Relâcher tous les servos (toujours disponible) |

### Sécurité : si le gant se tait

Si la main ne reçoit plus rien pendant **300 ms** (batterie vide, gant trop loin), elle **garde sa
position** et l'écrit dans le moniteur série. Elle ne s'ouvre pas toute seule, pour ne pas lâcher un
objet. Pour tout arrêter : `x` ou l'interrupteur d'arrêt d'urgence. Dès que les paquets reviennent,
la main suit de nouveau le gant.

## 6. Estimations

| Grandeur | Estimation | Détail |
|---|---|---|
| Délai gant → consigne de la main | 20 à 40 ms | Un envoi toutes les 20 ms + une lecture toutes les 20 ms côté main |
| Temps pour que le doigt suive | Jusqu'à 1 s pour 0 → 100 % | Limité par la `vitesse` de la main (2 %/pas). Monter la vitesse avec `+` en mode gant si la main paraît « en retard ». |
| Portée | Au moins toute une salle | ESP-NOW en intérieur : plusieurs dizaines de mètres |
| Consommation du gant | ≈ 100 à 150 mA | ESP32 avec la radio active |
| Autonomie avec une batterie de 5000 mAh | ≈ 25 à 35 h | En pratique moins : certaines batteries s'éteignent quand le courant est faible |

## 7. Simulation sur Wokwi

Wokwi ne simule qu'**une seule carte** par projet : la liaison ESP-NOW entre deux ESP32 ne peut se
tester que sur le vrai matériel. On peut quand même vérifier le programme du gant seul, avec
5 potentiomètres à glissière à la place des capteurs. Le schéma est prêt :
[`firmware/gant_esp_now/diagram.json`](../firmware/gant_esp_now/diagram.json).

1. Sur wokwi.com, créer un nouveau projet ESP32.
2. Coller `gant_esp_now.ino` dans `sketch.ino` et `diagram.json` dans l'onglet du même nom.
3. Lancer la simulation, taper `c`, puis faire aller les glissières d'un bout à l'autre **jusqu'au
   message de fin de calibration**. La simulation est lente : les 5 s durent plusieurs minutes.
4. Taper `s` pour afficher les mesures en %.

**Résultat du 11/12/2026 (essai G0) : réussi** (détail dans [`essais.md`](essais.md)).

## 8. Essais

| N° | Essai | Résultat attendu | Statut |
|---|---|---|---|
| G0 | Gant seul sur Wokwi, potentiomètres à la place des capteurs | Calibration et mesures en % correctes | **Fait** |
| G1 | Chaque capteur à l'ohmmètre, tendu et plié | Résistance qui augmente en pliant, valeurs notées | À faire |
| G2 | Gant seul, touche `s` après calibration | 0 % main ouverte, ≈ 100 % poing, pas de saut | À faire |
| G3 | Liaison : 5 min de fonctionnement, touche `i` côté main | Moins de 1 % de paquets perdus ; tester aussi à 5 m et 10 m | À faire |
| G4 | Gant + main, **servos sans fil attaché** | Chaque servo suit le bon doigt, dans le bon sens | À faire |
| G5 | Gant + main complète : gestes, prise d'un objet | Mouvement fluide, pas de tremblement au repos ; délai ressenti noté | À faire |
| G6 | Couper le gant pendant un mouvement | La main garde sa position, message « Gant perdu » | À faire |

Les résultats vont dans [`essais.md`](essais.md).
