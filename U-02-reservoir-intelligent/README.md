# U-02 · Le réservoir intelligent

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u02`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti).

> **Question posée :** et si l'eau stockée en hauteur remplaçait la batterie d'un système solaire ?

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
| Code | **U-02** |
| Titre | Le réservoir intelligent |
| Catégorie | I : projets utiles pour Djibouti |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Origine | Proposition venue d'un membre de la promotion (dossier de présentation) |
| Faisabilité annoncée | **Élevée** : composants courants, premier prototype réalisable dès la première année |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 603 USD ≈ 107 200 FDJ, ≈ 693 USD ≈ 123 200 FDJ avec 15 % d'imprévus (rubrique 7) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Banc de table : capteurs, pompe sur panneau, 2 bidons de 30 L à 1,5 m | À faire |
| 2 | Pilotage automatique + sécurités + page téléphone | À faire |
| 3 | Démonstrateur : réservoir de 200 L en hauteur, boucle fermée, détection de fuite | À faire |
| 4 | Endurance au soleil et bilan (litres/kWh, fuites, marche à vide évitée) | À faire |

## 2. Problème et contexte

### Le problème (dossier de présentation)

- Les **pompes tournent souvent à vide** (cuve d'aspiration vide) : elles s'usent ou grillent, et
  consomment de l'électricité pour rien.
- Les **réservoirs débordent** quand personne ne coupe la pompe à temps : eau et électricité perdues.
- Les **fuites passent inaperçues** (robinet, chasse d'eau, tuyau enterré, réservoir fissuré).
- L'**électricité utilisée pour le pompage est chère**.

### Pourquoi à Djibouti

- **Électricité chère** : ≈ 28 cents de dollar le kWh en 2022 (Africa Energy Portal), soit
  ≈ 50 FDJ/kWh (1 USD ≈ 177,7 FDJ). Une partie de l'électricité est importée d'Éthiopie (Trésor français,
  fiche pays Djibouti).
- **Soleil abondant** : l'irradiation est de l'ordre de 5,5 à 6 kWh/m² par jour (ordre de grandeur, à
  vérifier pour le site exact sur Global Solar Atlas ou PVGIS) : un panneau produit presque tous les jours.
- **Eau rare** : chaque litre perdu par débordement ou fuite compte. Le prix réel de l'eau du réseau
  (tarif de l'office de l'eau) est **À compléter** par l'équipe, avec sa source.
- **Chaleur** : les batteries vieillissent vite au chaud (voir rubrique 5). Un réservoir d'eau, lui, ne
  s'use presque pas.
- **Moustiques** : un réservoir mal fermé devient un gîte larvaire. Le moustique *Anopheles stephensi*,
  qui pond dans les réserves d'eau des villes, a été signalé à Djibouti (OMS). Le réservoir doit donc être
  **fermé**, et l'évent et le trop-plein protégés par une moustiquaire.

### Ce qui existe déjà

| Solution | Ce qu'elle fait | Ce qui manque |
|---|---|---|
| Interrupteur à flotteur seul | Coupe la pompe quand le réservoir est plein | Aucune mesure, aucune alerte de fuite, pas de protection contre la marche à vide si un seul flotteur |
| Contrôleur de niveau à électrodes (du commerce) | Plein / vide, parfois protection marche à sec | Pas de mesure en litres, pas de suivi de l'énergie, pas de téléphone |
| Kits de pompage solaire du commerce (pompe + contrôleur MPPT) | Pompage au fil du soleil, fiables | Chers ; pas de détection de fuite ; données souvent fermées |
| Projets libres « niveau de cuve » avec ESP32 | Affichent le niveau sur téléphone | Ne pilotent pas une pompe solaire et ne mesurent pas les litres/kWh |

**Ce que le projet apporte :** un ensemble complet et bon marché (pompe solaire sans onduleur + mesure +
pilotage + détection de fuite + téléphone), avec des **mesures publiées** : litres pompés par kWh, fuites
détectées, heures de marche à vide évitées.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** remplir un réservoir en hauteur avec une pompe solaire à courant continu, sans
batterie pour la pompe et sans onduleur, et le surveiller en continu pour couper la pompe au bon moment,
détecter les fuites et afficher le niveau et la consommation sur téléphone.

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X1 | Pompage aux heures de soleil, sans batterie ni onduleur pour la pompe | Panneau → pompe en direct, la pompe démarre seule quand le soleil suffit | E4, E8 |
| X2 | Mesure du niveau | Précision ≤ ± 1 cm (≈ ± 2,6 L sur le réservoir de 200 L), toutes les 10 s | E1, E10 |
| X3 | Arrêt avant débordement | Arrêt logiciel à 90 % ; **arrêt câblé** par flotteur haut même si l'ESP32 est en panne ; zéro débordement en essai | E5 |
| X4 | Arrêt avant marche à vide | Cuve d'aspiration vide (flotteur bas) : coupure câblée immédiate (< 2 s). Débit pompé nul : arrêt logiciel après 10 s de débit nul, donc **≤ 12 s** au total | E5 |
| X5 | Détection de fuite | Fuite de **5 L/h** détectée en moins de 1 h ; **1 L/h** en une nuit ; moins d'une fausse alerte par semaine | E6 |
| X6 | Mesure de l'énergie et de l'eau | Énergie de la pompe à ± 3 % ; volumes à ± 5 % après étalonnage | E2, E3 |
| X7 | Indicateur principal | Litres pompés par kWh, calculés chaque jour (estimation : 11 000 à 22 000 L/kWh à 5 m) | E4, E8 |
| X8 | Affichage sur téléphone | Niveau, litres, kWh, alarmes ; page protégée par mot de passe ; mise à jour ≤ 10 s | E7 |
| X9 | Électronique autonome la nuit | ≥ 3 jours sans soleil (petite batterie de l'électronique seulement) | E8 |
| X10 | Tenue au climat | Fonctionne 7 jours au soleil sans panne ; boîtier ≤ 60 °C à l'intérieur | E8, E9 |

**Contraintes :**

- Budget : voir rubrique 7 (**À compléter** : budget réellement disponible et qui paie).
- Taille : démonstrateur de **200 L** en hauteur (≈ 4 m de hauteur totale) ; banc de table avant cela.
- Climat : chaleur (pièces imprimées en **PETG**, pas en PLA), poussière (boîtier IP65, panneau incliné),
  air salin (vernis de protection des cartes, visserie inox).
- Eau : en **boucle fermée** pendant les essais (l'eau « consommée » retourne à la cuve basse) : aucun
  gaspillage.
- Sécurité : charge lourde en hauteur, eau et électricité (rubrique 13).
- Délais : **À compléter**.

## 4. Principe de fonctionnement

### Stocker le soleil sous forme d'eau montée

Au lieu de charger une batterie le jour pour faire tourner la pompe la nuit, on **pompe pendant le jour**
et on garde l'eau **en hauteur**. Ensuite l'eau descend toute seule par gravité, à toute heure, sans
électricité.

L'énergie pour monter un volume V d'eau d'une hauteur H est :

```
E = ρ · g · V · H        ρ = 1000 kg/m³, g = 9,81 m/s²
```

Pour 1 m³ monté de 1 m : E = 9 810 J ≈ **2,7 Wh** (9 810 / 3 600 = 2,725 Wh). C'est peu : le réservoir ne stocke pas « beaucoup
d'énergie », il stocke **le service rendu** (de l'eau déjà montée, disponible sous pression). C'est
exactement ce qu'aurait fait la batterie : faire tourner la pompe la nuit.

La pression au robinet vient de la hauteur d'eau : p = ρ · g · h. Avec un réservoir dont le fond est à
3 m au-dessus du robinet : p ≈ 0,29 bar (≈ 0,38 bar réservoir plein). Suffisant pour un robinet ou un remplissage, pas pour une
machine à laver (≈ 1 bar, soit 10 m).

### Pompe en couplage direct

Le panneau est branché directement sur la pompe (à travers un relais). Pas d'onduleur, pas de batterie :
plus le soleil est fort, plus la pompe tourne vite. On choisit une pompe **à courant continu sans balais
(« brushless »)** qui accepte toute la plage de tension du panneau (de ≈ 12 V le matin à ≈ 22 V à vide).

### Ce que fait le contrôle

| Fonction | Comment |
|---|---|
| Pomper aux heures de fort soleil | L'ESP32 mesure la tension du panneau à vide. Au-dessus d'un seuil, il essaie de démarrer ; si la puissance reste trop faible, il arrête et réessaie 10 min plus tard |
| Couper avant le débordement | Niveau ≥ 90 % (ultrasons) → arrêt logiciel ; flotteur haut → **arrêt câblé** |
| Couper avant la marche à vide | Flotteur bas de la cuve d'aspiration → **arrêt câblé** ; débit pompé nul pendant 10 s → arrêt logiciel |
| Détecter une fuite | Bilan de l'eau : ce qui entre − ce qui sort = ce que le niveau dit. Si de l'eau disparaît, c'est une fuite |
| Afficher | Page web sur téléphone (Wi-Fi de l'ESP32) + petit écran sur le boîtier |

### Schéma bloc

```
                     ┌──────────── ENTRÉES ─────────────┐
 Panneau 100 W ──► INA226 (V, I, P) ─┐
 Niveau (ultrasons JSN-SR04T) ───────┤
 Température air (DS18B20) ──────────┤                     ┌──── SORTIES ────┐
 Débit pompé (YF-S201 n°1) ──────────┼──► ESP32 ───────────┤ Relais pompe    │
 Débit distribué (YF-S201 n°2) ──────┤   (décide,          │ Page téléphone  │
 Flotteur haut / flotteur bas ───────┤    mesure,          │ Écran OLED      │
 Horloge DS3231 ─────────────────────┘    enregistre)      │ Alarme (buzzer) │
                                                           └─────────────────┘
 Sécurité câblée : 5 V ─► flotteur haut ─► flotteur bas ─► alimentation du relais
 (si l'un des deux s'ouvre, la pompe s'arrête même si l'ESP32 est bloqué)

 Circuit de l'eau :
 cuve basse ─► pompe immergée ─► clapet ─► débitmètre 1 ─► réservoir haut 200 L ─► débitmètre 2 ─► robinet
     ▲                                                          │ trop-plein                       │
     └──────────────────────────────────────────────────────────┴──────────────────────────────────┘
                                   (boucle fermée pendant les essais)
```

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Alimentation de la pompe | Batterie + pompe ; onduleur + pompe AC ; **panneau → pompe DC en direct** | **Direct** | C'est l'idée du projet ; moins de pertes, rien qui vieillit au chaud |
| Type de pompe | Pompe à membrane 12 V (de surface) ; pompe DC à balais ; **pompe DC sans balais immergée, 12-24 V** | **Sans balais immergée** | Pas d'amorçage, refroidie par l'eau, silencieuse, pas de balais à changer ; plage de tension compatible avec le panneau |
| Mesure du niveau | Flotteurs seuls ; **ultrasons étanche (JSN-SR04T)** ; capteur de pression immergé 4-20 mA | **Ultrasons + 2 flotteurs** | Ultrasons : pas de contact avec l'eau, bon marché. Flotteurs : sécurité câblée indépendante. Le capteur de pression est l'amélioration prévue si les ultrasons gênent (condensation) |
| Mesure électrique | INA219 ; **INA226 + shunt externe** ; ACS712 | **INA226** | Accepte 36 V (le panneau monte à ≈ 22 V à vide) ; avec un shunt de 10 A, mesure tout le courant de la pompe. L'INA219 (26 V max, 3,2 A avec son shunt) est trop juste |
| Commutation de la pompe | **Relais 30 A** ; MOSFET ; relais statique DC | **Relais** (comme prévu dans le dossier) | Simple, robuste, isolation galvanique. MOSFET avec démarrage progressif = amélioration possible |
| Électronique la nuit | Rien (pas de mesure la nuit) ; batterie partagée avec la pompe ; **petit panneau + petite batterie séparée** | **Séparée** | La détection de fuite se fait surtout la nuit. Une batterie séparée n'est pas « vidée » par la pompe |
| Batterie de l'électronique | Plomb 12 V ; Li-ion 18650 ; **LiFePO4 12,8 V 6 Ah** | **LiFePO4** | Supporte mieux la chaleur et le cyclage que le plomb ; plus sûr que le Li-ion classique |
| Affichage | Moniteur série ; application dédiée ; **page web de l'ESP32** | **Page web** | Rien à installer sur le téléphone ; fonctionne sans Internet (point d'accès de l'ESP32) |
| Heure | NTP (Internet) ; **DS3231** | **DS3231** | Le site n'a peut-être pas Internet ; l'heure sert aux fenêtres de nuit (fuites) et aux bilans du jour |

### Écarté (pour ne pas reposer la question)

- **Batterie pour la pompe** : c'est ce que le projet veut remplacer. Au chaud, une batterie au plomb
  perd vite sa durée de vie (règle courante des fabricants : environ divisée par deux pour chaque 8 à 10 °C
  au-dessus de 25 °C).
- **Onduleur + pompe AC** : pertes, coût, panne fréquente au chaud ; le dossier promet « sans onduleur ».
- **Pompe 12 V (maximum 13-14 V) branchée directement sur le panneau** : la tension à vide du panneau
  (≈ 22 V) la détruirait. Il faudrait un convertisseur en plus.
- **Capteur ultrasons HC-SR04 (non étanche)** : ne survit pas à l'humidité d'un réservoir. Il ne sert que
  pour la simulation Wokwi (même principe de mesure).
- **Capteur de niveau capacitif « à bande » ou à électrodes nues** : se couvre de dépôts ; les électrodes
  nues se corrodent et peuvent polluer l'eau.

## 6. Dimensionnement et calculs

Détail, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Résumé (toutes des **estimations**) :

| Grandeur | Valeur estimée |
|---|---|
| Hauteur géométrique du démonstrateur | ≈ 3,9 m (cuve basse au sol → arrivée en haut du réservoir sur un support de 3 m) |
| Pertes de charge (tuyau PE 25 mm, 12 m équivalents, 15 L/min) | ≈ 0,6 m |
| Hauteur manométrique totale (HMT) retenue | **5 m** (avec marge) |
| Point de fonctionnement visé de la pompe | ≈ 15 L/min à 5 m, ≈ 50 W électriques (à lire sur la courbe du fabricant) |
| Rendement fil-à-eau d'une petite pompe DC | 15 à 30 % (25 % retenu) |
| Énergie électrique pour 1 m³ à 5 m | ≈ 55 Wh/m³ (45 à 90 Wh/m³ selon le rendement) |
| **Litres pompés par kWh à 5 m** | **≈ 18 300 L/kWh** (11 000 à 22 000) |
| Temps de remplissage du réservoir de 200 L | ≈ 13 min en plein soleil |
| Capacité de pompage d'un jour de soleil | ≈ 5 à 7 m³/jour à 5 m (bien plus que les 200 L du démonstrateur) |
| Énergie « stockée » dans 200 L montés à 3,9 m | ≈ 2,1 Wh (voir rubrique 4 : on stocke le service, pas l'énergie) |
| Résolution du niveau | 1 cm ≈ 2,6 L (réservoir Ø ≈ 0,58 m) |
| Erreur sans correction de température (20 → 40 °C) | ≈ 3,5 % de la distance (≈ 3,5 cm sur 1 m) : **correction obligatoire** |
| Seuil de fuite | alerte si > 4 L perdus : 5 L/h en ≈ 48 min ; 1 L/h (6 L) sur une nuit de 6 h en ≈ 4 h |
| Consommation de l'électronique | ≈ 0,7 W, soit ≈ 17 Wh/jour |
| Autonomie de l'électronique sans soleil | ≈ 3,5 jours (LiFePO4 77 Wh, 80 % utilisables) |
| Chute de tension, câble de 10 m (aller-retour 20 m), 5 A | 4 mm² : ≈ 0,5 V (≈ 3 %) ; 2,5 mm² : ≈ 0,8 V (≈ 4 %) |
| Charge sur le support | ≈ 210 kg (eau + réservoir), à multiplier par un coefficient de sécurité ≥ 2 |

## 7. Matériel (nomenclature)

Nomenclature complète (référence, caractéristiques, rôle, prix, statut, matériel refusé) :
[`docs/materiel.md`](docs/materiel.md). Résumé :

| Groupe | Contenu principal | Prix estimé |
|---|---|---|
| Énergie | Panneau 100 W (pompe) ; panneau 20 W + régulateur PWM + batterie LiFePO4 12,8 V 6 Ah (électronique) | ≈ 115 USD ≈ 20 400 FDJ |
| Pompe et hydraulique | Pompe DC sans balais immergée 12-24 V ; réservoir 200 L ; cuve basse 200 L ; support ; tuyaux, vannes, clapet, crépine ; 2 bidons de 30 L (banc) | ≈ 330 USD ≈ 58 600 FDJ |
| Électronique | ESP32, JSN-SR04T, 2 × YF-S201, 2 flotteurs, INA226 + shunt, relais 30 A, DS3231, DS18B20, OLED, convertisseur 5 V | ≈ 61 USD ≈ 10 800 FDJ |
| Protections, câbles, boîtier | Sectionneur DC, fusibles, TVS, câble solaire 4 mm² + MC4, boîtier IP65, petit matériel | ≈ 85 USD ≈ 15 100 FDJ |
| Impression 3D | ≈ 0,5 kg de PETG | ≈ 12 USD ≈ 2 100 FDJ |
| **Total estimé** | | **≈ 603 USD ≈ 107 200 FDJ** |
| **Avec 15 % d'imprévus** | | **≈ 693 USD ≈ 123 200 FDJ** |
| Budget réel | | **À compléter** (factures) |

Prix en ligne courants convertis à 1 USD ≈ 177,7 FDJ (les FDJ sont arrondis ; 603 USD × 177,7 ≈ 107 150, arrondi
à 107 200), **port et douane non compris**. Le support du
réservoir (≈ 100 USD) est le poste le plus incertain : il peut être nul si l'université fournit un
emplacement en hauteur déjà construit (**À compléter**).

**Statut de tout le matériel : À commander.** Matériel déjà disponible au fablab : **À compléter**.

**Outillage nécessaire :** multimètre (avec calibre 10 A DC), pince ampèremétrique DC si possible, fer à
souder, pince à sertir MC4, perceuse + scie cloche (passages dans le réservoir), clés et ruban PTFE,
imprimante 3D (PETG), seau gradué de 10 L + chronomètre (étalonnage), éprouvette graduée (fuites),
thermomètre. Disponibilité au fablab : **À compléter**.

## 8. Alimentation et câblage

Deux circuits **séparés**, avec une **masse commune** (le − des deux panneaux et le GND de l'ESP32 sont
reliés en un seul point, dans le boîtier) :

### Circuit de puissance (pompe), sans batterie

```
Panneau 100 W (+) ─► sectionneur DC ─► fusible 15 A ─► IN+ shunt INA226 IN− ─► contact relais (NO) ─► pompe (+)
        │                                 │                                                               │
        │                           TVS 5KP24A (+ → −)                                                    │
Panneau (−) ─────────────────────────────────────────────────────────────── masse commune ◄────────── pompe (−)
```

- **Sectionneur DC** : coupe la pompe à la main (arrêt d'urgence, entretien).
- **TVS** (diode de protection contre les surtensions, tension de veille 24 V) entre + et − à l'entrée du
  boîtier : absorbe les pointes de tension (orage, commutation). Point de vigilance du dossier.
- **Fusible 15 A** : un seul panneau ne peut pas fournir plus que son courant de court-circuit (≈ 6 A),
  donc ce fusible protège surtout le câblage si on ajoute un 2ᵉ panneau en parallèle.
- **Câble solaire 4 mm²** (résistant aux UV), connecteurs **MC4** détrompés. Vérifier la polarité au
  multimètre avant le premier branchement de la pompe : une inversion peut la détruire.
- Le **cadre du panneau** et le support métallique sont reliés à une **terre** (piquet), si le site le
  permet (**À compléter** avec les encadrants).

### Circuit de l'électronique (avec une petite batterie)

```
Panneau 20 W ─► régulateur PWM 10 A (réglé LiFePO4) ─► batterie LiFePO4 12,8 V 6 Ah
                                                    └─► sortie « charge » ─► fusible 3 A ─► interrupteur ─► convertisseur 5 V
5 V ─► ESP32 (VIN), JSN-SR04T, débitmètres, chaîne des flotteurs → module relais
3,3 V (sortie de l'ESP32) ─► INA226, DS3231, DS18B20, OLED
```

### Sécurité câblée par les flotteurs

```
5 V ─► flotteur HAUT (fermé tant que le réservoir n'est pas plein) ─► nœud A ─► flotteur BAS (fermé tant que
       la cuve basse contient de l'eau) ─► nœud B ─► VCC du module relais
```

Si l'un des deux flotteurs s'ouvre, le module relais n'est plus alimenté : la pompe s'arrête **quoi que
fasse le programme**. L'ESP32 lit les nœuds A et B (ponts diviseurs 10 kΩ / 20 kΩ) pour savoir lequel a
déclenché. Après un déclenchement du flotteur haut, le programme garde la pompe arrêtée jusqu'à ce que le
niveau redescende sous 80 % (hystérésis) : les vagues ne font pas « claquer » le relais.

### Tableau des broches (ESP32 DevKit V1)

| Broche | Branché sur | Remarque |
|---|---|---|
| GPIO 26 | TRIG du JSN-SR04T | Sortie |
| GPIO 27 | ECHO du JSN-SR04T | Pont 10 kΩ / 20 kΩ (5 V → 3,3 V) |
| GPIO 34 | Débitmètre n°1 (pompé) | Entrée seule ; pont diviseur ; interruption |
| GPIO 35 | Débitmètre n°2 (distribué) | Entrée seule ; pont diviseur ; interruption |
| GPIO 18 | Nœud A (flotteur haut) | Pont 10 kΩ / 20 kΩ |
| GPIO 19 | Nœud B (flotteur bas) | Pont 10 kΩ / 20 kΩ |
| GPIO 23 | Entrée IN du module relais | Module à déclenchement **niveau haut** ; résistance de 10 kΩ vers GND : pompe arrêtée au démarrage de l'ESP32 |
| GPIO 21 / 22 | SDA / SCL (I²C) | INA226 (0x40), DS3231 (0x68), OLED SSD1306 (0x3C) |
| GPIO 4 | DS18B20 (température de l'air près du capteur de niveau) | Résistance de 4,7 kΩ vers 3,3 V |
| GPIO 36 (VP) | Tension de la batterie | Pont 100 kΩ / 22 kΩ (14,6 V → 2,6 V), ADC1 |
| GPIO 13 | Buzzer + LED d'alarme | Par un transistor si le buzzer consomme plus de 10 mA |
| GPIO 16 | Bouton (acquitter une alarme) | `INPUT_PULLUP` |

On évite les broches de démarrage (0, 2, 5, 12, 15). Toutes les entrées analogiques sont sur l'ADC1
(l'ADC2 ne marche pas quand le Wi-Fi est actif).

## 9. Fabrication et mécanique

Procédure complète, réglages et contrôles : [`docs/fabrication.md`](docs/fabrication.md). Résumé :

1. **Banc de table** : 2 bidons de 30 L (un au sol, un sur une table à 1,5 m), pompe immergée, tuyau,
   débitmètre, capteur de niveau sur le bidon du haut.
2. **Boîtier électronique** IP65, à l'ombre, plus haut que le niveau d'eau maximal, presse-étoupes en
   bas, boucle d'égouttement sur chaque câble, membrane respirante. Cartes vernies (air salin).
3. **Pièces imprimées en PETG** : bride du capteur ultrasons sur le couvercle, supports des flotteurs,
   support des débitmètres, pare-soleil du boîtier.
4. **Support du réservoir** (3 m) : structure du commerce ou emplacement existant, **validé par un
   encadrant avant tout remplissage**.
5. **Hydraulique** : pompe posée 5-10 cm au-dessus du fond (dépôts), crépine, clapet anti-retour,
   vanne, débitmètre n°1, arrivée par le haut ; trop-plein vers la cuve basse ; sortie 5 cm au-dessus du
   fond → vanne → débitmètre n°2 → retour à la cuve basse.
6. **Panneau** orienté plein sud, incliné de 10 à 15° (latitude ≈ 11,6° N ; l'inclinaison aide la pluie
   et le vent à le nettoyer), solidement fixé (vent).

> **Statut :** rien n'est fabriqué. Les photos de chaque étape iront dans `docs/photos/`.

## 10. Programme

Le programme est **écrit** (25/12/2026) dans [`firmware/reservoir/`](firmware/reservoir/). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : simulation 1 133 746 octets (86 %), vrai montage 1 187 618 octets (90 %) ; tests de la logique réussis.
Il n'a **jamais tourné sur une vraie carte ni avec de vrais capteurs** : les réglages
(seuils, étalonnages) restent des estimations jusqu'aux essais E1 à E10.

### Mise en route

1. Installer dans l'Arduino IDE la carte **esp32 d'Espressif** et les bibliothèques `OneWire`,
   `DallasTemperature`, `Adafruit SSD1306` et `Adafruit GFX Library`.
2. Copier `config.exemple.h` en `config.h` et changer les **deux mots de passe** (sinon la compilation est refusée).
3. Laisser `MODE_SIMULATION true` pour le premier essai : un ESP32 seul suffit, aucun capteur.
4. Téléverser, ouvrir le Moniteur série (115200 bauds), se connecter au Wi-Fi « Reservoir », ouvrir `http://192.168.4.1`.
5. Avec le vrai montage : `MODE_SIMULATION false`, téléverser, puis taper `i` pour lire les mesures brutes.

### Architecture

Un seul programme Arduino sur l'ESP32, en tâches périodiques avec `millis()` (pas de `delay()` long) :

| Tâche | Période | Rôle |
|---|---|---|
| Mesure rapide | 1 s | Débits (compteurs d'impulsions), puissance de la pompe (INA226), flotteurs |
| Mesure du niveau | 10 s | 7 mesures ultrasons, médiane, correction de température, conversion en litres |
| Pilotage de la pompe | 1 s | Machine à états (ci-dessous) |
| Détection de fuite | 60 s | Bilan de l'eau sur fenêtres glissantes de 1 h et sur la nuit |
| Enregistrement | 60 s | Ligne CSV dans la mémoire flash (LittleFS) ; bilan du jour à minuit |
| Page web | en continu | Réponses aux requêtes du téléphone |
| Écran | 2 s | Niveau, état de la pompe, alarme |

**Machine à états de la pompe :**

```
ARRET_NUIT ──(tension à vide du panneau > seuil)──► ESSAI_DEMARRAGE ──(P > Pmin et débit > Qmin après 15 s)──► POMPAGE
     ▲                                                     │ (échec)                                          │
     │                                                     ▼                                                  │
     └──────────── PAUSE (10 min, anti-cycle) ◄────────────┴──── (niveau ≥ 90 %, débit nul, P trop faible) ◄──┘
 DEFAUT (flotteur bas, capteur absent, 3 échecs de suite) : pompe arrêtée jusqu'à acquittement
```

### Fichiers

```
firmware/reservoir/
  reservoir.ino          boucle principale, tâches, relais, écran, page web, commandes
  pompe.h                machine à états de la pompe             (logique pure, testée)
  fuite.h                bilan de l'eau et alertes               (logique pure, testée)
  niveau.h               écho → distance → litres, médiane       (logique pure, testée)
  simulation.h           réservoir imaginaire pour les essais    (logique pure, testée)
  materiel.h             broches et capteurs : JSN-SR04T, YF-S201, INA226, DS3231, DS18B20, batterie
  journal.h              fichiers CSV dans LittleFS, bilan du jour
  page.h                 page du téléphone
  securite.h             mots de passe (copie de celle de U-10)
  config.exemple.h       modèle de réglages (publié) ; config.h, le vrai, n'est jamais publié
  diagram.json           montage Wokwi (ESP32, écran, bouton, LED d'alarme)
tests/
  test_reservoir.cpp     tous les tests de la logique
```

### Choix faits en écrivant le programme

- **Manque de soleil ≠ panne.** Si la tension du panneau s'écroule quand la pompe démarre, c'est le soleil qui manque :
  pause de 10 min, sans compter un échec. Sinon la pompe se mettrait en défaut chaque matin. Un débit nul
  avec de la puissance, ou une pompe qui ne tire rien, compte comme un échec (3 de suite → défaut).
- **Arrêt à sec après 10 s aussi pendant le démarrage** (pas 15 s) : l'exigence X4 (≤ 12 s) est respectée partout.
- **Flotteur haut ouvert = les deux nœuds à 0** (ils sont en série) : le programme ne conclut « cuve basse vide »
  que si le nœud A est à 1 et le nœud B à 0.
- **Anti-cycle dès l'allumage** : après une coupure de courant, la pompe attend 10 min.
- **Un défaut n'est pas gardé en mémoire** : après un redémarrage de l'ESP32, la pompe peut réessayer au bout de 10 min.
  Si la cause est toujours là, le défaut revient. L'arrêt demandé sur la page, lui, est gardé.
- **Bilan de fuite** : un seul nombre suivi (pompé − distribué − litres du réservoir). Le seuil de 4 L est augmenté de 5 % de
  l'eau distribuée (erreur du débitmètre), et 3 minutes de suite au-dessus du seuil sont demandées.
- **10 jours de mesures détaillées au lieu de 60** : ≈ 70 ko par jour pour ≈ 1,4 Mo de mémoire. Le bilan de chaque jour
  (`/bilans`) n'est jamais effacé.
- **INA226 et DS3231 lus directement** (quelques registres) : `RTClib` et `INA226` de Rob Tillaart ne sont pas nécessaires.
- **Chien de garde** : si le programme se bloque 15 s, l'ESP32 redémarre et le relais s'ouvre.

### Page du téléphone et commandes

| Adresse | Contenu |
|---|---|
| `/` | Page principale, mise à jour toutes les 2 s |
| `/etat` | Les mêmes valeurs en JSON |
| `/bilans` | CSV : litres, kWh, **litres par kWh**, heures de pompage, **heures à vide évitées**, alarmes de chaque jour |
| `/journal?jour=AAAA-MM-JJ` | CSV : mesures minute par minute |

Les nombres des CSV ont une virgule décimale, pour Excel en français (`SIGNE_DECIMAL` dans `config.h`).

Commandes : acquitter une alarme, arrêter ou reprendre la pompe, mettre l'horloge à l'heure du téléphone.

### Simulation

`MODE_SIMULATION true` remplace les capteurs par un réservoir imaginaire (1 journée = 24 min) ; **le relais n'est jamais
commandé**. C'est plus simple que le montage Wokwi prévu au départ (boutons pour les impulsions, potentiomètre pour le soleil).
Touches du Moniteur série : `f` fuite 5 L/h, `r` rupture, `v` cuve basse vide, `b` vanne bouchée, `n` nuages, `o` robinet ouvert,
`+` vitesse, `a` acquitter, `x` arrêt/reprise. Limite : les vrais capteurs ne sont pas simulés, ils se vérifient en E1 à E3.

### Tests de la logique

Les tests sont exécutés **par le compilateur** (`static_assert`) : un test raté empêche la compilation. Ils couvrent la machine à
états, les flotteurs, la marche à sec, les fuites (5 L/h en moins d'une heure, 1 L/h en une nuit, pas de fausse alerte avec un
bruit de ± 1,3 L) et deux journées simulées seconde par seconde. Commande dans l'en-tête de `tests/test_reservoir.cpp`.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. Chaque étape n'est finie que lorsque son essai passe.

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Dossier de conception (ce rapport), avis des encadrants | Dossier relu par les encadrants | 1-2 semaines | — |
| 1 | Simulation Wokwi : niveau, flotteurs, machine à états, page web | **E0** réussi | 2 semaines | 0 |
| 2 | Capteur de niveau seul sur un seau, avec la correction de température | **E1** réussi (± 1 cm) | 1 semaine | matériel reçu |
| 3 | Débitmètres étalonnés au seau | **E2** réussi (± 5 %) | 1 semaine | 2 |
| 4 | Panneau → pompe en direct, mesure INA226, banc de 2 bidons à 1,5 m (sans pilotage) | **E3** et **E4** (première journée de mesures) | 2 semaines | 3 |
| 5 | Relais + chaîne des flotteurs + pilotage automatique | **E5** réussi (aucun débordement, arrêt marche à vide) | 2 semaines | 1, 4 |
| 6 | Page téléphone + enregistrement + bilan du jour | **E7** réussi | 1-2 semaines | 5 |
| 7 | Démonstrateur : support validé, réservoir 200 L, boucle fermée, étalonnage du volume | **E10** puis **E4** à la vraie hauteur | 3 semaines | 5, validation du support |
| 8 | Détection de fuite | **E6** réussi (5 L/h en < 1 h, 1 L/h en une nuit) | 2 semaines | 7 |
| 9 | Endurance au soleil et bilan | **E8** (7 jours, puis 30 jours si possible) et **E9** | 4-5 semaines | 8 |

Durée totale estimée : ≈ 19 à 22 semaines (certaines étapes se chevauchent : la simulation peut se faire
pendant l'attente du matériel). **Dates des jalons : À compléter** (calendrier universitaire, délais de
livraison).

## 12. Essais

Fiches à remplir : [`docs/essais.md`](docs/essais.md).

| N° | Essai | Méthode (résumé) | Critère de réussite | Statut |
|---|---|---|---|---|
| E0 | Simulation Wokwi | Scénarios : remplissage, plein, cuve vide, fuite simulée | Toutes les transitions de la machine à états correctes | À faire |
| E1 | Capteur de niveau | Seau + règle, 10 hauteurs, à 25 °C et à ≥ 40 °C | Écart ≤ ± 1 cm après correction | À faire |
| E2 | Étalonnage des débitmètres | 10 L au seau gradué, 3 débits | Écart ≤ ± 5 % après étalonnage | À faire |
| E3 | Mesure électrique | INA226 comparé au multimètre | Écart ≤ ± 3 % ; Voc mesurée < 24 V | À faire |
| E4 | Pompe sur panneau en direct | Journée complète : P, débit, HMT | Journée enregistrée sans trou ; courbe débit-puissance ; litres/kWh mesurés et comparés à l'estimation | À faire |
| E5 | Sécurités | Flotteur haut ESP32 débranché ; flotteur bas ; débit nul | Flotteurs : arrêt < 2 s ; débit nul : arrêt ≤ 12 s ; zéro débordement | À faire |
| E6 | Détection de fuite | Fuites étalonnées de 1, 2 et 5 L/h ; 72 h sans fuite ; fuite après compteur | 5 L/h en < 1 h ; 1 L/h en une nuit ; < 1 fausse alerte/semaine | À faire |
| E7 | Page téléphone | Affichage, mot de passe, commandes | Mise à jour ≤ 10 s ; refus sans mot de passe | À faire |
| E8 | Endurance | 7 jours (puis 30) au soleil | Aucune panne ni redémarrage inexpliqué ; bilans complets ; batterie jamais sous la coupure basse | À faire |
| E9 | Chaleur et surtensions | Température du boîtier et de la batterie, Voc à midi et au matin | Boîtier ≤ 60 °C ; batterie ≤ 45 °C en charge ; Voc < tension max de la pompe | À faire |
| E10 | Étalonnage du volume | Remplissage par seaux de 10 L | Table hauteur → litres, écart ≤ 2 % | À faire |

## 13. Sécurité

Ce projet n'utilise que de la très basse tension continue (≤ 25 V), mais il réunit **eau, électricité,
charge lourde en hauteur et travail au soleil**. Règles à respecter :

### Charge en hauteur (risque principal)

- 200 L d'eau = **200 kg**, à 3 m de haut. Une chute peut tuer.
- Le support est une structure du commerce prévue pour cette charge, ou un emplacement existant dont la
  résistance est connue. **Ne jamais poser le réservoir sur un toit-terrasse sans l'avis d'un
  responsable des bâtiments** : ≈ 210 kg sur 0,26 m² font ≈ 7,8 kN/m², bien plus que ce qu'une dalle
  courante est prévue pour porter en charge répartie.
- **Validation du support par un encadrant avant tout remplissage.** Premier remplissage par étapes
  (25 %, 50 %, 100 %) en surveillant le support ; zone interdite sous le réservoir pendant ce temps.
- Travail en hauteur : échelle stable tenue par une 2ᵉ personne, **jamais seul**, réservoir **vide** pour
  toute intervention en hauteur.

### Électricité

- Panneau en plein soleil = toujours sous tension : **couvrir le panneau** (carton, bâche) ou ouvrir le
  sectionneur avant de toucher aux câbles. **Ne jamais débrancher un connecteur MC4 pompe en marche** :
  en courant continu, la coupure fait un arc ; ouvrir d'abord le sectionneur.
- Batterie LiFePO4 : un court-circuit fait passer des centaines d'ampères (fils qui fondent, brûlures).
  **Fusible au plus près de la batterie**, outils isolés, bornes protégées.
- LiFePO4 : ne pas la charger au-dessus de ≈ 45 °C (limite courante des fabricants, à vérifier sur la
  fiche) ; la placer à l'ombre, dans un endroit ventilé, avec un BMS.
- Boîtier **au-dessus** du niveau d'eau maximal ; boucles d'égouttement ; aucun connecteur dans une zone
  où l'eau peut couler.
- Surtensions et foudre : TVS, terre du cadre du panneau (si possible), débrancher en cas d'orage.

### Eau

- Réservoir **fermé**, évent et trop-plein sous **moustiquaire** (moustiques, dont *Anopheles stephensi*).
- Pendant les essais, l'eau n'est **pas potable** (boucle fermée, débitmètres non alimentaires) : panneau
  « eau non potable » sur le robinet. Une version pour l'eau de boisson demanderait un réservoir et des
  tuyaux de qualité alimentaire et un contrôle de la qualité de l'eau.
- Pas de marche à sec prolongée de la pompe pour « voir » : l'essai E5 se fait avec le flotteur, pas en
  vidant la cuve.

### Chaleur

- Travail en extérieur aux heures fraîches si possible, eau à boire, chapeau. Le panneau et les pièces
  métalliques au soleil dépassent 60-70 °C : gants pour les manipuler.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 603 USD ≈ 107 200 FDJ (≈ 693 USD ≈ 123 200 FDJ avec imprévus) : estimation, rubrique 7. Coût réel :
**À compléter**.

### Coût d'utilisation

- Énergie de la pompe : **gratuite** (solaire), ≈ 0,3 à 0,4 kWh par jour de pompage.
- Électronique : ≈ 17 Wh/jour, fournis par son propre petit panneau.
- Pour comparer : la même eau pompée avec le réseau et une pompe AC (rendement ≈ 40 %) coûterait peu par
  mètre cube (≈ 34 Wh/m³ à 5 m, soit ≈ 1,7 FDJ/m³ à 50 FDJ/kWh ; voir `docs/calculs.md`, paragraphe 17). **L'économie principale n'est pas là** : elle vient des pertes évitées.

### Ce que le contrôle fait économiser (exemples, estimations)

| Situation courante | Perte par an sans contrôle | Valeur |
|---|---|---|
| Pompe de 0,75 kW du réseau oubliée 1 h par jour (réservoir plein ou marche à vide) | ≈ 274 kWh | ≈ 13 700 FDJ/an, plus l'usure de la pompe |
| Débordement de 15 min par jour avec une pompe de 3 m³/h | ≈ 270 m³ d'eau | Prix de l'eau : **À compléter** |
| Fuite de chasse d'eau de 5 L/h jamais détectée | ≈ 44 m³ d'eau | Prix de l'eau : **À compléter** |

### Batterie ou réservoir ?

Pour pomper 1 m³ la nuit à 10 m, il faudrait ≈ 110 Wh d'électricité, soit une batterie LiFePO4
d'environ 140 Wh (80 % utilisables), à remplacer au bout de quelques années au chaud. Un réservoir de
1 m³ (estimation : coût du même ordre) dure plus de 10 ans s'il est à l'abri des UV, ne perd rien au
chaud et rend l'eau même en panne. En contrepartie, il faut **de la hauteur** (support solide) et la
pression reste faible (≈ 0,1 bar par mètre).

### À grande échelle à Djibouti

Pour une maison ou un bâtiment qui a déjà une citerne en hauteur et une pompe (fréquence à Djibouti :
**À compléter**), ajouter ce contrôle
(≈ 60 USD d'électronique) supprime la marche à vide et les débordements, et
signale les fuites. Avec une pompe solaire, la citerne devient en plus la « batterie » de l'installation.
Les chiffres d'impact réels (nombre de foyers équipés, prix de l'eau) sont **À compléter**.

## 15. Entretien et durabilité

| Élément | Risque à Djibouti | Mesure prévue | Entretien |
|---|---|---|---|
| Panneau | Poussière (perte de quelques % à plus de 10 %), chaleur | Inclinaison 10-15° | Nettoyer à l'eau (pas d'eau salée), sans abrasif, tôt le matin, toutes les 1 à 2 semaines ; comparer la puissance avant/après |
| Boîtier électronique | Chaleur, sel, poussière | IP65, à l'ombre, pare-soleil PETG, cartes vernies, membrane respirante | Contrôle visuel mensuel (corrosion, joints) |
| Connecteurs | Corrosion saline | MC4, graisse diélectrique, visserie inox | Contrôle tous les 3 mois |
| Capteur ultrasons | Condensation sur la sonde | Sonde orientée vers le bas, ≥ 25 cm au-dessus du niveau maximal | Essuyer la sonde si mesures instables |
| Débitmètres YF-S201 | Dépôts, usure de la turbine | Crépine sur l'aspiration | Contrôle de l'étalonnage tous les 3 mois (E2) ; pièce d'usure |
| Pompe | Sable, marche à sec | Pompe surélevée dans la cuve, crépine, flotteur bas | Nettoyer la crépine chaque mois |
| Réservoir | UV, algues, moustiques | Réservoir opaque, couvercle, moustiquaire | Nettoyage intérieur 1 à 2 fois par an |
| Batterie LiFePO4 | Chaleur | À l'ombre, ventilée, BMS | Vérifier la tension le matin (journal) ; durée de vie à mesurer |
| Pièces imprimées | Ramollissement | **PETG** (pas de PLA) | Remplacer si déformées |

## 16. Résultats et conclusion

**À compléter** après les essais. À remplir :

- Litres pompés par kWh mesurés (comparés à l'estimation de ≈ 18 300 L/kWh à 5 m).
- Fuites détectées (taille, délai), fausses alertes.
- Heures de marche à vide évitées (par rapport à une minuterie simple).
- Ce qui marche, ce qui ne marche pas, écart entre estimations et mesures.
- Améliorations possibles : capteur de pression 4-20 mA, MOSFET avec démarrage progressif, alerte par SMS,
  plusieurs réservoirs, version pour l'eau potable.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 11/12/2026 | Création du dossier : rapport complet, calculs, nomenclature, fabrication et protocole d'essais, à partir de la fiche du dossier de présentation. Aucun matériel commandé, aucun essai fait, aucun programme écrit. |
| 19 décembre 2026 | Relu et corrigé : (1) seuils de fuite : 5 L/h donnait exactement 5 L en 1 h et 1 L/h exactement 6 L en 6 h, soit le seuil lui-même (jamais détecté) → seuil unique de 4 L ; (2) pression au robinet : 3,5 m → 3 m (support de 3 m), soit 0,29 bar (0,38 bar plein) ; (3) dilatation de l'eau : 0,03 % → 0,3 % (0,6 L sur 200 L) ; (4) économie « minuterie » 13 600 → 13 700 FDJ/an ; (5) X4 : « < 10 s » incompatible avec une temporisation de 10 s → flotteur < 2 s, débit nul ≤ 12 s ; (6) X7 aligné sur 11 000 à 22 000 L/kWh, valeur centrale 18 300 partout ; coût réseau aligné sur calculs.md (34 Wh/m³, η 40 %) ; (7) ajouts : note sur le volume réel de la citerne « 200 L » (≈ 238 L), courant d'appel du relais, consigne « pas de débrancher un MC4 en charge » ; (8) critères d'essais README et `docs/essais.md` alignés, statut « à faire » sur chaque fiche ; (9) dépôt d'origine du code précisé. Formules et ordres de grandeur refaits avec Python : le reste est juste. Aucun code, donc aucun test lancé. |
| 25/12/2026 | Programme écrit (`firmware/reservoir/`) avec ses tests. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : simulation 1 133 746 octets (86 %), vrai montage 1 187 618 octets (90 %) ; tests de la logique réussis. Page du téléphone essayée dans un navigateur avec de fausses valeurs. Aucun essai sur carte ni sur Wokwi, aucun matériel. |
| À compléter | Avis des encadrants sur le dossier et sur l'emplacement du réservoir |
| À compléter | Commande du matériel |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt (par le coordinateur).

## 18. Références et licences

Contexte de Djibouti (sources citées dans le dossier de présentation) :

- Africa Energy Portal : prix du kWh à Djibouti (2022).
- Trésor français, fiche pays Djibouti : importations d'électricité.

Soleil et santé :

- Global Solar Atlas (Banque mondiale / Solargis) et PVGIS (Commission européenne) : irradiation du site
  (à consulter et citer avec la date).
- Organisation mondiale de la santé (OMS) : documents sur *Anopheles stephensi* et sa présence à Djibouti.

Hydraulique et pompage solaire :

- Cours de mécanique des fluides (puissance hydraulique, pertes de charge, formule de Blasius).
- Fiches et courbes débit-hauteur du fabricant de la pompe retenue (**À compléter** au choix de la pompe).

Fiches techniques : ESP32 (Espressif), INA226 (Texas Instruments), DS3231 et DS18B20 (Analog Devices /
Maxim), JSN-SR04T, YF-S201, SSD1306, diode TVS 5KP24A, batterie LiFePO4 et régulateur retenus.

Code : le futur programme reprendra la méthode de sécurité de `commun/securite.h` du dépôt
`hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie` (dépôt du coordinateur ; fichier
**non vérifié ici**, à recopier et tester au moment de l'écriture).
Licences des bibliothèques Arduino (rubrique 10) : à noter au moment de leur installation.
