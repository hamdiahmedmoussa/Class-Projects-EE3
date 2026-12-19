# Calculs du robot autonome à hydrogène vert (P-00)

Tous les chiffres de ce fichier sont des **estimations** de conception. Les hypothèses sont écrites
pour pouvoir les corriger quand les essais (voir [`essais.md`](essais.md)) donneront les vraies valeurs.
Quand une valeur mesurée remplace une estimation, l'écrire à côté avec le numéro de l'essai.

## 0. Constantes et conventions

| Grandeur | Valeur | Remarque |
|---|---|---|
| Constante de Faraday F | 96 485 C/mol | Charge d'une mole d'électrons |
| Volume molaire normal | 22,414 L/mol | À 0 °C et 1,013 bar. « NL » = litre normal |
| Masse molaire de H₂ | 2,016 g/mol | 1 NL de H₂ ≈ 0,0899 g |
| PCI de H₂ (pouvoir calorifique inférieur) | 241,8 kJ/mol = 33,3 kWh/kg ≈ **3,00 Wh/NL** | Eau produite sous forme de vapeur |
| PCS de H₂ (pouvoir calorifique supérieur) | 285,8 kJ/mol = 39,4 kWh/kg ≈ **3,54 Wh/NL** | Eau produite liquide |
| Tension réversible d'une cellule | 1,23 V | Minimum théorique de l'électrolyse |
| Tension thermoneutre | 1,48 V | Au-dessus, l'électrolyseur chauffe |
| Prix de l'électricité (Djibouti, 2022) | ≈ 0,28 $/kWh ≈ **50 FDJ/kWh** | Africa Energy Portal ; 1 USD ≈ 177,7 FDJ |

**Convention :** tous les rendements « hydrogène » de ce dossier sont donnés **sur le PCI**
(c'est l'usage pour les piles à combustible). Il faut toujours écrire lequel on utilise.

## 1. Électrolyseur (station)

### 1.1 Loi de Faraday

Dans une cellule, il faut 2 électrons pour produire une molécule de H₂ :

```
n(H₂) [mol/s] = N_cellules × I / (2 × F)
```

Avec un rendement de Faraday proche de 100 % (PEM), le débit ne dépend que du courant.
La tension, elle, fixe l'énergie dépensée.

### 1.2 Énergie par litre de H₂

Hypothèse : tension de fonctionnement **1,9 V par cellule** (valeur courante pour un petit
électrolyseur PEM à courant nominal ; à remplacer par la courbe U-I mesurée, essai H1/H2).

```
E par mole = 2 × F × U_cellule = 2 × 96 485 × 1,9 = 366,6 kJ/mol = 101,8 Wh/mol
E par NL   = 101,8 / 22,414 ≈ 4,54 Wh/NL   (pile d'électrolyse seule)
```

| Grandeur | Calcul | Estimation |
|---|---|---|
| Énergie de la pile d'électrolyse | 2F × 1,9 V | ≈ 4,5 Wh/NL |
| Énergie du système (pompe, sécheur, convertisseur, pertes) | +20 % environ | ≈ **5,5 Wh/NL** |
| Rendement de la pile d'électrolyse (PCI) | 3,00 / 4,54 | ≈ 66 % |
| Rendement du système (PCI) | 3,00 / 5,5 | ≈ **55 %** |
| Débit pour 100 W électriques dans la pile | 100 / 366 600 × 3600 × 22,414 | ≈ **22 NL/h** |

### 1.3 Besoin journalier

Objectif : remplir chaque jour **4 cartouches de 20 NL = 80 NL** (une journée de mission, voir § 5).
On vise **100 NL/jour** de capacité pour avoir une marge.

| Grandeur | Calcul | Estimation |
|---|---|---|
| Temps d'électrolyse pour 80 NL avec 100 W dans la pile d'électrolyse (≈ 120 W système) | 80 / 22 | ≈ 3,6 h |
| Électricité pour 80 NL | 80 × 5,5 | ≈ **440 Wh** |
| Électricité pour 100 NL | 100 × 5,5 | ≈ 550 Wh |

### 1.4 Eau consommée

2 H₂O → 2 H₂ + O₂ : 1 mole de H₂ demande 1 mole d'eau (18 g).

```
80 NL de H₂ = 80 / 22,414 = 3,57 mol  →  3,57 × 18 g ≈ 64 g d'eau  (≈ 0,065 L par jour)
```

La quantité est faible, mais l'eau doit être **déminéralisée** (conductivité très basse, valeur exigée
par le fabricant de l'électrolyseur ; souvent de l'ordre de quelques µS/cm au maximum). L'eau du robinet
de Djibouti, salée, détruirait la membrane. Lien possible avec le projet U-01 (eau distillée par le soleil),
avec une finition sur résine échangeuse d'ions.

## 2. Station : solaire, vent, batterie

### 2.1 Bilan journalier de la station

| Poste | Calcul | Estimation |
|---|---|---|
| Électrolyse (80 NL) | § 1.3 | 440 Wh |
| Pertes batterie + régulateur (η ≈ 0,9 × 0,95) | 440 / 0,855 | ≈ 515 Wh |
| Électronique de la station (ESP32, capteurs) 1 W × 24 h | | ≈ 25 Wh |
| Pompe de refroidissement pendant la charge des cartouches 10 W × 4 h | | ≈ 40 Wh |
| **Total à produire** | | ≈ **580 Wh/jour** |

### 2.2 Panneaux solaires

Hypothèses : ensoleillement à Djibouti ≈ **5,5 kWh/m²/jour** en moyenne (ordre de grandeur des cartes
d'ensoleillement, par exemple le Global Solar Atlas ; à vérifier pour le site exact) ; ratio de
performance **PR ≈ 0,75** (chaleur : un panneau perd ≈ 0,35 à 0,45 % par °C au-dessus de 25 °C, et
ses cellules montent souvent à 60-65 °C ; poussière ; câbles).

```
Puissance crête nécessaire = 580 Wh / (5,5 h × 0,75) ≈ 140 Wc
```

**Choix : 2 panneaux de 100 Wc = 200 Wc**, soit ≈ 40 % de marge (poussière entre deux nettoyages,
jours voilés, électrolyseur à rendement plus faible que prévu).
Production attendue : 200 × 5,5 × 0,75 ≈ **825 Wh/jour** (à vérifier par l'essai ST1).

Inclinaison : Djibouti est vers 11,6° de latitude nord → panneaux inclinés **≈ 12 à 15° vers le sud**.
Une pente un peu plus forte aide la pluie et le nettoyage à enlever la poussière.

### 2.3 Éolienne de démonstration

Une petite éolienne « 12 V / 300-400 W » produit beaucoup moins que sa puissance nominale en ville :
la puissance du vent est

```
P = ½ × ρ × S × v³ × Cp
```

avec ρ ≈ 1,15 kg/m³ (air chaud), S la surface balayée, v la vitesse du vent, Cp ≈ 0,25 à 0,35 pour une
petite éolienne. Exemple : rotor de 1,2 m de diamètre (S = 1,13 m²), vent de 5 m/s, Cp = 0,3 :

```
P = 0,5 × 1,15 × 1,13 × 125 × 0,3 ≈ 24 W
```

À 5 m/s, on attend donc **quelques dizaines de watts**, pas 400 W. L'éolienne sert à démontrer la
complémentarité soleil / vent (le vent souffle aussi la nuit) et à mesurer ; elle n'est **pas comptée**
dans le dimensionnement. Le vent réel du site est inconnu : **à mesurer** (anémomètre, essai ST2).

### 2.4 Batterie de la station

Hypothèse : on veut tenir **1 journée sans soleil** (580 Wh) en ne descendant pas sous 20 % de charge.

```
Capacité = 580 Wh / 0,8 ≈ 725 Wh  →  à 12,8 V : ≈ 57 Ah
```

**Choix : LiFePO₄ 12,8 V 100 Ah (1,28 kWh)**. La marge permet de faire tourner l'électrolyseur en fin de
journée et de garder la batterie entre 20 et 90 % de charge, ce qui la ménage dans la chaleur.

## 3. Cartouches d'hydrures métalliques

### 3.1 Contenu d'une cartouche de 20 NL

| Grandeur | Calcul | Estimation |
|---|---|---|
| Quantité de H₂ | 20 / 22,414 | 0,89 mol |
| Masse de H₂ | 0,89 × 2,016 | ≈ **1,8 g** |
| Énergie chimique (PCI) | 1,8 g × 33,3 Wh/g | ≈ 60 Wh |
| Énergie électrique utile sur le bus du robot | voir § 4 | ≈ **25 Wh** |

Pour vérifier le remplissage on **pèse la cartouche** avant et après (balance au 0,01 g) : 1,8 g de H₂
se voient bien. C'est la mesure la plus simple et la plus honnête de la quantité stockée.

### 3.2 Pression selon la température (loi de Van 't Hoff)

Dans un hydrure, la pression d'équilibre (« plateau ») dépend surtout de la température :

```
ln(P / 1 bar) = − ΔH / (R × T) + ΔS / R
```

Valeurs typiques d'un alliage courant de type LaNi₅ (littérature) : ΔH ≈ 30,8 kJ/mol H₂,
ΔS ≈ 108 J/(mol·K). **L'alliage réel de nos cartouches est inconnu : prendre les valeurs du fabricant.**

| Température | Pression de plateau estimée (LaNi₅) |
|---|---|
| 25 °C | ≈ 1,8 bar |
| 35 °C | ≈ 2,6 bar |
| 50 °C | ≈ 4,6 bar |
| 70 °C (cartouche laissée au soleil dans un coffre fermé) | ≈ 9 bar |

Conséquences pour Djibouti :
- **La chaleur aide à vider la cartouche** (la désorption absorbe de la chaleur, voir § 3.3) : c'est
  un avantage du climat.
- **La chaleur gêne le remplissage** : il faut une pression d'alimentation nettement au-dessus du plateau
  et refroidir la cartouche (bain d'eau). C'est pourquoi l'électrolyseur doit fournir l'hydrogène
  **sous pression** (critère de choix éliminatoire, voir `materiel.md`).
- **Ne jamais laisser une cartouche au soleil** : la pression monte. Ne jamais dépasser la température
  et la pression maximales du fabricant.

### 3.3 Chaleur à fournir et à évacuer

| Situation | Calcul | Estimation |
|---|---|---|
| Vidage pendant la mission (0,88 mol/h, § 4.2) | 0,88 × 30,8 kJ / 3600 s | ≈ **7,5 W** de chaleur à apporter |
| Chaleur rejetée par la pile à combustible (§ 4.2) | | ≈ 26 W |
| Remplissage de 4 cartouches en 3,6 h (3,57 mol) | 3,57 × 30,8 kJ / (3,6 × 3600 s) | ≈ **8,5 W** de chaleur à évacuer |

La pile rejette plus de chaleur qu'il n'en faut aux cartouches : **diriger l'air chaud de la pile vers
les cartouches** suffit à les maintenir à bonne température (sans les dépasser 50 °C : à surveiller par
une sonde de température).

## 4. Pile à combustible (robot)

### 4.1 Débit d'hydrogène

```
n(H₂) [mol/s] = N_cellules × I / (2 × F)       P = N_cellules × U_cellule × I
⇒ n(H₂) = P / (2 × F × U_cellule)
```

Hypothèses : tension de cellule **0,65 V** en charge (une pile PEM fonctionne entre ≈ 0,6 et 0,8 V par
cellule selon la charge) ; **10 % d'hydrogène perdu** par les purges ; convertisseur DC-DC à 90 %.

### 4.2 Pour une consommation moyenne du robot de 25 W (§ 5)

| Grandeur | Calcul | Estimation |
|---|---|---|
| Puissance demandée à la pile | 25 / 0,9 | ≈ 27,8 W |
| Débit de H₂ (avec purges) | 27,8 / (2 × 96 485 × 0,65) × 3600 × 1,1 | ≈ 0,88 mol/h |
| En litres normaux | 0,88 × 22,414 | ≈ **20 NL/h** |
| En masse | 0,88 × 2,016 | ≈ 1,8 g/h |
| Rendement de la pile (PCI, sans purges) | 0,65 / 1,25 | ≈ 52 % |
| Rendement pile + purges + DC-DC | 0,52 / 1,1 × 0,9 | ≈ **43 %** |
| Chaleur rejetée par la pile | 27,8 × (1,25 / 0,65 − 1) | ≈ 26 W |

(1,25 V est la tension qui correspond au PCI : 241,8 kJ/mol / 2F.)

### 4.3 Choix de la puissance de la pile

Consommation moyenne ≈ 25 W, pointes de traction et des bras prises par la batterie tampon et les
supercondensateurs. Une pile d'environ **100 W** travaille à ≈ 30 % de sa puissance : tension de cellule
plus haute (meilleur rendement) et marge contre la baisse de performance dans l'air chaud et sec
(une pile refroidie par air sèche sa membrane au-dessus de 35-40 °C : **à vérifier sur la fiche** et à
mesurer, essai H4). Une pile de 30 W serait au maximum en permanence : écartée pour le robot, mais
un petit kit pédagogique sert à apprendre en année 1.

## 5. Bilan de puissance du robot

Hypothèses : masse totale **m ≈ 20 kg** ; vitesse 0,5 m/s ; le robot roule la moitié du temps de
mission ; bus principal 12,8 V (LiFePO₄ 4S).

| Consommateur | Puissance moyenne estimée | Pointe estimée |
|---|---|---|
| Ordinateur embarqué Raspberry Pi 5 + caméra | 6 W | 12 W |
| LiDAR 2D | 1,5 W | 2 W |
| 4 ESP32 + capteurs (IMU, distance, INA226) | 1,5 W | 3 W |
| Traction (§ 6), moyenne sur la mission (6 W en roulant sur le plat × la moitié du temps ≈ 3 W, doublé pour couvrir démarrages, virages et pentes) | 6 W | 50 W (démarrage, pente) |
| Deux bras (maintien + mouvements) | 5 W | 150 W (< 1 s, § 8) |
| Auxiliaires de la pile (ventilateur, vanne de purge) | 2 W | 5 W |
| Pertes des convertisseurs (≈ 10 %) | 2,5 W | |
| **Total** | **≈ 25 W** | ≈ 200 W (rare, court) |

### 5.1 Autonomie

| Configuration | Calcul | Estimation |
|---|---|---|
| 1 cartouche de 20 NL | 20 NL / 20 NL/h | ≈ 1 h |
| **4 cartouches de 20 NL à bord** | 80 / 20 | ≈ **4 h** |
| Batterie tampon seule (LiFePO₄ 12,8 V 10 Ah, 80 % utilisable) | 102 Wh / 25 W | ≈ 4 h |

Le cahier des charges demande **≥ 2 h sur hydrogène** : la marge de ×2 couvre les incertitudes
(cartouches moins pleines, rendement plus faible, chaleur).

### 5.2 Énergie par mètre parcouru

Le robot roule la moitié du temps à 0,5 m/s : sa vitesse moyenne sur la mission est donc ≈ 0,25 m/s.

```
e = P / v_moyenne = 25 W / 0,25 m/s = 100 J/m ≈ 0,028 Wh/m  (soit ≈ 28 Wh/km)
(en roulant sans arrêt à 0,5 m/s : 25 / 0,5 = 50 J/m ≈ 14 Wh/km)
```

C'est une estimation globale (tout le robot, y compris l'ordinateur et les bras) ; l'essai R1 mesurera l'énergie de traction seule en Wh/m,
qui servira au calcul du retour (§ 10).

## 6. Traction

Hypothèses : 2 roues motrices de 150 mm de diamètre (r = 0,075 m) + 2 roues folles ; coefficient de
roulement Crr ≈ 0,03 (sol dur, roues en caoutchouc) ; rendement moteur + réducteur ≈ 50 % ; pente maximale
5° ; accélération 0,5 m/s².

```
F = m × g × (Crr × cos θ + sin θ) + m × a
```

| Cas | Calcul | Force | Puissance mécanique à 0,5 m/s | Puissance électrique (η 50 %) |
|---|---|---|---|---|
| Sol plat, vitesse constante | 20 × 9,81 × 0,03 | ≈ 5,9 N | ≈ 2,9 W | ≈ **6 W** |
| Pente de 5° | 20 × 9,81 × (0,03 + 0,087) | ≈ 23 N | ≈ 11,5 W | ≈ 23 W |
| Pente de 5° + accélération 0,5 m/s² | 23 + 20 × 0,5 | ≈ 33 N | ≈ 16,5 W | ≈ 33 W |

### 6.1 Couple et vitesse de chaque moteur

| Grandeur | Calcul | Estimation |
|---|---|---|
| Couple par moteur (cas le plus dur, 2 moteurs) | 33 / 2 × 0,075 | ≈ 1,2 N·m |
| Avec un coefficient de sécurité de 1,5 | | **≥ 1,8 N·m** en continu |
| Vitesse de roue pour 0,5 m/s | 0,5 / (π × 0,15) × 60 | ≈ 64 tr/min |
| Vitesse de sortie choisie (marge) | | ≈ 100 tr/min |

→ Motoréducteur 12 V à codeur, ≈ 100 tr/min, couple nominal ≥ 1,8 N·m (vérifier le couple **nominal**,
pas le couple de blocage).

## 7. Stabilité de la base

### 7.1 Basculement sur le côté

Avec une voie (écart entre roues) b = 0,45 m et un centre de gravité à h = 0,35 m de hauteur :

```
Angle de basculement = arctan((b / 2) / h) = arctan(0,225 / 0,35) ≈ 33°
```

C'est bien au-dessus des pentes rencontrées (< 10°), mais **h monte quand les bras se lèvent** : placer
la pile, les cartouches et les batteries **le plus bas possible**.

### 7.2 Basculement vers l'avant, bras tendus avec un objet

Hypothèses : robot de 18,5 kg (sans les avant-bras) dont le centre de gravité est à 0,20 m en arrière
de l'axe des roues avant ; avant-bras + mains (1,5 kg) à 0,35 m devant ; objet de 0,5 kg à 0,50 m devant ;
freinage à 1 m/s².

| Moment (autour de l'appui avant) | Calcul | Valeur |
|---|---|---|
| Moment qui retient (poids du robot) | 18,5 × 0,20 | 3,70 kg·m |
| Moment qui fait basculer : bras | 1,5 × 0,35 | 0,53 kg·m |
| Moment qui fait basculer : objet | 0,5 × 0,50 | 0,25 kg·m |
| Moment qui fait basculer : freinage (m × a × h / g) | 20 × 1 × 0,35 / 9,81 | 0,71 kg·m |
| **Coefficient de stabilité** | 3,70 / (0,53 + 0,25 + 0,71) | ≈ **2,5** |

Critère retenu : **coefficient ≥ 2**. À recalculer avec les vraies masses et positions (pesée de chaque
sous-ensemble), puis à vérifier par l'essai R2 (plan incliné).

## 8. Supercondensateurs des bras

Hypothèses : chaque bras a son rail **6 V**, alimenté par un abaisseur 12 → 6 V **limité à 10 A** ;
pointe de 25 A pendant 1 s (plusieurs servos qui démarrent ensemble ou forcent) ; le rail ne doit pas
descendre sous **5,0 V** (en dessous, les servos ralentissent et l'électronique peut redémarrer).

Énergie à fournir par les supercondensateurs :

```
E = (25 − 10) A × 6 V × 1 s = 90 J
```

Énergie disponible entre deux tensions :

```
E = ½ × C × (V1² − V2²)   ⇒   V2 = √(V1² − 2E / C)
```

| Banc (3 cellules 2,7 V en série, tension max 8,1 V) | C équivalente | V2 après 90 J | Chute due à l'ESR (15 A) | Tension mini |
|---|---|---|---|---|
| 3 × 100 F (ESR ≈ 15 mΩ par cellule) | 33 F | 5,53 V | ≈ 0,7 V | ≈ 4,9 V → **insuffisant** |
| **3 × 350 F** (ESR ≈ 3 mΩ par cellule) | 117 F | 5,87 V | ≈ 0,15 V | ≈ **5,7 V → retenu** |

À 6 V, chaque cellule ne voit que 2,0 V (sous ses 2,7 V) : c'est bon pour sa durée de vie dans la chaleur
(la durée de vie d'un supercondensateur diminue fortement avec la tension et la température).
Ajouter une carte d'équilibrage. L'abaisseur limité en courant sert aussi de **précharge** : pas d'appel
de courant énorme quand on branche un banc vide.

## 9. Freinage récupératif

L'énergie cinétique du robot est petite :

```
E = ½ × m × v² = 0,5 × 20 × 0,5² = 2,5 J   par freinage à 0,5 m/s
```

En descente, c'est plus intéressant : E = m × g × h = 20 × 9,81 × 1 m ≈ **196 J** par mètre de dénivelé
(au mieux ≈ 50 % récupérés à cause des pertes des moteurs et du variateur).

Conclusion honnête : sur sol plat, le freinage récupératif rapportera **moins de 1 %** de l'énergie de
mission. On le mesure quand même (c'est une exigence du dossier) avec un INA226 **bidirectionnel** sur
l'alimentation des variateurs (essai R3), et on compare au calcul.

Point de sécurité : l'énergie récupérée remonte sur le bus 12,8 V. Si la batterie est pleine, son BMS
peut refuser la charge et la tension du bus monte → **hacheur de freinage** (MOSFET + résistance de
puissance) qui s'enclenche au-dessus de 14,8 V, et batterie maintenue sous ≈ 90 % de charge par la pile.

## 10. Décision de retour à la station

Le robot connaît en permanence :
- l'énergie restante `E_rest` = hydrogène restant (compté par la loi de Faraday sur le courant de la pile,
  car la pression d'un hydrure reste presque constante pendant le vidage et **n'indique pas** le niveau)
  + énergie de la batterie tampon (comptage des Ah) ;
- la distance du chemin de retour `d` (donnée par la carte de navigation).

```
E_retour = d × e_m × k_marge + P_fixe × t_retour + E_réserve
Retour si   E_rest ≤ E_retour
```

| Terme | Signification | Valeur proposée |
|---|---|---|
| e_m | Énergie de traction par mètre, mesurée (essai R1) | ≈ 0,003 à 0,01 Wh/m (estimation) |
| k_marge | Marge pour les détours et obstacles | 1,5 |
| P_fixe | Consommation qui ne dépend pas du déplacement (ordinateur, capteurs…) | ≈ 13 W |
| t_retour | d / v_moyenne | |
| E_réserve | Énergie qui doit rester à l'arrivée | 20 % de la batterie tampon (≈ 20 Wh) |

Exemple : station à 200 m, v = 0,4 m/s en moyenne → t_retour = 500 s.
E_retour = 200 × 0,01 × 1,5 + 13 × 500 / 3600 + 20 ≈ 3 + 1,8 + 20 ≈ **25 Wh**.
On voit que **la réserve domine** : sur un petit site, le vrai risque n'est pas l'énergie du trajet mais
un blocage (obstacle, accostage raté). D'où une réserve fixe et un nombre limité de tentatives d'accostage.

## 11. Rendement de toute la chaîne

| Étape | Rendement estimé | Cumul |
|---|---|---|
| Panneau → batterie de la station (régulateur MPPT + charge/décharge) | ≈ 0,85 | 0,85 |
| Électricité → hydrogène (électrolyseur système, PCI) | ≈ 0,55 | 0,47 |
| Remplissage et stockage (pertes, purges de la ligne) | ≈ 0,95 | 0,44 |
| Hydrogène → électricité sur le bus du robot (pile + purges + DC-DC) | ≈ 0,43 | **≈ 0,19** |

Sans compter le panneau, électricité de la batterie de la station → bus du robot :
0,55 × 0,95 × 0,43 ≈ **22 %**. Une batterie seule ferait ≈ 85-90 %.

À dire clairement dans le rapport : **l'hydrogène ne gagne pas sur le rendement.** Son intérêt est
ailleurs : stocker longtemps sans perte, recharger en quelques minutes (échange de cartouche), bien
supporter la chaleur, séparer la puissance (pile) de l'énergie (nombre de cartouches). C'est
exactement ce que le projet doit **mesurer** (essai H5).

## 12. Coût de l'énergie (en FDJ)

| Grandeur | Calcul | Estimation |
|---|---|---|
| Électricité pour remplir 4 cartouches (80 NL) | § 1.3 | 0,44 kWh |
| Si elle venait du réseau | 0,44 × 50 FDJ/kWh | ≈ **22 FDJ** par plein |
| Même énergie utile (≈ 100 Wh) stockée en batterie depuis le réseau | 0,1 / 0,88 × 50 | ≈ 6 FDJ |
| Avec la station solaire | coût de l'énergie ≈ 0 ; coût réel = amortissement du matériel | voir README § 14 |

## 13. Sécurité : quantité d'hydrogène et volume de la salle

Limite inférieure d'inflammabilité (LII) de H₂ dans l'air : **4 % en volume**. Règle de conception
proposée : si **tout** l'hydrogène présent s'échappait et se mélangeait dans la salle, on doit rester
sous **10 % de la LII, soit 0,4 %**.

```
Quantité maximale [NL] = Volume de la salle [m³] × 1000 × 0,004
```

| Volume de la salle | Quantité maximale de H₂ présente |
|---|---|
| 30 m³ | 120 NL |
| 50 m³ | 200 NL |
| 100 m³ | 400 NL |

Avec 4 cartouches à bord + 2 à la station (6 × 20 = 120 NL), il faut **au moins 30 m³** et une
ventilation. Attention : l'hydrogène monte et s'accumule **sous le plafond** avant de se mélanger ;
la règle ne remplace pas la ventilation haute, le détecteur et les essais en extérieur ou sous abri ouvert.

## 14. Câbles et fusibles (station et robot)

Densité de courant retenue pour des câbles courts : ≈ 4 à 5 A/mm² (câble souple, chaleur ambiante de
40 °C) ; chute de tension visée < 3 %.

| Liaison | Courant max | Section proposée | Fusible |
|---|---|---|---|
| Panneaux → régulateur MPPT (200 Wc, 12 V) | ≈ 12 A (Isc des 2 panneaux en parallèle) | 4 mm² (distance de quelques mètres) | Selon la notice du régulateur |
| Batterie de la station → répartiteur | ≈ 30 A | 6 mm² | 40 A au plus près de la batterie |
| Batterie → électrolyseur (≈ 100-150 W) | ≈ 12 A | 2,5 mm² | 15 A |
| Batterie du robot → bus 12,8 V | ≈ 30 A (calibre du fusible ; pointes réelles ≈ 16 A, § 5) | 6 mm² (30 A / 6 mm² = 5 A/mm²) | 30 A au plus près de la batterie |
| Bus → chaque variateur de moteur | ≈ 10 A (pointes plus fortes très courtes) | 2,5 mm² | 15 A |
| Bus → abaisseur 6 V de chaque bras | ≈ 6 A | 1,5 mm² | 10 A |
| Rail 6 V → servos d'un bras | jusqu'à 25 A (pointe < 1 s ; ≈ 10 A en continu, limité par l'abaisseur) | 2,5 mm², fils courts | Pas de fusible entre banc et servos ; fusible en amont |

Les sections sont à **vérifier** avec les longueurs réelles (chute de tension U = R × I).
