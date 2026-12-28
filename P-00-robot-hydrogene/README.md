# P-00 · Le robot autonome à hydrogène vert

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py p00`.*

Rapport de conception du projet principal de la promotion Electric Engineering 3, Université de
Djibouti (2026-2027), porté par toute la promotion sur trois ans.

> *Un robot peut-il vivre de l'énergie du soleil et du vent, et savoir de lui-même quand rentrer faire le plein ?*

**État au 28/12/2026 :** conception sur papier (ce dossier). Aucun matériel commandé, aucun essai
réalisé, tous les programmes écrits et testés en simulation, jamais essayés sur le robot. Tous les chiffres sont des **estimations** jusqu'aux essais.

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
7. [Matériel (nomenclature)](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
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

---

## 1. Fiche d'identité

| | |
|---|---|
| Code | **P-00** |
| Titre | Le robot autonome à hydrogène vert |
| Catégorie | **P** : projet principal (toute la promotion, 3 ans) |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Toute la promotion ; répartition en sous-équipes : liste chez le coordinateur |
| Faisabilité (dossier de présentation) | **Ambitieuse**, « ambitieux mais réaliste sur trois ans » |
| Date de début | Année universitaire 2026-2027 (date exacte : **à compléter**) |
| Date visée de fin | Fin de l'année 3, 2028-2029 (date de soutenance : **à compléter**) |
| Budget estimé | ≈ 10 965 USD ≈ 1,95 million FDJ de matériel ; ≈ 13 700 USD ≈ 2,4 millions FDJ avec transport et imprévus (**estimation**, voir rubrique 7) |

### Statut des phases

| Phase | Objectifs (dossier de présentation) | Livrable | Statut |
|---|---|---|---|
| **Année 1** (2026-2027) | Station de production, chaîne hydrogène sur banc d'essai, premier bras et première main | Banc d'essai énergétique fonctionnel | **Conception en cours** (ce dossier). Bras et main : voir projet E-02 |
| Année 2 (2027-2028) | Base à roues, intégration des deux bras, alimentation par pile à combustible, premier plein | Robot mobile alimenté à l'hydrogène | À venir |
| Année 3 (2028-2029) | Navigation autonome, gestion de l'énergie, retour et raccordement automatiques | Démonstrateur complet et rapport final | À venir |

Lien avec les autres projets : la main et le bras viennent du projet **E-02** ; l'eau déminéralisée peut
venir du projet **U-01** (eau par le soleil) ; la mesure de l'ensoleillement peut être partagée avec
**U-09** (banc photovoltaïque).

## 2. Problème et contexte

### Le problème

Les véhicules et robots électriques dépendent de batteries lourdes, longues à recharger et sensibles à la
chaleur. Un robot autonome qui épuise son énergie loin de sa base devient inutilisable : quelqu'un doit
aller le chercher.

### Pourquoi à Djibouti

| Fait | Chiffre | Source |
|---|---|---|
| Prix de l'électricité | ≈ 28 cents de dollar le kWh en 2022 (≈ 50 FDJ), contre ≈ 5 cents en Éthiopie | Africa Energy Portal |
| Dépendance | Une grande partie de l'électricité est importée | Trésor français, fiche Djibouti |
| Premier parc éolien | Ghoubet, 60 MW, inauguré en septembre 2023 | FMO, African Business |
| Soleil | ≈ 5,5 kWh/m²/jour en moyenne (ordre de grandeur, **à vérifier** pour le site) | Global Solar Atlas |
| Chaleur | Souvent plus de 40 °C en été ; air salin et poussière | Climat local |
| Change | 1 USD ≈ 177,7 FDJ (franc arrimé au dollar) | |

Djibouti commence à exploiter ses propres ressources (soleil, vent). Le projet relie ces deux ressources
à un moyen de stockage qui supporte la chaleur, l'hydrogène, et **mesure chaque étape**, du kWh produit
au mètre parcouru par le robot.

### Ce qui existe déjà

| Existant | Ce que ça fait | Limite pour nous |
|---|---|---|
| Kits pédagogiques hydrogène (petit électrolyseur + petite pile, voitures miniatures) | Montrent la chaîne soleil → H₂ → électricité | Quelques watts, pas de robot utile, pas de plein autonome |
| Robots de service et robots aspirateurs | Retour automatique à la base pour se recharger | Batteries uniquement |
| Chariots et drones à pile à combustible (industrie, recherche) | Hydrogène sur un engin mobile | Coûteux, fermés, pas adaptés à une université |
| Logiciels libres ROS 2, Nav2, slam_toolbox | Cartographie, navigation, évitement d'obstacles | À adapter à notre robot |
| Main InMoov (open source), reprise par le projet E-02 | Main imprimée en 3D à 5 doigts | Force limitée (≈ 300-500 g en prise enveloppante, estimation E-02) |

**Ce que le projet apporte :** une chaîne complète et mesurée (soleil + vent → batterie → hydrogène →
robot), construite avec les moyens de l'université, un robot qui **décide seul** de rentrer, et un
**plein fait avec ses propres mains**.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** construire une station solaire et éolienne qui produit de l'hydrogène, et
un robot à roues à deux bras, alimenté par pile à combustible, qui travaille seul, revient avant la
panne et refait lui-même son plein.

### Exigences mesurables

Valeurs visées **proposées** (à valider avec les encadrants) ; le n° renvoie à [`docs/essais.md`](docs/essais.md).

| # | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| 1 | Production solaire de la station | ≥ 580 Wh/jour en moyenne (jours clairs) | ST1 |
| 2 | Production d'hydrogène | ≥ 20 NL/h ; ≥ 80 NL par jour de soleil | H2, H3 |
| 3 | Rendement de l'électrolyseur (système, PCI) | ≥ 50 % (≤ 6 Wh/NL) | H2 |
| 4 | Rendement de la pile (PCI) à 28 W | ≥ 40 % | H4 |
| 5 | Rendement de toute la chaîne (électricité → électricité) | Mesuré et expliqué (estimation ≈ 22 %) | H5 |
| 6 | Étanchéité du circuit hydrogène | Chute < 1 % en 1 h, aucune fuite détectée | H0 |
| 7 | Vitesse du robot | 0,5 m/s maximum (limite de sécurité) | R1 |
| 8 | Autonomie sur hydrogène | ≥ 2 h de mission | R5 |
| 9 | Stabilité | Aucun basculement sur 10°, bras tendus + 0,5 kg | R2 |
| 10 | Énergie de freinage récupérée | Mesurée et comparée au calcul | R3 |
| 11 | Tenue aux pointes des bras | Rail 6 V ≥ 5,0 V | R4 |
| 12 | Charge portée par les deux mains | 0,5 kg sur 10 m, 9 fois sur 10 | R6 |
| 13 | Évitement d'obstacles | 20 sur 20 sans contact, arrêt ≥ 0,3 m | N1 |
| 14 | Retour avant la panne | 10 sur 10, réserve ≥ 20 % à l'arrivée | N2 |
| 15 | Précision de l'accostage | ± 2 cm, ± 3°, 9 fois sur 10 | N3 |
| 16 | Plein par les mains du robot | 9 sur 10, aucune fuite, ≤ 5 min | R7, N4 |
| 17 | Arrêt d'urgence | Moteurs et hydrogène coupés en < 0,5 s | AU |

### Contraintes

| Contrainte | Valeur |
|---|---|
| Budget | ≈ 13 700 USD avec imprévus (**estimation**) ; budget réel **à compléter** (le dossier indique que la marge de financement est suffisante) |
| Taille du robot | ≈ 0,55 × 0,45 m au sol (passe une porte de 0,8 m) |
| Masse du robot | ≤ 25 kg (estimation actuelle ≈ 20 kg) |
| Climat | Fonctionner à 40 °C ; PETG (pas de PLA), aluminium et inox, coffrets IP65, filtres à poussière |
| Sécurité hydrogène | Petites quantités (≤ 120 NL sur le site), hydrures métalliques, essais encadrés |
| Délai | 3 ans (une phase par an) ; dates précises **à compléter** |

## 4. Principe de fonctionnement

### 4.1 La chaîne d'énergie

```
 Soleil ─► Panneaux 200 Wc ─► Régulateur MPPT ─┐
                                               ├─► Batterie LiFePO₄ de la station ─► Électrolyseur PEM ─► H₂ sous pression
 Vent ──► Éolienne de démo ─► Régulateur ──────┘                                    (eau déminéralisée)      │
                                                                                                       Sécheur │
                                                                                                               ▼
                                                                                          Cartouches d'hydrures (station)
                                                                                                               │
                                                                    échange de cartouche par les mains du robot│
                                                                                                               ▼
  Roues ◄─ Variateurs ◄─┐                                                           Cartouches d'hydrures (robot)
  (freinage ─► bus)     │                                                                                      │
  Bras ◄─ Supercondens. ◄─ Bus 12,8 V ◄─ Batterie tampon LiFePO₄ ◄─ DC-DC ◄─ Pile à combustible PEM ◄─ Détendeur
  Ordinateur, capteurs ◄┘
```

### 4.2 La physique en termes simples

**Électrolyse (station).** Le courant électrique casse l'eau : 2 H₂O → 2 H₂ + O₂. Dans un électrolyseur
PEM, une membrane laisse passer les protons et sépare l'hydrogène de l'oxygène. Deux règles suffisent :

- **Loi de Faraday :** il faut 2 électrons par molécule de H₂, donc le débit ne dépend que du courant :
  n(H₂) = N_cellules × I / (2F), avec F = 96 485 C/mol.
- **La tension fixe le prix en énergie :** au minimum 1,23 V par cellule ; en pratique ≈ 1,8 à 2 V.
  À 1,9 V, un litre normal (NL) de H₂ coûte ≈ 4,5 Wh (≈ 5,5 Wh avec les auxiliaires).

**Stockage par hydrures métalliques.** Certains alliages (type LaNi₅) absorbent l'hydrogène comme une
éponge, à basse pression (quelques bars). L'absorption **dégage de la chaleur** (il faut refroidir pour
remplir) et le vidage **en absorbe** (il faut un peu de chaleur pour vider : la chaleur de Djibouti et
celle de la pile aident). La pression dépend de la température (loi de Van 't Hoff) : ≈ 1,8 bar à 25 °C,
≈ 9 bar à 70 °C pour un alliage type LaNi₅. **Ne jamais laisser une cartouche au soleil.**

**Pile à combustible (robot).** L'inverse de l'électrolyse : H₂ + ½ O₂ → H₂O + électricité + chaleur.
Chaque cellule donne ≈ 0,6 à 0,8 V ; on en met plusieurs en série. Rendement ≈ 40 à 50 % (PCI) ;
le reste devient chaleur.

**Hybridation.** La pile n'aime pas les variations brusques. Elle fournit la **puissance moyenne**
(≈ 25 W) ; la **batterie tampon** fournit les pointes de traction et reçoit l'énergie de freinage ; les
**supercondensateurs** fournissent les pointes très courtes des bras (jusqu'à ≈ 150 W pendant moins d'une
seconde). Énergie d'un supercondensateur : E = ½ C V².

**Freinage récupératif.** En freinant, le moteur devient générateur et renvoie de l'énergie au bus :
½ m v² sur le plat (petit : 2,5 J à 0,5 m/s), m g h en descente.

**Décision de retour.** Le robot compare en permanence son énergie restante à l'énergie du retour,
plus une marge et une réserve (rubrique 6).

### 4.3 Schéma bloc

```
 ENTRÉES                               TRAITEMENT                                   SORTIES
 Soleil, vent, eau déminéralisée ─► ESP32 station (mesure, sécurité, électrolyse) ─► H₂ en cartouches, journal des énergies
 LiDAR, caméra, IMU, distances  ─►                                               ─► Roues (déplacement, évitement)
 Codeurs des roues              ─► Raspberry Pi 5 (carte, navigation, vision,     ─► Bras et mains (saisir, échanger les cartouches)
 Tensions, courants (INA226)    ─►   gestion de l'énergie, décision de retour)    ─► Accostage, plein
 Pression, température, H₂      ─► ESP32 traction / énergie / bras ×2             ─► Alarmes, coupure H₂, arrêt d'urgence
```

## 5. Choix de conception

| Question | Options étudiées | Critères | Retenu | Pourquoi |
|---|---|---|---|---|
| Stockage de l'hydrogène | Bouteille comprimée 200 bar ; hydrures métalliques ; ballon basse pression | Sécurité, quantité, encombrement | **Hydrures métalliques** | Basse pression, petites quantités, demandé par le dossier |
| Comment faire le « plein » | (A) Échange de cartouches par les mains ; (B) les mains engagent un raccord et la station transfère le H₂ dans les hydrures du robot | Sécurité, durée, faisabilité | **(A) Échange de cartouches** | Circuit H₂ du robot jamais ouvert (raccords auto-obturants), plein en quelques minutes ; (B) demande de refroidir les hydrures du robot pendant des heures |
| Type d'électrolyseur | Alcalin « fait maison » ; PEM | Sécurité, pureté | **PEM** | Gaz séparés par la membrane, H₂ pur ; l'alcalin maison est interdit (mélange explosif) |
| Pression de sortie de l'électrolyseur | Atmosphérique ; sous pression | Remplir les hydrures à 35-40 °C | **Sous pression** (critère éliminatoire) | À 35 °C le plateau est ≈ 2,6 bar : il faut pousser au-dessus |
| Puissance de la pile | 30 W ; 100 W | Marge, chaleur | **≈ 100 W** | Travaille à ≈ 30 % : meilleur rendement, marge dans la chaleur |
| Stockage électrique tampon | LiPo ; plomb ; LiFePO₄ | Chaleur, sécurité | **LiFePO₄** (station et robot) | Bien plus stable à la chaleur, pas d'emballement violent |
| Pointes des bras | Batterie seule ; supercondensateurs | Chute de tension | **Supercondensateurs 3 × 350 F par bras** | Le rail reste ≥ 5,7 V (calcul), la batterie est ménagée |
| Base | 4 roues motrices ; 2 roues motrices + 2 folles (différentiel) ; chenilles | Simplicité, odométrie, énergie | **Différentiel 2 + 2** | Simple à commander, odométrie fiable, demande peu d'énergie |
| Châssis | Bois ; acier ; profilés aluminium | Masse, sel, modularité | **Profilés aluminium** | Léger, ne rouille pas, se modifie facilement |
| Ordinateur embarqué | Raspberry Pi 5 ; Jetson Orin Nano | Prix, consommation, logiciels | **Raspberry Pi 5** | ≈ 6 W, ROS 2 fonctionne ; Jetson seulement si la vision le demande en année 3 |
| Microcontrôleurs | Arduino ; ESP32 | Continuité, Wi-Fi | **ESP32** | Déjà utilisé par E-02, Wi-Fi, assez d'entrées |
| Mesure de puissance | INA219 ; INA226 | Tension max, précision | **INA226** | 36 V et 16 bits (INA219 limité à 26 V) |
| Accostage | Ligne au sol ; infrarouge ; marqueur visuel + cône mécanique | Précision, robustesse au soleil | **Marqueur ArUco + cône de guidage + capteurs de distance** | La caméra donne la position, le cône corrige les derniers centimètres |
| Niveau d'hydrogène restant | Pression ; comptage par la loi de Faraday | Fiabilité | **Comptage (courant de la pile) + pesée au plein** | La pression d'un hydrure reste presque constante pendant le vidage |

**Écarté (pour ne pas reposer la question) :** bouteille 200 bar, électrolyseur maison ou « HHO »,
compresseur d'hydrogène, LiPo, PLA, MQ-8 comme seule sécurité, pile de 30 W pour le robot,
supercondensateurs de 100 F pour les bras. Détails : [`docs/materiel.md`](docs/materiel.md) § 8.

## 6. Dimensionnement et calculs

Toutes les valeurs sont des **estimations** ; détail, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md).

### 6.1 Bilan de puissance du robot (moyenne de mission)

| Consommateur | Moyenne | Pointe |
|---|---|---|
| Raspberry Pi 5 + caméra | 6 W | 12 W |
| LiDAR | 1,5 W | 2 W |
| ESP32 + capteurs | 1,5 W | 3 W |
| Traction (m ≈ 20 kg, 0,5 m/s, roule la moitié du temps : ≈ 3 W sur le plat, arrondi à 6 W pour les démarrages, virages et pentes) | 6 W | 50 W |
| Deux bras | 5 W | 150 W (< 1 s) |
| Auxiliaires de la pile | 2 W | 5 W |
| Pertes des convertisseurs | 2,5 W | |
| **Total** | **≈ 25 W** | |

### 6.2 Résultats principaux

| Grandeur | Estimation |
|---|---|
| Consommation d'hydrogène du robot (pile à 0,65 V/cellule, purges 10 %, DC-DC 90 %) | ≈ **20 NL/h** (≈ 1,8 g/h) |
| Énergie utile d'une cartouche de 20 NL (1,8 g de H₂) | ≈ 25 Wh sur le bus du robot |
| Autonomie avec 4 cartouches | ≈ **4 h** (exigence : ≥ 2 h) |
| Électrolyseur : énergie par NL (système) | ≈ 5,5 Wh/NL (rendement ≈ 55 % PCI) |
| Électricité pour remplir 4 cartouches (80 NL) | ≈ 440 Wh, ≈ 3,6 h avec 100 W dans la pile d'électrolyse (≈ 120 W pour tout le système) |
| Panneaux nécessaires | ≈ 140 Wc → **200 Wc** retenus (≈ 825 Wh/jour attendus) |
| Batterie de la station | LiFePO₄ 12,8 V **100 Ah** (1 jour sans soleil, entre 20 et 90 %) |
| Couple par moteur de roue | ≥ 1,8 N·m nominal, ≈ 100 tr/min, roues de 150 mm |
| Angle de basculement latéral | ≈ 33° (centre de gravité à 0,35 m) |
| Coefficient de stabilité vers l'avant (bras tendus + 0,5 kg + freinage) | ≈ 2,5 (critère ≥ 2) |
| Supercondensateurs d'un bras (3 × 350 F, pointe de 15 A au-delà de l'abaisseur pendant 1 s) | Rail 6 V → ≈ 5,7 V au plus bas |
| Énergie récupérée au freinage | 2,5 J par arrêt à 0,5 m/s ; ≈ 100 J par mètre de descente (≈ 50 % de m g h) |
| Rendement électricité → hydrogène → électricité | ≈ **22 %** (batterie seule : ≈ 85-90 %) |
| Quantité maximale de H₂ sur le site | 120 NL → salle d'au moins 30 m³, ventilée (règle : 10 % de la LII) |

### 6.3 Décision de retour

```
E_retour = d × e_m × 1,5 + P_fixe × t_retour + E_réserve       Retour si E_restante ≤ E_retour
```

`e_m` (énergie de traction par mètre) sera mesurée à l'essai R1. Exemple à 200 m : E_retour ≈ 25 Wh,
dont 20 Wh de réserve : sur un petit site, **la réserve domine**.

## 7. Matériel (nomenclature)

Nomenclature complète (référence, quantité, caractéristiques, rôle, prix estimé, statut) :
[`docs/materiel.md`](docs/materiel.md). Résumé :

| Ensemble | Pièces principales | Prix estimé (USD) | Statut |
|---|---|---|---|
| Station | 2 panneaux 100 Wc, MPPT 20 A, éolienne de démo + délestage, LiFePO₄ 12,8 V 100 Ah, **électrolyseur PEM sous pression ≈ 100-150 W**, sécheur, eau déminéralisée, électrovannes NF, capteurs de pression, raccords inox, soupape | ≈ 4 435 | À commander |
| Mesure | 10 INA226 + shunts, balance 0,01 g, charge électronique, sondes DS18B20, anémomètre | ≈ 265 | À commander |
| Sécurité | Détecteur H₂ certifié, MQ-8 (complément), extincteur, arrêts d'urgence, protections | ≈ 435 | À commander |
| Robot | **Pile PEM ≈ 100 W**, kit pédagogique, **6 cartouches d'hydrures ≈ 20 NL**, raccords auto-obturants, DC-DC, LiFePO₄ 12,8 V 10 Ah, supercondensateurs 350 F, motoréducteurs à codeur, BTS7960, châssis alu, Raspberry Pi 5, caméra, LiDAR, BNO085, VL53L1X, 4 ESP32, 2 bras E-02, PETG | ≈ 5 830 | À commander |
| **Total** | | **≈ 10 965 USD ≈ 1,95 million FDJ** (+25 % transport, douane, imprévus ≈ 13 700 USD ≈ 2,4 millions FDJ) | |

- Fournisseurs à Djibouti, devis et prix payés : **à compléter** (aucun fournisseur identifié à ce jour).
- Budget réel disponible et qui paie : **à compléter**.
- Matériel déjà disponible (fablab, laboratoires) : **à compléter**.
- Outillage : imprimante 3D PETG, outils pour profilés, fer à souder, multimètre, oscilloscope, clés pour
  raccords à bague, bouteille d'azote pour les essais d'étanchéité (disponibilité **à compléter**).
- Matériel refusé et pourquoi : [`docs/materiel.md`](docs/materiel.md) § 8.

## 8. Alimentation et câblage

### 8.1 Station (12 V)

```
 Panneaux 2 × 100 Wc ─► MPPT ─┐
 Éolienne ─► Régulateur + délestage ─┤
                                     ├─► Sectionneur + fusible 40 A ─► Batterie LiFePO₄ 12,8 V 100 Ah
                                     │
                                     ├─► fusible 15 A ─► relais ─► Électrolyseur PEM
                                     ├─► fusible 5 A ─► électrovannes NF, pompe du bain
                                     └─► fusible 2 A ─► ESP32 station + capteurs
 Arrêt d'urgence (contact NF) : coupe le relais de l'électrolyseur et les électrovannes (qui se ferment).
```

### 8.2 Robot (bus 12,8 V)

```
 Batterie LiFePO₄ 10 Ah ─► fusible 30 A ─► sectionneur ─► contacteur d'arrêt d'urgence ─► BUS 12,8 V
 Pile PEM ─► diode idéale ─► INA226 ─► DC-DC CC/CV 13,6 V ─────────────────────────────────┘
 BUS ─► fusibles 15 A ─► INA226 bidirectionnel ─► 2 × BTS7960 ─► 2 moteurs        (+ hacheur de freinage > 14,8 V)
 BUS ─► fusible 10 A ─► abaisseur 6 V / 10 A ─► banc 3 × 350 F ─► servos bras gauche   (idem bras droit)
 BUS ─► fusible 5 A ─► abaisseur 5 V / 5 A ─► Raspberry Pi 5 (+ ESP32 par USB)
 Électrovanne H₂ NF : alimentée seulement si arrêt d'urgence relâché ET ESP32 énergie d'accord.
```

### 8.3 Protections

- **Fusible au plus près de chaque batterie**, puis un fusible par départ.
- **Arrêt d'urgence matériel** (bouton coup de poing NF) : coupe les moteurs, les bras et l'électrovanne
  H₂ (qui se ferme sans courant : sécurité positive). Il ne passe **pas** par un programme.
- **Diode idéale** en sortie de pile : le courant ne peut pas y revenir.
- **Hacheur de freinage** : si le bus dépasse 14,8 V (freinage avec batterie pleine), une résistance
  dissipe l'excédent. La pile ne charge la batterie que jusqu'à ≈ 90 % (13,6 V).
- **Masse commune en étoile** depuis le − de la batterie ; les ESP32 et le Raspberry Pi partagent cette masse.
- Sections de câbles et calibres : [`docs/calculs.md`](docs/calculs.md) § 14.

### 8.4 Tableau des broches (proposition, à confirmer au câblage)

**ESP32 « traction »**

| Fonction | Broche |
|---|---|
| I²C (VL53L1X ×4 : avant gauche, avant centre, avant droit, arrière) SDA / SCL | GPIO 21 / 22 |
| BNO085 en mode « RVC » (sa sortie SDA/TX ; P0 au 3,3 V, P1 à la masse) | GPIO 13 |
| XSHUT des VL53L1X (changement d'adresse au démarrage) | GPIO 4, 16, 17, 23 |
| Moteur gauche RPWM / LPWM | GPIO 25 / 26 |
| Moteur droit RPWM / LPWM | GPIO 27 / 14 |
| R_EN + L_EN des deux variateurs (**10 kΩ vers la masse sur chacun** : moteurs coupés sans programme) | GPIO 32 (gauche) / 33 (droit) |
| Codeur gauche A / B | GPIO 34 / 35 (entrées seules, résistances de tirage externes) |
| Codeur droit A / B | GPIO 36 / 39 (entrées seules, résistances de tirage externes) |
| Pare-chocs (4 contacts **NF en série** vers la masse : un fil coupé arrête le robot) | GPIO 18 |
| Retour de l'arrêt d'urgence (lecture) | GPIO 19 |
| Liaison Raspberry Pi | USB (série) |

**ESP32 « énergie »**

| Fonction | Broche |
|---|---|
| I²C (INA226 : pile, DC-DC, batterie, traction, bras G, bras D) | GPIO 21 / 22 |
| Électrovanne H₂ (MOSFET) | GPIO 25 |
| Relais de sortie de la pile | GPIO 26 |
| Hacheur de freinage (MOSFET) | GPIO 27 |
| Capteur MQ-8 (sortie 5 V ramenée à 3,3 V par pont diviseur) | GPIO 34 |
| Capteur de pression 0,5-4,5 V (pont diviseur) | GPIO 35 |
| Sondes DS18B20 (1-Wire) | GPIO 4 |
| Ventilateur de la zone hydrogène | GPIO 32 |
| Buzzer d'alarme | GPIO 33 |
| Retour de l'arrêt d'urgence (lecture, contact fermé = tout va bien) | GPIO 19 |
| Bouton d'armement, à tenir 3 s (vers la masse) | GPIO 18 |

Adresses des INA226 : pile 0x40, DC-DC 0x41, batterie 0x44, traction 0x45, bras gauche 0x42 (A0 sur SDA), bras droit 0x43 (A0 sur SCL).
**10 kΩ vers la masse sur chaque sortie** : carte éteinte = vanne fermée.

**ESP32 « bras » (×2)** : même câblage que E-02 (PCA9685 en I²C sur GPIO 21/22, adresse 0x40 ; un
second PCA9685 en 0x41 si un bras dépasse 16 servos).

## 9. Fabrication et mécanique

Procédure détaillée, réglages et photos à prendre : [`docs/fabrication.md`](docs/fabrication.md).

| Pièce ou ensemble | Fabrication | Où |
|---|---|---|
| Support des panneaux | Cornière alu ou acier galvanisé, visserie inox, 12-15° vers le sud | Atelier |
| Mât de l'éolienne | Tube haubané, pales à ≥ 2,5 m du sol | Atelier |
| Coffret de la station | Coffret IP65 du commerce, à l'ombre, ventilé avec filtres | Atelier |
| Circuit hydrogène | Tube inox, raccords à bague, essai d'étanchéité à l'azote | Banc, avec encadrant |
| Châssis du robot | Profilés aluminium 2020/2040, masses lourdes en bas | Atelier / fablab |
| Supports de cartouches, poignées, cônes d'accostage, boîtiers | Impression 3D **PETG** (filament séché, 4 parois, 35-40 %) | Fablab |
| Bras et mains | Conception E-02 (InMoov, PETG) | Fablab |

**Étapes de montage dans l'ordre :** (1) coffret et panneaux de la station ; (2) éolienne ; (3) banc
hydrogène et étanchéité ; (4) châssis et traction ; (5) énergie à bord ; (6) bras ; (7) station
d'accostage et râtelier de cartouches. Photos : `docs/photos/`. **Statut : rien n'est fabriqué.**

## 10. Programme

> **Écrit (25/12/2026) : le programme de la station**, [`firmware/station_energie/`](firmware/station_energie/) (rubrique 10.0). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 439 686 octets (33 %), simulation 386 110 octets (29 %) ; tests de la logique réussis.
> Il n'a jamais tourné sur une vraie carte. 
> **Écrit (27/12/2026) : le programme des roues**, [`firmware/robot_traction/`](firmware/robot_traction/) (rubrique 10.0 bis). Compilation ESP32 (carte 4.0.0) réussie : vrai robot 364 143 octets (27 %), simulation 354 567 octets (27 %) ; tests de la logique réussis.
> **Écrits (28/12/2026) : l'énergie à bord, les bras et le Raspberry Pi** (rubriques 10.0 ter, quater et quinquies). Tous les programmes du robot existent ;
> aucun n'a jamais tourné sur le vrai matériel.

### 10.0 La station (`station_energie`)

**Trois protections dans le programme, en plus du câblage :**

1. **L'hydrogène est interdit par défaut.** `HYDROGENE_AUTORISE false` dans `config.h` : la station mesure l'énergie (essais M1, ST1, ST2), mais
   l'électrolyseur et la vanne restent coupés. On ne met `true` qu'après l'essai S0 (procédure signée) et avec un encadrant.
2. **La production ne démarre jamais seule.** Il faut tenir le bouton 3 s, sur place. Elle s'arrête seule à la quantité demandée (20 NL estimés) ou après 4 h.
3. **Une alarme coupe tout et reste verrouillée.** Il faut que la cause ait disparu et que quelqu'un tienne le bouton. Acquitter ne relance pas la production.

```
 ATTENTE ─(bouton 3 s, tout est normal)─► VENTILATION 60 s ─► PRODUCTION ─► FIN 10 s ─► ATTENTE
    ▲                                              │ une anomalie, dans n'importe quel état
    └─(bouton 3 s, cause disparue)─ ALARME ◄───────┘
```

| Déclenche une alarme | Empêche ou arrête la production, sans alarme |
|---|---|
| Arrêt d'urgence, détecteur certifié, MQ-8 (+ 0,4 V par rapport à l'air propre), pression ≥ 10 bar, cartouche > 45 °C, **tout capteur de sécurité absent** | Batterie < 50 % (60 % pour démarrer), plus d'eau, pression ≥ 8 bar, quantité atteinte, MQ-8 en chauffe (5 min) |

> **Les seuils de pression et de température sont provisoires.** Les remplacer par ceux du fabricant dans `hydrogene.h` avant le premier hydrogène.
> **Le MQ-8 est une indication, pas une sécurité.** L'arrêt d'urgence et le détecteur certifié doivent couper l'électrolyseur et la vanne **par le
> câblage**, sans passer par l'ESP32.

**Broches (ajoutées au dossier, à confirmer au câblage) :**

| Fonction | Broche |
|---|---|
| I²C : INA226 solaire 0x40, éolien 0x41, batterie 0x44, électrolyseur 0x45 ; DS3231 0x68 | GPIO 21 / 22 |
| Pression 1 (électrolyseur) / 2 (cartouches) ; MQ-8 n° 1 / n° 2 (ponts 10 kΩ / 20 kΩ) | GPIO 34 / 35 ; GPIO 36 / 39 |
| DS18B20 : cartouche A, cartouche B, panneau, bain | GPIO 4 |
| Anémomètre ; carte SD | GPIO 27 ; GPIO 18, 19, 23, 5 |
| Relais électrolyseur ; électrovanne ; ventilateur ; buzzer (**10 kΩ vers la masse sur chaque sortie**) | GPIO 25 ; 26 ; 32 ; 33 |
| Arrêt d'urgence ; détecteur certifié ; niveau d'eau (contacts fermés = tout va bien) | GPIO 16 ; 14 ; 13 |
| Bouton (3 s) | GPIO 17 |

**Mise en route :** bibliothèques `OneWire` et `DallasTemperature`. Laisser `MODE_SIMULATION true` et téléverser sur un ESP32 seul : 1 min simulée par
seconde, aucune sortie commandée. Au Moniteur série : `d` bouton, `z 1` fuite, `z 2` plus d'eau, `z 3` arrêt d'urgence, `z 4` surpression.
Commandes utiles aux essais : `f` (étanchéité H0, perte corrigée de la température), `m 1.8 110` (H2 : 1,8 g pesés pour 110 Wh → Wh/NL et rendement).
Fichiers sur la carte SD : mesures par minute, événements, bilans du jour.

**Limites :** les litres affichés sont **estimés** à partir de l'énergie (5,5 Wh/NL), la vraie mesure est la pesée ; l'envoi de l'état par Wi-Fi au robot
n'est pas écrit (année 3) ; la pompe du bain n'est pas commandée.

**Tests :** `tests/test_station.cpp`, exécutés **par le compilateur** (`static_assert`) : chaque anomalie, dans chaque état, coupe tout en une seconde et
reste verrouillée. Ne jamais modifier `hydrogene.h` sans les relancer.

### 10.0 bis Les roues (`robot_traction`)

Le Raspberry Pi (ou le clavier) **demande** une vitesse ; l'ESP32 décide si elle est **permise**, 100 fois par seconde.

| Situation | Réaction |
|---|---|
| Arrêt d'urgence, pare-chocs, inclinaison > 15°, roue bloquée ou codeur débranché, codeur inversé, vitesse > 0,75 m/s | **Arrêt verrouillé** : supprimer la cause, puis réarmer (`a`). Rien ne repart seul |
| Plus de consigne depuis 0,2 s, obstacle à 30 cm, laser muet | Arrêt ; le mouvement reprend quand la raison disparaît |
| BNO085 muet | 0,2 m/s au maximum |
| Accostage | 5 cm/s, jusqu'à 3 cm |

Freinage rapide : 1,5 m/s² (de 0,5 m/s à 0 en 0,33 s et 8 cm). Avec ce freinage, le coefficient de stabilité du calcul 7.2 passe de 2,5 à ≈ 2,0 :
juste au critère, à vérifier par l'essai R2. Après un réarmement, le robot attend une consigne nulle avant de repartir.

**Mise en route (roues en l'air, avec un encadrant) :**

1. `MODE_SIMULATION true`, carte seule : `a` (armer), `t 0.2 0 5` (0,2 m/s pendant 5 s), `z 1` à `z 5` (pannes simulées), `i` (état).
2. Vrai robot, moteurs encore interdits (`ETALONNAGE_FAIT false`) : `c`, tourner une roue de 10 tours vers l'avant, `c`. Diviser par 10 → `IMPULSIONS_PAR_TOUR`.
   Si le nombre est négatif, inverser ce codeur dans `config.h`.
3. `ETALONNAGE_FAIT true`, roues en l'air : vérifier le sens de chaque moteur, puis l'arrêt d'urgence (essai AU).
4. Au sol, à 0,2 m/s. Passer `VITESSE_MAX` à 0,5 seulement après l'essai AU réussi. Tourner le robot à gauche : le cap doit augmenter, sinon `SIGNE_LACET -1`.

**Messages avec le Raspberry Pi** (USB, 115200 bauds, `HH` = OU exclusif des caractères entre `$` et `*`) : le Pi envoie `$V,vitesse,rotation,accostage*HH`
au moins 10 fois par seconde ; l'ESP32 répond 20 fois par seconde `$O,x,y,cap,vitesse,rotation,avant,arrière,cause,limite*HH`.
Le Pi ne doit envoyer `a` (réarmer) **qu'à la demande d'une personne**.

**Limites :** les lasers voient un cône de ≈ 27° (un pied de table fin peut passer entre deux : le LiDAR et les pare-chocs complètent) ; en plein soleil, un
laser peut devenir muet et arrêter le robot ; le hacheur de freinage (bus > 14,8 V) dépend du programme « énergie », jamais essayé : avant l'essai R3, ne pas
rouler en descente avec la batterie pleine.

**Tests :** `tests/test_traction.cpp`, exécutés par le compilateur. Onze erreurs glissées exprès dans la logique ont toutes été détectées.

### 10.0 ter L'énergie à bord (`robot_energie`)

```
 ARRÊT ─(bouton 3 s)─► VENTILATION 10 s ─► DÉMARRAGE (vanne) ─► PILE (vanne + relais) ─► FERMETURE 30 s ─► ARRÊT
                       une anomalie, dans n'importe quel état ─► ALARME : tout coupé, une personne doit la lever
```

- **`HYDROGENE_AUTORISE false`** dans `config.h` : la vanne et la pile restent coupées, les mesures et le hacheur marchent. `true` seulement après S0.
- **Une personne arme** en tenant le bouton 3 s, sur place, pour 5 h au plus. Ensuite seulement, le Raspberry Pi peut arrêter et relancer la pile, par
  exemple pour changer une cartouche. S'il se tait 10 s, la pile s'arrête.
- **Alarme :** arrêt d'urgence, MQ-8, pression, pile > 65 °C, cartouche > 45 °C, ou **capteur de sécurité absent**. La lever ne relance rien.
- **Hydrogène compté** par la loi de Faraday sur le courant de la pile (10 % de purges ajoutés), gardé en mémoire après une coupure.
- **Hacheur de freinage :** en marche à 14,8 V, arrêt à 14,4 V, 20 s au plus puis repos, car la résistance chauffe.

> **Les seuils sont provisoires.** Les remplacer par ceux du fabricant de la pile dans `bord.h` avant le premier hydrogène. L'arrêt d'urgence doit
> couper la vanne **par le câblage** : ce programme n'est que la deuxième barrière.

**Essayer sans rien :** `MODE_SIMULATION true`, Moniteur série : `b` bouton, `i` état, `z 1` fuite, `z 2` arrêt d'urgence, `z 3` pile chaude, `z 4` MQ-8
débranché, `z 5` plus de gaz. `n 80` note 80 NL dans les cartouches (pile à l'arrêt).

**Vérifié le 28/12/2026 :** compilation ESP32 (carte 4.0.0) réussie sur les serveurs de GitHub : vrai robot 360 029 octets (27 %), simulation 339 301 octets (25 %). Tests : `tests/test_bord.cpp`, dont un
million de secondes tirées au hasard, sans jamais une vanne ouverte à tort.

### 10.0 quater Les bras (`robot_bras`)

**Repris de E-02** (`firmware/bras_gestes/`, version du dépôt au 28/12/2026) : `protocole.h` sans changement, `limites.h` avec les mêmes canaux et butées.
**Ajouté :** `mouvement.h` (vitesse lente de 20 °/s près d'une cartouche, arrêt sur place, « arrivé » vérifiable), trames à somme de contrôle, réponse
5 fois par seconde. Au démarrage, aucun servo ne reçoit de signal ; si le Raspberry Pi se tait, la main ne lâche pas ce qu'elle tient.

Un programme pour les deux bras : changer `BRAS` ('G' ou 'D') dans `config.h`. Compilation réussie : vrai bras 319 993 octets (24 %), simulation 318 137 octets (24 %). Tests : `tests/test_bras.cpp`.

### 10.0 quinquies Le Raspberry Pi (`logiciel/robot_ros2`)

Paquet **ROS 2 Jazzy** (Ubuntu 24.04), en Python. Les décisions sont dans des fichiers **sans ROS**, testés seuls ; trois nœuds les relient au robot.

| Fichier | Rôle |
|---|---|
| `mission.py` | Machine à états : attente, mission, retour, accostage, plein, urgence |
| `retour.py` | Quand rentrer (rubrique 6.3) ; énergie inconnue = on rentre |
| `accostage.py` | Le dernier mètre et demi, avec le marqueur et les roues ; 3 essais au plus |
| `echange.py` | L'échange d'une cartouche en 11 étapes, chacune vérifiée |
| `trames.py` | Messages avec les ESP32 |
| `pont.py`, `chef.py`, `camera.py` | Nœuds ROS 2 : ports USB ; mission et Nav2 ; marqueur ArUco (n° 0, 4×4, 15 cm) |

```bash
# dans ~/ros2_ws, après avoir copié robot_ros2 dans src/
rosdep install --from-paths src -y && colcon build && source install/setup.bash
ros2 launch robot_p00 robot.launch.py etalonnage:=/home/robot/camera.yaml
ros2 topic pub --once robot/ordre std_msgs/String "data: 'mission 2,0,0; 2,3,1.57'"     # aussi : retour, reprendre, stop
```

Donner un nom fixe à chaque carte (`/dev/robot_roues`, `robot_energie`, `robot_bras_g`, `robot_bras_d`) avec une règle udev. Le paramètre `station` du
nœud `chef` est le point d'approche, **1,5 m devant** la station et face à elle.

**Une urgence** (fuite, arrêt d'urgence, choc, liaison perdue, échange raté) arrête le robot, coupe la pile et fige les bras. Seule une personne le fait
repartir, avec `reprendre`.

**Vérifié en simulation le 28/12/2026**, sur les serveurs de GitHub :

| Essai | Résultat |
|---|---|
| 100 accostages, avec bruit de caméra et images manquées | 100 à ± 2 cm et ± 3°, au premier essai |
| 3 cycles mission → retour → plein | Au moins 20,9 Wh en arrivant, pour 20 Wh de réserve |
| Pannes pendant l'échange (main vide, bras bloqué, vanne, raccord) | Toutes détectées, robot arrêté |
| Vrais nœuds ROS 2 avec de fausses cartes USB | Mission, retour, accostage et urgence corrects |

**Ce que la simulation ne prouve pas :** le glissement des roues, la lumière réelle, la force de prise, l'étanchéité des raccords.

**À compléter sur le vrai robot :**
- `config/positions.json` : les 11 positions du bras (essai R7). Tant qu'il en manque une, **l'échange est refusé** ;
- l'étalonnage de la caméra, sans lequel le nœud `camera` refuse de démarrer ;
- le nœud du LiDAR et sa position sur le robot, selon le modèle acheté ; les réglages de Nav2 (essai N1). Le fichier de lancement n'a pas été essayé ;
- l'énergie par mètre (`retour.py`), après l'essai R1.

### 10.0 sexies « Viens » : le robot rejoint la personne qui porte le gant (écrit le 28/12/2026)

**Idée de Hamdi**, en plus de ce que promet le dossier. Jamais essayé avec de vrais modules.

```mermaid
stateDiagram-v2
  state "Cherche : un tour sur place" as C
  state "Avance : contourne les obstacles" as A
  state "Arrivé, à 1 m" as R
  state "Arrêt" as X
  [*] --> C : pouce et auriculaire tendus, 1 s
  C --> A : position du gant connue
  A --> C : la distance augmente, il s'est trompé
  A --> R : environ 1 m
  C --> X : main grande ouverte, ou signal perdu
  A --> X : main grande ouverte, signal perdu, pas de chemin, 2 min
```

| Geste | Effet |
|---|---|
| Pouce et auriculaire tendus, les trois autres pliés, **pendant 1 s** | « Viens » |
| Main grande ouverte, 0,2 s | Arrêt (seulement pendant qu'il vient) |

**Comment il sait où est le gant.** Pas de GPS : il se trompe de plusieurs mètres et marche mal à l'intérieur. Deux modules radio **UWB** sur le robot mesurent
leur distance au gant. À 40 cm l'un de l'autre, ils ne donnent presque pas la direction. Le robot fait donc **un tour sur place** : ses balises se déplacent, et les
distances se recoupent (`gant.py`, un filtre à particules). Il continue d'affiner en avançant.

**Comment il évite les obstacles.** Comme pour ses missions : LiDAR et navigation pour contourner, lasers et pare-chocs pour s'arrêter. Aucune intelligence
artificielle ne décide de sa sécurité.

**Sécurités :** 0,3 m/s au plus vers une personne ; arrêt à 1 m environ, et immédiat à 0,8 m ; signal du gant perdu 1 s, distance perdue 2 s ou batterie basse : il ne vient
pas, ou s'arrête ; un geste ne lève **jamais** une urgence. Une mission interrompue reprend avec l'ordre `continuer`.

| Fichier | Rôle |
|---|---|
| `firmware/gant_robot/` | Le gant : programme de [E-02](../E-02-bras-main/docs/gant.md) + module UWB |
| `firmware/robot_balises/` | ESP32 du robot : gestes et deux balises. Ne commande aucun moteur |
| `logiciel/robot_ros2/robot_p00/gant.py`, `venir.py` | Position du gant ; décision d'avancer ou de s'arrêter |

**Câblage :** modules REYAX **RYUW122**, en **3,3 V** (jamais 5 V). Gant : RX 16, TX 17. Robot : balise gauche RX 16, TX 17 ; balise droite RX 25, TX 26 ; antennes
dégagées, à 20 cm à gauche et à droite du centre. Carte reliée au Raspberry Pi par USB (`/dev/robot_balises`).

**Mise en route :** copier `config.exemple.h` en `config.h` dans les **deux** dossiers, avec la même clé secrète de 32 caractères. `config.h` n'est jamais publié. Sans
matériel : `MODE_SIMULATION true`, puis `v` (viens), `s` (stop), `d 2.5` (distance) au Moniteur série de `robot_balises`.

**Vérifié en simulation**, sur les serveurs de GitHub, avec 10 cm d'erreur, une mesure sur dix perdue et une sur dix fausse :

| Essai | Résultat |
|---|---|
| 100 appels, personne à 2 à 10 m, dans toutes les directions | 100 arrivées, entre 1,07 et 1,35 m, 24 s en moyenne |
| Personne qui marche lentement | Rejointe 20 fois sur 20 |
| Main ouverte, signal perdu, chemin bloqué, arrêt d'urgence | Arrêt correct à chaque fois |

Compilation réussie (carte 4.0.0) : balises 948 813 octets (72 %), gant 965 993 octets (73 %).

**Limites :** l'erreur, la portée et la cadence des vrais modules sont **inconnues** (le guide des commandes ne les donne pas) : essai V1 d'abord. Le corps humain gêne la radio UWB : garder
le gant vers le robot. La navigation est simplifiée dans la simulation : le contournement d'obstacles se vérifie en N1, puis V3. Une seule personne à la fois.

**Et le drone E-06 ?** Le Tello n'a ni capteur de distance devant lui, ni place pour un module. L'idée y est gardée pour un autre drone, plus tard.

### 10.1 Qui fait quoi

| Carte | Programme | Rôle |
|---|---|---|
| ESP32 station | `firmware/station_energie/` | Mesure PV, vent, batterie, électrolyseur ; sécurité H₂ ; pilotage de l'électrolyseur et des électrovannes ; journal sur carte SD ; envoi de l'état par Wi-Fi |
| ESP32 traction | `firmware/robot_traction/` | Asservissement de vitesse des roues, odométrie, IMU, distances, pare-chocs ; **arrêt si plus de commande pendant 200 ms** |
| ESP32 énergie | `firmware/robot_energie/` | INA226, comptage de l'énergie et de l'hydrogène, électrovanne, hacheur, températures, détection H₂ |
| ESP32 bras ×2 | `firmware/robot_bras/` (repris et complété depuis E-02) | Servos par PCA9685, gestes, calibration, saisie des cartouches |
| ESP32 balises (option « viens ») | `firmware/robot_balises/` | Gestes du gant et distances UWB, sans aucune commande |
| Raspberry Pi 5 | `logiciel/robot_ros2/` | Carte, navigation, vision (ArUco), gestionnaire de mission et d'énergie |

Communication : chaque ESP32 du robot est relié au Raspberry Pi par **USB (série)** avec des messages
courts et une somme de contrôle (ou micro-ROS, à décider en année 2). Station ↔ robot : **Wi-Fi** local.

### 10.2 Machine à états du robot (Raspberry Pi)

```
 ATTENTE ─► MISSION ─(énergie ≤ E_retour)─► RETOUR ─► ACCOSTAGE ─► PLEIN ─► ATTENTE / MISSION
                │                                         │  (3 échecs)
                └──────────────── URGENCE ◄───────────────┴─ (fuite H₂, basculement, arrêt d'urgence, perte de liaison)
```

### 10.3 Fonctions prévues au départ

Toutes écrites, sauf : envoi de l'état de la station par Wi-Fi, détection du basculement par le Raspberry Pi (faite par les roues).

**Station (`station_energie`)**
- `lireMesures()` : tous les INA226, pressions, températures, MQ-8, anémomètre.
- `integrerEnergies()` : Wh produits (PV, vent), Wh consommés (électrolyseur), toutes les secondes.
- `autoriserElectrolyse()` : seulement si batterie > 50 %, pression < seuil, pas d'alarme H₂, eau présente.
- `surveillerSecurite()` : alarme H₂ ou surpression → couper l'électrolyseur, fermer les électrovannes,
  buzzer ; ne redémarre **qu'après** acquittement humain.
- `journaliserSD()` : une ligne par minute (CSV horodaté par la RTC).
- `envoyerEtat()` : état de la station au robot et au PC de suivi.

**Robot, traction (`robot_traction`) : écrit, voir 10.0 bis**
- `lireCodeurs()`, `calculerOdometrie()` ; `asservirVitesse()` (PID par roue, toutes les 10 ms).
- `lireObstaclesProches()` (VL53L1X) et `pareChocs()` → arrêt immédiat, indépendant du Raspberry Pi.
- `chienDeGarde()` : plus de consigne depuis 200 ms → arrêt.
- `surveillerInclinaison()` (BNO085) : au-delà d'un seuil → arrêt et alarme.

**Robot, énergie (`robot_energie`)**
- `lireINA226()` pour chaque voie ; `integrerEnergie()` (Wh, dans les deux sens pour la traction).
- `compterHydrogene()` : H₂ consommé = N_cellules × I_pile / 2F (+ purges) ; remis à zéro à chaque
  nouvelle cartouche pleine.
- `estimerEnergieRestante()` : hydrogène restant + batterie tampon.
- `gererHacheur()` : bus > 14,8 V → résistance de freinage.
- `couperHydrogene()` : détection H₂, surchauffe, arrêt d'urgence → électrovanne fermée.

**Raspberry Pi (`robot_ros2`)**
- Cartographie et navigation : **ROS 2** (version LTS du moment), **slam_toolbox**, **Nav2**.
- `decisionRetour()` : formule de la rubrique 6.3, recalculée chaque seconde.
- `accostage()` : détection du marqueur ArUco (OpenCV), approche lente, contrôle par les VL53L1X,
  3 tentatives au maximum.
- `echangeCartouche()` : séquence des bras (prendre la vide, la poser, prendre la pleine, l'insérer,
  vérifier la pression), avec vérification à chaque étape.

### 10.4 Bibliothèques, configuration, compilation

- ESP32 : cœur Arduino ESP32 ; bibliothèques **Adafruit PWM Servo Driver**, **VL53L1X** (Pololu) 1.3.1,
  **OneWire** + **DallasTemperature**. Codeurs, BNO085 et INA226 sont lus directement, sans bibliothèque.
  Les **versions exactes** seront notées ici au premier programme compilé (à compléter).
- Raspberry Pi : Raspberry Pi OS ou Ubuntu compatible avec la version de ROS 2 choisie (à compléter).
- Mots de passe Wi-Fi dans un fichier `config.h` **non publié** (ajouté au `.gitignore`), avec un
  `config.exemple.h` publié.
- Simulation : chaque programme ESP32 est d'abord essayé sur **Wokwi** quand c'est possible (capteurs
  remplacés par des potentiomètres), comme pour E-02.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet ; **chaque étape se termine par un essai qui passe**. Durées : estimations
en semaines de travail de la sous-équipe concernée ; les étapes sans dépendance peuvent avancer en parallèle.

| # | Étape | Dépend de | Durée estimée | Preuve que c'est fini |
|---|---|---|---|---|
| **Année 1 : banc d'essai énergétique** | | | | |
| 1 | Procédure de sécurité écrite, lieu des essais accordé, détecteurs | — | 3 sem. | Essai **S0** |
| 2 | Carte de mesure ESP32 + INA226, étalonnage | — | 2 sem. | Essai **M1** |
| 3 | Station solaire : panneaux, MPPT, batterie, coffret, journal SD | 2 | 4 sem. | Essais **ST1**, **AU** |
| 4 | Éolienne de démonstration + délestage | 3 | 3 sem. | Essai **ST2** |
| 5 | Kit pédagogique : courbes U-I, loi de Faraday | 1 | 2 sem. | Essai **H1** |
| 6 | Circuit hydrogène monté, étanchéité | 1 | 3 sem. | Essai **H0** |
| 7 | Électrolyseur principal : débit, rendement | 3, 6 | 3 sem. | Essai **H2** |
| 8 | Remplissage et pesée d'une cartouche | 7 | 2 sem. | Essai **H3** |
| 9 | Pile sur banc : polarisation, rendement, chaleur | 6, 8 | 3 sem. | Essai **H4** |
| 10 | Chaîne complète sur banc (jalon de fin d'année 1) | 3 à 9 | 2 sem. | Essai **H5** |
| 11 | Premier bras + main (avec E-02) | E-02 | en parallèle | Essai **B1** |
| **Année 2 : robot mobile à hydrogène** | | | | |
| 12 | Base à roues sur batterie, téléopérée | — | 6 sem. | Essais **R1**, **AU** |
| 13 | Stabilité (pesées, centre de gravité) | 12 | 1 sem. | Essai **R2** |
| 14 | Freinage récupératif et hacheur | 12 | 2 sem. | Essai **R3** |
| 15 | Bras sur la base, supercondensateurs | 11, 12 | 4 sem. | Essai **R4** |
| 16 | Pile à bord (hybride pile + batterie) | 10, 12 | 4 sem. | Essai **R5** |
| 17 | Deux bras intégrés | 15 | 4 sem. | Essai **R6** |
| 18 | Premier plein : échange de cartouche (factices puis réelles) (jalon de fin d'année 2) | 16, 17 | 4 sem. | Essai **R7** |
| **Année 3 : autonomie complète** | | | | |
| 19 | Carte du site, navigation, évitement | 12 | 8 sem. | Essai **N1** |
| 20 | Gestion de l'énergie et décision de retour | 16, 19 | 4 sem. | Essai **N2** |
| 21 | Accostage automatique | 19 | 6 sem. | Essai **N3** |
| 22 | Plein automatique | 18, 21 | 6 sem. | Essai **N4** |
| 23 | Démonstration complète et rapport final | tout | 4 sem. | Essai **N5** |

Jalons : fin d'année 1 = H5 ; fin d'année 2 = R7 ; fin d'année 3 = N5. Dates réelles des séances,
présentations et soutenances : **à compléter**.

## 12. Essais

| N° | Essai | Résultat attendu | Statut |
|---|---|---|---|
| S0 | Procédure de sécurité et détecteurs | Procédure signée, coupure automatique < 2 s | À faire |
| AU | Arrêt d'urgence (à chaque phase) | Tout coupé en < 0,5 s | À faire |
| M1 | Étalonnage des INA226 | Écart ≤ 2 % | À faire |
| ST1 | Production solaire | ≥ 580 Wh/jour | À faire |
| ST2 | Éolienne | Courbe puissance / vent, délestage | À faire |
| H1 | Kit : U-I et Faraday | ± 10 % | À faire |
| H0 | Étanchéité | < 1 % en 1 h, aucune fuite | À faire |
| H2 | Électrolyseur | ≥ 20 NL/h, ≤ 6 Wh/NL | À faire |
| H3 | Remplissage d'une cartouche | ≥ 90 % de la capacité | À faire |
| H4 | Pile sur banc | ≥ 40 % (PCI) à 28 W | À faire |
| H5 | Chaîne complète | Rendement mesuré et expliqué (≈ 22 % estimé) | À faire |
| B1 | Bras + main : saisir une cartouche | 10 / 10 | À faire |
| R1 | Base : vitesse, Wh/m | 0,5 m/s, e_m mesuré | À faire |
| R2 | Stabilité | Pas de basculement à 10° | À faire |
| R3 | Freinage récupératif | Énergie mesurée, bus ≤ 14,8 V | À faire |
| R4 | Pointes des bras | Rail ≥ 5,0 V | À faire |
| R5 | Autonomie sur pile | ≥ 2 h | À faire |
| R6 | Deux bras : transport | 9 / 10 | À faire |
| R7 | Premier plein | 9 / 10, aucune fuite, ≤ 5 min | À faire |
| N1 | Évitement | 20 / 20 | À faire |
| N2 | Décision de retour | 10 / 10, réserve ≥ 20 % | À faire |
| N3 | Accostage | ± 2 cm, ± 3°, 9 / 10 | À faire |
| N4 | Plein automatique | 9 / 10 | À faire |
| N5 | Démonstration complète | 3 cycles enchaînés | À faire |

Méthodes, mesures et critères détaillés : [`docs/essais.md`](docs/essais.md).

## 13. Sécurité

Ce projet cumule plusieurs risques : **hydrogène**, batteries, pièces en mouvement, éolienne, chaleur.
Le dossier de présentation impose : **petites quantités, stockage par hydrures, ventilation, absence de
flamme et procédures écrites validées par les enseignants.**

### 13.1 Encadrement (obligatoire)

- **Aucune manipulation d'hydrogène sans un encadrant présent** (Dr Fathi Farah Fadoul ou Mme Hamda Abdi
  Atteyeh, ou une personne qu'ils désignent).
- Une **procédure écrite** par type d'essai (étanchéité, remplissage, pile, plein), relue et **signée par
  les encadrants** avant le premier essai (essai S0). Toute modification du circuit = nouvelle validation.
- **Lieu des essais hydrogène : à compléter** : c'est la question 2 posée aux enseignants dans le dossier
  de présentation (« L'université peut-elle accueillir des essais d'hydrogène en petite quantité, et sous
  quelles conditions de sécurité ? »). En attendant la réponse : **aucun hydrogène**, seulement le kit
  pédagogique de quelques watts sous surveillance.

### 13.2 Hydrogène : ce qu'il faut savoir

| Propriété | Valeur | Conséquence |
|---|---|---|
| Domaine d'inflammabilité dans l'air | 4 % à 75 % en volume | Un mélange devient dangereux vite |
| Énergie d'allumage | Très faible (≈ 0,02 mJ, une étincelle d'électricité statique suffit) | Pas de flamme, pas d'étincelle, pas de téléphone ou d'outil électrique près d'une fuite |
| Flamme | Presque invisible en plein jour | Ne jamais chercher une fuite à la main ; utiliser le détecteur |
| Densité | 14 fois plus léger que l'air | Monte et s'accumule sous les plafonds : ventilation **haute** |
| Petite molécule | Traverse les plastiques, fragilise certains aciers | Tube inox 316, raccords compatibles |

### 13.3 Règles pendant les essais hydrogène

1. Essais **en extérieur ou sous abri ouvert**, loin des flammes et des prises ; panneau « hydrogène, ni
   flamme ni étincelle ».
2. **Quantité maximale sur le site : 120 NL** (6 cartouches de 20 NL), et jamais plus de 0,4 % du volume
   de la pièce si tout s'échappait (10 % de la LII, voir `docs/calculs.md` § 13).
3. **Détecteur certifié** allumé au-dessus du banc ; capteurs MQ-8 reliés à la coupure automatique.
4. **Étanchéité vérifiée** (essai H0) avant le premier hydrogène et après toute modification ; jamais
   resserrer un raccord sous pression.
5. **Oxygène de l'électrolyseur** évacué à l'extérieur (l'air enrichi en oxygène fait brûler plus fort).
6. **Cartouches** : jamais au soleil ni dans un coffre fermé, jamais au-dessus de la température et de la
   pression du fabricant ; stockées à l'ombre, dans un endroit ventilé, étiquetées (pleine / vide / date).
7. **Électrovannes normalement fermées** : une coupure de courant ferme l'hydrogène.
8. **Soupape de sûreté** sur le circuit de la station, sortie dirigée vers le haut et l'extérieur.
9. Lunettes de protection, extincteur à portée, deux personnes au minimum, téléphone d'urgence **loin du banc**.
10. **En cas de fuite :** fermer les vannes, couper l'électricité par l'arrêt d'urgence (pas par une prise),
    éloigner tout le monde, ventiler, prévenir l'encadrant. Ne rien rallumer avant un nouvel essai H0.

### 13.4 Autres risques

| Risque | Protection |
|---|---|
| Batteries LiFePO₄ (courts-circuits, courants forts) | Fusible au plus près, BMS, cosses serties, outils isolés ; batterie toujours branchée en dernier |
| Robot qui roule (choc, pincement) | Vitesse limitée à 0,5 m/s, pare-chocs, arrêt sur perte de liaison (200 ms), arrêt d'urgence sur le robot (et radio en année 3) |
| Bras et mains (pincement) | Pas les doigts dans les mains du robot pendant les essais ; calibration sans charge d'abord (comme E-02) |
| Basculement | Masses lourdes en bas, essai R2, arrêt automatique si inclinaison anormale |
| Éolienne (pales, emballement) | Pales à ≥ 2,5 m du sol, régulateur à délestage, ne jamais débrancher la charge, mât haubané |
| Panneaux (tension continue au soleil) | Couvrir pendant le câblage, connecteurs MC4, sectionneur DC |
| Supercondensateurs | Courant de court-circuit énorme : les décharger avant toute intervention, cartes d'équilibrage |
| Chaleur (coffrets, cartouches, électronique) | Tout à l'ombre, ventilation, sondes de température et coupure au-delà des seuils |

## 14. Coût, énergie et impact

### 14.1 Coût de fabrication

≈ **10 965 USD ≈ 1,95 million FDJ** de matériel, ≈ 13 700 USD ≈ 2,4 millions FDJ avec transport et
imprévus (**estimation**, rubrique 7). Les pièces hydrogène (électrolyseur, pile, cartouches, raccords)
en représentent environ les deux tiers. Coût réel : **à compléter**.

### 14.2 Coût d'utilisation

| Grandeur | Estimation |
|---|---|
| Électricité pour un plein (4 cartouches, 80 NL) | ≈ 0,44 kWh |
| Si elle venait du réseau (≈ 50 FDJ/kWh) | ≈ 22 FDJ par plein |
| Même énergie utile stockée dans une batterie depuis le réseau | ≈ 6 FDJ |
| Avec la station solaire | Énergie gratuite ; le coût est l'amortissement du matériel |
| Consommation d'eau déminéralisée | ≈ 65 g par plein |

### 14.3 Ce que le projet montre (et ne montre pas)

- **Montre :** qu'on peut produire de l'hydrogène avec le soleil et le vent de Djibouti, le stocker sans
  haute pression, et faire fonctionner un robot qui gère seul son énergie ; chaque rendement est mesuré.
- **Ne cache pas :** la chaîne hydrogène rend ≈ 22 % de l'électricité, contre ≈ 85-90 % pour une
  batterie. L'hydrogène a d'autres atouts : stockage long sans perte, plein en quelques minutes, puissance
  et énergie séparées.

### 14.4 À grande échelle à Djibouti

- Stocker l'électricité des surplus solaires et éoliens (le parc du Ghoubet) sous forme d'hydrogène,
  pour des usages loin du réseau.
- Robots de surveillance ou de logistique (port, zones franches, sites isolés) qui rentrent seuls se ravitailler.
- Former des techniciens et ingénieurs aux technologies de l'hydrogène.
- Ces idées restent des pistes : le projet fournira des **mesures** pour en discuter, pas une étude économique.

## 15. Entretien et durabilité

| Élément | Menace à Djibouti | Prévu |
|---|---|---|
| Panneaux | Poussière (perte de production), chaleur | Nettoyage à l'eau douce chaque semaine (mesurer le gain, ST1) ; pente ≥ 12° |
| Coffrets, électronique | Poussière, air salin, chaleur | IP65, filtres, à l'ombre, vernis de tropicalisation sur les cartes, connecteurs dorés ou étamés |
| Châssis et visserie | Sel (corrosion) | Aluminium, inox ; pas d'acier nu |
| Pièces imprimées | Chaleur | PETG (pas de PLA) |
| Électrolyseur | Eau non pure (membrane détruite) | Eau déminéralisée contrôlée au conductimètre à chaque remplissage ; entretien selon la notice |
| Sécheur | Saturé d'eau | Changer ou régénérer le dessiccant (indicateur de couleur) |
| Pile à combustible | Air chaud et sec (membrane sèche), poussière | Filtre à air, fonctionnement dans sa plage de température, stockage selon la notice |
| Cartouches d'hydrures | Impuretés (eau, air), chaleur | H₂ sec, purges avant raccordement, jamais au soleil ; nombre de cycles à suivre |
| Batteries LiFePO₄ | Chaleur | Entre 20 et 90 % de charge, à l'ombre, ventilées |
| Supercondensateurs | Chaleur, tension | Utilisés à 2,0 V par cellule (sous les 2,7 V) |
| Servos, réducteurs, roues | Usure, poussière | Contrôle tous les mois ; pièces de rechange |
| Raccords hydrogène | Desserrage, vibrations | Repères au feutre, contrôle au détecteur à chaque séance |

## 16. Résultats et conclusion

**À compléter** : aucun essai n'a encore été réalisé.

À remplir au fil des essais :
- ce qui marche, ce qui ne marche pas ;
- tableau **estimation / mesure** pour chaque grandeur de la rubrique 6 (débit, Wh/NL, rendements,
  autonomie, énergie de freinage, précision d'accostage) et explication des écarts ;
- améliorations possibles et suite du projet.

## 17. Journal d'avancement

| Date | Avancement |
|---|---|
| 2026 | Projet proposé dans le dossier de présentation (projet principal, plan sur 3 ans) |
| 11/12/2026 | Dossier de conception rédigé : cahier des charges, choix, calculs, nomenclature estimée, plan de réalisation, fiches d'essais. Aucun matériel commandé, aucun essai |
| 19/12/2026 | Relecture du dossier : calculs refaits (Faraday, Van 't Hoff, pile, supercondensateurs, stabilité, budget) ; précisions ajoutées (puissance système de l'électrolyseur, traction moyenne, énergie par mètre ≈ 28 Wh/km, section du câble batterie du robot portée à 6 mm²) ; aucun code repris à vérifier. Toujours aucun matériel commandé, aucun essai |
| 25/12/2026 | Programme de la station écrit (`firmware/station_energie/`) avec ses tests, hydrogène interdit par défaut. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 439 686 octets (33 %), simulation 386 110 octets (29 %) ; tests de la logique réussis. Aucun essai, aucun matériel, aucun hydrogène |
| 27/12/2026 | Programme des roues écrit (`firmware/robot_traction/`) avec ses tests. Compilation ESP32 (carte 4.0.0) réussie : vrai robot 364 143 octets (27 %), simulation 354 567 octets (27 %) ; tests de la logique réussis. Câblage modifié : 10 kΩ sur GPIO 32 et 33, pare-chocs NF en série, BNO085 sur GPIO 13. Aucun essai |
| 28/12/2026 | Programmes de l'énergie à bord, des bras et du Raspberry Pi écrits. Compilations réussies, tests réussis, 3 cycles complets en simulation. Rien d'essayé sur le vrai matériel |
| 28/12/2026 | Option « viens » : le robot rejoint la personne qui porte le gant (UWB). Programmes du gant, des balises et du Raspberry Pi écrits, 100 arrivées sur 100 en simulation. Modules pas encore achetés |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt (par le coordinateur).

**Informations à obtenir (à compléter) :**
1. Réponse de l'université sur les essais d'hydrogène (lieu, conditions) : question 2 du dossier.
2. Budget disponible, qui paie, et règles d'achat (devis, importation).
3. Matériel déjà disponible : fablab (imprimante 3D PETG ?), laboratoires (oscilloscope, charge
   électronique, bouteille d'azote), kits hydrogène éventuels.
4. Fournisseurs possibles à Djibouti et délais d'importation pour l'électrolyseur, la pile et les cartouches.
5. Emplacement de la station (toit, terrasse) et accès.
6. Organisation des sous-équipes (liste chez le coordinateur) et dates des présentations.

## 18. Références et licences

**Contexte (cités par le dossier de présentation)**
- Africa Energy Portal : prix du kWh à Djibouti (2022).
- Trésor français, fiche pays Djibouti : importations d'électricité.
- FMO et African Business : parc éolien du Ghoubet (2023).
- Global Solar Atlas (Banque mondiale / Solargis) : ensoleillement (valeur à vérifier pour le site).

**Hydrogène (à lire avant les essais)**
- NIST Chemistry WebBook : propriétés de l'hydrogène (PCI, PCS, densité).
- ISO/TR 15916 : considérations fondamentales pour la sécurité des systèmes à hydrogène.
- H2Tools (Pacific Northwest National Laboratory) : bonnes pratiques de sécurité hydrogène.
- Fiches techniques et notices de l'électrolyseur, de la pile et des cartouches choisis (**à ajouter** dès le choix).
- Valeurs ΔH et ΔS de LaNi₅ : valeurs typiques de la littérature sur les hydrures (à remplacer par celles du fabricant).

**Électronique**
- Fiches techniques : ESP32 (Espressif), INA226 (Texas Instruments), BTS7960 (Infineon), BNO085 (CEVA),
  VL53L1X (STMicroelectronics), PCA9685 (NXP), Raspberry Pi 5.

**Logiciels et projets libres (avec leur licence)**
- ROS 2 (Apache 2.0) ; Nav2 (Apache 2.0) ; slam_toolbox (LGPL 2.1) ; OpenCV et son module ArUco (Apache 2.0).
- InMoov, de Gaël Langevin (Creative Commons BY-NC : usage non commercial, en citant l'auteur) : base de la
  main, via le projet E-02.
- Bibliothèques Arduino : licences indiquées dans chaque bibliothèque (à noter lors de l'installation).

Licence de ce dossier : **à compléter** (choix du coordinateur pour tout le dépôt).
