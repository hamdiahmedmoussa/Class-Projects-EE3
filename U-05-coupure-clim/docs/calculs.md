# Dimensionnement et calculs

Toutes les valeurs ci-dessous sont des **estimations** : elles servent à choisir le matériel et à
savoir quoi mesurer. Elles seront remplacées par les mesures des essais (`essais.md`).

Données communes :
- Prix de l'électricité à Djibouti : **≈ 0,28 $/kWh** (Africa Energy Portal, 2022). Le tarif
  appliqué à l'université (tarif professionnel ou administratif) peut être différent : **à compléter**
  (facture de l'université ou service financier).
- Change : **1 USD ≈ 177,7 FDJ** (franc arrimé au dollar), donc 0,28 $/kWh ≈ **49,8 FDJ/kWh**.

## 1. Puissance d'un climatiseur de salle

Un climatiseur « split » de 12 000 BTU/h fournit ≈ 3,5 kW de froid. Avec un rendement (EER) de
2,7 à 3,2, il absorbe :

```
P_élec = P_froid / EER = 3,5 kW / 3,0 ≈ 1,2 kW      (ordre de grandeur : 1,1 à 1,4 kW)
```

Une salle de classe de 30 étudiants a souvent **un ou deux** appareils de 18 000 à 24 000 BTU/h
(≈ 1,7 à 2,4 kW électriques chacun). Le programme utilise `PUISSANCE_CLIM_W = 1200` par défaut :
**il faut le remplacer par la puissance mesurée** de la salle d'essai (essai T10).

Par forte chaleur, le compresseur tourne presque tout le temps. On prend un **taux de charge moyen
de 0,8** (le compresseur fonctionne 80 % du temps, estimation) :

```
P_moy = P_élec × taux de charge = 1,2 kW × 0,8 ≈ 0,96 kW
```

## 2. Économie par salle

```
E_évitée (kWh/mois) = P_moy (kW) × heures évitées par jour × jours de cours par mois
Économie (FDJ/mois) = E_évitée × 0,28 $/kWh × 177,7 FDJ/$
```

Hypothèse : **22 jours de cours par mois**. Le nombre d'heures de clim inutile par jour est
justement ce que le projet doit **mesurer** ; trois scénarios pour fixer les idées :

| Scénario (1 clim de 1,2 kW, P_moy 0,96 kW) | Heures évitées / jour | kWh / mois | $ / mois | FDJ / mois |
|---|---|---|---|---|
| A : seulement les pauses | 1 h | ≈ 21 | ≈ 5,9 | ≈ 1 050 |
| B : pauses + fin d'après-midi | 2 h | ≈ 42 | ≈ 11,8 | ≈ 2 100 |
| C : clim oubliée le soir | 4 h | ≈ 84 | ≈ 23,7 | ≈ 4 200 |

Pour une salle équipée de **deux clims de 2 kW** (P_moy ≈ 3,2 kW), le scénario B donne
≈ 141 kWh/mois, soit ≈ 39 $ ≈ **7 000 FDJ par mois** (estimation).

### Ce qui réduit l'économie réelle (« effet rebond »)

Quand la clim redémarre dans une salle qui s'est réchauffée, elle tourne à pleine puissance plus
longtemps pour refaire le froid. Une partie de l'énergie « évitée » est donc reconsommée. Cette part
n'est pas connue (peut-être 10 à 30 %, estimation à vérifier). C'est pourquoi :

- le compteur du tableau de bord (temps évité × `PUISSANCE_CLIM_W`) est une **borne haute** ;
- l'économie **réelle** se mesure en comparant la consommation d'**une semaine de référence**
  (boîtier en observation, il n'éteint rien) avec celle d'**une semaine active** (essais T11 et T12),
  avec un compteur d'énergie, à météo et emploi du temps comparables.

### Délai sans présence : pourquoi 15 minutes

Chaque minute de délai coûte `P_moy / 60` ≈ **16 Wh** par clim de 1,2 kW. Mais un délai trop court
éteindrait la clim pendant chaque intercours (5 à 10 min) : la salle se réchauffe, le compresseur
redémarre souvent (usure, pic de courant) et les étudiants qui reviennent ont chaud. 15 minutes
couvrent un intercours ; le réglage se fait dans `config.h` (`DELAI_SANS_PRESENCE_MIN`) après
l'essai T12. Ne pas descendre sous **5 minutes** : la plupart des compresseurs demandent au moins
3 minutes d'arrêt avant de redémarrer.

## 3. Consommation du boîtier lui-même

| Élément | Courant estimé (sous 5 V) | Puissance |
|---|---|---|
| ESP32 en Wi-Fi (moyenne, pics à ≈ 240 mA pendant l'émission) | ≈ 100 mA | ≈ 0,5 W |
| Radar LD2410C (fiche technique : ≈ 80 mA en moyenne) | ≈ 80 mA | ≈ 0,4 W |
| DHT22, récepteur IR, LED IR (impulsions rares) | < 5 mA | ≈ 0,02 W |
| **Total côté 5 V** | ≈ 185 mA | ≈ 0,9 W |
| **À la prise** (chargeur ≈ 75 % de rendement) | — | **≈ 1,2 W** |

```
Énergie du boîtier = 1,2 W × 24 h × 30 j ≈ 0,86 kWh/mois ≈ 0,24 $ ≈ 43 FDJ/mois
```

C'est ≈ **2 %** de l'économie du scénario B : négligeable. Un chargeur 5 V / 1 A suffit
(marge × 5 sur le courant moyen, et les pics de l'ESP32 sont absorbés par ses condensateurs).
À mesurer : essai T9.

## 4. Émetteur infrarouge

Montage (repris du code d'origine) : GPIO4 → 1 kΩ → base du 2N2222 ; 5 V → 100 Ω → LED IR → collecteur.

**Courant dans la LED** (tension de la LED V_F ≈ 1,3 V, transistor saturé V_CE ≈ 0,2 V) :

```
I_LED = (5 − V_F − V_CE,sat) / R = (5 − 1,3 − 0,2) / 100 ≈ 35 mA
```

**Courant de base** : `I_B = (3,3 − 0,7) / 1 000 ≈ 2,6 mA` (largement dans les capacités d'une
broche ESP32). Pour saturer franchement le transistor, on vise `I_C / I_B ≤ 10 à 20` :
35 / 2,6 ≈ 13, c'est correct.

**Puissance dans la résistance de 100 Ω** : `0,035² × 100 ≈ 0,12 W` pendant l'émission ; la LED
est modulée à 38 kHz (allumée ≈ 1/3 du temps) et n'émet que quelques dizaines de millisecondes :
une résistance de ¼ W suffit.

**Portée** : une télécommande ordinaire porte à 6–8 m. Si l'essai T4 montre que 35 mA ne suffisent
pas pour la salle (clim au fond, boîtier à l'avant), passer à **R = 47 Ω** :
`(5 − 1,4 − 0,25) / 47 ≈ 71 mA`, toujours sous les 100 mA continus de la TSAL6200, avec une
résistance de **½ W** et une base à **470 Ω** (`I_B ≈ 5,5 mA`). Vérifier la fiche technique de la
LED réellement achetée avant de changer.

## 5. Radar de présence (LD2410C)

- Le radar découpe la distance en **portes** de 0,75 m ; 8 portes → **≈ 6 m** de portée.
- Une salle de 8 × 8 m n'est donc pas couverte entièrement depuis un coin. Placement conseillé :
  **milieu du mur du fond ou du devant, à 1,5–2 m de hauteur**, incliné vers les tables. La distance
  la plus lointaine à couvrir devient ≈ 6 m. Si l'essai T5 montre des zones mortes : **deux radars**
  (sorties OUT combinées par un OU dans le programme), ou un réglage plus sensible des portes
  lointaines.
- Les **sensibilités par porte** se règlent par Bluetooth (application HLKRadarTool) ou par l'UART :
  à faire si les rideaux ou les ventilateurs, qui bougent dans le souffle de la clim, donnent de
  fausses présences (essai T6). Une fausse présence ne coûte que de l'argent ; une **fausse absence**
  éteint la clim devant les étudiants : on règle toujours **du côté de la présence**.

## 6. Temps et horloge

- L'heure vient d'internet (NTP). Sans internet, l'heure est inconnue (`heureMin = -1`) : le mode
  nuit ne bloque plus rien et l'**arrêt programmé** prévu (étape 8) ne peut pas fonctionner. Si le
  réseau de l'université ne donne pas internet aux boîtiers, ajouter un module horloge **DS3231**
  (≈ 2 $, pile bouton).
- `millis()` revient à zéro après ≈ 49,7 jours ; le code calcule toujours des **différences** en
  entiers non signés, ce qui reste juste au passage à zéro.

## 7. Retour sur investissement

```
Temps de retour = coût du boîtier / économie mensuelle
```

| Scénario | Économie / mois | Boîtier ≈ 25 $ remboursé en |
|---|---|---|
| A (1 h/j) | ≈ 5,9 $ | ≈ 4 mois de cours |
| B (2 h/j) | ≈ 11,8 $ | ≈ 2 mois |
| C (4 h/j) | ≈ 23,7 $ | ≈ 1 mois |

Estimations brutes (sans effet rebond, sans temps de main-d'œuvre). À recalculer avec les mesures
de l'essai T12.

## 8. À grande échelle (ordre de grandeur)

Pour **100 salles** équipées (université, lycées, administrations), au scénario B :
`100 × 42 kWh ≈ 4 200 kWh/mois`, soit ≈ 1 180 $ ≈ **210 000 FDJ par mois** (estimation brute).
Le nombre réel de salles climatisées concernées à Djibouti n'est pas connu : **à compléter**.
