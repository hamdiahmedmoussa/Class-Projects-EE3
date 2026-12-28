# U-06 · L'éolienne de toit

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u06`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti).

> **Question posée :** que produit une maison solaire lorsque le soleil se couche ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

## Par où commencer ?

| Vous êtes… | Lisez |
|---|---|
| Nouveau dans le projet, ou membre du jury | [Présentation en clair](docs/presentation.md) (5 minutes) |
| Curieux de savoir comment ça marche | [Fonctionnement détaillé](docs/fonctionnement.md) |
| Prêt à construire | [Matériel](docs/materiel.md), [fabrication](docs/fabrication.md), [planning et temps](docs/planning.md) |
| Chargé des mesures | [Essais](docs/essais.md) et [calculs](docs/calculs.md) |

Le rapport complet suit.

## Sommaire

1. [Fiche d'identité](#1-fiche-didentité)
2. [Problème et contexte](#2-problème-et-contexte)
3. [Objectif et cahier des charges](#3-objectif-et-cahier-des-charges)
4. [Principe de fonctionnement](#4-principe-de-fonctionnement) (détail : [`docs/fonctionnement.md`](docs/fonctionnement.md))
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
8. [Alimentation et câblage](#8-alimentation-et-câblage)
9. [Fabrication et mécanique](#9-fabrication-et-mécanique) (détail : [`docs/fabrication.md`](docs/fabrication.md))
10. [Programme](#10-programme)
11. [Plan de réalisation](#11-plan-de-réalisation) (temps détaillés : [`docs/planning.md`](docs/planning.md))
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
| Code | **U-06** |
| Titre | L'éolienne de toit |
| Catégorie | I : projets utiles pour Djibouti |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Origine | Proposition venue d'un membre de la promotion (dossier de présentation) |
| Faisabilité annoncée | **Bonne** : fabrication possible au FabLab ; la production dépend du vent mesuré sur le site |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 1 590 USD ≈ 282 400 FDJ, ≈ 1 830 USD ≈ 324 700 FDJ avec 15 % d'imprévus (rubrique 7) ; ≈ 310 USD de moins si une batterie et un panneau existent déjà sur le site |
| Toit choisi | **À compléter** (bâtiment de l'université, accord des services techniques) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole d'essais (ce dossier) | **En cours** |
| 1 | Station de mesure du vent sur le toit (campagne d'au moins 3 mois, idéalement 12) | À faire |
| 2 | Maquette du rotor en PETG, banc du générateur, électronique de puissance et frein | À faire |
| 3 | Rotor taille réelle, essai au sol en vent réel | À faire |
| 4 | Installation sur le toit (après validation de la fixation), courbe de puissance, énergie de nuit | À faire |
| 5 | Couplage avec le solaire, usages prioritaires, endurance et bilan | À faire |

## 2. Problème et contexte

### Le problème (dossier de présentation)

- La production photovoltaïque **s'arrête le soir**, au moment où la consommation des ménages augmente
  (éclairage, ventilation, appareils).
- Pour couvrir la soirée et la nuit, il faut une **batterie**, qui reste **coûteuse** et vieillit vite
  à la chaleur.
- Le vent, lui, ne s'arrête pas au coucher du soleil. Une petite éolienne sur le toit peut **produire de
  jour comme de nuit** et compléter une installation solaire existante.

### Pourquoi à Djibouti

- **Électricité chère** : ≈ 28 cents de dollar le kWh en 2022 (Africa Energy Portal), soit
  **≈ 50 FDJ/kWh** (1 USD ≈ 177,7 FDJ, le franc de Djibouti étant arrimé au dollar). Le pays dépend en
  partie de l'électricité importée d'Éthiopie (Trésor français, fiche pays Djibouti).
- **Gisement éolien réel mais peu utilisé** : le parc éolien du Ghoubet (60 MW, mis en service en 2023,
  sources : FMO et African Business) montre que le pays a des sites très ventés. En ville et sur les
  toits, le gisement est **beaucoup moins connu** : c'est ce que le projet mesurera.
- **Régime de vent saisonnier** (description générale, **à confirmer par la campagne de mesure**) :
  vents d'est assez réguliers pendant la saison fraîche (octobre à avril) ; en été (juin à août), le
  **Khamsin**, vent chaud, sec et chargé de poussière, avec de fortes rafales. Les vitesses moyennes du
  site seront relevées sur le Global Wind Atlas puis **mesurées sur le toit** : **À compléter**.
- **Climat dur pour le matériel** : chaleur (plus de 40 °C l'été, toit au soleil bien plus chaud),
  **poussière**, **air salin** près de la mer. Ces contraintes guident le choix des matériaux
  (aluminium marin, inox A4, PETG ou ASA, boîtiers IP65).

### Ce qui existe déjà

| Solution | Ce qu'elle fait | Ce qui manque |
|---|---|---|
| Petites éoliennes à axe horizontal du commerce (400 W à 1 kW, « 12/24 V ») | Bon rendement en vent régulier et non perturbé | Doivent s'orienter face au vent ; supportent mal la **turbulence des toits** ; puissance annoncée souvent mesurée à 12-15 m/s, rarement atteinte ; bruit |
| Petites éoliennes à axe vertical du commerce (Savonius, Darrieus « H », hélicoïdales) | Captent le vent de toutes les directions, mieux adaptées aux toits | Chères pour leur production ; courbes de puissance rarement vérifiées de façon indépendante |
| Kits « hybrides » éolien + solaire avec régulateur commun | Associent les deux sources sur une batterie | Aucune mesure publiée dans les conditions de Djibouti |
| Atlas éoliens (Global Wind Atlas) | Donnent le vent moyen à 10 m, 50 m, 100 m en terrain dégagé | Ne disent rien du vent **sur un toit** de Djibouti-ville, très perturbé par les bâtiments |

**Ce que le projet apporte :** (1) une **mesure du vent sur un toit** de Djibouti pendant plusieurs mois
(vitesse, direction, rafales, turbulence, différence jour/nuit), données qui manquent aujourd'hui ;
(2) une éolienne de toit **fabriquée au FabLab**, avec freinage automatique ; (3) sa **courbe de
puissance mesurée** et l'**énergie produite après le coucher du soleil**, comparée honnêtement aux
estimations.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** concevoir, fabriquer et installer sur un toit de l'université une petite
éolienne à axe vertical qui complète une installation solaire 12 V, se freine seule par vent violent,
et mesurer ce qu'elle produit réellement, en particulier après le coucher du soleil.

### Exigences mesurables

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X1 | Campagne de vent préalable | ≥ 3 mois de données à 1 min (idéal 12 mois), disponibilité ≥ 95 %, anémomètre étalonné à ± 0,5 m/s | E1, E2 |
| X2 | Toutes les directions de vent | Démarrage et production quelle que soit la direction (pas d'orientation) | E8, E10 (rose des vents de la production) |
| X3 | Démarrage seul | Le rotor démarre seul, sans aide, dès ≈ 3,5 m/s (estimation) | E8, E10 |
| X4 | Puissance électrique | ≥ 40 W à 10 m/s (estimation : ≈ 50 W) ; ≥ 70 W à 12 m/s (estimation : ≈ 85 W) | E10 |
| X5 | Vitesse du rotor limitée | Jamais plus de 250 tr/min, quel que soit le vent | E5, E12 |
| X6 | Freinage automatique | Frein serré en moins de 5 s si : vent moyen 10 min > 15 m/s, rafale > 20 m/s, rotor > 250 tr/min ou tension > 40 V | E5, E12 |
| X7 | Frein « à sécurité positive » | ESP32 éteint, planté ou arrêt d'urgence enfoncé → frein serré | E5 |
| X8 | Énergie après le coucher du soleil | Compteur séparé jour / nuit, précision ± 3 %, relevé chaque jour pendant ≥ 1 mois | E7, E11 |
| X9 | Complément d'une installation solaire | Panneau et éolienne chargent la même batterie 12 V par un régulateur hybride ; production solaire et éolienne mesurées séparément | E7, E13 |
| X10 | Usages prioritaires | La charge prioritaire reste alimentée jusqu'à 15 % de charge de la batterie ; la charge secondaire est coupée sous 50 % | E13 |
| X11 | Consommation propre de l'électronique | ≤ 0,6 W en moyenne (≤ 15 Wh/jour) | E7 |
| X12 | Tenue mécanique | Mât et ancrages calculés pour 40 m/s rotor freiné, coefficient de sécurité ≥ 2 ; vérifiés par une personne qualifiée avant la pose | Calculs + E9 |
| X13 | Vibrations et bruit | Pas de vibration transmise gênante au bâtiment ; bruit ≤ 50 dB(A) à 5 m par 10 m/s (estimation, à mesurer) | E6, E10 |
| X14 | Tenue au climat | 30 jours sans panne sur le toit ; boîtier ≤ 60 °C à l'intérieur ; batterie ≤ 45 °C en charge | E14 |

**Contraintes :**

- Budget : rubriques 7 et 14 (**À compléter** : budget réellement disponible, qui paie).
- Taille : rotor de 1 m de diamètre et 1 m de haut, posé à ≈ 1,2 m au-dessus du toit ; masse en tête
  de mât ≈ 45 kg (rotor ≈ 34 kg + générateur et transmission ≈ 10 kg, estimation).
- Électricité : tout en **très basse tension** (batterie 12 V ; tension du générateur à vide limitée par
  le frein à 40 V, jamais plus de ≈ 75 V même en défaut grâce à la diode d'écrêtage).
- Climat : chaleur (pièces imprimées en **PETG**, **ASA** pour les pièces en plein soleil), poussière
  (boîtiers IP65, roulements étanches), air salin (aluminium 5754, visserie **inox A4**, vernis sur les
  cartes, mât galvanisé).
- Sécurité : rotation, travail en hauteur, fixation sur le toit (rubrique 13). Pose sur le toit
  **seulement** après la campagne de vent, l'essai au sol et l'accord des services techniques.
- Délais : **À compléter**.

## 4. Principe de fonctionnement

### La puissance du vent

Le vent est de l'air en mouvement : il transporte de l'énergie cinétique. La puissance qui traverse une
surface A perpendiculaire au vent est :

```
P_vent = ½ · ρ · A · v³
```

- ρ : masse volumique de l'air (≈ 1,15 kg/m³ à 35 °C au niveau de la mer, ≈ 1,2 kg/m³ à 20 °C) ;
- A : surface balayée par le rotor (pour un rotor vertical : diamètre × hauteur) ;
- v : vitesse du vent (m/s).

**La puissance varie comme le cube de la vitesse** : quand le vent double, la puissance est multipliée
par 8. C'est pour cela que la **mesure du vent sur le site** est indispensable avant tout : une erreur de
20 % sur la vitesse moyenne donne une erreur de ≈ 70 % sur l'énergie.

Une éolienne ne récupère qu'une partie de cette puissance, le **coefficient de puissance Cp** :

```
P_rotor = Cp · P_vent            (Cp ≤ 0,593, limite de Betz)
P_électrique = P_rotor · η_transmission · η_générateur · η_électronique
```

Pour un rotor **Savonius** comme celui du projet, Cp ≈ 0,15 à 0,25 en pratique (ordre de grandeur de la
revue d'Akwa et al., 2012 ; on prend 0,15 par prudence, **à mesurer**). Exemple à 10 m/s (ρ = 1,15 kg/m³,
A = 1 m²) : le vent porte ≈ 575 W ; la limite de Betz permet au mieux ≈ 341 W ; avec Cp = 0,15 on
attend ≈ 86 W sur l'arbre, soit ≈ 25 % de la limite de Betz.

### Le rotor Savonius : un rotor « à traînée »

Un Savonius est fait de deux **demi-cylindres** (les « godets ») décalés. Le vent pousse plus fort sur
le creux d'un godet que sur le dos de l'autre : la différence fait tourner le rotor, **quelle que soit la
direction du vent**. Il démarre seul, même par vent faible, et tourne **lentement** : la vitesse des
bords des godets reste proche de celle du vent. On mesure cela par la **vitesse spécifique** λ :

```
λ = (vitesse du bout du rotor) / (vitesse du vent) = ω · R / v        (Savonius : λ ≈ 0,8 au meilleur point)
```

Avec R = 0,5 m et λ = 0,8 : ω = 1,6 · v rad/s, soit **≈ 15 tr/min par m/s de vent** (≈ 150 tr/min à
10 m/s).

### Le multiplicateur : adapter la vitesse du rotor à celle du générateur

Le rotor tourne lentement mais avec beaucoup de couple ; un petit générateur à aimants a besoin de tourner
vite pour donner une tension suffisante. Une **courroie crantée** (rapport ≈ 1:6, à confirmer en E4) fait
tourner le générateur 6 fois plus vite que le rotor. Le rapport est un compromis : trop petit, le
générateur ne dépasse pas la tension de la batterie par vent faible et ne charge pas ; trop grand, il
freine trop le rotor, qui s'éloigne de son meilleur λ.

### Le générateur à aimants permanents

En tournant, les aimants induisent dans les bobines une tension **proportionnelle à la vitesse**
(E = Ke · n, avec n en tr/min). Le générateur est **triphasé** ; un pont de diodes triphasé la redresse
en continu. Le courant ne passe vers la batterie que si la tension redressée dépasse celle de la
batterie (≈ 13 V) plus les chutes dans les diodes.

### Le frein électrique

Si l'on **court-circuite** le générateur (ici, la sortie du pont de diodes, ce qui revient à relier les
trois phases), un fort courant circule dans les bobines et crée un **couple qui s'oppose à la
rotation** : le rotor ralentit fortement. Le court-circuit est fait par un transistor MOSFET **conducteur
par défaut** : il faut que l'ESP32 agisse activement pour **desserrer** le frein. Panne d'ESP32, coupure
de son alimentation ou arrêt d'urgence enfoncé : le frein se serre tout seul (sécurité positive). Le
régulateur hybride du commerce a son propre frein, et un **frein mécanique** manuel (disque de vélo) sert
pour l'entretien.

### Le régulateur hybride et les usages prioritaires

Le **régulateur hybride éolien/solaire** reçoit le panneau solaire et l'éolienne, charge la batterie et
envoie le surplus dans une **résistance de délestage** quand la batterie est pleine (une éolienne ne doit
jamais tourner « à vide », sinon elle s'emballe). L'ESP32 mesure tout et **répartit l'énergie** : la
charge **prioritaire** (éclairage LED, recharge de téléphones) reste alimentée le plus longtemps possible,
la charge **secondaire** (ventilateur) n'est alimentée que s'il y a de l'énergie en réserve.

### Schéma bloc

```
                      ┌───────────────────────── PUISSANCE ─────────────────────────────┐
 Vent ─► rotor Savonius ─► courroie 1:6 ─► générateur triphasé ─► pont de diodes ─┬─► INA228 ─► diode ─► régulateur ─► batterie
         (1 m × 1 m)                        à aimants              triphasé        │   (éolien)  anti-retour  hybride      LiFePO4
                                                                                   │                          12 V        12,8 V 50 Ah
                                                    frein MOSFET (serré par défaut)┘                ▲             │
                                                                                                    │             ├─► INA226 (batterie seule)
 Soleil ─► panneau 100 W ─► INA226 (solaire) ───────────────────────────────────────────────────────┘             │
                                                                                                                  ├─► charge prioritaire (LED)
                                                                                                                  └─► charge secondaire (ventilateur)
                      └──────────────────────────────────────────────────────────────────────────────────────────┘
 MESURE ET COMMANDE
 Anémomètre + girouette (mât séparé) ─┐
 Capteur à effet Hall (vitesse rotor) ─┼─► ESP32 ─► frein (desserré seulement si tout va bien)
 INA228 + 2 × INA226, DS18B20 ×2 ─────┤          ─► charges prioritaire / secondaire
 Horloge DS3231 ──────────────────────┘          ─► carte microSD (journal à 1 min), écran OLED, Wi-Fi (option)
```

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Type de rotor | Axe horizontal (hélice) ; Darrieus « H » (pales profilées) ; Darrieus + Savonius au centre ; **Savonius à 2 étages** | **Savonius 2 étages décalés de 90°** | Démarre seul par vent faible, accepte toutes les directions et la turbulence des toits, tourne lentement (≈ 150 tr/min à 10 m/s, donc beaucoup moins dangereux), se fabrique en tôle d'aluminium cintrée au FabLab ; les 2 étages décalés lissent le couple. **Prix à payer : Cp plus faible (≈ 0,15 contre ≈ 0,25-0,30 pour un Darrieus)** |
| Taille | 0,6 × 0,8 m ; **1,0 × 1,0 m** ; 1,5 × 1,5 m | **D = 1,0 m, H = 1,0 m (A = 1 m²)** | Assez grand pour des mesures significatives (≈ 50 W à 10 m/s), assez petit pour être monté à 2-3 personnes et rester raisonnable pour un toit (efforts : rubrique 6) |
| Matériau des godets | PETG imprimé ; tôle d'acier ; **tôle d'aluminium 5754 de 1 mm** ; fût plastique découpé | **Aluminium 5754** (maquette en PETG) | Léger (≈ 1,15 kg par godet), résiste à l'air salin (alliage « marine »), se cintre à la main sur un gabarit ; l'impression 3D d'un rotor de 1 m serait longue, lourde et fragile au soleil. Les « pales imprimées en 3D » du dossier servent pour la **maquette à l'échelle 1/5** |
| Flasques (disques) | Contreplaqué ; **aluminium 1,5 mm raidi** ; panneau composite alu (type Dibond 3 mm) | **Aluminium 1,5 mm** (composite en variante) | Ne gonfle pas à l'humidité, ne pourrit pas ; diamètre 1,1 D (recommandation courante pour le Savonius) |
| Support de l'arbre | Arbre tenu en haut et en bas par un cadre autour du rotor ; **arbre en porte-à-faux sur 2 paliers espacés sous le rotor** | **Porte-à-faux, arbre plein Ø 40 mm, 2 paliers UCF208 espacés de 300 mm** | Pas de cadre dans le vent (moins de traînée, moins de masse), montage et démontage plus simples ; l'arbre de 40 mm tient l'effort de survie (rubrique 6) |
| Multiplicateur | Engrenages imprimés ; réducteur à engrenages du commerce monté à l'envers ; **courroie crantée HTD 5M** | **Courroie HTD 5M, 90 dents / 15 dents (1:6, provisoire)** | Silencieuse, sans graissage, tolère un petit défaut d'alignement, rapport facile à changer (autres poulies) après la mesure du générateur ; les engrenages en PETG s'useraient à la chaleur |
| Générateur | Moteur à courant continu à balais ; moteur brushless de modélisme ; alternateur de voiture ; **générateur triphasé à aimants permanents « basse vitesse » pour petite éolienne** | **Générateur à aimants 12 V, 200 W, basse vitesse** | Pas de balais à user (poussière), pas d'excitation à alimenter (l'alternateur de voiture consomme ≈ 30-50 W d'excitation, plus que la production à vent moyen), faible couple de démarrage à choisir (« coreless » ou faible effet de crantage) |
| Régulation | Régulateur maison (ESP32 + délestage) ; régulateur solaire MPPT seul ; **régulateur hybride éolien/solaire du commerce + frein indépendant piloté par l'ESP32** | **Régulateur hybride + frein ESP32** | C'est ce que promet le dossier (« régulateur de charge hybride ») ; il gère la charge et le délestage, testé par le fabricant ; notre frein ajoute une 2ᵉ protection indépendante. Un régulateur solaire seul est **dangereux** : batterie pleine, il coupe l'entrée et l'éolienne s'emballe |
| Batterie | Plomb 12 V ; **LiFePO4 12,8 V 50 Ah** | **LiFePO4** | Supporte mieux la chaleur et les cycles quotidiens, plus sûre que le Li-ion classique ; 640 Wh suffisent pour un démonstrateur (rubrique 6). Le régulateur doit avoir un profil LiFePO4 ou des tensions réglables |
| Mesure de l'éolien | INA219 ; INA226 (36 V max) ; **INA228 (85 V max)** | **INA228** | Le générateur peut dépasser 36 V à vide avant que le frein ne se serre : l'INA226 serait détruit. L'INA228 accepte 85 V et mesure aussi l'énergie |
| Mesure solaire et batterie | **INA226 + shunts 20 A / 75 mV** | **INA226** | Tensions < 25 V, 16 bits, courant jusqu'à 20 A avec le shunt externe |
| Anémomètre | Anémomètre analogique 0-5 V ; anémomètre à ultrasons (cher) ; **anémomètre à coupelles à impulsions + girouette (kit SparkFun SEN-15901)** | **Kit à coupelles** | Simple (un contact par tour), sans alimentation, 1 Hz = 2,4 km/h (0,667 m/s) d'après la fiche du kit ; girouette à résistances lue par l'ADC ; étalonné contre un anémomètre portatif (E1) |
| Vitesse du rotor | Fréquence d'une phase du générateur ; **capteur à effet Hall + aimant sur l'arbre** | **Effet Hall** | Mesure directe, même frein serré ou générateur débranché |
| Fixation sur le toit | Lest seul (≈ 500 kg pour éviter le basculement) ; mât encastré sur platine ; **mât basculant haubané (3 haubans)** | **Mât basculant + 3 haubans** | Le lest serait trop lourd pour une dalle de toit ; les haubans reprennent l'effort du vent avec des ancrages plus petits ; le mât basculant permet de **descendre le rotor** pour l'entretien et avant une tempête annoncée |
| Mesure du jour et de la nuit | Heure fixe ; **calcul du lever et du coucher du soleil + courant du panneau** | **Les deux** | L'horloge donne le coucher du soleil calculé ; le courant du panneau quasi nul (< 50 mA) confirme la nuit réelle ; les deux compteurs sont comparés |

### Écarté (pour ne pas reposer la question)

- **Darrieus « H » à pales profilées** (Cp plus élevé) : démarre mal seul, tourne 3 à 4 fois plus vite
  (≈ 600-800 tr/min pour 1 m de diamètre à 12 m/s) ; les pales subissent alors une accélération
  centrifuge de plusieurs centaines de g : une pale qui se détache sur un toit est un **danger grave**.
  À reconsidérer seulement après un Savonius qui fonctionne, avec l'accord des encadrants.
- **Éolienne à axe horizontal** : doit s'orienter, souffre de la turbulence des toits ; ce n'est pas ce
  que promet le dossier (axe vertical).
- **Alternateur de voiture** : courant d'excitation trop important pour une petite éolienne, vitesse
  utile trop élevée (> 1 500 tr/min).
- **Engrenages imprimés en 3D pour le multiplicateur** : usure et fluage à la chaleur du toit.
- **Régulateur solaire (PWM ou MPPT) seul sur l'éolienne** : il ouvre le circuit quand la batterie est
  pleine, l'éolienne tourne alors à vide et s'emballe.
- **Batterie plomb** : vieillit vite à la chaleur ; la LiFePO4 coûte plus cher à l'achat mais dure plus
  longtemps.
- **PLA** pour les pièces imprimées : ramollit vers 55-60 °C, température vite atteinte au soleil sur un
  toit de Djibouti.
- **Visserie zinguée ordinaire** et **acier non protégé** : rouillent vite à l'air salin.

## 6. Dimensionnement et calculs

Détail, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Résumé (toutes des **estimations**) :

| Grandeur | Valeur estimée |
|---|---|
| Surface balayée | A = D × H = 1,0 × 1,0 = **1 m²** |
| Masse volumique de l'air | ρ ≈ 1,15 kg/m³ (35 °C) ; 1,2 kg/m³ pour les calculs d'efforts (cas défavorable) |
| Coefficient de puissance du rotor | Cp ≈ 0,15 (à mesurer en E3 sur maquette, en E10 en vrai) |
| Rendement électrique (courroie 0,9 × générateur 0,75 × pont + régulateur 0,85) | η ≈ 0,57 |
| Puissance électrique | P ≈ 0,049 · v³ W : ≈ 3 W à 4 m/s, ≈ 6 W à 5 m/s, ≈ 25 W à 8 m/s, **≈ 50 W à 10 m/s**, **≈ 85 W à 12 m/s** |
| Vent de démarrage de la charge | ≈ 3,5 m/s (dépend du générateur et du rapport, E4) |
| Vitesse du rotor (λ = 0,8) | ≈ 15 tr/min par m/s : 76 tr/min à 5 m/s, 153 à 10 m/s, 183 à 12 m/s |
| Vitesse du générateur (rapport 1:6) | ≈ 320 tr/min au démarrage, ≈ 1 100 tr/min à 12 m/s |
| Couple sur l'arbre du rotor à 12 m/s | ≈ 7,8 N·m (≈ 1,2 N·m côté générateur) |
| Énergie électrique par an (loi de Rayleigh, vent moyen à hauteur du rotor) | 3 m/s (cas défavorable) : ≈ 19 kWh ; 4 m/s : **≈ 50 kWh** ; 5 m/s : **≈ 98 kWh** ; 6 m/s : **≈ 154 kWh** |
| Énergie par jour | 3 m/s : ≈ 51 Wh ; 4 m/s : ≈ 137 Wh ; 5 m/s : ≈ 268 Wh ; 6 m/s : ≈ 422 Wh |
| Part du temps où le vent dépasse 10 m/s (Rayleigh) | 4 m/s moyen : ≈ 0,7 % ; 5 m/s : ≈ 4 % ; 6 m/s : ≈ 11 % : la puissance « nominale » est rarement atteinte |
| Vitesse en bout de flasque à 250 tr/min (rotation) | ≈ 14 m/s ≈ 52 km/h : rotor lent, mais zone d'exclusion obligatoire (rubrique 13) |
| Part produite la nuit | ≈ 50 % si le vent est le même jour et nuit (**à mesurer** : profil horaire du vent en E2) |
| Consommation propre de l'électronique | ≈ 0,5 W ≈ 12 Wh/jour (3 à 9 % de la production) |
| Effort du vent de survie sur le rotor freiné (40 m/s, Ct = 1,5) | ≈ 1 440 N |
| Moment à la base du mât (rotor à 1,75 m) | ≈ 2 600 N·m → tube acier **88,9 × 4 mm** : ≈ 120 MPa (S235 : coefficient ≈ 2) |
| Arbre plein Ø 40 mm en porte-à-faux | ≈ 126 MPa au palier haut dans le cas de survie |
| Haubans (3, fixés à 1,2 m, ancrés à 1,5 m du pied) | ≈ 2,8 kN par hauban au pire (≈ 3,2 kN avec marge) → câble inox Ø 5 mm (rupture ≈ 13 kN, coefficient ≈ 4) |
| Effort centrifuge sur un godet à 250 tr/min | ≈ 200 N (tenu par les rivets dans les flasques) |
| Énergie cinétique du rotor à 250 tr/min | ≈ 750 J (raison de la barrière de sécurité pendant les essais) |
| Batterie | LiFePO4 12,8 V 50 Ah = 640 Wh ; ≈ 3 jours de la charge de démonstration (≈ 160 Wh/jour) à 80 % de décharge |

**Bilan honnête :** sur un toit, une éolienne de 1 m² produit **peu** : de l'ordre de 0,05 à 0,4 kWh par
jour selon le vent (vent moyen de 3 à 6 m/s). À 50 FDJ le kWh, cela fait ≈ 950 à 7 700 FDJ par an : **le projet ne se rembourse
pas** par l'énergie produite (rubrique 14). Sa valeur est ailleurs : **mesurer** le vent sur les toits de
Djibouti et dire, chiffres à l'appui, dans quels cas une éolienne de toit vaut la peine.

## 7. Matériel (nomenclature)

Nomenclature complète (référence, caractéristiques, rôle, prix, statut, matériel refusé) :
[`docs/materiel.md`](docs/materiel.md). Résumé :

| Groupe | Contenu principal | Prix estimé |
|---|---|---|
| Station de mesure du vent | ESP32, kit anémomètre + girouette SparkFun SEN-15901, anémomètre portatif de référence, DS3231, microSD, OLED, boîtier IP65, petit mât | ≈ 183 USD ≈ 32 500 FDJ |
| Maquette | PETG, petit moteur à courant continu utilisé en générateur, ventilateur, tachymètre optique, roulements | ≈ 104 USD ≈ 18 500 FDJ |
| Mécanique | Générateur 200 W, poulies et courroie HTD 5M, arbre Ø 40 mm, 2 paliers UCF208, tôles d'aluminium 5754, visserie inox A4, frein à disque, mât 88,9 × 4 galvanisé, haubans inox, ancrages | ≈ 672 USD ≈ 119 400 FDJ |
| Électrique et électronique | Régulateur hybride, batterie LiFePO4 50 Ah, panneau 100 W, pont triphasé, MOSFET de frein, INA228 + 2 × INA226, capteurs, fusibles, câbles, boîtier IP65 | ≈ 630 USD ≈ 112 000 FDJ |
| **Total estimé** | | **≈ 1 590 USD ≈ 282 400 FDJ** |
| **Avec 15 % d'imprévus** | | **≈ 1 830 USD ≈ 324 700 FDJ** |
| Budget réel | | **À compléter** (factures) |

Prix en ligne courants convertis à 1 USD ≈ 177,7 FDJ, **port et douane non compris**. Les postes les plus
incertains : le générateur (40 à 150 USD selon la qualité), la batterie et le mât (prix local du tube et
de la soudure : **À compléter**).

**Statut de tout le matériel : À commander.** Matériel déjà disponible (panneau, batterie, outillage,
imprimante 3D, poste à souder au FabLab) : **À compléter**.

**Outillage nécessaire :** multimètre (calibre 10 A DC), pince ampèremétrique DC si possible, tachymètre
optique, perceuse à colonne (ou tour) à vitesse variable pour le banc du générateur, cisaille et plieuse
ou rouleuse à tôle (ou gabarit de cintrage en bois), riveteuse, scie à métaux, poste à souder (mât et
platines, **soudeur qualifié**), clé dynamométrique, imprimante 3D (PETG/ASA), fer à souder, pince à
sertir. Disponibilité au FabLab : **À compléter**.

## 8. Alimentation et câblage

### Schéma de puissance

```
Générateur triphasé ─(3 fils 4 mm²)─► pont triphasé 35 A ─┬─────────────► INA228 (shunt côté +) ─► diode Schottky ─► entrée « éolienne »
 (U, V, W)                           sur radiateur        │                                         100 V 20 A         du régulateur hybride
                                                          ├─► MOSFET de frein (D-S entre + et −, serré par défaut)
                                                          └─► diode d'écrêtage TVS 5KP48A (surtensions brèves)

Panneau 100 W ─► fusible 10 A ─► shunt INA226 n°1 ─► entrée « PV » du régulateur hybride

Régulateur hybride ─► sortie batterie ─► shunt INA226 n°2 ─► fusible 40 A (au plus près de la borne) ─► coupe-batterie ─► batterie LiFePO4 12,8 V 50 Ah
                   ─► sortie délestage ─► résistance de délestage fournie (sur support métallique, à l'ombre, ventilée)

Sortie batterie du régulateur, AVANT le shunt INA226 n°2 ─► fusible 10 A ─► répartiteur :
              ├─ fusible 2 A ─► convertisseur 12 V → 5 V ─► ESP32, capteurs
              ├─ fusible 5 A ─► module MOSFET n°1 ─► charge prioritaire (LED 12 V)
              └─ fusible 5 A ─► module MOSFET n°2 ─► charge secondaire (ventilateur 12 V)
```

Remarques :

- Le régulateur hybride retenu doit accepter une **entrée éolienne en continu** déjà redressée (la plupart
  ont leur propre pont triphasé : du continu appliqué sur deux de ses bornes passe par ses diodes). **À
  vérifier sur la notice du modèle choisi** avant l'achat, et à l'essai E7. Si ce n'est pas possible :
  mesurer l'éolien côté alternatif (variante décrite dans `docs/calculs.md`, section 8).
- **Répartiteur des charges côté régulateur du shunt n°2** (corrigé le 25/12/2026) : l'INA226 n°2 voit alors tout ce qui entre et
  sort de la batterie. Branché directement sur la batterie, il laisserait passer la consommation des charges sans la compter, et le
  niveau de charge calculé serait faux.
- La **diode anti-retour** empêche la batterie de se vider dans le frein ou dans le générateur.
- Le frein court-circuite la sortie du pont **avant** le shunt de l'INA228 : le fort courant de freinage
  ne traverse pas la mesure.
- La **masse commune** est le − de la batterie. Le − du pont triphasé n'est relié au − de la batterie
  qu'à travers le régulateur (à vérifier : certains régulateurs coupent le − ; dans ce cas, relier
  l'INA228 au − du régulateur, voir E7).
- **Mise à la terre** : le mât est relié à la terre du bâtiment (protection contre la foudre et les
  charges électrostatiques dues au vent chargé de poussière). Accord et branchement par un
  **électricien** : **À compléter**.

### Commande du frein (sécurité positive)

```
Batterie +12 V ─► diode ─┬─► 10 kΩ ─┬──────────────► grille du MOSFET IRFB4110 (100 V)  → frein SERRÉ par défaut
Bus éolien     ─► diode ─┘          ├─► Zener 15 V vers la masse (protège la grille)
                                    └─► collecteur du phototransistor PC817 (émetteur à la masse)

ESP32 GPIO 25 ─► 330 Ω ─► contact NF de l'ARRÊT D'URGENCE ─► LED du PC817 ─► masse
   GPIO 25 = HIGH  →  LED allumée  →  grille tirée à 0 V  →  frein DESSERRÉ
   GPIO 25 = LOW, ESP32 éteint, en redémarrage, ou arrêt d'urgence enfoncé  →  frein SERRÉ
```

Le frein est alimenté par la batterie **ou** par le générateur lui-même (deux diodes en « OU ») : il
fonctionne même batterie débranchée. Le comportement exact quand le générateur est la seule source
(la tension s'effondre dès que le frein serre) est **à vérifier en E5** ; si le frein « hoquette », ajouter
un condensateur de maintien sur la grille ou garder la batterie toujours branchée.

### Tableau des broches (ESP32 DevKit V1)

| Broche | Rôle | Remarque |
|---|---|---|
| GPIO 21 / 22 | I²C (SDA / SCL) | INA228 (0x40, éolien), INA226 (0x41, solaire), INA226 (0x44, batterie), DS3231 (0x68), OLED (0x3C) |
| GPIO 27 | Anémomètre (contact sec) | Interruption, rappel 10 kΩ vers 3,3 V, filtre RC 1 kΩ / 100 nF + anti-rebond logiciel |
| GPIO 35 | Girouette | ADC1 (entrée seule), pont avec 10 kΩ vers 3,3 V |
| GPIO 34 | Capteur à effet Hall (rotor) | Entrée seule, rappel externe 10 kΩ vers 3,3 V ; capteur A3144 alimenté en 5 V (sortie à collecteur ouvert) |
| GPIO 4 | Bus 1-Wire | 2 × DS18B20 (batterie, boîtier), rappel 4,7 kΩ |
| GPIO 25 | Commande du frein (HIGH = desserré) | Via l'arrêt d'urgence et l'optocoupleur PC817 |
| GPIO 26 | Charge prioritaire | Module MOSFET compatible 3,3 V |
| GPIO 33 | Charge secondaire | Module MOSFET compatible 3,3 V |
| GPIO 32 | Bouton « frein manuel / réarmement » | Rappel interne, appui long 3 s pour réarmer |
| GPIO 18 / 19 / 23 / 5 | Carte microSD (SCK / MISO / MOSI / CS) | SPI |
| GPIO 2 | LED d'état | Clignote en marche, fixe = frein serré |

Les capteurs sur le mât (Hall, anémomètre) sont reliés par **câble blindé** (blindage à la masse côté
boîtier seulement) ; longueur ≈ 3 à 10 m.

### Sections de câbles et fusibles (estimation)

| Liaison | Courant maximal | Câble | Protection |
|---|---|---|---|
| Générateur → pont | ≈ 15 A en charge, ≈ 20-30 A brefs au freinage (à mesurer en E4) | 4 mm², 3 fils | Aucune (un fusible qui fond laisserait l'éolienne sans charge : interdit) |
| Pont → régulateur | ≈ 8 A | 4 mm² | Aucune, pour la même raison |
| Panneau → régulateur | ≈ 6 A | 2,5 mm² | Fusible 10 A |
| Régulateur → batterie | ≈ 15 A | 6 mm² | Fusible 40 A au plus près de la batterie + coupe-batterie |
| Batterie → charges | ≈ 5 A | 1,5 à 2,5 mm² | Fusibles 2 A et 5 A |

## 9. Fabrication et mécanique

Étapes détaillées, cotes, réglages et contrôles : [`docs/fabrication.md`](docs/fabrication.md). Résumé :

| Pièce | Procédé | Matériau |
|---|---|---|
| Maquette du rotor à l'échelle 1/5 (D = 0,2 m) | Impression 3D (godets interchangeables : recouvrement 0 ; 0,15 ; 0,25) | PETG |
| Godets (4) | Tôle découpée à la cisaille, cintrée sur un gabarit de rayon 270 mm | Aluminium 5754, 1 mm |
| Flasques (3 disques Ø 1,1 m) | Découpe, perçage, raidisseurs rivetés | Aluminium 1,5 mm |
| Équerres de fixation des godets | Pliage | Aluminium 2 mm |
| Arbre | Tronçonnage, portées usinées (tour du FabLab ou atelier extérieur) | Acier Ø 40 mm (inox 304 ou C45 galvanisé) |
| Moyeux | Usinage ou achat (moyeux à serrage pour arbre de 40 mm) | Acier |
| Platine de tête de mât (paliers + générateur) | Découpe, perçage, trous oblongs pour tendre la courroie | Acier 8 mm galvanisé |
| Mât, charnière de pied, points d'attache des haubans | Soudure par un **soudeur qualifié**, puis galvanisation ou peinture riche en zinc | Tube 88,9 × 4, S235 |
| Capot de transmission, supports de capteurs | Impression 3D | ASA (ou PETG peint en blanc) |

**Ordre de montage :** maquette → banc du générateur → rotor (étage 1, puis étage 2 décalé de 90°)
→ équilibrage → tête de mât (paliers, poulies, générateur, frein à disque) → essai au sol → mât,
haubans, ancrages sur le toit → levage par basculement → raccordement électrique.

Photos de chaque étape : `docs/photos/` (**À compléter**).

## 10. Programme

Le programme est **écrit** (25/12/2026) dans [`firmware/eolienne_toit/`](firmware/eolienne_toit/). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : éolienne 462 390 octets (35 %), station de vent 459 482 octets (35 %), simulation 409 794 octets (31 %) ; tests de la logique réussis.
Il n'a **jamais tourné sur une vraie carte ni avec de vrais capteurs** : les seuils restent des estimations jusqu'aux essais.

**Un seul programme au lieu de deux :** avec `STATION_SEULE true` (dans `config.h`), c'est la station de vent de la campagne E1-E2 ;
avec `false`, c'est l'éolienne complète. Les fichiers de mesure ont le même format.

### Ce qu'il fait

| Tâche | Période | Rôle |
|---|---|---|
| Mesures et frein | 1 s | Vent, rotor, tensions et courants, puis machine à états du frein, puis charges |
| Statistiques du vent | 1 s | Rafale 3 s, moyenne et turbulence sur 10 min (fenêtre glissante) |
| Journal | 60 s | Une ligne sur la carte SD : vent, écart-type, rafale, direction, puissances, état |
| Événements | à chaque changement | Date, heure, état et cause : c'est la preuve de l'essai E12 |
| Bilan | au lever du soleil | Énergie éolienne **de jour et de nuit**, solaire, vent moyen, freinages |

### Machine à états du frein

| État | Frein | Entrée dans l'état | Sortie |
|---|---|---|---|
| `DEMARRAGE` | Serré | Mise sous tension | Capteurs présents et cohérents depuis 30 s → `MARCHE` |
| `MARCHE` | Desserré | Tout va bien | Un seuil dépassé → `FREIN_VENT_FORT` / `FREIN_SURVITESSE` / `FREIN_TENSION` |
| `FREIN_VENT_FORT` | Serré | Vent moyen 10 min > 15 m/s ou rafale 3 s > 20 m/s | Vent moyen 10 min < 12 m/s **et** aucune rafale > 17 m/s pendant 10 min → `MARCHE` |
| `FREIN_SURVITESSE` | Serré | Rotor > 250 tr/min, ou λ > 1,5 pendant 10 s au-dessus de 100 tr/min, par rapport au vent moyen d'une minute (rotor qui s'emballe) | Réarmement automatique après 30 min si le vent est redescendu ; après 3 déclenchements dans la journée : `DEFAUT` |
| `FREIN_TENSION` | Serré | Tension du bus éolien > 40 V, ou batterie > 14,6 V, ou batterie > 50 °C | Retour sous les seuils pendant 5 min → `MARCHE` |
| `MAINTENANCE` | Serré | Bouton (appui long) ou commande série | Appui long → `DEMARRAGE` |
| `DEFAUT` | Serré | Capteur absent (INA, anémomètre muet alors que le rotor tourne, Hall muet alors que l'éolien produit) ; une carte SD pleine ou absente n'entraîne **pas** de défaut (simple alarme) | Réarmement **manuel** seulement |

Précisions ajoutées en écrivant le programme :

- **λ se compare au vent d'une minute**, pas au vent instantané : dans une accalmie, le rotor continue sur sa lancée et λ monte sans danger.
- Le frein ne se desserre que si **aucun** seuil n'est dépassé, quel que soit l'état : un frein serré pour la tension reste serré par vent fort.
- `DEFAUT` est **gardé en mémoire** : une coupure de courant ne l'efface pas.
- Délais avant `DEFAUT` : mesure électrique absente 10 s, anémomètre muet 30 s (rotor au-dessus de 60 tr/min), capteur du rotor muet 10 s (production au-dessus de 5 W).
- Alarme si le rotor dépasse 60 tr/min malgré le frein (voir `docs/calculs.md`, section 5).

### Fichiers

```
firmware/eolienne_toit/
  eolienne_toit.ino    tâches, sorties, écran, bouton, commandes
  vent.h               fréquence, girouette, statistiques, lever et coucher du soleil   (logique pure, testée)
  frein.h              machine à états et seuils du frein                               (logique pure, testée)
  energie.h            batterie, usages prioritaires, bilan jour / nuit                 (logique pure, testée)
  simulation.h         éolienne imaginaire                                              (logique pure, testée)
  materiel.h           broches et capteurs
  journal.h            fichiers CSV sur la carte SD
  config.h             réglages (aucun mot de passe : pas de Wi-Fi)
logiciel/analyse_vent.py     analyse des fichiers sur ordinateur (E2, E10, E11)
tests/test_eolienne.cpp      tests de la logique
tests/test_analyse_vent.py   tests de l'analyse
```

### Mise en route

1. Arduino IDE : carte **esp32 d'Espressif**, bibliothèques `OneWire`, `DallasTemperature`, `Adafruit SSD1306`, `Adafruit GFX Library`.
   INA228, INA226 et DS3231 sont lus directement, sans bibliothèque.
2. Laisser `MODE_SIMULATION true` et téléverser : un ESP32 seul suffit (1 minute simulée par seconde, frein toujours serré).
   Taper `w 18` pour une tempête, `w 6` pour revenir au calme, `z 1`, `z 2`, `z 3` pour les pannes.
3. Station de vent : `MODE_SIMULATION false`, `STATION_SEULE true`, puis régler l'horloge (`h`).
4. Éolienne : `STATION_SEULE false`, puis attribuer les sondes (`l`, `p`).

| Commande (Moniteur série) | Effet |
|---|---|
| `i` / `b` | Mesures / bilan de la journée en cours |
| `m` / `r` | Maintenance (frein serré) / réarmer. Même effet avec le bouton, appui de 3 s |
| `h 2026-12-25 14:30` | Régler l'horloge, à l'heure de Djibouti |
| `c 0.667 0` | Étalonnage de l'anémomètre, v = a × f + b (essai E1) |
| `l` / `p 2 1` | Liste des sondes / la sonde n° 2 est sur la batterie (1) ou dans le boîtier (2) |

### Analyse sur ordinateur

```
python logiciel/analyse_vent.py CARTE_SD/2026-*.csv --bilans CARTE_SD/bilans.csv
```

Affiche la disponibilité, le vent moyen (jour, nuit), la loi de Weibull, la rose des vents, la turbulence, la rafale maximale, l'énergie
estimée, la courbe de puissance par intervalles de 0,5 m/s et l'énergie des nuits (médiane et P80). Python 3 seul suffit.

### Limites connues

- **L'ESP32 ne sait pas si l'arrêt d'urgence est enfoncé** : il croit le frein desserré alors que le câblage le serre. C'est sans danger, mais l'état affiché est faux.
- **Pas de détection d'un frein en panne quand il devrait être desserré** ; frein serré, l'alarme des 60 tr/min prévient.
- La charge de la batterie est supposée à 50 % au premier démarrage ; elle devient juste après une charge complète.
- Pas de Wi-Fi (consommation, exigence X11) : les données se lisent sur la carte SD.

### Tests de la logique

Les tests en C++ sont exécutés **par le compilateur** (`static_assert`) : ils reprennent tous les scénarios de la fiche E0 et une tempête simulée
de 30 min. Les tests Python vérifient l'analyse, dont l'énergie estimée de `docs/calculs.md` (≈ 268 Wh par jour pour 5 m/s).

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. Chaque étape se termine par un essai qui prouve qu'elle est finie.
Durées : **estimations** ; dates réelles : **À compléter**.

| Étape | Contenu | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 1 | **Station de mesure du vent** : ESP32 + anémomètre + girouette + horloge + microSD, étalonnée puis posée sur le toit choisi | E1 réussi, puis E2 lancé (données valides pendant 7 jours) | 3 semaines | Accord pour accéder au toit |
| 2 | **Campagne de vent** (tourne en parallèle des étapes 3 à 6) | E2 : ≥ 3 mois de données, rapport (Weibull, rose, profil jour/nuit) ; **décision « on continue / on change de toit »** | 3 à 12 mois | Étape 1 |
| 3 | **Maquette PETG 1/5** devant un ventilateur, frein de Prony | E3 : courbe Cp(λ) comparative, choix du recouvrement des godets | 3 semaines | Imprimante 3D |
| 4 | **Banc du générateur** : entraîné par une perceuse à colonne, mesure de Ke, rendement, courant de court-circuit ; choix du rapport de la courroie | E4 | 2 semaines | Générateur reçu |
| 5 | **Électronique de puissance et frein** sur banc (pont, MOSFET, diode, INA228, régulateur, batterie, panneau) | E5 (frein, sécurité positive), E7 (chaîne complète, précision des mesures, consommation propre) | 4 semaines | Étape 4 |
| 6 | **Rotor taille réelle** : godets, flasques, arbre, équilibrage | E6 | 4 semaines | Étape 3 (recouvrement choisi), matériaux |
| 7 | **Essai au sol** en vent réel, rotor à 1 m du sol dans un espace dégagé et balisé | E8 : démarrage seul, première courbe de puissance, frein en vrai | 3 semaines | Étapes 5 et 6 |
| 8 | **Mât et fixation sur le toit** : fabrication, contrôle des ancrages par une personne qualifiée | E9 | 3 semaines | Étape 2 (décision), accord des services techniques |
| 9 | **Mise en service sur le toit** | E10 (courbe de puissance ≥ 1 mois), E12 (frein par vent fort réel) | 1 à 3 mois | Étapes 7 et 8 |
| 10 | **Couplage solaire + usages prioritaires** | E11 (énergie après le coucher du soleil), E13 (délestage) | En parallèle de l'étape 9 | Étape 9 |
| 11 | **Endurance et bilan** | E14 (30 jours sans panne), rubrique 16 remplie | 1 mois minimum | Étape 10 |

Jalons : **J1** station de vent en service ; **J2** décision après 3 mois de vent ; **J3** essai au sol
réussi ; **J4** éolienne sur le toit ; **J5** premier mois de mesures complet. Dates : **À compléter**.

## 12. Essais

Fiches détaillées (méthode, mesures, critère de réussite) : [`docs/essais.md`](docs/essais.md).
**Aucun essai n'a encore été fait.**

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| E0 | Logique sur PC, puis simulation sur ESP32 | Scénarios de vent, de vitesse et de tension simulés | Bonnes transitions du frein et des charges | Logique testée par le compilateur le 25/12/2026 ; simulation sur carte à faire |
| E1 | Étalonnage de l'anémomètre | Côte à côte avec un anémomètre portatif, moyennes 1 min | Écart ≤ 0,5 m/s entre 3 et 15 m/s | À faire |
| E2 | Campagne de vent sur le toit | Journal à 1 min, ≥ 3 mois | Vent moyen, Weibull, rose, profil jour/nuit, turbulence, rafale max | À faire |
| E3 | Maquette 1/5 devant un ventilateur | Frein de Prony, tachymètre | Courbe Cp(λ) comparative ; meilleur recouvrement | À faire |
| E4 | Banc du générateur | Perceuse à colonne, bras de réaction + capteur de force | Ke, rendement, courant de court-circuit, rapport retenu | À faire |
| E5 | Frein électrique et sécurité positive | Générateur entraîné, coupures volontaires | Frein serré dans tous les cas de défaut | À faire |
| E6 | Équilibrage et rotation du rotor | Équilibrage statique, accéléromètre du téléphone (phyphox) | Vibration ≤ 0,5 m/s² eff. à 150 tr/min (estimation), faux-rond ≤ 3 mm | À faire |
| E7 | Chaîne électrique complète sur banc | Comparaison avec le multimètre, mesure de la consommation propre | Erreur ≤ 3 %, ≤ 0,6 W | À faire |
| E8 | Essai au sol en vent réel | Rotor à 1 m du sol, zone balisée | Démarrage ≤ 3,5 m/s, frein efficace | À faire |
| E9 | Contrôle de la fixation sur le toit | Couples de serrage, tension des haubans, contrôle par une personne qualifiée | Fiche de contrôle signée | À faire |
| E10 | Courbe de puissance sur le toit | Intervalles de 0,5 m/s, moyennes 1 min, ≥ 1 mois | ≥ 40 W à 10 m/s (si ce vent est assez fréquent ; sinon compléter par E8) | À faire |
| E11 | Énergie après le coucher du soleil | Compteurs jour / nuit, ≥ 1 mois | Valeur mesurée et comparée à l'estimation | À faire |
| E12 | Freinage par vent fort réel | Journal des événements | Frein serré < 5 s après le seuil ; rotor freiné lent | À faire |
| E13 | Usages prioritaires | Décharge contrôlée de la batterie | Secondaire coupée à 50 %, prioritaire à 15 % | À faire |
| E14 | Endurance climat | 30 jours sur le toit, inspection | Aucune panne ; boîtier ≤ 60 °C ; batterie ≤ 45 °C | À faire |

## 13. Sécurité

Le projet cumule trois risques sérieux : **pièces en rotation**, **travail en hauteur** et **objet
lourd fixé sur un toit exposé au vent**. Les règles ci-dessous sont **obligatoires**. Comme prévu par le
dossier (« fixation sur le toit et sécurité par vent fort »), **aucune pose ni aucun essai sur le toit
sans la présence d'un encadrant** et sans l'accord écrit des services techniques de l'université.

### Rotation

- Rotor de ≈ 34 kg, ≈ 750 J d'énergie cinétique à 250 tr/min (estimation) : **zone d'exclusion** d'un
  rayon de 5 m (rubalise) pendant tous les essais en rotation, au sol comme sur le toit.
- **Jamais d'intervention sur le rotor s'il n'est pas immobilisé** : frein électrique serré **et** frein
  à disque serré **et** goupille de blocage en place.
- Courroie et poulies sous **capot** ; aucun vêtement ample, cheveux attachés.
- Avant chaque mise en rotation : contrôle visuel des rivets, des vis (repères de peinture sur les
  écrous), des godets et des flasques.
- Tout bruit ou vibration anormale : frein, arrêt, inspection.

### Travail en hauteur et toit

- Accès au toit **uniquement** par l'accès prévu par l'université ; toit avec **garde-corps** (ou
  acrotère ≥ 1 m) ; sinon harnais et point d'ancrage : **À vérifier** avec les services techniques.
- **Jamais seul** sur le toit : au moins 2 personnes, dont un encadrant pour la pose, le levage et la
  dépose.
- **Pas de travail sur le toit si le vent dépasse 8 m/s** (lu sur la station de mesure) ni aux heures
  les plus chaudes (risque de coup de chaleur : eau, chapeau, pauses à l'ombre).
- Levage du mât par **basculement** avec une perche de levage et un treuil ou un palan, 3 personnes au
  minimum, procédure dans `docs/fabrication.md`. Personne dans l'axe de chute du mât.
- Outils attachés ; rien ne doit pouvoir tomber du toit ; zone balisée en bas du bâtiment pendant les
  travaux.

### Fixation et vent fort

- Fixation calculée pour **40 m/s rotor freiné** (rubrique 6), **vérifiée par une personne qualifiée**
  (services techniques, ingénieur structure) avant la pose : état de la dalle, type et nombre
  d'ancrages, étanchéité du toit. **À compléter.**
- Haubans contrôlés chaque mois (tension, serre-câbles, corrosion).
- **Avant une tempête annoncée** (alerte météo, épisode de Khamsin fort) : frein serré, puis **mât
  basculé et rotor descendu** si possible.
- Le frein électrique **ne bloque pas forcément** le rotor par vent très fort (un Savonius a beaucoup de
  couple à l'arrêt) : il le fait tourner lentement. Vitesse du rotor freiné à mesurer en E5 et E12 ; si
  elle est trop élevée, ajouter un frein mécanique commandé.

### Électricité

- Batterie LiFePO4 12,8 V 50 Ah : **fusible 40 A au plus près de la borne** et coupe-batterie ; un
  court-circuit franc d'une batterie peut dépasser 1 000 A (fusion des outils, brûlures).
- Le générateur produit une tension **dès qu'il tourne**, même déconnecté : à vide et sans frein, il
  peut dépasser 40 V (au-delà de 75 V en survitesse). Toujours serrer le frein avant de toucher aux fils.
- Jamais de fusible ni d'interrupteur entre le générateur et le régulateur (une ouverture du circuit
  ferait s'emballer l'éolienne).
- Résistance de délestage : **brûlante** (plusieurs centaines de watts possibles) ; à monter sur un
  support métallique, loin de tout ce qui brûle.
- Mât relié à la terre (électricien).

### Pendant les essais

- Essais au sol : espace dégagé, zone balisée de 5 m, arrêt d'urgence à portée de main.
- Le premier essai de chaque étape se fait **en présence d'un encadrant**.
- Trousse de premiers secours, extincteur à poudre ou CO₂ près de la batterie.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 1 590 USD ≈ 282 400 FDJ (≈ 1 830 USD avec imprévus), dont ≈ 310 USD de batterie et de panneau qui
peuvent déjà exister sur le site. Coût réel : **À compléter**.

### Énergie produite et valeur (estimations)

| Vent moyen à hauteur du rotor | Énergie par an | Valeur au prix du réseau (≈ 50 FDJ/kWh) | Dont la nuit (si vent égal jour/nuit) |
|---|---|---|---|
| 3 m/s (défavorable) | ≈ 19 kWh | ≈ 950 FDJ ≈ 5 USD | ≈ 9 kWh |
| 4 m/s | ≈ 50 kWh | ≈ 2 500 FDJ ≈ 14 USD | ≈ 25 kWh |
| 5 m/s | ≈ 98 kWh | ≈ 4 900 FDJ ≈ 27 USD | ≈ 49 kWh |
| 6 m/s | ≈ 154 kWh | ≈ 7 700 FDJ ≈ 43 USD | ≈ 77 kWh |

Consommation propre de l'électronique : ≈ 4 kWh par an (≈ 200 FDJ). **Coût d'utilisation** : entretien
(rubrique 15), pas de combustible.

**Conclusion honnête :** au prix du réseau, l'éolienne de démonstration **ne se rembourse pas** (plus de
30 ans pour 1 600 USD). C'est le cas de la plupart des petites éoliennes de toit dans le monde : le vent
des toits est faible et turbulent. Le projet doit donc être jugé sur :

- la **mesure du gisement** sur un toit de Djibouti (donnée rare, utile pour tout projet futur) ;
- la **comparaison honnête** avec le solaire : à budget égal, combien de kWh produit un panneau
  (≈ 0,4 kWh/jour pour 100 W, estimation) et combien l'éolienne ;
- la **réduction de batterie** possible : chaque kWh produit la nuit est un kWh que la batterie n'a pas
  à stocker. Avec une LiFePO4 à ≈ 250-400 USD le kWh (estimation), l'énergie éolienne de nuit **régulière**
  vaut plus que son prix au réseau ; mais le vent n'est pas garanti chaque nuit : le gain réel sur la
  taille de la batterie se calcule avec les **nuits sans vent** mesurées en E2 et E11
  (`docs/calculs.md`, section 7).

### Ce que cela changerait à grande échelle

- Si la campagne montre des toits **bien ventés** (≥ 6 m/s), une éolienne de toit peut compléter un
  système solaire domestique et réduire la batterie nécessaire pour la soirée.
- Si les toits de la ville sont **peu ventés** (≤ 4 m/s), le résultat est aussi utile : il évitera aux
  ménages d'acheter des petites éoliennes qui ne produiront presque rien, et orientera vers des sites
  dégagés (bord de mer, plateaux) ou vers le solaire + batterie.
- Les données de vent (anonymes, sans adresse précise) pourront être publiées pour d'autres projets.

## 15. Entretien et durabilité

| Élément | Risque à Djibouti | Mesure prévue | Entretien |
|---|---|---|---|
| Godets et flasques | Air salin, sable (érosion) | Aluminium 5754 (marine), rivets alu ou inox (pas de mélange acier / alu sans isolation) | Inspection mensuelle des rivets ; nettoyage à l'eau douce tous les 3 mois |
| Paliers UCF208 | Poussière, chaleur | Roulements étanches (2RS), graisse haute température, capot | Graissage tous les 3 à 6 mois ; écouter le bruit |
| Courroie HTD 5M | Chaleur, UV, poussière | Capot, à l'ombre | Tension et usure tous les mois ; changement prévu chaque année (estimation) |
| Générateur | Poussière, sel, chaleur | Sous capot ventilé, presse-étoupes | Inspection ; mesure de Ke une fois par an (aimants) |
| Mât, platine, haubans | Corrosion | Acier galvanisé ou peinture riche en zinc, câble et accastillage inox A4 | Tension des haubans chaque mois ; retouche de peinture chaque année |
| Électronique | Chaleur, sel, poussière | Boîtier IP65 **à l'ombre**, vernis de tropicalisation, presse-étoupes | Inspection tous les 3 mois ; dessiccant |
| Batterie LiFePO4 | Chaleur (vieillissement) | Dans un local ou un coffre ventilé à l'ombre, sonde DS18B20, charge coupée > 45 °C | Contrôle de la capacité tous les 6 mois |
| Anémomètre | Usure des coupelles et du roulement, sable | Kit remplaçable | Nouvel étalonnage (E1) tous les 6 mois |
| Pièces imprimées | Soleil (UV, chaleur) | ASA, ou PETG peint en blanc | Remplacer si déformées ou fissurées |

Pièces d'usure à avoir en réserve : courroie, 2 roulements, rivets, coupelles d'anémomètre, fusibles.

## 16. Résultats et conclusion

**À compléter** quand les essais auront été faits. À remplir :

- Vent mesuré sur le toit (moyenne, Weibull, profil jour/nuit) et comparaison avec le Global Wind Atlas.
- Courbe de puissance mesurée et comparaison avec l'estimation P ≈ 0,049 · v³.
- Énergie produite après le coucher du soleil, par jour et par mois.
- Ce qui marche, ce qui ne marche pas, écarts entre estimations et mesures et leurs causes.
- Améliorations possibles : rotor Darrieus + Savonius (si le vent le justifie et avec l'accord des
  encadrants), régulateur MPPT éolien, mesures sur plusieurs toits, autre site plus venté.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 11/12/2026 | Dossier de conception rédigé (README, calculs, matériel, fabrication, essais). Rien de commandé, rien de fabriqué, aucun essai. |
| 19 décembre 2026 | Relu et corrigé : calculs refaits en Python (puissance, Rayleigh/Weibull, efforts, mât, haubans : tout confirmé) ; couple côté générateur 1,3 → 1,2 N·m ; batterie 150 → 160 Wh/jour (même valeur que calculs.md) ; coefficient des haubans 4,5 → 4 ; énergie cinétique 760 → 750 J ; plage de Cp harmonisée (0,15-0,25) ; panneau 100 W ≈ 0,4 kWh/jour ; scénario défavorable 3 m/s, limite de Betz chiffrée et part du temps au-dessus de 10 m/s ajoutés ; lest de l'essai au sol : poussée de 1 100 N = rafale de 35 m/s (et non 25) ; fiches d'essais avec statut « à faire » ; point ouvert signalé sur les hauteurs du mât (calculs.md, section 6). Aucun code dans ce dossier : aucune compilation ni test. |
| 25/12/2026 | Programme écrit (`firmware/eolienne_toit/`) avec ses tests, et outil d'analyse (`logiciel/`). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : éolienne 462 390 octets (35 %), station de vent 459 482 octets (35 %), simulation 409 794 octets (31 %) ; tests de la logique réussis. Schéma corrigé : les charges se branchent côté régulateur du shunt de la batterie. Aucun essai sur carte, aucun matériel. |
| À compléter | Choix du toit et accord des services techniques |
| À compléter | Station de vent en service (J1) |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt (par le
coordinateur).

## 18. Références et licences

### Sources des chiffres

- Africa Energy Portal : prix de l'électricité à Djibouti (≈ 0,28 USD/kWh, 2022).
- Trésor français (Direction générale du Trésor), fiche pays Djibouti : importations d'électricité.
- FMO et African Business : parc éolien du Ghoubet (2023).
- Global Wind Atlas (Université technique du Danemark, DTU) : vent moyen du site, **à consulter**.
- Normales climatiques de Djibouti (Météo Djibouti) : **À compléter**.

### Ouvrages et articles

- J. F. Manwell, J. G. McGowan, A. L. Rogers, *Wind Energy Explained: Theory, Design and Application*,
  Wiley (2ᵉ éd., 2009) : puissance du vent, loi de Weibull, courbe de puissance.
- J. V. Akwa, H. A. Vielmo, A. P. Petry, « A review on the performance of Savonius wind turbines »,
  *Renewable and Sustainable Energy Reviews*, 16 (2012), 3054-3064 : Cp, recouvrement, flasques.
- S. J. Savonius, « The S-rotor and its applications », *Mechanical Engineering*, 53 (1931).
- H. Piggott, *A Wind Turbine Recipe Book* (petites éoliennes artisanales, générateurs à aimants).
- Normes (à consulter, non reproduites) : IEC 61400-2 (conception des petites éoliennes),
  IEC 61400-12-1 (mesure de la courbe de puissance).

### Fiches techniques

ESP32 (Espressif) ; INA228 et INA226 (Texas Instruments) ; DS3231 (Analog Devices) ; DS18B20 (Analog
Devices) ; IRFB4110 (Infineon) ; PC817 (Sharp) ; A3144 (capteur à effet Hall, Allegro et équivalents) ;
kit SparkFun Weather Meter SEN-15901 ; notice du régulateur hybride choisi (**À compléter**) ; fiche du
générateur choisi (**À compléter**).

### Logiciels et bibliothèques (licences à vérifier dans chaque dépôt au moment de l'utilisation)

Arduino-ESP32 (Espressif, LGPL 2.1) ; bibliothèques INA228 / INA226 de Rob Tillaart (MIT) ; RTClib et
Adafruit SSD1306 / GFX (Adafruit, licences MIT et BSD) ; OneWire, DallasTemperature ; phyphox (RWTH Aachen,
application gratuite) pour les mesures de vibration ; Python, NumPy, pandas, Matplotlib, SciPy pour
l'analyse.
