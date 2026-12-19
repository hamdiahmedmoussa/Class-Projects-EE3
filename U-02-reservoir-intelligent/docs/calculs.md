# Calculs du projet U-02 (dimensionnement)

Toutes les valeurs de ce fichier sont des **estimations**. Elles seront remplacées par les mesures des
essais (colonne « Mesuré » à remplir, voir `essais.md`). Les formules sont données pour pouvoir refaire
les calculs avec les vraies valeurs (pompe choisie, hauteur réelle, réservoir réel).

## 0. Hypothèses

| Grandeur | Valeur retenue | Source / remarque |
|---|---|---|
| Masse volumique de l'eau ρ | 1 000 kg/m³ | (997 kg/m³ à 25 °C : écart négligeable) |
| Pesanteur g | 9,81 m/s² | |
| Viscosité cinématique de l'eau ν | 0,8 × 10⁻⁶ m²/s | Eau à ≈ 30 °C |
| Irradiation journalière | 5,5 kWh/m²/jour | Ordre de grandeur pour Djibouti, **à vérifier** (Global Solar Atlas / PVGIS) |
| Coefficient de performance du panneau en couplage direct | 0,65 | Chaleur (−0,35 à −0,45 %/°C), poussière, pas de MPPT. **À mesurer** (E4) |
| Prix de l'électricité | 0,28 USD/kWh ≈ 50 FDJ/kWh | Africa Energy Portal, 2022 ; 1 USD ≈ 177,7 FDJ |
| Réservoir haut | 200 L, cylindre vertical Ø ≈ 0,58 m, hauteur ≈ 0,9 m | Dimensions courantes, **à remplacer** par celles du réservoir acheté |
| Support | 3 m sous le fond du réservoir | Démonstrateur ; banc de table : 1,5 m |

## 1. Hauteur manométrique totale (HMT)

La pompe doit vaincre :

```
HMT = hauteur géométrique + pertes de charge (+ pression à la sortie, ici nulle : arrivée à l'air libre)
```

- Hauteur géométrique : de la surface de l'eau dans la cuve basse (≈ 0 m, au sol) jusqu'à l'arrivée en haut
  du réservoir : 3 m (support) + 0,9 m (réservoir) ≈ **3,9 m**.
- Pour le banc de table : 1,5 m + 0,4 m ≈ **1,9 m**.

### Pertes de charge dans le tuyau

Tuyau PE de 25 mm extérieur, diamètre intérieur D ≈ 20 mm ; longueur 8 m + 4 m « équivalents » pour les
coudes et raccords = L ≈ 12 m ; débit Q = 15 L/min = 2,5 × 10⁻⁴ m³/s.

```
Section     A = π·D²/4 = π × 0,02² / 4 = 3,14 × 10⁻⁴ m²
Vitesse     v = Q / A = 2,5 × 10⁻⁴ / 3,14 × 10⁻⁴ ≈ 0,80 m/s
Reynolds    Re = v·D / ν = 0,80 × 0,02 / 0,8 × 10⁻⁶ ≈ 19 900   (> 4 000 : écoulement turbulent)
Blasius     f = 0,316 · Re^(−0,25) ≈ 0,0266   (tuyau lisse, valable jusqu'à Re ≈ 10⁵)
Darcy       h_f = f · (L/D) · v²/(2g) = 0,0266 × 600 × 0,0323 ≈ 0,52 m
Singulières h_s = ΣK · v²/(2g) ≈ (1 sortie + 2 clapet + 0,5 vanne) × 0,0323 ≈ 0,11 m
```

Pertes totales ≈ **0,6 m**. HMT ≈ 3,9 + 0,6 = 4,5 m → on retient **HMT = 5 m** (marge pour le débitmètre
et la crépine).

Si le débit double, les pertes sont multipliées par ≈ 3,4 (elles varient comme Q^1,75) : ≈ 2 m. D'où
l'intérêt de ne pas prendre un tuyau plus fin que 20 mm intérieur.

## 2. Puissance hydraulique et rendement

```
P_hydraulique = ρ · g · Q · HMT
```

À 15 L/min et 5 m : P_h = 1000 × 9,81 × 2,5 × 10⁻⁴ × 5 ≈ **12,3 W**.

Le **rendement fil-à-eau** η (de l'électricité à l'eau montée) d'une petite pompe DC est faible : on
retient 15 à 30 %, 25 % comme valeur centrale. Il faut donc ≈ 12,3 / 0,25 ≈ **50 W électriques**.

**Choix de la pompe :** sa courbe débit-hauteur (fiche du fabricant) doit donner au moins 15 L/min à 5 m,
et sa **hauteur maximale** doit être d'au moins 10 m (une pompe centrifuge travaillant près de sa hauteur
maximale ne débite presque plus). Plage de tension : au moins 12 à 24 V, **tension maximale ≥ 30 V**
(idéalement 36 V) pour supporter la tension à vide du panneau.

## 3. Indicateur principal : litres pompés par kWh

Énergie électrique pour 1 m³ :

```
E (Wh/m³) = ρ · g · HMT / (3 600 · η)       (1 Wh = 3 600 J)
Litres par kWh = 1 000 000 / E
```

| HMT | η = 15 % | η = 25 % | η = 30 % |
|---|---|---|---|
| 5 m (démonstrateur) | 91 Wh/m³ → 11 000 L/kWh | **55 Wh/m³ → 18 300 L/kWh** | 45 Wh/m³ → 22 000 L/kWh |
| 10 m (citerne de toit d'un immeuble bas) | 182 Wh/m³ → 5 500 L/kWh | 109 Wh/m³ → 9 200 L/kWh | 91 Wh/m³ → 11 000 L/kWh |

Pour 1 m³ monté de 1 m, l'énergie minimale (η = 100 %) est 2,725 Wh : c'est la référence physique.

**Mesure prévue (E4, E8) :** litres comptés par le débitmètre n°1 ÷ kWh comptés par l'INA226, par jour.
Le rendement réel se déduit : η = (ρ·g·V·HMT) / E_électrique.

## 4. Panneau et couplage direct

Panneau « 12 V » de 100 W (valeurs typiques d'une fiche, à remplacer par celles du panneau acheté) :
Vmp ≈ 18 V, Imp ≈ 5,5 A, Voc ≈ 22 V, Isc ≈ 5,9 A, coefficient de Voc ≈ −0,3 %/°C.

- En plein soleil à Djibouti, les cellules montent vers 60-65 °C : Vmp baisse d'environ 12 à 15 % →
  ≈ 15,5 V. La pompe doit encore bien tourner à cette tension.
- Tension à vide la plus haute : un matin frais (≈ 20 °C), Voc ≈ 22 à 23 V. La diode TVS (5KP24A, tension
  de veille 24 V) ne conduit pas en fonctionnement normal. **À vérifier par la mesure (E3, E9)** ; si Voc
  dépasse 23,5 V, prendre une 5KP26A.
- **Rapport panneau / pompe ≈ 2** (100 W pour ≈ 50 W) : en couplage direct, la pompe atteint sa puissance
  plus tôt le matin et la garde plus tard le soir. C'est la pratique habituelle sans MPPT.
- Un 2ᵉ panneau de 100 W en **parallèle** (pas en série : Voc passerait à 44 V) si la pompe retenue fait
  80-100 W.

## 5. Production d'une journée

```
E_jour (pompe) ≈ P_panneau × irradiation (en « heures de plein soleil ») × coefficient de performance
              ≈ 100 W × 5,5 h × 0,65 ≈ 360 Wh   (limite haute)
```

Mais la pompe ne prend que ≈ 50 W : elle tourne à pleine puissance ≈ 6 à 7 h par jour, et moins le matin
et le soir. On estime donc **0,3 à 0,4 kWh/jour** utilisés par la pompe.

Volume possible : 0,35 kWh × 18 300 L/kWh ≈ **6 400 L/jour** à 5 m (fourchette ≈ 5 à 7 m³/jour).

Le réservoir de 200 L se remplit en ≈ 200 / 15 ≈ **13 min**. Le démonstrateur fonctionne en **boucle
fermée** : le robinet de distribution renvoie l'eau dans la cuve basse, avec un débit réglé pour simuler
une consommation (exemple : 1 L/min). Cela permet de mesurer de nombreux cycles de remplissage par jour.

### Extrapolation : une maison

Besoin : 1 m³/jour, citerne à 10 m (HMT). Énergie : ≈ 110 Wh/jour (η = 25 %). Panneau minimal :
110 / (5,5 × 0,65) ≈ 31 W. En pratique un panneau de 100 W donne une grande marge pour les jours de
poussière ou de nuages. Réservoir : 1 m³ = 1 jour d'autonomie ; 2 m³ = 2 jours.

## 6. Énergie « stockée » et comparaison avec une batterie

```
E = m · g · h = 200 kg × 9,81 × 3,9 m ≈ 7 650 J ≈ 2,1 Wh
```

C'est très peu : on ne récupère pas cette énergie (pas de turbine). Ce que le réservoir stocke, c'est
**l'eau déjà montée**, c'est-à-dire le service qu'aurait rendu une batterie en faisant tourner la pompe la
nuit.

Batterie équivalente pour pomper 1 m³ la nuit à 10 m : 110 Wh / 0,8 (profondeur de décharge LiFePO4)
≈ **140 Wh** (≈ 12,8 V × 11 Ah) ; au plomb (50 % de décharge seulement) : ≈ 220 Wh. À comparer à une
citerne de 1 m³ (prix : **À compléter**), qui dure plus de 10 ans à l'abri des UV.

## 7. Pression par gravité

```
p = ρ · g · h        1 m d'eau ≈ 0,098 bar
```

Robinet au sol, 3 m sous le fond du réservoir : p ≈ 1000 × 9,81 × 3 ≈ 29 400 Pa ≈ **0,29 bar** (réservoir
presque vide) ; ≈ 0,38 bar réservoir plein (3,9 m). Suffisant pour un robinet ; une machine à laver ou
un chauffe-eau demande souvent ≥ 1 bar (10 m).

## 8. Mesure du niveau par ultrasons

```
distance d = c · t / 2          c = 331,3 + 0,606 · T   (m/s, T en °C)
hauteur d'eau h = H_capteur − d
```

- À 20 °C, c ≈ 343,4 m/s ; à 40 °C, c ≈ 355,5 m/s : **+3,5 %**. Sans correction, sur 1 m de distance,
  l'erreur est de ≈ **3,5 cm** (≈ 9 L). La sonde DS18B20 placée près du capteur sert à cette correction.
  (L'air au-dessus de l'eau n'a pas partout la même température : l'erreur restante est à mesurer, E1.)
- JSN-SR04T : zone morte ≈ 20-25 cm. Le capteur est placé **≥ 25 cm au-dessus du niveau maximal**.
- Section du réservoir : A = π × 0,29² ≈ 0,264 m² → **1 cm ≈ 2,64 L**. (Ø 0,58 m × 0,9 m donne un volume total
  de ≈ 238 L : la citerne « 200 L » du commerce a un volume utile nominal plus petit que son volume total ;
  les 200 L et la hauteur d'eau réels viennent de la table d'étalonnage E10.)
- Précision visée après médiane de 7 mesures : ± 0,5 cm (≈ ± 1,3 L). **À vérifier (E1).**
- Les réservoirs du commerce ne sont pas parfaitement cylindriques (nervures, fond bombé) : on remplace le
  calcul par une **table d'étalonnage** hauteur → litres, faite en versant des seaux de 10 L (E10).

## 9. Débitmètres YF-S201

- Fréquence typique (fiche) : F (Hz) ≈ 7,5 × Q (L/min), soit ≈ **450 impulsions par litre**. Précision
  annoncée ≈ ± 10 % sans étalonnage → **étalonnage au seau** obligatoire (E2), visée ± 5 %.
- Plage : ≈ 1 à 30 L/min. **En dessous de ≈ 1 L/min, la turbine ne tourne pas** : une petite fuite après
  le compteur (goutte-à-goutte) n'est pas vue par le débitmètre. D'où la deuxième méthode de détection
  (bilan par le niveau, paragraphe 10).
- À 15 L/min : F ≈ 112 Hz, bien en dessous des limites d'une interruption de l'ESP32.

## 10. Détection de fuite

### Méthode 1 : bilan de l'eau (fuite entre les deux débitmètres : réservoir, raccords)

```
Fuite (L) = V_pompé − V_distribué − ΔV_réservoir        sur une fenêtre de temps
```

L'incertitude vient surtout du niveau : ± 1,3 L par lecture, donc ≈ ± 2,6 L sur une différence de deux
lectures, plus ± 5 % des volumes comptés. Le seuil doit être **inférieur** au volume perdu par la fuite visée
(sinon elle n'est jamais détectée : 5 L/h donne exactement 5 L en 1 h) et **supérieur** au bruit. Seuils
retenus (estimations, à régler en E6) :

| Fenêtre | Seuil d'alerte | Fuite détectable |
|---|---|---|
| Fenêtre glissante de 1 h, pompe arrêtée | ΔV inexpliqué > 4 L (≈ 1,5 cm) | 5 L/h : seuil atteint après ≈ 48 min (≈ 1 L/h : jamais sur 1 h) |
| Nuit (1 h - 7 h = 6 h), pompe arrêtée, aucun débit distribué | Baisse > 4 L (≈ 1,5 cm) | ≈ 1 L/h : 6 L perdus, seuil atteint après ≈ 4 h |
| 5 min | Baisse > 20 L inexpliquée | Rupture de tuyau : alarme immédiate |

Pendant le pompage, l'incertitude du débitmètre n°1 (± 5 % de 15 L/min = ± 0,75 L/min) masque les petites
fuites : le bilan fin ne se fait que pompe arrêtée.

L'évaporation est négligeable dans un réservoir **fermé**. La dilatation de l'eau est faible mais pas nulle :
≈ 0,3 % pour + 10 °C (masse volumique 997,05 → 994,03 kg/m³ entre 25 et 35 °C), soit ≈ 0,6 L sur 200 L.
C'est bien inférieur aux seuils d'alerte ci-dessous (4 L), mais à garder en tête dans la table E6.

### Méthode 2 : débit permanent (fuite après le compteur : robinet, chasse d'eau)

Si le débit distribué ne descend **jamais à zéro** entre 1 h et 4 h du matin, il y a probablement une fuite
(ou un usage permanent) après le compteur. Limite : seulement pour des fuites ≥ 1 L/min (seuil du YF-S201).

## 11. Heures de marche à vide évitées

Il faut une référence. On compare à une **minuterie simple** (pompe en marche de 8 h à 16 h, sans
capteur), très courante :

```
Temps évité = temps, dans la plage 8 h - 16 h, où la pompe est arrêtée par le contrôle
              parce que le réservoir est plein ou la cuve basse vide
```

Énergie évitée (pour une pompe du réseau de puissance P) = P × temps évité. Exemple : pompe de 0,75 kW,
1 h évitée par jour → 0,75 × 365 ≈ 274 kWh/an ≈ 274 × 50 ≈ **13 700 FDJ/an**.

## 12. Électronique : consommation et batterie

| Élément | Consommation moyenne estimée |
|---|---|
| ESP32 avec Wi-Fi actif (point d'accès) | ≈ 0,1 A × 3,3 V ≈ 0,35 W (pointes plus fortes à l'émission) |
| JSN-SR04T, débitmètres, DS3231, INA226, OLED | ≈ 0,15 W |
| Module relais (bobine, pendant le pompage seulement) | ≈ 0,4 W × 7 h/24 h ≈ 0,12 W en moyenne |
| Pertes du convertisseur 5 V (rendement ≈ 85 %) | ≈ 0,1 W |
| **Total** | **≈ 0,7 W → ≈ 17 Wh/jour** |

- Batterie LiFePO4 12,8 V × 6 Ah = 77 Wh, 80 % utilisables = 61 Wh → **≈ 3,5 jours** sans soleil.
- Panneau de 20 W : 20 × 5,5 × 0,65 ≈ 71 Wh/jour, soit ≈ 4 fois la consommation : marge pour la
  poussière et les jours couverts.
- Pour gagner : couper le Wi-Fi la nuit (page disponible seulement sur appui du bouton), écran éteint.
- Tension de la batterie lue sur GPIO 36 : pont 100 kΩ / 22 kΩ → 14,6 V × 22/122 ≈ 2,63 V (< 3,3 V).

## 13. Câbles : chute de tension

```
ΔV = ρ_cuivre · L_aller-retour · I / S        ρ_cuivre ≈ 0,0195 Ω·mm²/m à ≈ 50 °C
```

Panneau à 10 m du boîtier (20 m aller-retour), I = 5 A :

| Section | ΔV | % de 18 V |
|---|---|---|
| 1,5 mm² | ≈ 1,3 V | ≈ 7 % (trop) |
| 2,5 mm² | ≈ 0,8 V | ≈ 4 % |
| **4 mm²** (câble solaire courant) | **≈ 0,5 V** | **≈ 3 %** |

## 14. Mesure du courant (INA226)

- Shunt externe 10 A / 75 mV → R = 7,5 mΩ. Plage d'entrée de l'INA226 : ± 81,92 mV → courant maximal
  mesurable ≈ 10,9 A. À 6 A : 45 mV, puissance dissipée dans le shunt ≈ 0,27 W.
- Résolution : 2,5 µV / 7,5 mΩ ≈ 0,33 mA : largement suffisant.
- Tension mesurée (bus) jusqu'à 36 V : couvre la tension à vide du panneau.
- Le shunt du module (0,1 Ω, pour < 0,8 A) doit être **retiré** ou le module choisi sans shunt.

## 15. Relais

- Pompe ≈ 3 à 6 A sous 12-22 V DC. Les relais coupent moins bien le continu que l'alternatif (arc) : on
  prend un relais de **30 A** pour une bonne marge, et on évite les marches/arrêts fréquents (anti-cycle de
  10 min). Le contrôleur d'une pompe sans balais a des condensateurs : au démarrage, l'appel de courant est
  bref mais plus fort que le courant normal (valeur à mesurer en E3/E4, estimation : quelques fois In). Si le
  contact colle ou noircit, passer au démarrage progressif par MOSFET (amélioration prévue).
- Bobine 5 V d'un relais 30 A : ≈ 70 à 90 mA. Les flotteurs (contact sec, ≈ 0,5 A max, à vérifier sur la
  fiche) supportent ce courant.

## 16. Support et vent

- Charge : 200 kg d'eau + ≈ 10 kg de réservoir ≈ 210 kg ≈ 2,1 kN. Coefficient de sécurité ≥ 2 → support
  prévu pour **≥ 4,2 kN** (≈ 430 kg), plus le vent.
- Pression au sol sous le réservoir : 2,06 kN / 0,264 m² ≈ 7,8 kN/m² : **trop pour une dalle courante**
  en charge répartie, d'où la règle de la rubrique 13 (avis d'un responsable des bâtiments).
- Vent sur le panneau de 100 W (≈ 0,67 m²) à 25 m/s : q = ½ · ρ_air · v² ≈ 0,5 × 1,2 × 25² ≈ 375 Pa ;
  force ≈ q × A × 1,2 ≈ **300 N**. Fixation par boulons, pas par collage ni par simple poids léger.

## 17. Coût d'exploitation

- Pompe : énergie solaire, 0 FDJ.
- Si la même eau (≈ 6 m³/jour à 5 m) était pompée avec le réseau et une pompe AC (η ≈ 40 %) :
  1000 × 9,81 × 5 / (3 600 × 0,4) ≈ 34 Wh/m³ → ≈ 0,2 kWh/jour ≈ 10 FDJ/jour. L'économie d'énergie
  directe est faible à cette hauteur ; l'intérêt est l'**autonomie** (pas de réseau, pas de batterie) et
  les **pertes évitées** (paragraphe 11).

## Récapitulatif estimé / mesuré

| Grandeur | Estimation | Mesuré | Essai |
|---|---|---|---|
| HMT du démonstrateur | 4,5-5 m | À compléter | E4 |
| Débit à HMT, plein soleil | ≈ 15 L/min | À compléter | E4 |
| Puissance électrique de la pompe | ≈ 50 W | À compléter | E3, E4 |
| Rendement fil-à-eau | 15-30 % | À compléter | E4 |
| Litres par kWh | ≈ 18 300 | À compléter | E4, E8 |
| Énergie pompe par jour | 0,3-0,4 kWh | À compléter | E8 |
| Voc maximale | 22-23 V | À compléter | E3, E9 |
| Précision du niveau | ± 0,5 à 1 cm | À compléter | E1 |
| Facteur K des débitmètres | ≈ 450 imp/L | À compléter | E2 |
| Seuil de fuite détectée | 5 L/h (1 h), 1 L/h (nuit) | À compléter | E6 |
| Consommation de l'électronique | ≈ 17 Wh/jour | À compléter | E8 |
