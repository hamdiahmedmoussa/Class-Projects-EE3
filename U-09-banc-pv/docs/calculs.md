# Calculs et dimensionnement du banc d'essai photovoltaïque

Toutes les valeurs de ce fichier sont des **estimations** faites à partir des fiches techniques
courantes et d'hypothèses écrites. Elles seront remplacées par des mesures (voir `essais.md`).
Change de taux utilisé : **1 USD ≈ 177,7 FDJ** (franc arrimé au dollar).

## 0. Hypothèses de départ

| Grandeur | Valeur retenue | Origine / remarque |
|---|---|---|
| Latitude de Djibouti | ≈ 11,6° nord | Carte |
| Ensoleillement moyen (plan horizontal) | ≈ 5,5 à 6 kWh/m²/jour, soit 5,5 à 6 « heures de plein soleil » | Ordre de grandeur des atlas solaires (Global Solar Atlas). **À vérifier** pour le site exact. |
| Température de l'air l'après-midi | ≈ 28 à 30 °C en janvier, ≈ 40 à 42 °C en juillet | Normales climatiques de Djibouti (ordre de grandeur). **À vérifier** avec la station météo. |
| Panneau étudié | « 12 V », 20 W : Vmp ≈ 18 V, Imp ≈ 1,11 A, Voc ≈ 21,5 à 22,5 V, Isc ≈ 1,2 à 1,3 A | Valeurs typiques ; lire l'étiquette du panneau acheté |
| Coefficient de température de Pmax | ≈ −0,40 %/°C (mono), ≈ −0,42 à −0,45 %/°C (poly) | Fiches techniques courantes |
| Coefficient de température de Isc | ≈ +0,05 %/°C | Fiches techniques courantes |
| NOCT (température nominale de fonctionnement) | ≈ 45 °C | Fiches techniques courantes |
| Prix de l'électricité | ≈ 0,28 $/kWh ≈ 50 FDJ/kWh | Africa Energy Portal, 2022 (0,28 × 177,7 ≈ 49,8) |

## 1. Puissance, énergie et pertes (formules utilisées par le programme)

| Grandeur | Formule | Exemple |
|---|---|---|
| Puissance | P = U × I | 17,5 V × 1,0 A = 17,5 W |
| Énergie | E (Wh) = somme de P × Δt / 3600 (Δt en secondes) | 20 W pendant 1 h = 20 Wh |
| Perte due à la chaleur (modèle) | perte (%) = −coef × (T − 25) si T > 25 °C, sinon 0 | −(−0,40) × (65 − 25) = 16 % |
| Puissance ramenée à 25 °C | P25 = P ÷ (1 + coef/100 × (T − 25)) | 16,8 ÷ 0,84 = 20 W |
| Production relative | P ÷ Pnominale × 100 | 17 ÷ 20 = 85 % |

Ces quatre formules sont dans `firmware/suivi-solaire/solaire.h` et vérifiées par `tests/test_solaire.cpp`.

**Attention :** la « perte due à la chaleur » affichée par le programme d'origine est un **modèle**
(coefficient de la fiche technique × écart de température). Le banc la **mesure** en plus,
en comparant le panneau refroidi P3 au panneau de référence P1 (voir § 6).

## 2. Température des panneaux à Djibouti

Modèle simple (NOCT) : **Tcellule ≈ Tair + (NOCT − 20) ÷ 800 × G**, avec G l'éclairement en W/m².

| Saison | Tair | G | Tcellule estimée | Perte de puissance estimée (coef −0,40 %/°C) |
|---|---|---|---|---|
| Janvier, midi | 29 °C | 900 W/m² | 29 + 25/800 × 900 ≈ **57 °C** | 0,40 × 32 ≈ **13 %** |
| Juillet, midi | 41 °C | 1000 W/m² | 41 + 25/800 × 1000 ≈ **72 °C** | 0,40 × 47 ≈ **19 %** |

Ordre de grandeur : la chaleur seule coûte **≈ 10 à 20 %** de la puissance à midi. C'est cette
estimation que le banc doit confirmer ou corriger avec des mesures réelles.

## 3. Charge des panneaux : résistance de puissance

Le panneau doit débiter dans une charge pour produire. Version 1 : une résistance fixe par panneau.

- Résistance idéale au point de puissance maximale : **R = Vmp ÷ Imp = 18 ÷ 1,11 ≈ 16 Ω**
  (valeurs normalisées proches : 15 Ω ou 18 Ω ; 15 Ω conseillé).
- Puissance dissipée : jusqu'à ≈ 20 W par résistance, **80 W pour les 4 panneaux** à midi.
- Résistance à boîtier aluminium **50 W** : cette valeur n'est valable que **vissée sur un dissipateur**.
  Ces résistances perdent de la puissance admissible quand il fait chaud (souvent 100 % à 25 °C et
  0 % vers 200 °C, à vérifier sur la fiche) : à 50 °C dans le boîtier, il reste ≈ 85 %, soit ≈ 43 W
  admissibles pour 20 W réels. Marge suffisante.

### Dissipateur commun des 4 résistances

- Une simple plaque d'aluminium 300 × 200 × 3 mm (deux faces, h ≈ 10 W/m²·K) :
  Rth ≈ 1 ÷ (10 × 0,12 m²) ≈ 0,83 K/W, soit ΔT ≈ 0,83 × 80 ≈ 67 K : **≈ 110 °C, trop chaud**.
- Dissipateur à ailettes d'environ 0,3 K/W (profilé ≈ 200 × 150 × 40 mm, ailettes verticales, à l'ombre) :
  ΔT ≈ 0,3 × 80 ≈ 24 K, soit **≈ 70 °C** par 45 °C d'air. Retenu (brûlant : grille de protection).
- Les 4 résistances sur le même dissipateur restent à la même température : leurs variations de
  valeur avec la chaleur (≈ 50 ppm/K, soit 0,25 % pour 50 K) sont identiques et ne faussent pas la comparaison.

### Limite importante de la charge fixe

Avec une résistance fixe, le panneau ne travaille pas toujours à son point de puissance maximale :

- **éclairement faible ou panneau sale** : le panneau se comporte comme une source de courant,
  P ≈ I² × R, donc P varie comme le carré de l'éclairement. Une perte de lumière de 5 % donne
  ≈ 10 % de perte de puissance mesurée : la poussière serait **surestimée** ;
- **panneau très chaud** : Vmp baisse (≈ 15 V à 65 °C), le panneau se comporte plutôt comme une
  source de tension, P ≈ V² ÷ R : la poussière serait **sous-estimée**.

**Décision :** la perte due à la poussière est mesurée avec le **courant de court-circuit Isc**
(méthode recommandée par la norme IEC 61724-1 pour le « soiling ratio ») : Isc est proportionnel à la
lumière qui traverse le verre et dépend très peu de la température (+0,05 %/°C). La résistance sert à
mesurer la **production réelle sur charge fixe**. Une charge électronique à point de puissance maximale
(MPPT) ou un traceur de courbe I-V est prévu comme amélioration (version 3).

### Mesure de Isc (version 2)

Un MOSFET à commande logique (IRLZ44N ou IRLB8721) branché entre VIN− de l'INA219 et la masse
court-circuite le panneau pendant ≈ 200 ms une fois par minute.

- Courant : Isc ≈ 1,25 A. Chute dans le shunt (0,1 Ω) + le MOSFET (≈ 0,05 à 0,1 Ω à Vgs = 3,3 V,
  **à mesurer**, la fiche donne Rds(on) à 4 à 5 V) : U ≈ 1,25 × 0,2 ≈ 0,25 V. À 0,25 V au lieu de 0 V, le
  courant d'un panneau diffère de Isc de bien moins de 0,1 % : la mesure est valable.
- Puissance dans le MOSFET : 1,25² × 0,1 ≈ 0,16 W pendant 200 ms : aucun dissipateur.
- Un panneau en court-circuit ne risque rien : son courant est limité à Isc par construction.

## 4. Capteurs : calibre et précision

| Capteur | Calibre | Résolution | Précision (fiche) | Conclusion |
|---|---|---|---|---|
| INA219, `setCalibration_32V_2A` | 26 V max sur le bus, ≈ 3,2 A max | 4 mV ; 0,1 mA | ≈ ±0,5 à 1 % (gain) | Voc ≈ 22 V < 26 V : **marge ≈ 15 %**. Un panneau « 24 V » (Voc ≈ 40 V) détruirait le module. |
| DS18B20 | −55 à +125 °C | 0,0625 °C (12 bits) | ±0,5 °C entre −10 et +85 °C | Suffit (dos du panneau ≤ 80 °C) |
| BME280 | −40 à +85 °C ; 0-100 % HR | 0,01 °C | ±1 °C ; ±3 % HR | Air ambiant, sous abri ventilé |

**Comparer des panneaux entre eux** demande mieux que ±1 % : on fait une **intercalibration**
(tous les panneaux propres pendant 7 jours, essai E6). On calcule pour chaque panneau i un facteur
ki = Isc,i ÷ Isc,1 (moyenne des mesures entre 10 h et 14 h, ciel clair). Toutes les comparaisons
utilisent ensuite Isc,i ÷ ki. Cela corrige à la fois les écarts de fabrication des panneaux
(tolérance souvent ±3 %) et les écarts entre les INA219.

## 5. Perte due à la poussière et gain de chaque nettoyage

### Rapport de propreté (soiling ratio)

Avec G l'éclairement donné par la cellule de référence (§ 7) :

- Isc normalisé du panneau i : **Ii* = Isc,i ÷ (ki × G ÷ 1000)**, corrigé en température :
  Ii* ÷ (1 + 0,0005 × (Ti − 25)).
- **Rapport de propreté du panneau sale P2 : SR = I2* ÷ I1*** (P1 étant nettoyé par la brosse).
- **Perte due à la poussière : Lpoussière = (1 − SR) × 100 %**.
- On ne garde que les mesures entre 10 h et 14 h, G > 600 W/m², et on prend la **médiane du jour**
  (méthode de la norme IEC 61724-1) pour éliminer les nuages et l'ombre.

### Gain apporté par un nettoyage (mesure directe, sans capteur d'éclairement)

Juste avant et juste après un passage de brosse (≈ 1 minute d'écart), le panneau sale P2 ne change pas
et la lumière varie très peu. Avec r = Isc,1 ÷ Isc,2 :

**Gain du nettoyage = (r après ÷ r avant − 1) × 100 %**

Exemple : r avant = 1,00 (P1 aussi sale que P2), r après = 1,04, gain ≈ 4 %. On répète la mesure
3 fois avant et 3 fois après, et on refuse le résultat si la lumière (Isc de P2) a varié de plus de 1 %.

### Ordre de grandeur attendu

Dans les régions désertiques, la littérature donne des vitesses d'encrassement de **≈ 0,1 à 1 % par jour**
selon le vent, la poussière et l'humidité. **Aucune valeur propre à Djibouti n'est connue de l'équipe :
c'est précisément ce que le banc doit mesurer.** Valeur prise pour les exemples : s ≈ 0,3 %/jour (hypothèse).

## 6. Effet du refroidissement (panneau P3)

- Gain attendu : ΔP/P ≈ 0,40 %/°C × ΔT. Si le dissipateur collé au dos baisse la température de 3 à 8 °C
  (**estimation à vérifier**), le gain n'est que de **≈ 1 à 3 %**. Le banc dira si un refroidissement
  passif vaut son coût.
- Mesure : comparer P3 et P1 (même éclairement, mêmes nettoyages), avec leurs températures T3 et T1.
  Gain mesuré = (P3 ÷ k3P) ÷ P1 − 1, où k3P est le rapport des puissances P3 ÷ P1 mesuré **pendant
  l'intercalibration, avant le montage du dissipateur** (les deux panneaux encore identiques).
- Refroidissement par eau écarté : l'eau est rare et chère à Djibouti, et le sel laisse des dépôts.

## 7. Cellule de référence (mesure de l'éclairement)

- Petit panneau monocristallin ≈ 2 W « 6 V » (Isc ≈ 0,33 A), **court-circuité en permanence à travers
  l'INA219** (VIN+ ← +, VIN− → −) : l'INA219 lit directement son Isc, proportionnel à l'éclairement.
- G ≈ 1000 × Isc,ref ÷ Isc,ref,STC (Isc,ref,STC lu sur l'étiquette, puis corrigé par comparaison avec un
  pyranomètre si l'université en a un : **À compléter**).
- Elle est nettoyée **à la main une fois par semaine** (essuyage sec, 10 secondes) et en même temps que P1
  au début de la campagne. L'erreur due à sa propre poussière en une semaine est estimée à **≈ 1 à 2 %**
  (hypothèse s ≈ 0,1 à 0,3 %/jour) ; elle disparaît dans le calcul du gain de nettoyage (§ 5), qui
  n'utilise pas la cellule.

## 8. Mécanisme de nettoyage

| Grandeur | Calcul | Résultat (estimation) |
|---|---|---|
| Rangée à nettoyer | 3 panneaux 20 W côte à côte (≈ 0,45 × 0,35 m chacun) + jeux | ≈ 1,45 m × 0,35 m |
| Course du chariot | 1,45 m + 2 × 0,15 m de zone de parking | ≈ 1,75 m (rails de 1,8 m) |
| Effort à vaincre | frottement de la brosse ≈ 5 à 10 N + roulement du chariot ≈ 1 à 2 N | F ≈ 12 N |
| Couple sur la poulie GT2 20 dents (rayon ≈ 6,4 mm) | C = F × r = 12 × 0,0064 | ≈ 0,08 N·m ≈ 0,8 kg·cm ; avec marge × 3 : **≈ 2,5 kg·cm** |
| Vitesse visée | v = 0,1 m/s ; ω = v ÷ r = 15,6 rad/s | ≈ **150 tr/min** |
| Durée d'un aller-retour | 2 × 1,75 ÷ 0,1 | ≈ 35 s |
| Moteur retenu | motoréducteur 12 V ≈ 150 tr/min (type JGB37-520), couple de plusieurs kg·cm | Marge large |
| Énergie d'un passage | 12 V × ≈ 1 A × 35 s ≈ 420 J | ≈ **0,12 Wh** |
| Ombre sur les panneaux pendant le passage | ≈ 35 s une fois par jour au plus | négligeable (< 0,1 % de l'énergie du jour) |

Sécurité du mouvement : si le fin de course n'est pas atteint en **25 s** (course normale ≈ 17,5 s
+ marge), le moteur est coupé et une alarme est enregistrée (chariot bloqué, courroie cassée).

## 9. Bilan énergétique du boîtier (alimentation autonome)

| Consommateur | Puissance | Durée par jour | Énergie par jour |
|---|---|---|---|
| ESP32 avec Wi-Fi actif | ≈ 0,5 à 0,75 W (100 à 150 mA sous 5 V) | 24 h | ≈ 12 à 18 Wh |
| Capteurs, carte SD, horloge | ≈ 0,1 W | 24 h | ≈ 2,4 Wh |
| Convertisseur 12 → 5 V (rendement ≈ 85 %) | pertes | 24 h | ≈ 2 à 3 Wh |
| Moteur de nettoyage | ≈ 12 W | ≈ 35 s | ≈ 0,12 Wh |
| **Total** | | | **≈ 17 à 24 Wh/jour** (on retient 24 Wh) |

- **Batterie** : 3 jours d'autonomie → 3 × 24 = 72 Wh. Batterie **LiFePO4 12,8 V 6 Ah** = 77 Wh,
  utilisable à 80 % ≈ 61 Wh, soit ≈ 2,5 jours. Une 12,8 V 10 Ah (128 Wh, ≈ 102 Wh utilisables) donnerait ≈ 3,4 jours. Retenu : 6 Ah minimum,
  10 Ah si le budget le permet.
- **Panneau d'alimentation** : E ÷ (heures de plein soleil × rendement global) = 24 ÷ (5,5 × 0,6)
  ≈ 7,3 W. On prend **20 W** pour garder une marge face à la poussière (ce panneau n'est pas nettoyé
  par la brosse) et aux jours voilés.
- Option plus simple si une prise est disponible sur le toit (**À compléter**) : bloc secteur 12 V 2 A
  + la même batterie en secours. Les coupures de courant ne doivent pas interrompre la campagne d'un an.

## 10. Données enregistrées

- Une ligne par minute : date et heure, et pour chaque panneau U, I, P, T, Isc ; plus G, Tair, HR,
  tension batterie, état de la brosse. Environ 150 octets par ligne.
- 1 440 lignes par jour ≈ 216 ko/jour ≈ **79 Mo par an** : une carte microSD de 8 Go suffit très largement
  (une carte « endurance » ou « industrielle » supporte mieux la chaleur).
- Le programme d'origine garde 24 h en mémoire vive (1 440 points) : **perdu si le courant est coupé**.
  D'où l'ajout de la carte SD et d'une horloge DS3231 (heure juste même sans internet).

## 11. Structure et vent

- Surface exposée : 5 panneaux ≈ 0,8 m² (4 × 0,16 m² + cellule + panneau d'alimentation).
- Rafale de 25 m/s (90 km/h, hypothèse prudente) : F = ½ × ρ × v² × Cd × A
  = 0,5 × 1,15 × 625 × 1,2 × 0,8 ≈ **345 N** (≈ 35 kg-force).
- Il faut donc **lester ou fixer** la structure. Le lest doit résister à la fois au soulèvement
  (≈ 345 N ≈ 35 kg si tout l'effort tirait vers le haut) et au glissement : avec un frottement
  μ ≈ 0,5 sur le toit (hypothèse), il faut un poids ≥ 345 ÷ 0,5 ≈ 690 N ≈ 70 kg. Avec un coefficient de
  sécurité de 1,5 : **lest ≈ 100 kg réparti** (parpaings), ou fixation
  approuvée par les services de l'université (**À compléter**). On ne perce pas l'étanchéité d'un toit
  sans autorisation.
- Inclinaison : ≈ 15° plein sud pour tous les panneaux (bon compromis à 11,6° de latitude ; une pente un
  peu plus forte aide les rares pluies à nettoyer). La même inclinaison pour tous, sinon les comparaisons
  sont faussées.

## 12. Quand nettoyer ? (intérêt pour les installateurs)

Pour une installation de production quotidienne E (kWh), d'électricité valant p (FDJ/kWh), qui
s'encrasse de s (fraction par jour), et dont un nettoyage coûte C (FDJ) :

- La perte grandit en ligne droite : après t jours elle vaut s × t. Coût moyen par jour pour un intervalle T
  entre nettoyages : C ÷ T + s × E × p × T ÷ 2.
- Le minimum est atteint pour **T* = √(2 × C ÷ (s × E × p))**.

Exemple (toutes valeurs supposées) : toit de 3 kWc, E ≈ 3 × 5,5 × 0,8 ≈ 13,2 kWh/jour, p ≈ 50 FDJ/kWh,
s = 0,3 %/jour, C = 1 000 FDJ par nettoyage :
s × E × p = 0,003 × 13,2 × 50 ≈ 1,98 FDJ/jour² → T* = √(2 000 ÷ 1,98) ≈ **32 jours**.
La perte atteint alors ≈ 9,5 % juste avant le nettoyage (≈ 4,8 % en moyenne).

C'est pour cela que le banc doit **mesurer s** à Djibouti, saison par saison : T* en dépend directement.

### Seuil de déclenchement du nettoyage automatique du banc

Le banc nettoie la rangée P1-P3-P4 quand la perte estimée de P1 dépasse un seuil réglable
`SEUIL_NETTOYAGE_PCT` (valeur de départ : **3 %**), calculée comme la baisse de I1* (Isc normalisé par la
cellule de référence) depuis le dernier nettoyage, médiane de 10 h à 14 h sur **2 jours clairs consécutifs**,
et au plus un nettoyage par jour. Le seuil sera ajusté après les premiers mois de mesures.
