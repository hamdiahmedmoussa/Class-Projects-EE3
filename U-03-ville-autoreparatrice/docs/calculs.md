# Calculs et dimensionnement (U-03)

Toutes les valeurs sont des **estimations** tant que les essais (T3 à T9, voir [`essais.md`](essais.md))
ne les ont pas confirmées. Chaque calcul donne : hypothèses → formule → résultat → marge.

## 1. Hypothèses générales

| Hypothèse | Valeur | D'où elle vient |
|---|---|---|
| Tension du réseau | U = 12 V continu | Choix (très basse tension, §5 du rapport) |
| Nombre de quartiers | 4 (Q1 Hôpital, Q2 Quartier résidentiel, Q3 Zone portuaire, Q4 Centre-ville) | Choix |
| Charge d'un quartier | Bande LED 12 V ≈ 2,4 W (≈ 20 à 30 cm de bande courante) | Estimation, à mesurer (T3) |
| Organes de coupure | 5 relais (K1, K5 disjoncteurs ; K2, K4 interrupteurs ; K3 point d'ouverture) | Choix |
| Capteur | INA219, shunt 0,1 Ω, gain /8 (± 320 mV) ; 6 modules (K3 : un de chaque côté, car la tension lue est celle de la borne VIN−) | Fiche technique TI |
| Relais | Type SRD-05VDC-SL-C : bobine 5 V ≈ 70 Ω, fermeture ≤ 10 ms, ouverture ≤ 5 ms, contact 10 A / 30 V continu | Fiche technique courante |
| Résistivité du cuivre | ρ = 0,0175 Ω·mm²/m | Valeur usuelle à 20 °C (≈ +8 % à 40 °C) |

## 2. Courants normaux

Courant d'un quartier :

```
I_q = P / U = 2,4 W / 12 V = 0,2 A
```

| Situation | Quartiers derrière K1 | Courant dans K1 |
|---|---|---|
| Normale (K3 ouvert) | Q1 + Q2 | 2 × 0,2 = **0,4 A** |
| Après reconfiguration, cas le plus chargé (un poste alimente 3 quartiers ; 4 si l'autre poste est hors service) | jusqu'à 4 | 4 × 0,2 = **0,8 A** |

On prend **I_normal,max = 0,8 A** pour régler la protection (cas le plus défavorable).

## 3. Courant de défaut

Le défaut est une résistance R_déf = 4,7 Ω reliée entre un nœud et la masse par un interrupteur physique.
Résistance du chemin entre l'alimentation et le nœud le plus loin d'un poste (estimation) :

| Élément | Résistance |
|---|---|
| Fil 0,75 mm², 2 m aller-retour : R = ρ·L/S = 0,0175 × 2 / 0,75 | ≈ 0,05 Ω |
| Shunts INA219 traversés (jusqu'à 3 × 0,1 Ω) | ≈ 0,3 Ω |
| Contacts de relais (≈ 3 × 0,05 Ω) + fusible + borniers | ≈ 0,25 Ω |
| Résistance interne de l'alimentation (estimation) | ≈ 0,1 Ω |
| **Total R_chemin** | **≈ 0,4 à 0,7 Ω** |

```
I_déf = U / (R_déf + R_chemin) = 12 / (4,7 + 0,7) ≈ 2,2 A   (chemin le plus long)
I_déf = 12 / (4,7 + 0,4) ≈ 2,35 A                           (défaut proche du poste)
```

S'ajoute le courant des quartiers encore alimentés (≤ 0,2 A, car la tension du nœud baisse). On retient
**I_déf,min ≈ 2,2 A** et **I_déf,max ≈ 2,6 A** (estimation, à mesurer à l'essai T3).

Puissance dans la résistance de défaut (le courant traverse aussi le chemin, donc P = R_déf · I²) :

```
P_déf = R_déf · I_déf² = 4,7 × 2,22² ≈ 23 W   (chemin le plus long)
P_déf = 4,7 × 2,35² ≈ 26 W                     (défaut proche du poste)
Maximum théorique sans pertes dans le chemin : U² / R = 12² / 4,7 ≈ 31 W
```

À 26 W, une résistance « 25 W » est juste au-dessus de sa valeur nominale : **choisir 50 W** (ou 25 W
seulement sur radiateur et pour moins de 10 s).

Énergie par coupure (10 ms) : E ≈ 26 W × 0,01 s = **0,26 J ≈ 0,3 J** ; avec le réenclenchement, ≈ 0,5 J : la
résistance chauffe à peine. Si toutes les protections logicielles échouent, le fusible (§5) finit par couper
(voir ci-dessous) : 26 W pendant 10 s = 260 J, supportable par une résistance en boîtier alu vissée sur un
support métallique ; mais le fusible peut mettre bien plus de 10 s (§5), d'où la règle « défaut jamais
laissé plus de 10 s » et l'arrêt d'urgence.

Pourquoi pas un court-circuit franc : avec seulement R_chemin ≈ 0,5 Ω, I ≈ 24 A, bien au-delà du calibre
des INA219 (3,2 A) et de l'alimentation, et les fils chaufferaient.

## 4. Seuil de protection (coordination)

Règle : le seuil doit être au-dessus du courant normal maximal avec une marge de 30 %, et au-dessous du
courant de défaut minimal avec une marge de 50 % :

```
1,3 × I_normal,max  ≤  I_seuil  ≤  I_déf,min / 1,5
1,3 × 0,8 = 1,04 A  ≤  I_seuil  ≤  2,2 / 1,5 = 1,47 A
```

**Seuil retenu : I_seuil = 1,2 A** pour K1 et K5 (milieu de la plage). Plage acceptée par le pare-feu :
**1,0 à 1,5 A** (un seuil hors de cette plage est soit inutile, soit un sabotage).

Coordination entre organes : seuls K1 et K5 déclenchent. K2 et K4 ne font que **signaler** le passage
du défaut (seuil d'indication = même valeur, 1,2 A). Il n'y a donc pas de risque que deux protections
en série déclenchent ensemble : c'est la « coordination des protections » demandée dans le dossier,
réglée par le choix d'une seule protection par départ.

## 5. Fusibles de secours

Le fusible ne doit pas fondre en service normal, mais doit couper si la protection logicielle échoue.

| Calibre | Courant normal max / calibre | Courant de défaut / calibre | Conclusion |
|---|---|---|---|
| 2 A T | 0,4 | 1,1 à 1,3 | Risque de **ne jamais fondre** sur défaut : refusé |
| **1,25 A T** | 0,64 | 1,8 à 2,1 | Ne fond pas en service ; sur défaut il finit par fondre, mais un fusible temporisé à ≈ 2 × son calibre peut mettre de quelques secondes à plus de 2 minutes (ordre de grandeur de la norme CEI 60127, **à vérifier sur la courbe du fabricant**) : **retenu** comme protection des fils contre l'incendie, pas comme protection rapide |
| 1 A T | 0,8 | 2,2 à 2,6 | Trop près du courant normal maximal (vieillissement du fusible) |

La protection logicielle coupe en ≈ 10 ms : le fusible n'a pas le temps de chauffer. Il n'agit qu'en secours.
Fusible du 5 V : 2 A T (courant prévu ≈ 1,2 A, voir §8).

## 6. Capteur INA219

```
Calibre        = 320 mV / 0,1 Ω = ± 3,2 A           (> I_déf,max ≈ 2,6 A : marge ≈ 23 %)
Résolution     = 10 µV / 0,1 Ω = 0,1 mA             (pas de mesure de la tension du shunt)
Tension du bus = 0 à 26 V, pas de 4 mV               (12 V : marge large)
Puissance shunt = R·I² = 0,1 × 2,6² ≈ 0,68 W         (pendant ≈ 10 ms ; vérifier que le shunt du module est ≥ 1 W)
Conversion     = 532 µs en 12 bits sans moyenne     (fiche technique)
```

Le signe du courant indique le sens de circulation : utile quand un quartier peut être alimenté par l'un
ou l'autre poste.

## 7. Temps de coupure du défaut

| Étape | Durée estimée |
|---|---|
| Mesures : 1 par ms ; déclenchement si 3 mesures de suite > seuil (évite les faux déclenchements sur un pic) | 3 ms |
| Retard de lecture I²C (2 capteurs, 400 kHz) | < 1 ms |
| Ouverture du relais (fiche technique) | ≤ 5 ms |
| **Total** | **≈ 8 à 10 ms** (exigence X1 : < 20 ms) |

## 8. Bilan de puissance

### Côté 5 V

| Consommateur | Courant |
|---|---|
| 6 bobines de relais : 5 V / 70 Ω ≈ 71 mA chacune, toutes fermées au pire | ≈ 0,43 A |
| 3 ESP32 en Wi-Fi (pointes ≈ 250 mA chacun) | ≈ 0,75 A |
| 5 INA219, LED d'état | ≈ 0,02 A |
| **Total** | **≈ 1,2 A** |

Convertisseur 12 V → 5 V de 3 A (LM2596 : 3 A nominal, ≈ 2 A en continu sans radiateur) : marge suffisante.
Courant pris sur le 12 V : P = 5 V × 1,2 A = 6 W ; avec un rendement ≈ 85 % → 6 / 0,85 / 12 ≈ **0,6 A**.

### Côté 12 V

| Situation | Courant |
|---|---|
| Normal : 4 quartiers + convertisseur | 0,8 + 0,6 = **1,4 A** |
| Pendant un défaut (≈ 10 ms) | 1,4 + 2,6 ≈ **4,0 A** |

Alimentation retenue : **12 V / 5 A** (60 W). Marge en continu : 5 / 1,4 ≈ 3,5 ; en pointe : 5 / 4,0 = 1,25.

### Consommation et coût d'une séance

```
P ≈ 12 V × 1,4 A ≈ 17 W en sortie ; rendement de l'alimentation ≈ 80 % → ≈ 21-22 W à la prise
Séance de 4 h : E ≈ 22 W × 4 h ≈ 0,09 kWh
Coût : 0,09 kWh × 0,28 USD/kWh ≈ 0,025 USD ≈ 4,5 FDJ   (1 USD ≈ 177,7 FDJ)
```

## 9. Chute de tension

Chemin le plus long : poste A → Q4 (si K5 est ouvert et K3 fermé), ≈ 0,7 Ω (voir §3), courant décroissant
le long de la ligne. Majorant : tout le courant (0,8 A) sur tout le chemin :

```
ΔU ≤ 0,7 Ω × 0,8 A ≈ 0,56 V   soit 0,56 / 12 ≈ 4,7 %
```

Valeur réelle plus faible (≈ 0,3 V) car le courant diminue après chaque quartier. Les bandes LED 12 V
éclairent un peu moins à 11,5 V : sans importance. Un quartier qui éclaire moins quand il est alimenté
« par le long chemin » est même une bonne illustration pédagogique.

Option « lignes réalistes » : ajouter une résistance de 0,47 Ω (2 W) par tronçon pour rendre la chute
visible (ΔU ≈ 1 à 1,5 V). À décider après l'essai T5.

## 10. Temps de rétablissement (défaut permanent en Q1)

Hypothèses : interrogation des automates toutes les **T_p = 200 ms** ; temps d'un échange Modbus en Wi-Fi
local à travers le pare-feu ≈ **20 ms** (estimation à mesurer, T7) ; temporisation de réenclenchement
**T_r = 500 ms** ; vérification après chaque fermeture : **200 ms** sans redéclenchement.

| N° | Étape | Durée estimée | Cumul |
|---|---|---|---|
| 1 | Défaut → K1 ouvert (§7) | 10 ms | 0,01 s |
| 2 | Attente avant réenclenchement | 500 ms | 0,51 s |
| 3 | K1 refermé (10 ms), défaut toujours là, K1 rouvert (10 ms) et verrouillé | 20 ms | 0,53 s |
| 4 | Le contrôleur s'en aperçoit (au pire une période d'interrogation) | ≤ 200 ms | 0,73 s |
| 5 | Lecture des indicateurs des 3 automates (3 × 20 ms) | 60 ms | 0,79 s |
| 6 | Calcul du plan (Python) | < 1 ms | 0,79 s |
| 7 | Ouvrir K2 (20 ms + relais 5 ms) et relire son état (20 ms) | ≈ 50 ms | 0,84 s |
| 8 | Fermer K3 (20 ms + relais 10 ms) + vérification 200 ms | ≈ 230 ms | 1,07 s |
| 9 | Lecture finale de l'état (3 × 20 ms) et chronométrage | 60 ms | **≈ 1,13 s** |

Avec un défaut en Q2 il faut en plus refermer K1 (≈ 230 ms) : **≈ 1,4 s**. Avec les aléas du Wi-Fi
(retards de 50 à 100 ms, une requête répétée), on vise **≈ 1,5 à 3 s**. Exigence X4 : **≤ 5 s**.

Comparaison : intervention manuelle (déplacement, recherche du défaut, manœuvres à la main) de l'ordre de
**1 à 3 h** (ordre de grandeur courant en distribution ; chiffre réel de Djibouti **à compléter**).
Rapport ≈ (3 600 à 10 800 s) / 3 s ≈ **1 200 à 3 600 fois plus court** pour les quartiers sains (estimation ; ≈ 1 000 fois en ordre de grandeur).

## 11. Énergie non distribuée (exemple à l'échelle réelle, hypothétique)

```
END = P_coupée × durée
Sans automatisation : 4 quartiers × 0,5 MW × 2 h = 4 MWh
Avec rétablissement  : 0,5 MW × 2 h + 3 × 0,5 MW × 3 s ≈ 1,0 MWh + 1,25 kWh ≈ 1,0 MWh
Gain                 : ≈ 3 MWh par défaut ≈ 3 000 kWh × 0,28 USD ≈ 840 USD ≈ 150 000 FDJ (ventes préservées)
```

Hypothèses (0,5 MW par quartier, 2 h de coupure) **inventées pour l'exemple** : à remplacer par des
chiffres sourcés.

## 12. Indicateurs de cybersécurité (définitions)

```
Taux de blocage     = commandes malveillantes bloquées / commandes malveillantes envoyées   (visé : 100 %)
Taux de faux positifs = commandes légitimes bloquées / commandes légitimes envoyées        (visé : 0 sur 50)
Retard du pare-feu  = temps de réponse via pare-feu − temps de réponse direct              (visé : < 20 ms)
```

Conflit à résoudre (vient du code repris) : le pare-feu autorise **6 écritures par minute**. Une séquence
de rétablissement en demande 2 à 4 en ≈ 1 s, et un exploitant peut en faire quelques-unes juste après : la
limite doit être **par source** et le contrôleur doit avoir ses propres règles (séquences autorisées).
