# E-10 · La batterie de sable

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (projets d'exploration scientifique).

> **Question posée :** le sable peut-il conserver la chaleur du jour pour la restituer la nuit ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important :** le cœur de la batterie monte à **300 °C, voire 400 °C**, et le fil chauffant à plus de
> **600 °C** (estimation : ≈ 600-800 °C). Une fois chargée, elle reste brûlante **plus de 24 heures**, même quand on ne voit rien.
> **Aucun essai au-dessus de 150 °C sans la présence d'un encadrant, jamais de chauffe sans surveillance,
> jamais de récipient fermé hermétiquement, extincteur à portée de main** (rubrique 13).

## Sommaire

1. [Fiche d'identité](#1-fiche-didentité)
2. [Problème et contexte](#2-problème-et-contexte)
3. [Objectif et cahier des charges](#3-objectif-et-cahier-des-charges)
4. [Principe de fonctionnement](#4-principe-de-fonctionnement)
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
8. [Alimentation et câblage](#8-alimentation-et-câblage)
9. [Fabrication et mécanique](#9-fabrication-et-mécanique) (détail : [`docs/fabrication.md`](docs/fabrication.md))
10. [Programme](#10-programme)
11. [Plan de réalisation](#11-plan-de-réalisation)
12. [Essais](#12-essais) (fiches : [`docs/essais.md`](docs/essais.md))
13. [Sécurité](#13-sécurité)
14. [Coût, énergie et impact](#14-coût-énergie-et-impact)
15. [Entretien et durabilité](#15-entretien-et-durabilité)
16. [Résultats et conclusion](#16-résultats-et-conclusion)
17. [Journal d'avancement](#17-journal-davancement)
18. [Références et licences](#18-références-et-licences)

## 1. Fiche d'identité

| | |
|---|---|
| Code | **E-10** |
| Titre | La batterie de sable |
| Catégorie | II : projets d'exploration scientifique |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Ambitieuse** : le principe est simple, mais la maîtrise des hautes températures est exigeante |
| Points de vigilance (dossier) | **Isolation thermique** ; **sécurité liée aux hautes températures** |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 687 USD ≈ 122 000 FDJ si l'alimentation de laboratoire et le panneau solaire sont prêtés par l'université ; ≈ 867 USD ≈ 154 000 FDJ si tout est acheté. Ajouter ≈ 15 % d'imprévus. Frais de port et de douane non compris (rubrique 7) |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Chaîne de mesure (thermocouples, puissance) étalonnée ; programme d'enregistrement | À faire |
| 2 | Sable local préparé (lavé, tamisé, séché) et caractérisé (densité, humidité, capacité thermique) | À faire |
| 3 | Petite maquette (≈ 2 kg de sable) jusqu'à 150 °C : valider la résistance chauffante et la mesure | À faire |
| 4 | Batterie complète (≈ 20 kg de sable, isolée) : paliers 150 °C, 250 °C puis 300 °C ; mesure des pertes | À faire |
| 5 | Restitution par flux d'air : température et puissance de l'air chaud, durée | À faire |
| 6 | Cycle complet jour / nuit chargé par un panneau solaire ; bilan énergétique ; démonstration | À faire |
| 7 | Bonus : 400 °C, comparaison de plusieurs sables locaux, isolation renforcée | À faire |

## 2. Problème et contexte

### Ce que le projet cherche à montrer

Une batterie au lithium stocke de l'**électricité**. Une batterie de sable stocke de la **chaleur** : on
chauffe du sable avec de l'électricité solaire quand il y en a trop (en milieu de journée), puis on
récupère cette chaleur plus tard (le soir, la nuit) en faisant passer de l'air dans le sable.

Le projet est un **projet d'exploration** : il transforme une loi du cours (la chaleur stockée vaut
`Q = m · c · ΔT`, et elle s'échappe à travers l'isolant selon la loi de Fourier) en une démonstration
**mesurée**. Il répond à trois questions chiffrées :

1. Quelle **température** peut-on atteindre et à quelle vitesse ?
2. Combien de **temps** le sable garde-t-il sa chaleur, et combien en perd-il **par heure** ?
3. Peut-on récupérer cette chaleur la nuit à une température utile pour la **cuisson** (≥ 150 °C) ou
   pour un **procédé** (séchage, eau chaude) ?

### Pourquoi à Djibouti

- **L'électricité est chère** : environ **0,28 USD le kWh en 2022** (≈ 50 FDJ), contre ≈ 0,05 USD en
  Éthiopie voisine (Africa Energy Portal). Le pays dépend fortement de l'électricité importée (Trésor
  français, fiche Djibouti).
- **Le soleil est abondant** : de l'ordre de 5,5 à 6 kWh/m² par jour sur un plan horizontal (ordre de
  grandeur, à vérifier sur le Global Solar Atlas pour le lieu exact). Un panneau solaire produit beaucoup
  à midi, quand on en a le moins besoin, et rien le soir.
- **Les batteries électrochimiques souffrent de la chaleur** : à 35-45 °C, une batterie au lithium ou au
  plomb vieillit beaucoup plus vite. Le dossier de présentation fixe cette priorité : « stocker l'énergie
  sans dépendre de batteries qui souffrent de la chaleur ». Le sable, lui, ne vieillit pas, ne brûle pas
  et ne coûte presque rien.
- **Le sable et la roche volcanique (basalte) sont disponibles sur place.** Le projet mesurera ce que vaut
  un **sable local**.

### Ce qui existe déjà

| Solution | Principe | Ce qu'on en retient |
|---|---|---|
| **Polar Night Energy** (Finlande) | Première batterie de sable commerciale à Kankaanpää (2022) : de l'ordre de **100 t de sable**, ≈ 8 MWh, chauffée vers 500-600 °C par des résistances qui chauffent de l'air ; l'air circule dans des tubes noyés dans le sable. Une version bien plus grande (≈ 100 MWh, roche concassée) a suivi à Pornainen (ordres de grandeur annoncés par l'entreprise) | Le principe marche à grande échelle ; plus la batterie est grande, plus elle garde sa chaleur longtemps (des semaines) |
| **NREL** (États-Unis), stockage par particules | Particules de silice chauffées à très haute température (> 1 000 °C) pour refaire de l'électricité | Le sable supporte des températures que l'eau ne supporte pas |
| **Cuiseurs à stockage de chaleur** (pierres, briques, huile) | Une masse chauffée le jour sert à cuire le soir | Même idée, à l'échelle d'une cuisine |
| **Chauffe-eau à accumulation** | Eau chauffée à 60-80 °C, stockée dans un ballon isolé | L'eau stocke plus par kilogramme, mais ne dépasse pas 100 °C sans pression |

**Ce que le projet apporte :** une petite batterie de sable **instrumentée**, construite avec les moyens de
l'université, qui donne des **mesures réelles** (température, durée de conservation, pertes par heure,
chaleur restituée) avec un **sable de Djibouti**, et une méthode pour **extrapoler** à une batterie plus
grande.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** construire un réservoir isolé d'environ 20 kg de sable local, le chauffer à
300 °C avec de l'électricité (solaire ou de laboratoire), mesurer combien de chaleur il perd par heure
et combien il peut en restituer par un flux d'air, puis en déduire s'il peut fournir la nuit une chaleur
de cuisson ou de procédé.

| N° | Exigence | Valeur visée | Comment on la vérifie |
|---|---|---|---|
| X1 | Température atteinte au cœur du sable | **≥ 300 °C** (bonus : 400 °C) | Essais E6, E7 (E11 pour 400 °C) |
| X2 | Durée de charge de 35 °C à 300 °C | ≤ 8 h avec un circuit de ≈ 300 W (≈ 6,3 h estimées, ≈ 7 h avec les écarts de température dans le sable) | Essai E7 |
| X3 | Pertes thermiques mesurées | Coefficient de pertes `UA` (W/K) et pertes par heure à 150, 250 et 300 °C, à ± 15 % près ; estimation ≈ 120 W à 300 °C | Essais E6, E7, E8 |
| X4 | Durée de conservation | Après 12 h sans soutirage, cœur **≥ 120 °C** (estimation ≈ 127 °C : marge faible) | Essai E8 |
| X5 | Restitution à la demande | Air en sortie **≥ 150 °C pendant ≥ 1 h**, puissance restituée mesurée | Essai E9 |
| X6 | Bilan énergétique | Énergie fournie = énergie stockée + pertes + énergie restituée, à ± 15 % près | Essais E7, E10 |
| X7 | Charge solaire | Charge par un panneau solaire sans onduleur, sur une journée ; la température atteinte et l'énergie stockée sont **mesurées** (estimation : ≈ 180-200 °C avec un panneau, rubrique 14) | Essai E10 |
| X8 | Paroi extérieure | **≤ 60 °C** partout quand le cœur est à 300 °C (hors sorties de tube, protégées) | Essai E7 (thermomètre infrarouge) |
| X9 | Sécurité | Coupure logicielle **et** coupure matérielle indépendante ; arrêt d'urgence manuel ; aucune pression possible | Essais E0, S0, E5 |
| X10 | Mesures | Températures enregistrées toutes les 10 s pendant ≥ 36 h sans trou | Essai E8 (fichier CSV) |

**Contraintes :**

- **Budget** : ≈ 687 à 867 USD estimés (rubrique 7) ; budget disponible : à compléter.
- **Taille et masse** : ≈ Ø 50 cm × 55 cm et ≈ 45-50 kg une fois rempli (estimation : sable 20 kg, marmite 3 kg, isolants ≈ 8 kg, enveloppe ≈ 10-15 kg, pieds) : se déplace à deux,
  **à froid uniquement**.
- **Climat** : air ambiant de 25 à 45 °C ; poussière ; air salin (corrosion de l'enveloppe et des
  bornes) ; humidité de l'air la nuit en bord de mer (le sable froid reprend de l'humidité).
- **Sécurité** : hautes températures, résistance chauffante, courant continu de 10 A (rubrique 13).
- **Délai** : à compléter (dates de présentation et de soutenance).

## 4. Principe de fonctionnement

### En une image

```
   JOUR (charge)                                   NUIT (restitution)

   panneau solaire ─► fil chauffant noyé            ventilateur ─► air froid (35 °C)
   (ou alim. labo)    dans le sable                                   │
                          │                                           ▼
                          ▼                            tube de cuivre en spirale dans le sable
                 sable à 300 °C, bien isolé                           │
                 (la chaleur reste dedans)                            ▼
                                                        air chaud (150-250 °C) ─► cuisson, séchage
```

### Étape par étape

1. **Charge.** Un courant traverse un fil résistant (Kanthal A1) enfilé dans des perles de céramique et
   noyé dans le sable. Le fil chauffe par effet Joule (`P = U²/R`) et cède sa chaleur au sable qui
   l'entoure. Le sable monte en température lentement, couche par couche.
2. **Stockage.** Le sable est entouré de 10 cm d'isolant (couverture de fibres bio-solubles côté chaud,
   laine de roche côté froid). La chaleur s'échappe quand même, mais lentement.
3. **Restitution.** Un ventilateur pousse de l'air ambiant dans un tube de cuivre enroulé en spirale dans
   le sable. L'air se réchauffe en traversant le tube et ressort chaud. En réglant la vitesse du
   ventilateur, on règle la puissance et la température de l'air.
4. **Mesure.** Six thermocouples (T1 à T6) dans le sable, sur le fil chauffant et dans l'air de sortie, des sondes
   pour l'air ambiant et la paroi, et un wattmètre continu sont lus par un ESP32 qui enregistre tout
   toutes les 10 secondes.

### Les formules utiles

- **Chaleur stockée** : `Q = m · c · ΔT` avec `m` la masse (kg), `c` la capacité thermique massique
  (J/(kg·K)) et `ΔT` l'écart de température (K). Sable sec : `c ≈ 800 J/(kg·K)` (0,75 à 0,85 selon le
  sable ; à mesurer, essai E2). Pour tout le réservoir on utilise la **capacité thermique totale**
  `C = Σ m·c` (J/K) : sable, marmite, tube, perles.
- **Effet Joule** : `P = U · I = U²/R = R · I²`.
- **Pertes à travers l'isolant** : `P_pertes = UA · (T − T_air)`, avec `UA` (W/K) le coefficient de
  pertes global. Pour une couche cylindrique d'isolant : `R_th = ln(r_ext/r_int) / (2π · k · H)` ; pour
  une couche plane : `R_th = e / (k · A)` ; `UA = 1 / R_th` (résistances en série qui s'additionnent).
- **Refroidissement** (sans chauffe ni soutirage) : `C · dT/dt = −UA · (T − T_air)`, donc
  `T(t) = T_air + (T_0 − T_air) · e^(−t/τ)` avec la **constante de temps** `τ = C / UA`. Mesurer la
  courbe de refroidissement donne `τ`, donc `UA = C / τ`.
- **Charge** (puissance `P` constante) : `T(t) = T_air + (P/UA) · (1 − e^(−t/τ))`. Durée pour atteindre
  `T` : `t = τ · ln[(P/UA) / (P/UA − (T − T_air))]`.
- **Chaleur emportée par l'air** : `P_air = ṁ · c_p,air · (T_sortie − T_entrée)` avec `ṁ` le débit massique
  (kg/s) et `c_p,air ≈ 1 005 J/(kg·K)`.
- **Diffusion de la chaleur dans le sable** : le sable conduit mal (`k ≈ 0,2 à 0,35 W/(m·K)` sec). Le
  temps pour que la chaleur traverse une épaisseur `L` est de l'ordre de `L² / α` avec la diffusivité
  `α = k / (ρ · c) ≈ 2,4 × 10⁻⁷ m²/s`. Pour 2,5 cm : ≈ 45 min ; pour 14 cm : ≈ 23 h. **C'est pour cela
  que le fil chauffant doit être réparti dans tout le sable** et pas seulement au centre.

### Schéma bloc

```
 ENTRÉES                        TRAITEMENT                               SORTIES
 panneau solaire / alim. 30 V ─► arrêt d'urgence ─► fusible ─► contacteur ─► relais statique ─► fil chauffant
 consigne (moniteur série)    ─► ESP32 : machine d'états, régulation, sécurités ─► ventilateur (PWM)
 6 thermocouples (MAX31855)   ─►   ▲                                        ─► carte microSD (CSV)
 3 sondes DS18B20             ─►   │                                        ─► moniteur série
 wattmètre PZEM-017 (RS485)   ─►   │                                        ─► LED d'alarme
 thermostat indépendant (REX-C100 + thermocouple) ─► coupe le contacteur, sans passer par l'ESP32
```

## 5. Choix de conception

| Question | Options étudiées | Critères | Option retenue et pourquoi |
|---|---|---|---|
| Matériau de stockage | Eau ; huile ; briques ; sable ; gravier de basalte | Température possible, prix, disponibilité, sécurité | **Sable local** (sujet du projet), basalte concassé en comparaison bonus. L'eau ne dépasse pas 100 °C sans pression ; l'huile chaude est inflammable |
| Température maximale | 150 °C ; 300 °C ; 400 °C ; 600 °C | Chaleur utile, tenue des matériaux, sécurité | **300 °C** comme objectif, **400 °C** au maximum en bonus. Au-delà : marmite, cuivre et bornes souffrent, et le risque augmente sans gain utile pour la démonstration |
| Façon de chauffer | Résistance de four tubulaire au centre ; cartouches chauffantes ; air chaud soufflé ; **fil Kanthal dans des perles céramique réparti en couches** | Répartition de la chaleur, température du fil, simplicité | **Fil Kanthal en perles réparti en 4 couches.** Le sable conduit mal : une résistance unique au centre serait à plus de 1 000 °C pour 300 W (calcul dans `docs/calculs.md`). Le fil réparti chauffe peu par mètre (≈ 130 W/m) |
| Source d'électricité | Réseau 230 V direct ; alimentation de laboratoire 30 V / 10 A ; panneau solaire direct | Sécurité, mesure, lien avec le solaire | **Très basse tension continue (< 60 V)** : alimentation de laboratoire pour les essais contrôlés, **panneau solaire en direct** (sans onduleur ni batterie) pour la démonstration. Pas de 230 V dans le sable |
| Nombre de circuits | 1 circuit ; 2 circuits identiques | Puissance, souplesse | **2 circuits identiques A et B (≈ 2,95 Ω chacun)**. Un seul suffit (≈ 300 W) ; les deux ensemble, sur deux sources, donnent ≈ 560 W (2 × 280 W) et divisent par plus de deux la durée de charge (≈ 2,7 h au lieu de ≈ 6,3 h pour 300 °C) |
| Restitution | Air soufflé dans le sable en vrac ; **air dans un tube enterré** ; eau dans un serpentin | Propreté, sécurité, mesure | **Air dans un tube de cuivre en spirale.** Pas de poussière soufflée, pas de vapeur sous pression (l'eau dans un tube à 300 °C ferait exploser le tube) |
| Ventilateur | Ventilateur axial de PC ; soufflante radiale 12 V ; soufflante brushless haute pression | Pression disponible face aux pertes de charge du tube (≈ 1 kPa) | **Soufflante brushless 12 V à haute pression (type WS7040, ≈ 4 kPa)**. Un ventilateur de PC ne donne que quelques dizaines de pascals |
| Récipient intérieur | Seau galvanisé ; fût de récupération ; **marmite en inox ≈ 20 L** ; caisson soudé | Tenue à 400 °C, disponibilité, pas de fumées | **Marmite en inox** : facile à trouver, sans soudure, ne dégage rien. Le galvanisé est refusé (le zinc dégage des fumées toxiques et fond à 419 °C) |
| Isolation | Laine de verre ; polystyrène ; laine de roche ; fibre céramique réfractaire ; **fibres bio-solubles (AES)** + laine de roche | Température de service, santé, prix | **5 cm de couverture AES (côté chaud, tenue ≈ 1 100 °C) + 5 cm de laine de roche haute densité (côté froid)**. La fibre céramique réfractaire (RCF) est classée cancérogène ; le polystyrène fond ; la laine de verre ne tient que vers 250 °C |
| Capteurs de température | Thermistances CTN ; DS18B20 ; **thermocouples K + MAX31855** | Plage jusqu'à 700 °C | **Thermocouples K gainés inox + MAX31855** dans le chaud ; **DS18B20** pour l'air ambiant, l'air d'entrée et la paroi (< 125 °C) |
| Mesure de puissance | INA219 (26 V max) ; INA226 (36 V max) ; **PZEM-017** (0-300 V continu, shunt externe) | Tension à vide d'un panneau (≈ 38-45 V) | **PZEM-017 + shunt 50 A**, lu en RS485 (Modbus). L'INA219 et l'INA226 seraient détruits par la tension à vide du panneau |
| Coupure | Relais statique seul ; **relais statique + contacteur commandé par un thermostat indépendant** | Un relais statique qui claque reste souvent **fermé** | **Double coupure** : relais statique piloté par l'ESP32 + contacteur continu piloté par un thermostat REX-C100 indépendant + interrupteur d'arrêt d'urgence |

**Ce qui a été écarté et pourquoi** (pour ne pas reposer la question) :

- **Chauffer en 230 V dans le sable** : risque d'électrocution si une perle casse et que le fil touche la
  marmite. On reste sous 60 V continu.
- **Eau ou vapeur comme fluide de restitution** : un tube d'eau dans du sable à 300 °C devient une bombe
  de vapeur.
- **Couvercle étanche** : l'humidité résiduelle du sable se transforme en vapeur. Le couvercle a toujours
  un **évent**.
- **Refaire de l'électricité avec la chaleur** (moteur Stirling, thermoélectricité) : hors sujet ici, et
  rendement très faible à 300 °C. Le projet E-08 traite du moteur Stirling.
- **Régulateur MPPT** pour le panneau : inutile si la résistance est adaptée au panneau (`R ≈ U_mp/I_mp`),
  ce qui donne déjà ≈ 90-95 % de la puissance maximale (à vérifier, essai E10).

## 6. Dimensionnement et calculs

Détail de chaque calcul, avec les hypothèses : [`docs/calculs.md`](docs/calculs.md). Résumé :

### Réservoir

| Grandeur | Hypothèse ou formule | Résultat (estimation) |
|---|---|---|
| Marmite inox | Ø intérieur ≈ 28 cm, hauteur ≈ 30 cm | ≈ 18 L |
| Sable | ≈ 13 L, masse volumique apparente ≈ 1 550 kg/m³ | **≈ 20 kg** (hauteur ≈ 21 cm) ; à peser |
| Capacité thermique | Sable 20 × 800 + marmite 3 × 500 + tube ≈ 500 + perles, fil, cage ≈ 350 J/K | **C ≈ 18,35 kJ/K** |
| Chaleur stockée de 35 à 150 °C | `C · ΔT` = 18 350 × 115 | ≈ 2,1 MJ ≈ **0,59 kWh** |
| de 35 à 250 °C | 18 350 × 215 | ≈ 3,9 MJ ≈ **1,10 kWh** |
| de 35 à 300 °C | 18 350 × 265 | ≈ 4,9 MJ ≈ **1,35 kWh** |
| de 35 à 400 °C | 18 350 × 365 | ≈ 6,7 MJ ≈ **1,86 kWh** |

### Isolation et pertes

| Grandeur | Hypothèse ou formule | Résultat (estimation) |
|---|---|---|
| Paroi latérale | 5 cm AES (`k ≈ 0,08`) + 5 cm laine de roche (`k ≈ 0,05`), H = 0,30 m | ≈ 2,0 + 2,5 = 4,5 K/W |
| Fond + couvercle | 10 cm chacun, surface ≈ 0,10 m² | ≈ 8,1 K/W pour les deux |
| Ponts thermiques (sorties de fil, de tube, de sondes) | + 30 % | — |
| **Coefficient de pertes** | `UA ≈ (1/4,5 + 1/8,1) × 1,3` | **UA ≈ 0,45 W/K** (fourchette 0,3 à 0,7) |
| Pertes par heure à 150 / 250 / 300 / 400 °C | `UA · (T − 35)` | ≈ 52 / 97 / **120** / 164 Wh par heure |
| Constante de temps | `τ = C / UA` = 18 350 / 0,45 | **τ ≈ 11,3 h** (le réservoir perd ≈ 9 % par heure de la chaleur au-dessus de l'ambiante) |
| Après 12 h depuis 300 °C | `35 + 265 · e^(−12/11,3)` | **≈ 127 °C** au cœur (modèle à une seule température) |
| Paroi extérieure à 300 °C | 120 W sur ≈ 1,25 m², `h ≈ 10 W/(m²·K)` | ≈ 10 K au-dessus de l'air (≈ 45 °C), à l'ombre |

### Chauffage

| Grandeur | Hypothèse ou formule | Résultat (estimation) |
|---|---|---|
| Résistance d'un circuit | Kanthal A1 Ø 1,2 mm (1,28 Ω/m), 2,3 m | **≈ 2,95 Ω** |
| Alimentation de laboratoire 30 V / 10 A | `P = U²/R` limitée à 10 A | ≈ **295 W** (10 A) |
| Panneau ≈ 330 Wc (U_mp ≈ 32 V, I_mp ≈ 10 A, à vérifier) | point de fonctionnement sur la résistance | ≈ 300 W en plein soleil (≈ 90-95 % de la puissance maximale) ; **beaucoup moins quand le soleil baisse** (≈ 130 W à 60 % de soleil, ≈ 14 W à 20 %, simulation) |
| Charge linéique et surfacique du fil | 300 W / 2,3 m ; 300 W / (π · d · L) | ≈ 130 W/m ; ≈ 3,5 W/cm² (fil à ≈ 600-800 °C, admissible pour le Kanthal A1 jusqu'à 1 400 °C) |
| Durée de charge 35 → 300 °C, 1 circuit (≈ 280 W utiles) | `t = τ · ln[(P/UA)/(P/UA − ΔT)]` | **≈ 6,3 h** (150 °C : 2,3 h ; 250 °C : 4,8 h ; 400 °C : 10,0 h) ; ≈ 10-20 % de plus en réalité |
| Même chose, 2 circuits (≈ 560 W) | idem | ≈ 2,7 h (400 °C : ≈ 3,9 h) |
| Énergie électrique pour une charge à 300 °C (1 circuit) | 280 W × 6,3 h | ≈ 1,75 kWh (dont ≈ 1,35 stocké, ≈ 0,4 perdu) |

### Restitution par l'air

| Grandeur | Hypothèse ou formule | Résultat (estimation) |
|---|---|---|
| Tube | Cuivre recuit Ø 12 mm (intérieur ≈ 10,4 mm), ≈ 4,2 m dont ≈ 3,6 m dans le sable | Surface d'échange ≈ 0,14 m² |
| Débit d'air nominal | ≈ 0,75 L/s ≈ 2,7 m³/h (≈ 0,9 g/s) | Vitesse ≈ 9 m/s à froid |
| Pertes de charge | `ΔP = f · (L/D) · ρv²/2`, `f ≈ 0,036` | ≈ 0,7 à 0,9 kPa : soufflante haute pression nécessaire |
| Efficacité de l'échangeur au départ | `NTU ≈ 3` → `ε = 1 − e^(−NTU)` | ≈ 0,95 : l'air sort presque à la température du sable qui touche le tube |
| Puissance au départ (sable à 300 °C) | `ṁ · c_p · ε · (300 − 35)` = 0,87 × 0,95 × 265 | ≈ 220 W (air de sortie ≈ 285 °C), puis décroissante (le sable près du tube s'appauvrit ; la chaleur du centre arrive lentement) |
| Chaleur récupérable de 300 à 100 °C | `C · 200 K` = 18 350 × 200 | ≈ 1,0 kWh au plus ; la part réellement récupérée sera **mesurée** (essai E9) |

### Bilan d'énergie de l'électronique

ESP32 ≈ 0,5 W, capteurs ≈ 0,2 W, soufflante 12 V ≈ 2 à 10 W selon la vitesse, thermostat REX-C100 ≈ 3 W,
bobine du contacteur ≈ 2 à 5 W : **≈ 10 à 20 W au total**, négligeable devant les 300 W de chauffe
(estimation).

## 7. Matériel (nomenclature)

Détail (caractéristiques, rôle, prix estimé, matériel à éviter) : [`docs/materiel.md`](docs/materiel.md).
**Tous les prix sont des estimations** (prix en ligne courants, convertis à 1 USD ≈ 177,7 FDJ), hors port
et douane. **Rien n'est commandé.** Les fournisseurs à Djibouti sont à compléter.

| Poste | Contenu principal | Prix estimé |
|---|---|---|
| Électronique et mesure | ESP32, 7 MAX31855 (6 + 1 de rechange) + 7 thermocouples K gainés inox, 4 DS18B20, PZEM-017 + shunt 50 A, 2 MAX485, lecteur microSD, boîtier IP54 | ≈ 142 USD |
| Puissance et sécurité électrique | 2 relais statiques DC-DC + dissipateurs, contacteur continu, thermostat REX-C100 + thermocouple, interrupteur-sectionneur continu, fusibles gPV 15 A, câbles, boutons marche / arrêt | ≈ 129 USD |
| Chauffage | Fil Kanthal A1 Ø 1,2 mm (10 m), ≈ 500 perles céramique, borniers céramique | ≈ 41 USD |
| Restitution | Tube cuivre recuit Ø 12 mm (5 m), soufflante brushless 12 V type WS7040, alimentation 12 V / 3 A, module MOSFET, raccords, filtre (anémomètre optionnel : + 20 USD) | ≈ 78 USD |
| Réservoir et isolation | Marmite inox ≈ 20 L, enveloppe métallique ≈ Ø 50 cm, couverture AES, laine de roche, tiges filetées inox, peinture haute température, sable | ≈ 162 USD |
| Sécurité et outils de mesure | Gants EN 407, lunettes, masques FFP2, extincteur CO₂ 2 kg, couverture anti-feu, thermomètre infrarouge (≥ 550 °C), peson 40 kg, balance, thermos | ≈ 135 USD |
| **Total (alimentation et panneau prêtés)** | | **≈ 687 USD ≈ 122 000 FDJ** |
| Alimentation de laboratoire 30 V / 10 A (≈ 70 USD) et panneau solaire ≈ 330 Wc + câbles MC4 (≈ 110 USD), si à acheter | | ≈ 180 USD |
| **Total (tout acheté)** | | **≈ 867 USD ≈ 154 000 FDJ** |
| Imprévus conseillés (+ 15 %) | | ≈ 100 à 130 USD |
| Budget réel | Factures | À compléter |

**Outillage nécessaire** : fer à souder, multimètre (avec mesure de faible résistance), pince à sertir,
cintreuse à ressort pour tube cuivre 12 mm, coupe-tube, perceuse et forets métal (scie cloche pour le
couvercle), cisaille à tôle, tournevis et clés, balance de cuisine (≤ 5 kg, ± 1 g), seaux et tamis pour
le sable, imprimante 3D (PETG) pour le boîtier électronique. Disponibilité au fablab : **à compléter**.

**Matériel refusé** (détail dans `docs/materiel.md`) : seau ou tôle galvanisés, fibre céramique
réfractaire (RCF), polystyrène et mousse polyuréthane, laine de verre côté chaud, câble isolé PVC ou
PTFE dans les zones chaudes, thermistances CTN et DS18B20 dans le sable, INA219 / INA226 sur le panneau,
relais automobile pour couper le courant continu, ventilateur de PC, PLA, bois au contact des parties
chaudes, sable de plage non lavé.

## 8. Alimentation et câblage

### Sources d'énergie

| Source | Tension | Courant | Usage |
|---|---|---|---|
| Alimentation de laboratoire 30 V / 10 A (branchée sur 230 V) | 0-30 V continu | ≤ 10 A | Essais contrôlés (E3 à E9) sur le circuit A |
| Panneau solaire ≈ 330 Wc (caractéristiques à relever sur l'étiquette) | U_mp ≈ 32 V, U_co ≈ 38-40 V (à vérifier) | I_mp ≈ 10 A | Démonstration solaire (E10) ; un second panneau pour le circuit B (bonus) |
| Alimentation 12 V / 3 A | 12 V | ≤ 1,5 A | Soufflante, bobine du contacteur ; régulateur 5 V (ou USB) pour l'ESP32 |
| Secteur 230 V | 230 V | — | Alimentation de laboratoire et thermostat REX-C100 **uniquement**, hors du réservoir |

**Panneau à 72 cellules** (U_mp ≈ 37-40 V) : la résistance de 2,95 Ω le ferait travailler loin de son
point de puissance maximale (≈ 80 % seulement). Dans ce cas, allonger le fil d'un circuit pour viser
`R ≈ U_mp / I_mp` (≈ 3,8 Ω, soit ≈ 3,0 m de Kanthal Ø 1,2 mm) : **à décider quand les panneaux de
l'université seront connus.** Ne jamais dépasser **60 V continu** à vide (pas de panneaux en série).

### Chaîne de puissance d'un circuit (dans l'ordre)

```
 (+) source ──► interrupteur-sectionneur DC 32 A (arrêt d'urgence) ──► fusible gPV 15 A
            ──► contacteur continu (bobine 12 V commandée par le thermostat REX-C100)
            ──► wattmètre PZEM-017 (shunt 50 A sur le −)
            ──► relais statique DC-DC (commandé par l'ESP32) ──► borne céramique ──► fil Kanthal (circuit A)
 (−) source ◄───────────────────────────────── shunt ◄──────── borne céramique ◄──┘
```

Le circuit B est identique (son propre fusible, son propre relais statique), derrière le même contacteur
et le même arrêt d'urgence s'il est utilisé.

### Protections

- **Arrêt d'urgence** : interrupteur-sectionneur pour courant continu (type sectionneur photovoltaïque
  ≥ 32 A, ≥ 60 V DC), à portée de main, coupe le + de la source. Un interrupteur prévu pour l'alternatif
  ne coupe pas sûrement un courant continu (l'arc ne s'éteint pas).
- **Fusible gPV 15 A** (porte-fusible 10 × 38) par circuit : protège les câbles. Les fusibles de voiture
  sont limités à 32 V : refusés avec un panneau dont la tension à vide approche 40 V.
- **Double coupure thermique** : (1) l'ESP32 coupe le relais statique ; (2) le **thermostat REX-C100**,
  avec **son propre thermocouple**, ouvre le contacteur si la température près du fil dépasse
  **650 °C** (réglage à valider), même si l'ESP32 est planté ou si le relais statique est resté fermé.
- **Masse** : la marmite et l'enveloppe métallique sont reliées à la **terre** du secteur (fil vert-jaune
  vers la prise de l'alimentation de laboratoire). Le circuit chauffant reste **flottant** (non relié à
  la marmite) ; contrôle d'isolement au multimètre avant chaque essai (> 1 MΩ entre fil et marmite).
- **Câbles** : 4 mm² (câble solaire) côté panneau, 2,5 mm² silicone ou fibre de verre côté résistance ;
  cosses serties (pas de domino plastique près du chaud).
- **Masses communes** : le − du 12 V, le GND de l'ESP32, du MAX485 et du module MOSFET sont reliés. Le −
  du circuit chauffant n'est **pas** relié au GND de l'ESP32 (le PZEM-017 est isolé côté RS485).

### Tableau des broches de l'ESP32 (prévu, à valider à l'essai E0)

| Broche ESP32 | Branché sur | Remarque |
|---|---|---|
| GPIO 18 | SCK commun (6 × MAX31855 + microSD) | Bus SPI (VSPI) |
| GPIO 19 | MISO commun (6 × MAX31855 + microSD) | Vérifier que le module microSD libère bien MISO |
| GPIO 23 | MOSI (microSD seulement) | Les MAX31855 n'ont pas de MOSI |
| GPIO 4 | CS du thermocouple T1 : cœur, centre, mi-hauteur | |
| GPIO 13 | CS de T2 : mi-rayon (r ≈ 7 cm), mi-hauteur | |
| GPIO 14 | CS de T3 : près de la paroi (r ≈ 12,5 cm), mi-hauteur | |
| GPIO 25 | CS de T4 : haut du sable, centre (h ≈ 19 cm) | |
| GPIO 26 | CS de T5 : sur une perle du fil chauffant (couche 2 pour le circuit B ; **couche 1 si seul le circuit A est utilisé**, pour qu'elle touche un fil sous tension : `docs/fabrication.md`, étape 5) | Sécurité du fil |
| GPIO 27 | CS de T6 : air en sortie du tube | |
| GPIO 5 | CS de la carte microSD | Broche de démarrage, tirée au niveau haut : correcte pour un CS |
| GPIO 32 | Bus 1-Wire : 3 × DS18B20 (air ambiant, air d'entrée, paroi extérieure) | Résistance de tirage 4,7 kΩ vers 3,3 V |
| GPIO 16 / 17 | RX2 / TX2 vers le MAX485 (RO / DI) | Liaison RS485 vers le PZEM-017 (9 600 bauds, Modbus RTU) |
| GPIO 33 | DE + RE du MAX485 | Sens de la liaison |
| GPIO 22 | Commande du relais statique, circuit A | Via le module ou directement si le relais accepte 3 V |
| GPIO 21 | Commande du relais statique, circuit B | |
| GPIO 15 | PWM de la soufflante | Broche de démarrage : vérifier que la soufflante ne démarre pas au boot ; sinon ajouter un tirage vers le bas (10 kΩ) sur l'entrée du module MOSFET (GPIO 2 est pris par la LED) |
| GPIO 34 | Tachymètre de la soufflante (entrée seule) | Tirage externe 10 kΩ vers 3,3 V |
| GPIO 35 | Bouton « arrêt logiciel » (entrée seule) | Tirage externe 10 kΩ, appui = 0 |
| GPIO 2 | LED d'alarme (LED de la carte) | |
| GPIO 36 (VP) | Contact auxiliaire du contacteur (lecture : contacteur fermé ou non) | Via un pont diviseur 12 V → 3,3 V |

Le thermostat REX-C100 et son thermocouple (T7, sur une perle de la couche 3, circuit A) **ne passent pas
par l'ESP32** : c'est voulu (6 MAX31855 pour T1 à T6 ; T7 se lit sur l'afficheur du REX-C100).

## 9. Fabrication et mécanique

Étapes détaillées, réglages et contrôles : [`docs/fabrication.md`](docs/fabrication.md). Résumé :

```
            couvercle : AES 5 cm + laine de roche 5 cm + tôle, évent Ø 10 mm
        ┌───────────────────────────────────────────────┐
        │  enveloppe acier Ø ≈ 50 cm, peinte en blanc    │
        │   ┌──────────── laine de roche 5 cm ───────┐   │
        │   │  ┌────────── couverture AES 5 cm ────┐  │   │
        │   │  │ ┌──── marmite inox Ø 28 cm ─────┐ │  │   │
        │   │  │ │ sable ≈ 20 kg (h ≈ 21 cm)       │ │  │   │
        │   │  │ │  4 couches de fil en perles    │ │  │   │
        │   │  │ │  (h = 3, 8, 13, 18 cm)          │ │  │   │
        │   │  │ │  spirale de cuivre r ≈ 11,5 cm │ │  │   │
        │   │  │ └────────────────────────────────┘ │  │   │
        │   │  └────────── fond AES 5 cm ──────────┘  │   │
        │   └──────────── laine de roche 5 cm ────────┘   │
        └───────────────────────────────────────────────┘
               pieds en acier (pas de bois sous le réservoir)
```

1. **Préparer le sable** : tamiser (garder 0,2 à 1 mm), laver à l'eau douce jusqu'à eau claire (sel,
   argile, débris organiques), sécher au soleil puis à 120 °C (essai E1).
2. **Fabriquer la cage** : 4 tiges filetées inox M6 verticales fixées au fond de la marmite par des
   rondelles et écrous, avec des « étages » en fil inox qui tiennent les couches chauffantes.
3. **Monter le fil chauffant** : couper 2 × 2,3 m de Kanthal Ø 1,2 mm (+ queues froides), enfiler les
   perles, poser chaque couche en 3 anneaux concentriques (r ≈ 2,5 ; 5,5 ; 8,5 cm). Circuit A = couches
   1 et 3, circuit B = couches 2 et 4. **Queues froides** : fil replié en 3 brins torsadés sur les 15
   derniers cm (résistance divisée par 3, il chauffe 9 fois moins).
4. **Cintrer le tube de cuivre** en spirale de 5 spires (r ≈ 11,5 cm, pas ≈ 4 cm) avec la cintreuse à
   ressort ; les deux extrémités sortent par le couvercle.
5. **Placer les thermocouples** aux positions T1 à T7 (tenus par du fil inox sur la cage).
6. **Remplir le sable** couche par couche en vérifiant à chaque couche : fil et tube écartés d'au moins
   2 cm, résistance de chaque circuit (≈ 2,95 Ω le fil, ≈ 3,1 Ω avec les queues froides), isolement fil / marmite (> 1 MΩ).
7. **Isoler** : fond (AES + laine de roche), tour (2 couches d'AES 25 mm + laine de roche), couvercle.
   Masque FFP2, gants, manches longues pendant la pose.
8. **Enveloppe** : tôle d'acier ou fût de récupération non galvanisé, peinte (blanc ou aluminium) contre
   le soleil et le sel ; pieds en acier ; passages des fils, sondes et tubes avec manchons en céramique ou
   en tôle et bourrage de fibre.
9. **Boîtier électronique** (PETG, ou boîtier électrique IP54) **à plus d'un mètre** du réservoir, à
   l'ombre : ESP32, MAX31855, MAX485, module MOSFET. Le PETG ramollit vers 80 °C : jamais sur le
   couvercle.
10. **Première chauffe dehors** (palier 120-150 °C, couvercle entrouvert) : le liant de la laine de roche
    et les traces d'huile fument une fois ; l'humidité du sable s'en va.

## 10. Programme

**Aucun programme n'est encore écrit** (19/12/2026). Il n'existe pas de code à reprendre pour ce
projet. L'architecture ci-dessous sera suivie au moment de l'écrire (étape 0 du plan).

### Organisation

- **Un seul programme** sur l'ESP32 : `firmware/batterie_sable/` (dossier à créer), plus un
  `diagram.json` Wokwi pour la simulation.
- **Pas de `delay()`** : boucle principale cadencée par `millis()` (comme dans E-02) :
  - toutes les **250 ms** : lecture d'un thermocouple à tour de rôle (le MAX31855 convertit en
    ≈ 100 ms), bouton d'arrêt, contacteur ;
  - toutes les **1 s** : sécurités, machine d'états, régulation ;
  - toutes les **2 s** : DS18B20 (conversion de 750 ms lancée sans attendre) et PZEM-017 ;
  - toutes les **10 s** : une ligne CSV sur la carte microSD et sur le moniteur série.
- **Chien de garde** (watchdog) matériel : si la boucle se bloque plus de 5 s, l'ESP32 redémarre et
  démarre **chauffe coupée**.

### Machine d'états

| État | Chauffe | Soufflante | Passe à |
|---|---|---|---|
| `ATTENTE` | coupée | arrêtée | `CHARGE`, `RESTITUTION`, `REFROIDISSEMENT` sur commande |
| `CHARGE` | marche jusqu'à la consigne du cœur (T1), limitée par T5 | arrêtée | `MAINTIEN` quand la consigne est atteinte |
| `MAINTIEN` | régulée pour garder la consigne (mesure directe des pertes : puissance moyenne = pertes) | arrêtée | `REFROIDISSEMENT` ou `RESTITUTION` sur commande |
| `REFROIDISSEMENT` | coupée | arrêtée, tube bouché | enregistrement seul (mesure de `τ`) |
| `RESTITUTION` | coupée | régulée (PI) pour garder l'air de sortie à sa consigne, ou débit fixe | `ATTENTE` quand T6 < consigne avec soufflante à 100 % |
| `DEFAUT` | **coupée** | marche si T5 trop chaude, sinon arrêtée | reste bloqué jusqu'à la commande `reset` et la disparition du défaut |

### Sécurités logicielles (en plus de la coupure matérielle du REX-C100)

| Condition | Réaction |
|---|---|
| T5 (fil) > 700 °C | `DEFAUT` |
| Un thermocouple du sable > consigne + 50 °C, ou > 450 °C | `DEFAUT` |
| Défaut signalé par un MAX31855 (thermocouple ouvert, court-circuit à la masse ou au +) ou lecture absente depuis 5 s | `DEFAUT` |
| Paroi extérieure (DS18B20) > 70 °C | `DEFAUT` |
| T1 monte de moins de 1 °C en 30 min alors que la chauffe est à 100 % | `DEFAUT` (thermocouple déplacé ou fil coupé) |
| PZEM-017 muet depuis 10 s | alarme (LED), chauffe autorisée si les températures sont lues |
| Bouton d'arrêt ou commande `x` | `ATTENTE`, chauffe coupée |
| Redémarrage de l'ESP32 | démarre en `ATTENTE`, jamais en `CHARGE` |

### Fonctions à écrire

| Fonction | Rôle |
|---|---|
| `lireThermocouple(i)` | Lit le MAX31855 n° i, vérifie les bits de défaut, applique la correction d'étalonnage (E0) |
| `lireDS18B20()` | Lance et lit les 3 sondes sans bloquer |
| `lirePZEM()` | Lit tension, courant, puissance et énergie du PZEM-017 en Modbus (registres d'entrée) |
| `temperatureMoyenneSable()` | Moyenne pondérée par le volume : `0,06·T1 + 0,45·T2 + 0,49·T3`, corrigée par T4 (voir `calculs.md`) |
| `energieStockee()` | `C · (T_moy − T_air)` en Wh |
| `verifierSecurites()` | Applique le tableau ci-dessus, met l'état `DEFAUT` |
| `commanderChauffe(circuit, rapport)` | Seule fonction qui touche aux relais statiques ; cycle lent (période 10 s) ; refuse tout si `DEFAUT` |
| `commanderSoufflante(pourcent)` | PWM 25 kHz sur la soufflante ; lit la vitesse au tachymètre |
| `regulerCharge()` | Tout ou rien avec hystérésis (± 2 °C) sur T1 ; plafond imposé par T5 |
| `regulerRestitution()` | PI sur T6 (consigne d'air) ou débit fixe |
| `puissanceAir()` | `ṁ · 1 005 · (T6 − T_entrée)`, `ṁ` à partir de l'étalonnage débit / PWM (essai E9) |
| `ecrireJournal()` | Ligne CSV horodatée : temps, état, T1-T6, DS18B20, U, I, P, énergie, PWM, débit, défauts |
| `traiterCommande()` | Commandes du moniteur série (ci-dessous) |
| `afficherInfos()` | État, températures, énergie fournie, stockée, restituée |

**Commandes prévues** (moniteur série, 115 200 bauds) : `c 250` charge jusqu'à 250 °C ; `m` maintien ;
`f` refroidissement ; `r 180` restitution avec air à 180 °C ; `v 40` soufflante à 40 % (débit fixe) ;
`x` arrêt ; `i` infos ; `z` remise à zéro des compteurs d'énergie ; `reset` sortie du défaut ;
`a A`, `a B`, `a AB` choix des circuits.

**Configuration** : seuils, coefficients d'étalonnage et capacité thermique `C` dans `config.h`. Si une
page Wi-Fi est ajoutée plus tard, le nom du réseau et le mot de passe vont dans un `secrets.h` **non
publié** (ajouté au `.gitignore`).

### Bibliothèques prévues (versions à noter au moment de l'écriture)

- Carte **ESP32** d'Espressif pour l'IDE Arduino (version 3.x : l'API LEDC a changé, utiliser
  `ledcAttach()` / `ledcWrite()` sur la broche).
- **Adafruit MAX31855 library** (et Adafruit BusIO).
- **OneWire** et **DallasTemperature** (DS18B20).
- **ModbusMaster** (lecture du PZEM-017), ou une bibliothèque PZEM-017 dédiée.
- **SD** et **SPI** (incluses dans la carte ESP32).

### Compiler, téléverser, simuler

- IDE Arduino 2.x, carte « ESP32 Dev Module », port USB ; moniteur série à 115 200 bauds.
- **Wokwi** : le MAX31855 et le PZEM-017 ne font pas partie des composants de base (à vérifier au moment
  de la simulation) ; un mode `SIMULATION` dans `config.h` remplacera les températures par des
  potentiomètres pour tester la machine d'états et **toutes les sécurités** (essai S0).

## 11. Plan de réalisation

Du plus simple au plus complet. **Une étape n'est terminée que si son essai passe.** Durées = estimations
pour une équipe disponible quelques heures par semaine ; dates réelles à compléter.

| Étape | Contenu | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Programme d'enregistrement et de sécurité écrit et simulé | **S0** | 2 semaines | — |
| 1 | Capteurs reçus et étalonnés (glace fondante, eau bouillante) ; PZEM-017 comparé au multimètre ; double coupure câblée | **E0** | 1 à 2 semaines | Matériel électronique |
| 2 | Sable local récolté, tamisé, lavé, séché ; masse volumique, humidité et capacité thermique mesurées | **E1**, **E2** | 2 semaines | Seaux, tamis, balance, thermos |
| 3 | Fil chauffant fabriqué ; résistance mesurée ; essai à l'air libre sur support céramique (5 min, faible puissance) | **E3** | 1 semaine | Kanthal, perles |
| 4 | Petite maquette : boîte en acier de ≈ 2 L, ≈ 3 kg de sable, 1 boucle de fil, isolation sommaire, jusqu'à 150 °C | **E4** | 1 semaine | E0, E3 |
| 5 | Réservoir complet monté (cage, 2 circuits, spirale, thermocouples, sable, isolation, enveloppe) ; contrôles à froid | **E5** | 3 semaines | E1, E4, marmite, isolants |
| 6 | Première chauffe dehors à 150 °C (séchage, fumées du liant), puis palier 250 °C avec maintien et refroidissement | **E6** | 1 à 2 semaines | E5, encadrant présent |
| 7 | **Palier 300 °C** : durée de charge, paroi extérieure, maintien (pertes) | **E7** | 1 semaine | E6 |
| 8 | **Conservation sur 12 à 24 h** (charge le jour, enregistrement toute la nuit) | **E8** | 1 semaine | E7 |
| 9 | **Restitution** : étalonnage du débit, air chaud ≥ 150 °C pendant ≥ 1 h, puissance et énergie restituées ; démonstration d'eau chauffée | **E9** | 2 semaines | E7, soufflante, anémomètre |
| 10 | **Cycle solaire complet** : charge par panneau le jour, restitution le soir, bilan énergétique ; démonstration | **E10** | 2 semaines | E9, panneau solaire |
| 11 | Bonus : 400 °C avec 2 circuits ; comparaison sable de plage lavé / sable d'oued / basalte concassé ; isolation portée à 15 cm | **E11**, **E12** | 3 semaines | E10 |

Total estimé ≈ 17 à 19 semaines hors bonus (somme des durées ci-dessus), hors délai de livraison ; moins si
les étapes 0 et 2 avancent **en parallèle** avec l'attente du matériel.

Jalons proposés : fin de l'étape 4 = **premier sable chaud mesuré** ; fin de l'étape 8 = **réponse à la
question du dossier** (durée de conservation, pertes par heure) ; fin de l'étape 10 = **démonstration
solaire jour / nuit**. Dates : à compléter.

## 12. Essais

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| S0 | Simulation Wokwi | Températures remplacées par des potentiomètres ; chaque sécurité provoquée | Toutes les sécurités coupent la chauffe ; journal CSV correct | À faire |
| E0 | Étalonnage et coupures | Thermocouples dans la glace fondante (0 °C) et l'eau bouillante (≈ 100 °C) ; PZEM contre multimètre ; REX-C100 et arrêt d'urgence testés sur une charge factice | Écarts ≤ 2 °C après correction ; puissance ± 3 % ; les deux coupures ouvrent le circuit | À faire |
| E1 | Préparation et caractérisation du sable | Tamisage, lavage, séchage ; pesée avant / après séchage ; masse d'un litre | Humidité ≤ 0,5 % après séchage ; masse volumique ≈ 1 450-1 650 kg/m³ | À faire |
| E2 | Capacité thermique du sable | Méthode des mélanges : sable chaud versé dans de l'eau d'un thermos | `c` mesuré (≈ 750-850 J/(kg·K) attendu), 3 mesures concordantes à ± 10 % | À faire |
| E3 | Fil chauffant à l'air libre | Résistance à froid ; 5 min à 10 V puis 20 V sur support céramique ; couleur du fil | R du fil seul ≈ 2,95 Ω ± 5 % (≈ 3,1 Ω avec les queues froides) ; perles intactes ; aucun échauffement des bornes | À faire |
| E4 | Petite maquette à 150 °C | 3 kg de sable, 1 boucle, alimentation de labo à puissance réduite | 150 °C atteints ; capacité thermique apparente cohérente avec E2 à ± 20 % | À faire |
| E5 | Contrôles à froid du réservoir | Résistances, isolement fil / marmite, continuité des thermocouples, débit d'air à froid | 2 × ≈ 3,1 Ω (queues comprises) ; > 1 MΩ ; T1 à T6 lus par l'ESP32, T7 sur l'afficheur du REX-C100 ; air sort du tube | À faire |
| E6 | Paliers 150 °C puis 250 °C | Charge, maintien 1 h (puissance moyenne = pertes), refroidissement 2 h | Pertes ≈ 52 W et ≈ 97 W (estimation) ; aucune fumée après la 1re chauffe | À faire |
| E7 | Palier 300 °C | Charge depuis l'ambiante avec 1 circuit ; maintien 1 h ; paroi au thermomètre infrarouge | ≥ 300 °C en ≤ 8 h ; pertes ≈ 120 W ; paroi ≤ 60 °C ; bilan à ± 15 % | À faire |
| E8 | Conservation 12-24 h | Refroidissement libre, tube bouché, enregistrement continu | `τ` et `UA` mesurés ; T1 ≥ 120 °C après 12 h | À faire |
| E9 | Restitution par l'air | Débit étalonné (méthode du sac, anémomètre en option) ; air de sortie et d'entrée ; 1 L d'eau dans une casserole sur la sortie d'air (démonstration) | Air ≥ 150 °C pendant ≥ 1 h ; énergie restituée mesurée | À faire |
| E10 | Cycle solaire jour / nuit | Panneau en direct sur un circuit (puis sur deux circuits avec deux panneaux, si disponibles) ; charge de 9 h à 16 h ; restitution le soir | Température atteinte (estimation ≈ 180-200 °C avec un panneau), énergie solaire stockée, énergie restituée, rendement global | À faire |
| E11 | Bonus : 400 °C | 2 circuits sur 2 sources ; encadrant présent | 400 °C sans défaut ; pertes à 400 °C | À faire |
| E12 | Bonus : comparaison des matériaux | Même protocole (E2 + refroidissement) avec 2 ou 3 sables ou un basalte | Tableau `c`, masse volumique, `τ` par matériau | À faire |

Fiches détaillées à remplir : [`docs/essais.md`](docs/essais.md). **Aucun essai n'a été fait** (19/12/2026).

## 13. Sécurité

Ce projet est **à risque** : hautes températures (sable à 300-400 °C, fil à plus de 600 °C, air de sortie
jusqu'à ≈ 280 °C), incendie, brûlures, courant continu de 10 A, fibres isolantes, poussière de silice.

### Encadrement

- **Tout essai au-dessus de 150 °C (E6 à E11) se fait en présence d'un encadrant** (Dr Fathi Farah Fadoul
  ou Mme Hamda Abdi Atteyeh, ou une personne qu'ils désignent), comme l'impose le point de vigilance du
  dossier (« sécurité liée aux hautes températures »).
- **Jamais de chauffe sans surveillance** : une personne formée reste à côté du réservoir pendant toute
  la charge. Pendant le refroidissement de nuit (chauffe coupée, contacteur ouvert, arrêt d'urgence en
  position « arrêt »), le réservoir reste dans un local fermé ou une zone balisée, avec l'accord de
  l'université (**lieu à compléter**).
- Lieu des essais à faire valider par l'université (à compléter) : **en extérieur ou local très ventilé**,
  sol minéral, rien d'inflammable à moins de 2 m, accès interdit au public.

### Risques et protections

| Risque | Protection |
|---|---|
| Brûlure au contact (couvercle, sorties de tube, bornes) | Gants EN 407, manchons isolants sur les sorties de tube, panneau « CHAUD » ; ne jamais ouvrir ni déplacer le réservoir chaud ; attendre T1 < 50 °C pour démonter |
| Air de sortie jusqu'à ≈ 280 °C | Tuyau métallique orienté vers le haut, loin des personnes ; pas de flexible plastique |
| Incendie | Rien d'inflammable autour ; pas de bois ni de PETG sur ou sous le réservoir ; **extincteur CO₂ 2 kg** à portée ; couverture anti-feu |
| Surchauffe du fil (perle cassée, fil à nu dans l'air) | Double coupure : ESP32 (T5 > 700 °C) **et** REX-C100 indépendant (contacteur) ; arrêt d'urgence |
| Relais statique claqué (reste fermé) | Le contacteur commandé par le REX-C100 coupe quand même ; contrôle du contacteur avant chaque essai |
| Pression de vapeur | Sable **séché** avant la première chauffe forte ; **couvercle jamais étanche**, évent Ø 10 mm toujours libre ; première chauffe à 120-150 °C couvercle entrouvert |
| Électrique : 230 V | Seulement pour l'alimentation de labo et le REX-C100, avec prise de terre ; rien en 230 V dans le réservoir |
| Électrique : 10 A continu, arcs | Sectionneur prévu pour le continu, fusibles gPV, cosses serties et serrées (une borne desserrée chauffe et peut brûler), câbles dimensionnés ; jamais brancher / débrancher sous charge |
| Fil chauffant touchant la marmite | Contrôle d'isolement > 1 MΩ avant chaque essai ; marmite reliée à la terre ; source flottante |
| Fibres (AES, laine de roche) | Masque FFP2, gants, manches longues, découpe dehors ; fibres AES bio-solubles (pas de fibre céramique réfractaire) ; isolant enfermé dans l'enveloppe |
| Poussière de silice (tamisage du sable sec) | Tamiser humide ou dehors, masque FFP2 |
| Fumées de la première chauffe (liant de la laine de roche, huiles) | Première chauffe dehors, rester au vent |
| Soulèvement | ≈ 45-50 kg : à deux, à froid, avec les poignées de l'enveloppe |

### Liste de contrôle avant chaque essai chaud

- [ ] Encadrant présent (si T > 150 °C) ; extincteur et gants sur place ; zone dégagée et balisée.
- [ ] Isolement fil / marmite > 1 MΩ ; résistance de chaque circuit ≈ 3,1 Ω (queues froides comprises ; valeur relevée à la fabrication).
- [ ] Tous les thermocouples lus, valeurs cohérentes à froid.
- [ ] REX-C100 réglé (650 °C) et testé : l'ouverture du contacteur coupe bien le courant.
- [ ] Arrêt d'urgence testé ; bouton d'arrêt logiciel testé.
- [ ] Évent du couvercle libre ; bouchons des tubes retirés si restitution prévue.
- [ ] Carte microSD insérée, journal en cours d'écriture.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 687 USD ≈ 122 000 FDJ (estimation, matériel de laboratoire prêté) à ≈ 867 USD ≈ 154 000 FDJ (tout
acheté), + ≈ 15 % d'imprévus. Réel : à compléter.

### Coût d'utilisation (estimation)

- Une charge à 300 °C demande ≈ **1,75 kWh** d'électricité (1 circuit, ≈ 6,3 h).
- **Sur le réseau** : 1,75 × 0,28 ≈ 0,49 USD ≈ **87 FDJ par charge**. Si l'on récupère ≈ 0,6 kWh de
  chaleur utile (rendement global ≈ 34 %, à mesurer), la chaleur coûte ≈ 0,8 USD par kWh : **chauffer une
  batterie de sable avec le réseau n'a aucun intérêt économique à Djibouti.**
- **Avec le surplus solaire** : l'énergie est gratuite une fois le panneau payé. Un panneau ≈ 330 Wc
  produit au plus de l'ordre de 1,4 à 1,8 kWh par jour à Djibouti (estimation à partir de
  ≈ 5,5-6 kWh/m²/jour, à vérifier). **Mais branché directement sur une résistance fixe, il en donne
  moins** : la puissance baisse plus vite que le soleil (rubrique 6). Une simulation simple (journée de
  11 h, 5,75 kWh/m², modèle de panneau à une diode, estimation) donne ≈ 1,2-1,3 kWh par jour, soit
  **≈ 180-200 °C en fin de première journée** et un plafond d'environ 220 °C après plusieurs jours avec un
  seul panneau. Atteindre 300 °C avec le soleil demande **deux panneaux** (un par circuit, ≈ 2,6 kWh par
  jour, jamais en série) ou un réglage de la résistance : à vérifier à l'essai E10 (`docs/calculs.md`, §3.4).

### Service rendu et impact

- **Ce que le prototype prouvera** : combien de temps un sable local garde sa chaleur et combien on en
  récupère, avec des **mesures**.
- **Cuisson du soir (exemple chiffré, estimation, avec une charge à 300 °C sur alimentation de laboratoire ou deux panneaux)** : charge terminée à 16 h à 300 °C ; à 19 h, le cœur
  est encore vers 235 °C ; la chaleur disponible au-dessus de 100 °C vaut ≈ 0,7 kWh. Faire bouillir 1 L
  d'eau (de 35 à 100 °C) demande ≈ 0,08 kWh sans pertes. À ≈ 150 W de restitution, cela prend ≈ 30 min.
  **Le prototype est donc trop petit pour une famille, mais suffisant pour démontrer le principe.**
- **À grande échelle** : les pertes viennent de la surface, le stockage vient du volume. Une batterie
  10 fois plus grande dans chaque direction stocke 1 000 fois plus et perd seulement ≈ 100 fois plus
  (même isolant) : la constante de temps passe de ≈ 11 h à plus de 4 jours. Une batterie de quelques
  mètres cubes chargée par des panneaux pourrait fournir de la chaleur la nuit à une cantine, une
  boulangerie, un séchoir (poisson, produits agricoles) ou un réseau d'eau chaude. Le sable ne contient
  ni lithium ni plomb, ne vieillit pas avec la chaleur et se trouve sur place.
- **Ce que la batterie de sable ne fait pas bien** : refaire de l'électricité (rendement trop faible à ces
  températures) ou fournir du froid (il faudrait une machine à absorption, hors projet).

## 15. Entretien et durabilité

| Facteur | Effet | Mesure prévue |
|---|---|---|
| Chaleur ambiante (jusqu'à 45 °C) | Électronique et PETG | Boîtier à l'ombre, à plus d'1 m du réservoir ; PETG (pas de PLA) |
| Air salin | Rouille de l'enveloppe, corrosion des bornes et des cosses | Peinture haute température ; bornes inox ou laiton ; graisse de contact sur les bornes froides ; resserrage tous les mois |
| Poussière | Bouche les entrées d'air, encrasse la soufflante et le tube | Filtre (grille + mousse) à l'entrée de la soufflante ; nettoyage avant chaque essai |
| Humidité de la nuit | Le sable froid reprend de l'humidité | Couvercle fermé, évent avec chicane ; sécher à 120 °C avant chaque essai chaud après une longue pause |
| Cycles chaud / froid | Le fil Kanthal s'oxyde (couche protectrice d'alumine, normal), devient cassant ; les perles peuvent se fendre | Mesurer la résistance de chaque circuit avant chaque essai (une hausse > 10 % = fil abîmé) ; ne pas tordre le fil après la première chauffe |
| Cuivre à 300-400 °C | S'oxyde en surface, devient mou | Sans conséquence sans pression ; contrôle visuel des sorties |
| Isolant | Tassement, humidité | Contrôle de la température de paroi à chaque palier (une hausse = isolant tassé ou mouillé) |
| Sable | Ne s'use pas | Peut être réutilisé indéfiniment |

**Pièces d'usure** : fil Kanthal et perles (≈ 15-30 USD), joints de fibre des passages, filtre de la
soufflante.

## 16. Résultats et conclusion

**À compléter** après les essais. À remplir :

- Ce qui marche, ce qui ne marche pas.
- Tableau des écarts entre les estimations (rubrique 6) et les mesures : capacité thermique du sable,
  durée de charge, `UA`, `τ`, pertes par heure, température après 12 h, puissance et énergie restituées,
  rendement global.
- Réponse à la question du dossier : combien de temps le sable local garde sa chaleur, et peut-il fournir
  la nuit une chaleur de cuisson ou de procédé ?
- Diagramme du bilan d'énergie : électricité fournie → chaleur stockée → pertes → chaleur restituée.

Améliorations déjà identifiées : isolation portée à 15 cm (pertes réduites d'environ un tiers, estimation
dans `docs/calculs.md`) ; ailettes en acier autour du tube pour restituer plus vite ; volume plus grand ;
basalte concassé (plus dense) ; régulation de la restitution sur une consigne de puissance ; page Wi-Fi
de suivi ; four de cuisson isolé alimenté par l'air chaud.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 2026 | Proposition du projet dans le dossier de présentation (catégorie II, faisabilité « ambitieuse ») |
| 19/12/2026 | Dossier de conception rédigé (README + `docs/`) : principe, calculs, nomenclature, plan, sécurité. Rien de commandé, rien de fabriqué, aucun programme écrit |
| 19 décembre 2026 | Relu et corrigé : budget recalculé d'après `docs/materiel.md` (≈ 687 / 867 USD au lieu de ≈ 540 / 720 : le tableau du README était périmé) ; capacité thermique `C` = 18,35 kJ/K partout (énergies stockées 0,59 / 1,10 / 1,35 / 1,86 kWh) ; τ ≈ 11,3 h, 127 °C après 12 h, durées de charge 2,3 / 4,8 / 6,3 / 10,0 h alignées sur `calculs.md` ; 2 circuits ≈ 560 W (2 × 280) au lieu de ≈ 600 W ; NTU ≈ 3 partout ; **charge solaire directe corrigée** (résistance fixe sur panneau : ≈ 1,2-1,3 kWh/jour et ≈ 180-200 °C avec un panneau, pas 250-300 °C) ; masse remplie ≈ 45-50 kg ; incohérences de thermocouples (6 lus par l'ESP32 + T7 sur le REX-C100), débit par méthode du sac, alimentation 12 V / 3 A, renvois `calculs.md` §3.4 ; fichiers manquants créés (`CLAUDE.md`, `docs/essais.md`, `docs/photos/.gitkeep`) |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt.

## 18. Références et licences

- F. P. Incropera, D. P. DeWitt et al., *Fundamentals of Heat and Mass Transfer*, Wiley : conduction
  cylindrique, convection forcée dans les tubes (Dittus-Boelter), méthode NTU.
- The Engineering ToolBox : capacité thermique massique et conductivité du sable sec, propriétés de l'air.
- Polar Night Energy (Finlande), site de l'entreprise et articles de presse (BBC, 2022) : batteries de
  sable de Kankaanpää et de Pornainen (ordres de grandeur cités, à vérifier sur les sources).
- NREL (National Renewable Energy Laboratory) : projet de stockage thermique par particules de silice.
- Kanthal (Sandvik) : fiche technique du **Kanthal A1** (résistivité 1,45 µΩ·m, température maximale
  1 400 °C) et guide de conception des résistances à fil.
- Fiches techniques : Espressif **ESP32** ; Analog Devices (Maxim) **MAX31855** et **DS18B20** ;
  Peacefair **PZEM-017** ; Texas Instruments **MAX485** / équivalent ; Wonsmart **WS7040** ; RKC
  **REX-C100**.
- Règlement européen CLP : classement des fibres céramiques réfractaires (cancérogène catégorie 1B) ;
  fiches de données de sécurité des couvertures en fibres AES et de la laine de roche.
- Norme EN 407 (gants contre les risques thermiques).
- Prix de l'électricité : Africa Energy Portal (≈ 0,28 USD/kWh, 2022) ; Trésor français, fiche Djibouti
  (importations d'électricité). Taux : 1 USD ≈ 177,7 FDJ (franc arrimé au dollar).
- Global Solar Atlas (Banque mondiale, Solargis) : rayonnement à Djibouti (à consulter pour le lieu exact).
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027, fiche E-10.
- Licences : ce dossier ne réutilise aucun code ni aucun plan extérieur. Les bibliothèques Arduino prévues
  sont sous licences libres (MIT, BSD ou LGPL selon la bibliothèque) : à noter au moment de les installer.
  Licence du dépôt : à compléter par le coordinateur.
