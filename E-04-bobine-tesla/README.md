# E-04 · La bobine Tesla musicale

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py e04`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (projets d'exploration scientifique).

> **Question posée :** peut-on moduler des arcs électriques au rythme d'une musique ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important : projet à haute tension.** Le montage final redresse le secteur (bus continu de ≈ 311 V,
> condensateur qui garde ≈ 23 J : **mortel**) et produit plusieurs dizaines de kilovolts en haute
> fréquence au sommet de la bobine. Le dossier de présentation l'impose : **encadrement par un enseignant
> et zone de sécurité obligatoires**. Aucun essai qui produit de la haute tension au sommet de la
> bobine (SSTC dès 24 V, essais E6 à E11) sans encadrant, sans zone balisée de 3 m et sans la liste de
> contrôle de la rubrique 13.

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
| Code | **E-04** |
| Titre | La bobine Tesla musicale |
| Catégorie | II : projets d'exploration scientifique |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Ambitieuse** : « techniquement accessible mais exigeant sur le plan de la sécurité » |
| Point de vigilance (dossier) | **Haute tension** : encadrement par un enseignant et zone de sécurité obligatoires |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 306 USD ≈ 54 400 FDJ (≈ 352 USD ≈ 62 500 FDJ avec 15 % d'imprévus) si le laboratoire prête variac, transformateur d'isolement et oscilloscope ; ≈ 542 USD ≈ 96 300 FDJ s'il faut acheter variac et transformateur ; **port et douane non compris** (rubrique 7) |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Secondaire bobiné, f₀ mesurée à basse puissance ; slayer exciter (9-12 V) | À faire |
| 2 | Interrupteur musical + carte de commande, testés sans puissance | À faire |
| 3 | SSTC en basse tension (24-48 V, alimentation de laboratoire), **avec encadrant** (le sommet produit déjà plusieurs kV) | À faire |
| 4 | SSTC sur le secteur via variac et transformateur d'isolement, **avec encadrant** : arcs, puissance | À faire |
| 5 | Modulation musicale (audio et mélodies), démonstration publique | À faire |

## 2. Problème et contexte

### Ce que le projet cherche à montrer

Le cours présente le circuit **LC** et sa **résonance** : à une fréquence précise, une bobine et un
condensateur échangent leur énergie et la tension peut devenir bien plus grande que la tension qu'on
leur applique. Le projet transforme cette loi en démonstration visible et audible :

- la bobine Tesla est un circuit LC (une longue bobine et la capacité de son « chapeau ») qui résonne
  vers **300 kHz** ;
- excitée exactement à cette fréquence, elle monte à plusieurs dizaines de kilovolts et produit des
  **arcs dans l'air** ;
- en allumant la bobine par rafales au rythme d'une musique, les arcs **jouent la musique** (chaque
  rafale chauffe l'air, qui se dilate et fait un « clic » ; une suite de clics à 440 par seconde donne
  un La).

Les trois mesures promises aux enseignants : **fréquence de résonance**, **longueur des arcs**,
**puissance absorbée**.

### Pourquoi à Djibouti

- C'est un projet d'exploration : il ne résout pas un problème du pays, il **rend une notion du cours
  visible** devant un public (journées portes ouvertes, lycéens, enseignants).
- Il fait pratiquer des compétences utiles dans les projets « énergie » de la promotion :
  **électronique de puissance** (demi-pont de MOSFET comme dans un onduleur solaire ou un chargeur),
  **magnétisme haute fréquence** (transformateurs ferrite), **mesure** et **sécurité électrique**.
- Contraintes du pays prises en compte : **chaleur** (jusqu'à 45 °C : refroidissement des transistors,
  pièces imprimées en PETG), **air humide et salin** (il réduit la tenue des isolants et favorise les
  arcs parasites : secondaire verni, distances d'isolement augmentées), **poussière** (capot sur
  l'électronique), électricité chère (≈ 28 cents de dollar le kWh en 2022, Africa Energy Portal : la
  bobine consomme peu, ≈ 3 FDJ par séance d'essai, rubrique 14).

### Ce qui existe déjà

| Solution | Principe | Ce qu'on en retient |
|---|---|---|
| Bobine Tesla à éclateur (historique) | Condensateur chargé par un transformateur HT, éclateur | Trop dangereuse (transformateur HT à courant mortel), ne fait pas de musique propre |
| **SSTC** (« solid state Tesla coil ») | Transistors qui attaquent le primaire à la fréquence du secondaire, rétroaction | **Retenue** : la plus simple des bobines à semi-conducteurs |
| DRSSTC (« double resonant ») | Primaire lui aussi accordé, courants de centaines d'ampères | Arcs plus longs mais détection de surintensité indispensable : trop ambitieux pour une première bobine ; suite possible |
| Kits commerciaux musicaux (petites bobines 15-24 V, kits DRSSTC éducatifs) | Bobine + interrupteur MIDI | Montrent que la musique fonctionne ; on ne les copie pas, on conçoit et on mesure |
| Projets amateurs documentés (SSTC de Steve Ward, pages de Kaizer Power Electronics, Loneoceans) | Schémas et retours d'expérience publics | Base des ordres de grandeur ; aucun schéma copié tel quel (licences à vérifier avant toute reprise) |

Ce que le projet apporte : une bobine **conçue et mesurée** (pas seulement montée), avec un protocole
écrit avant les essais, une progression du plus sûr au plus risqué, et une démonstration encadrée.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** construire une bobine Tesla à semi-conducteurs accordée en résonance vers
300 kHz, dont les arcs (≥ 10 cm) sont modulés par une musique, et mesurer sa fréquence de résonance, la
longueur de ses arcs et la puissance qu'elle absorbe.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Fréquence de résonance mesurée | f₀ mesurée à basse puissance, et fréquence de fonctionnement = f₀ ± 5 % | E2, E6 |
| Résonance démontrée | Courbe de résonance tracée, Q mesuré (> 80) | E2 |
| Arcs visibles | **≥ 10 cm** vers une cible reliée à la terre (étape secteur) | E8 |
| Modulation musicale | Fréquence entendue = fréquence demandée ± 2 % (gamme Do4-Do5), mélodie reconnaissable | E10 |
| Deux sources de musique | Entrée audio (téléphone) et mélodies enregistrées / MIDI | E10 |
| Puissance absorbée | Mesurée au wattmètre pour chaque réglage ; ≤ 150 W en moyenne | E9 |
| Limites de fonctionnement | Rafale ≤ 150 µs (logiciel), ≤ 200 µs (matériel), rapport cyclique ≤ 10 % | E4, E5 |
| Isolation de l'opérateur | Liaison par **fibre optique** de 5 m, interrupteur sur batterie | E4 |
| Arrêt | Bouton coup-de-poing qui coupe le secteur ; fibre coupée = bobine arrêtée | E4, E7, E11 |
| Bus déchargé | < 50 V en moins de 1 min après coupure | E7 |
| Tenue à la chaleur | Radiateur < 60 °C après 3 min au réglage maximal, par ≈ 40 °C ambiants | E9 |

**Contraintes :**

- **Sécurité** (rubrique 13) : encadrant présent pour tout essai de la SSTC (E6 à E11) ; zone de 3 m ; aucune pièce
  sous tension accessible au doigt.
- **Budget** : ≈ 300-550 USD selon le matériel prêté (rubrique 7).
- **Taille** : socle ≈ 40 × 40 cm, hauteur ≈ 50 cm, transportable par une personne (< 8 kg).
- **Climat** : PETG, vernis, ventilation ; ne pas faire les essais secteur par forte humidité sans
  l'avoir noté (arcs parasites plus fréquents).
- **Délai** : À compléter.

## 4. Principe de fonctionnement

### En une image

```
           topload (tore alu)  ← arcs
                ║
       secondaire : ≈ 1 070 spires, L ≈ 19 mH      → circuit LC qui résonne vers 300 kHz
                ║            (C = topload + capacité propre ≈ 14 pF)
       primaire : 8 spires   ← attaqué par un demi-pont de 2 MOSFET
                ║
       bas du secondaire → transformateur de courant → terre HF
                                  │
                                  └──► rétroaction : les transistors commutent au rythme du secondaire
```

### Étape par étape

1. **Un circuit LC résonne.** Une bobine L et un condensateur C reliés ensemble échangent leur énergie à
   la fréquence `f₀ = 1 / (2π √(LC))`. Ici, L est la grande bobine secondaire et C est la capacité entre
   le chapeau (topload) et tout ce qui l'entoure.
2. **La résonance multiplie la tension.** Si on pousse le circuit exactement à f₀, chaque cycle ajoute
   un peu d'énergie : la tension monte jusqu'à environ Q fois la tension appliquée (Q = facteur de
   qualité, ≈ 190 estimé à vide). C'est comme pousser une balançoire au bon moment.
3. **Le primaire pousse le secondaire.** Le primaire (8 spires) est couplé au secondaire comme dans un
   transformateur, mais un transformateur très peu couplé (k ≈ 0,25) : c'est la résonance du secondaire,
   pas le rapport des spires, qui fait la haute tension.
4. **La rétroaction garde le bon tempo.** Un petit transformateur de courant mesure le courant à la base
   du secondaire. Ce signal commande les transistors : la bobine est toujours poussée **à sa propre
   fréquence**, même si celle-ci bouge un peu (arcs, objets proches).
5. **L'interrupteur fait la musique.** Un ESP32-S3 allume la bobine par **rafales** de 50 à 150 µs
   (≈ 15 à 45 cycles à 300 kHz). Chaque rafale produit un arc bref qui fait claquer l'air. Répétées à la
   fréquence d'une note, ces rafales jouent la note. L'ordre passe par une **fibre optique** : aucun fil
   ne relie l'opérateur à la bobine.

### Les formules utiles

| Formule | Sens |
|---|---|
| `f₀ = 1 / (2π √(LC))` | Fréquence de résonance |
| `Q = f₀ / Δf` | Facteur de qualité, mesuré par la largeur de la courbe à −3 dB |
| `τ = Q / (π f₀)` | Temps de montée de la tension (≈ 190 µs) : fixe la longueur utile d'une rafale |
| `L (µH) = r² N² / (9r + 10h)` (pouces) | Inductance d'une bobine à une couche (Wheeler) |
| `V₁ = (4/π) × V_bus / 2` | Amplitude du fondamental appliqué au primaire par le demi-pont |
| `f_note = 440 × 2^((n − 69)/12)` | Fréquence d'une note MIDI n |
| `D = T_on × f_note` | Rapport cyclique de l'interrupteur (≤ 10 %) |
| `P_moy ≈ P_rafale × D` | Puissance moyenne absorbée |

### Schéma bloc

```
 Téléphone (audio) ──┐
 Mélodies en mémoire ┼─► ESP32-S3 (interrupteur, sur batterie) ──► émetteur fibre ══ fibre 5 m ══╗
 PC sur batterie (MIDI, option) ┘    limites : T_on ≤ 150 µs, D ≤ 10 %, arrêt, armement           ║
                                                                                                 ║
 Secteur ─► wattmètre ─► transfo d'isolement ─► variac ─► arrêt d'urgence ─► fusible ─► pont ─► bus 311 V
                                                                                                 ║
         récepteur fibre ─► limiteur 200 µs ─► ET ◄─ rétroaction (TC base secondaire)  ◄═══════════╝
                                              │
                                              └─► UCC27425 ─► TCG ─► 2 × IRFP460 ─► primaire ─► secondaire ─► arcs
```

## 5. Choix de conception

| Question | Options étudiées | Critères | Choix | Pourquoi |
|---|---|---|---|---|
| Type de bobine | Éclateur ; SSTC ; DRSSTC ; kit tout fait | Sécurité, difficulté, promesse du dossier (« à semi-conducteurs ») | **SSTC** | La plus simple à semi-conducteurs ; courants primaires de ≈ 10-20 A au lieu de centaines d'ampères (DRSSTC) |
| Topologie de puissance | 1 transistor (classe E) ; demi-pont ; pont complet | Simplicité, tension sur les transistors | **Demi-pont** | Chaque transistor ne voit que le bus (311 V) ; deux fois moins de composants qu'un pont complet |
| Transistors | IGBT (FGH40N60) ; MOSFET IRFP460 ; IRFP260N | Fréquence 250-550 kHz, tension 311 V | **IRFP460** | MOSFET sans « traînée » de courant à 300 kHz ; 500 V pour 311 V |
| Commande des grilles | Driver isolé à optocoupleur ; **transformateur de grille (TCG)** | Simplicité, isolation, vitesse | **UCC27425 + TCG** | Isolation et commande haute/basse en un seul composant magnétique ; solution éprouvée |
| Rétroaction | Antenne ; **transformateur de courant** à la base | Fiabilité du signal | **TC** (antenne en secours) | Signal propre et en phase avec le courant du secondaire |
| Liaison interrupteur → bobine | Fil ; optocoupleur ; **fibre optique** | Sécurité de l'opérateur, perturbations | **Fibre TOSLINK 5 m** | Isolation totale, insensible aux perturbations, pas chère |
| Microcontrôleur de l'interrupteur | Arduino Uno ; ESP32 ; **ESP32-S3** | MIDI par USB, timers précis | **ESP32-S3** | USB natif (MIDI possible), même famille que les autres projets de la promotion |
| Sécurité de durée de rafale | Logiciel seul ; **logiciel + limiteur matériel** | Un programme peut planter | **Les deux** | Monostable 74HC123 côté bobine : même si l'ESP32 reste bloqué, la rafale s'arrête à 200 µs |
| Alimentation du bus | Secteur direct ; **variac + transformateur d'isolement** ; basse tension seule | Sécurité, progressivité | **Basse tension d'abord, puis variac + isolement** | Montée progressive ; l'isolement limite le risque de choc par la terre et permet des mesures plus sûres |
| Secondaire | Ø 50, 75 ou 110 mm | Coût, longueur d'arc, fréquence | **Ø 75 mm, 300 mm, fil 0,25 mm** | Fréquence ≈ 300 kHz adaptée aux IRFP460 ; ≈ 250 m de fil, bobinage faisable en une séance |
| Matière des pièces imprimées | PLA ; **PETG** | Chaleur | **PETG** | Le PLA ramollit vers 55-60 °C |

**Écarté (pour ne pas reposer la question) :** bobine à éclateur et transformateur de micro-ondes ou de
néon (courant mortel, hors promesse) ; driver ZVS + flyback (pas de résonance LC à montrer) ; DRSSTC
pour cette première version (exige une détection de surintensité rapide, à envisager en suite) ;
mesure de la puissance par INA219/INA226 (limités à 26-36 V) ; liaison filaire avec l'opérateur.

## 6. Dimensionnement et calculs

Détail, hypothèses et formules : [`docs/calculs.md`](docs/calculs.md). Résumé des estimations :

| Élément | Valeur estimée | Essai de contrôle |
|---|---|---|
| Secondaire | Tube PVC Ø 75 mm, 300 mm bobinés, fil 0,25 mm, **≈ 1 070 spires, ≈ 253 m** | E1 |
| Résistance / inductance du secondaire | ≈ 89 Ω / **≈ 19 mH** | E1 |
| Capacités | propre ≈ 5 pF ; topload 150 × 50 mm ≈ 12 pF isolé, ≈ 9 pF effectifs ; **total ≈ 14 pF** | E2 |
| **Fréquence de résonance** | **≈ 310 kHz** (plage 270-330 kHz) ; ≈ 515 kHz sans topload | E2 |
| Q à vide / temps de montée | ≈ 190 / ≈ 190 µs | E2 |
| Primaire | 8 spires de câble silicone 2,5 mm² sur Ø 110 mm, prises à 5-6-7 ; **≈ 8 µH** ; k ≈ 0,25 | E6 |
| Courant primaire crête (bus 311 V) | ≈ 12 A à vide, **10-20 A** en fonctionnement | E7 |
| Tension au sommet | ordre de grandeur **50-100 kV** (non mesurable directement) | — |
| Transistors | IRFP460, ≈ 5-6 W chacun à D = 10 % ; T_j ≈ 63 °C par 45 °C ambiants avec radiateur 2 °C/W ventilé | E9 |
| Bus | 470 µF / 450 V (≈ 23 J), décharge par 47 kΩ : < 50 V en ≈ 40 s | E7 |
| TCG | TX25, 10 spires trifilaires, B ≈ 0,045 T (saturation ≈ 0,3 T) | E5 |
| Interrupteur | T_on ≤ 150 µs, D ≤ 10 %, notes 65-1 047 Hz | E4 |
| Puissance moyenne | **≈ 30-120 W** à D = 5-10 % | E9 |
| Arcs | objectif **≥ 10 cm** ; plafond théorique (formule de Freau) ≈ 43 cm à 100 W | E8 |
| Slayer exciter (étape 1) | Ø 32 mm, 680 spires, ≈ 2,8 mH, **≈ 1,6 MHz**, 9-12 V | E3 |

**Marges de sécurité :** transistors 500 V pour 311 V (× 1,6) ; courant 80 A en impulsion pour ≤ 20 A ;
TCG à 15 % de la saturation ; zeners de grille à 16,7 V pour un maximum de 20 V ; rafale limitée à
150 µs par le logiciel et 200 µs par le matériel.

**Bilan d'énergie :** ≈ 0,06 kWh par séance d'essai (rubrique 14).

## 7. Matériel (nomenclature)

Nomenclature complète avec références, caractéristiques, rôles et prix estimés :
[`docs/materiel.md`](docs/materiel.md). Résumé :

| Poste | Principales pièces | Prix estimé |
|---|---|---|
| Bobines et mécanique | Fil émaillé 0,25 mm, tubes PVC Ø 75 et Ø 110, câble silicone 2,5 mm², gaine alu Ø 50, vernis, PETG, socle | ≈ 70 USD |
| Puissance | 4 × IRFP460, pont KBPC3510, 470 µF / 450 V, MKP 1 µF / 630 V, décharge 47 kΩ, CTN, fusible T4A, arrêt d'urgence, radiateur + ventilateur | ≈ 72 USD |
| Driver | 3 × UCC27425, 74HC14 / 74HC08 / 74HC123, tores TX25, zeners, Schottky, alimentation 12 V, récepteurs TOSLINK | ≈ 49 USD |
| Interrupteur musical | ESP32-S3-DevKitC-1, émetteurs TOSLINK + fibre 5 m, LM393, potentiomètres, clé, OLED, batterie USB | ≈ 50 USD |
| Slayer exciter | BD139, fil 0,2 mm, tube Ø 32 mm | ≈ 10 USD |
| Sécurité et mesure | Wattmètre de prise, terre HF, néons, balisage, perche de décharge | ≈ 55 USD |
| **Total** | (laboratoire prêté) | **≈ 306 USD ≈ 54 400 FDJ** |
| Avec 15 % d'imprévus | | ≈ 352 USD ≈ 62 500 FDJ |
| Variac + transformateur d'isolement à acheter | | + ≈ 190 USD |

Tous les statuts sont **« À commander »**. Fournisseurs à Djibouti et prix réels : **À compléter**.

**Outillage :** fer à souder, multimètre CAT III 600 V, oscilloscope ≥ 20 MHz, GBF, pont LCR, alimentation
de laboratoire limitée en courant, imprimante 3D (PETG), bobineuse simple. Disponibilité au fablab et au
laboratoire : **À compléter**.

**Matériel refusé et pourquoi :** tableau complet dans [`docs/materiel.md`](docs/materiel.md)
(transformateurs HT nus, ZVS, électrochimiques au point milieu, INA219, liaison filaire, PLA…).

## 8. Alimentation et câblage

### Sources d'énergie

| Partie | Source | Tension | Remarque |
|---|---|---|---|
| Interrupteur musical | Batterie USB | 5 V | **Jamais relié au secteur** pendant le fonctionnement |
| Carte de commande (driver, logique, ventilateur) | Bloc 12 V / 2 A + régulateur 5 V | 12 V et 5 V | Isolée du bus par le TCG : aucune liaison électrique directe entre la commande et les transistors |
| Bus de puissance, étape 3 | Alimentation de laboratoire limitée en courant | 24 puis 48 V | Limitation 2 puis 4 A ; **encadrant présent** (kV au sommet) |
| Bus de puissance, étape 4 | Secteur via transformateur d'isolement et variac | jusqu'à ≈ 311 V continu | **Encadrant présent** |

### Chaîne de puissance (dans l'ordre)

```
Prise murale (avec terre) → wattmètre de prise → transformateur d'isolement 500 VA → variac 0-250 V
→ bouton coup-de-poing (coupe phase et neutre) → fusible T4A → interrupteur bipolaire → CTN 10 Ω
→ pont KBPC3510 → 470 µF / 450 V (+ 47 kΩ / 5 W soudée sur ses bornes)
→ demi-pont 2 × IRFP460 (+ 0,47 µF MKP au plus près) → primaire → point milieu 2 × 1 µF MKP
```

### Protections

| Protection | Rôle |
|---|---|
| Bouton coup-de-poing à accrochage | Coupe tout le secteur ; à portée de la personne chargée de la sécurité |
| Fusible T4A + CTN | Court-circuit, courant d'appel |
| Résistance de décharge 47 kΩ | Bus < 50 V en ≈ 40 s après coupure |
| Fibre optique + logique « sans lumière = arrêt » | Opérateur isolé ; fibre arrachée = bobine arrêtée |
| Limiteur matériel 74HC123 (200 µs) | Rafale bornée même si l'interrupteur plante |
| Limites logicielles (150 µs, 10 %) + armement à clé + arrêt | Fonctionnement normal borné |
| Zeners 16 V tête-bêche sur les grilles | Protègent les grilles (± 20 V max) |
| Terre HF séparée et courte au bas du secondaire | Le courant HF retourne par un chemin prévu, pas par le réseau ni par les gens |
| Capot isolant sur le bus et les transistors | Aucune pièce à 311 V accessible |

### Tableau des broches de l'ESP32-S3 (interrupteur, prévu, à valider en S0 / E4)

| Broche | Fonction | Remarque |
|---|---|---|
| GPIO 4 | Sortie vers l'émetteur fibre TOSLINK | Niveau haut = lumière = rafale ; 0 au démarrage |
| GPIO 1 (ADC1) | Potentiomètre « T_on max » | 20 à 150 µs |
| GPIO 2 (ADC1) | Potentiomètre « volume » (fraction de T_on) | |
| GPIO 5 | Entrée audio (sortie du comparateur LM393) | Interruption sur front montant |
| GPIO 6 | Interrupteur à clé d'armement | Pull-up interne ; armé = contact fermé |
| GPIO 7 | Bouton d'arrêt, contact **normalement fermé** | Fil coupé = arrêt |
| GPIO 8 / GPIO 9 | I²C (SDA / SCL) de l'écran OLED | Option |
| GPIO 10 | Bouton « mode / morceau suivant » | |
| GPIO 15 | LED « armé » | |
| GPIO 19 / GPIO 20 | USB natif (MIDI) | Réservées |

### Carte de commande côté bobine (logique câblée, pas de programme)

| Signal | De → vers |
|---|---|
| Interrupteur | Récepteur TOSLINK → entrée du 74HC123 (monostable, coupe à 200 µs) |
| Rétroaction | TC (50 spires, 100 Ω, 2 × 1N5819) → 74HC14 (mise en forme) |
| Commande | 74HC08 : (interrupteur limité) ET (rétroaction) → entrées du UCC27425 |
| Grilles | UCC27425 (sorties A inverseuse, B non inverseuse) → 1 µF film → primaire du TCG ; secondaires du TCG en opposition → 5,6 Ω → grilles des IRFP460 (10 kΩ + 2 zeners 16 V entre grille et source) |

Schéma électrique complet à dessiner (KiCad) dans `plans/` : **À compléter**.

## 9. Fabrication et mécanique

Procédure complète et réglages : [`docs/fabrication.md`](docs/fabrication.md). Ordre des étapes :

1. **F1 Secondaire** : tube PVC Ø 75 mm séché, ≈ 1 070 spires jointives de fil 0,25 mm à la bobineuse,
   comptées, puis 2 à 4 couches de vernis ; bouchons PETG.
2. **F2 Topload** : tore de gaine alu Ø 50 mm, diamètre 150 mm, recouvert de ruban alu lisse, pointe de
   sortie d'arc.
3. **F3 Slayer exciter** (démonstration de l'étape 1).
4. **F4 Interrupteur** : ESP32-S3, fibre, entrée audio, boîtier PETG sur batterie.
5. **F5 Carte de commande** : logique, UCC27425, TCG trifilaire, TC de rétroaction.
6. **F6 Puissance et assemblage** : IRFP460 isolés sur radiateur, demi-pont compact, primaire 8 spires à
   prises, carte de commande à ≥ 30 cm du secondaire, terre HF.
7. **F7 Passage au secteur** (avec encadrant) : redresseur, bus, décharge, fusible, arrêt d'urgence,
   capot isolant ; montée par paliers au variac.
8. **F8 Mise au point musicale** et préparation de la démonstration.

**Règles mécaniques :** aucune pièce métallique près du secondaire (visserie nylon) ; pièces imprimées en
**PETG** ; socle en contreplaqué de 15 mm ; topload sans pointe ni bavure (sauf la pointe de sortie
voulue).

Plans (socle, bouchons, boîtier, gabarit du primaire) à mettre dans `plans/` : **À compléter**.
Photos de chaque étape dans `docs/photos/` : **À compléter**.

## 10. Programme

Le programme de l'interrupteur est **écrit** (25/12/2026) dans [`firmware/interrupteur_musical/`](firmware/interrupteur_musical/). Compilation ESP32-S3 (carte 4.0.0) réussie le 26/12/2026 : vraie utilisation 353 681 octets (26 %), essai sur table 341 529 (26 %), MIDI USB 430 301 (32 %) ; tests de la logique réussis.
Il n'a **jamais tourné sur une vraie carte**. La carte côté bobine reste en logique câblée : aucun programme, donc aucun plantage possible.

| Fichier | Contenu |
|---|---|
| `limites.h` | Limites de sécurité et armement (logique pure, testée). **Ne pas les augmenter sans l'accord d'un encadrant** |
| `musique.h` | Notes, deux voix, morceaux du domaine public (logique pure, testée) |
| `interrupteur_musical.ino` | Sortie fibre, modes, boutons, clavier |
| `logiciel/resonance.py` | f₀, largeur à −3 dB et Q : circuit simulé (S0) ou mesures de l'essai E2 |

### Quatre barrières sur chaque rafale

1. `limiterTon()` : T_on ≤ 150 µs, et ≤ 10 % pour l'ensemble des voix.
2. `permettre()` : un « réservoir de temps » garantit ≤ 10 % en moyenne et au moins 2 × T_on de silence, **quelle que soit la source**, même en cas
   d'erreur de calcul. `emettreRafale()`, seule fonction qui allume la fibre, y passe toujours.
3. La durée est faite par le périphérique RMT : si le programme se bloque pendant une rafale, la lumière s'éteint à l'heure.
4. Côté bobine, le limiteur matériel 74HC123 (200 µs), indépendant de l'ESP32.

### Armement

- Il faut tourner la clé de « arrêt » à « marche ». **Allumer la carte avec la clé déjà tournée n'arme pas.**
- Bouton d'arrêt ou fil coupé : arrêt en ≈ 2 ms, et relâcher le bouton ne suffit pas pour repartir.
- Arrêt automatique après **3 minutes**, pour laisser refroidir (essai E9).

### Utilisation

| Mode | Comment |
|---|---|
| Mélodie | Bouton mode, appui court : morceau suivant (gamme Do4-Do5 pour E10, Frère Jacques, Hymne à la joie) |
| Audio | Une rafale par front du comparateur LM393, au plus 1 050 par seconde. Marche bien avec **une seule note à la fois** (voix, flûte) |
| Test | Moniteur série : `f 100`, `f 300`, `f 600` |
| MIDI (option) | `MIDI_USB true`, menu Outils > USB Mode > « USB-OTG (TinyUSB) ». Silence après 2 s sans message |

Bouton mode tenu 1 s : mode suivant. Moniteur série : `m 1` à `m 3` morceau, `i` infos (rapport cyclique mesuré), `s` silence.

**Essai S0, sans rien d'autre que la carte :** laisser `ESSAI_SUR_TABLE true`. La sortie va sur la LED (GPIO 15), **la fibre reste éteinte**. Taper `k`
(clé), `m 2`, `t 500` (la limite de 150 µs doit tenir), `f 1047`, `x` (bouton d'arrêt). Pour la vraie utilisation : `ESSAI_SUR_TABLE false`.

Carte « ESP32S3 Dev Module », aucune bibliothèque à installer. **Téléverser bobine éteinte et débranchée.**

### Limites connues

- Un message MIDI tenu plus de 2 s sans autre message s'arrête : c'est voulu (câble débranché = silence).
- L'écran OLED (option) n'est pas programmé : les infos sont au Moniteur série.
- Avec deux voix, les rafales qui se chevauchent sont décalées de quelques centaines de µs : l'accord sonne un peu moins pur.

### Tests

`tests/test_interrupteur.cpp`, exécutés **par le compilateur** (`static_assert`) : une demande de 500 µs toutes les 50 µs pendant 2 s ne dépasse jamais
les limites ; les 13 notes de Do4 à Do5 sont justes à moins de 1 % (exigence : 2 %) ; deux voix ensemble restent sous 10 %. `tests/test_resonance.py`
retrouve f₀ ≈ 309 kHz et Q ≈ 184 pour le circuit de `docs/calculs.md`. **Les relancer après toute modification.**

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple et du plus sûr au plus complet. Chaque étape est finie quand son essai passe.

| N° | Étape | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Calculs, simulation LC, protocole écrit | **S0** (partie LC) : f₀ simulée = 310 kHz ± 5 % | 1 semaine | — |
| 1 | Bobiner et vernir le secondaire, faire le topload | **E1** : R et L à ± 10 % ; **E2** : f₀ et Q mesurés à basse puissance | 2 semaines | 0, matériel reçu, labo (LCR, GBF) |
| 2 | Slayer exciter (9-12 V) | **E3** : néon allumé, f ≈ 1,6 MHz | 1 semaine | 0 (en parallèle de 1) |
| 3 | Programme de l'interrupteur, simulé puis monté | **S0** (programme) puis **E4** : limites et arrêts vérifiés à l'oscilloscope | 2 semaines | 0 |
| 4 | Carte de commande + TCG, sans puissance | **E5** : grilles ± 12 V en opposition, limiteur à 200 µs | 1-2 semaines | 3 |
| 5 | SSTC à 24 puis 48 V, **avec encadrant** | **E6** : verrouillage sur f₀ ± 5 %, néon à distance, radiateur < 50 °C | 2 semaines | 1, 4, présence d'un encadrant |
| 6 | Passage au secteur, **avec encadrant** | **E7** : 220 V au variac sans casse, I primaire ≤ 25 A | 1-2 séances | 5, accord et présence des encadrants, salle validée |
| 7 | Mesures : arcs et puissance | **E8** (≥ 10 cm) et **E9** (puissance, température) | 2 séances | 6 |
| 8 | Musique | **E10** : notes à ± 2 %, mélodie reconnue | 1-2 séances | 7 |
| 9 | Démonstration publique | **E11** : répétition complète sûre | 1 séance | 8 |

Durée totale estimée : ≈ 3 à 4 mois à raison d'une à deux séances par semaine. **Jalons et dates :
À compléter** (selon les dates de présentation).

## 12. Essais

Fiches détaillées : [`docs/essais.md`](docs/essais.md). **Aucun essai réalisé** (décembre 2026).

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| S0 | Simulation LC + programme | LTspice / Falstad ; Wokwi | f₀ ≈ 310 kHz ; scénarios de sécurité conformes | À faire |
| E1 | Secondaire au repos | Multimètre, pont LCR | R ≈ 89 Ω, L ≈ 19 mH (± 10 %) | À faire |
| E2 | **f₀ et Q à basse puissance** | GBF à la base, sonde posée à distance | f₀ 250-350 kHz, Q > 80 | À faire |
| E3 | Slayer exciter | 9-12 V, néon, oscilloscope | Néon à ≥ 3 cm, f ≈ 1,6 MHz | À faire |
| E4 | Interrupteur sur table | Oscilloscope sur sortie et récepteur | T_on ≤ 150 µs, D ≤ 10 %, fibre coupée = 0 | À faire |
| E5 | Commande + TCG sans puissance | Oscilloscope sur les grilles | ± 12 V en opposition, limiteur 200 µs | À faire |
| E6 | SSTC 24-48 V (encadrant) | Alimentation de labo limitée | Fonctionnement = f₀ ± 5 % | À faire |
| E7 | Montée au secteur (encadrant) | Paliers au variac | Pas de casse, I ≤ 25 A | À faire |
| E8 | **Longueur des arcs** (encadrant) | Cible à la terre sur rail, vidéo | ≥ 10 cm | À faire |
| E9 | **Puissance absorbée** (encadrant) | Wattmètre de prise, thermomètre IR | 30-120 W à D = 5-10 %, radiateur < 60 °C | À faire |
| E10 | Modulation musicale (encadrant) | Gamme + analyse de spectre | Notes ± 2 % | À faire |
| E11 | Répétition de la démonstration (encadrant) | Liste de contrôle complète | Démonstration sûre ≤ 10 min | À faire |

## 13. Sécurité

### Encadrement (exigence du dossier de présentation)

- **Tout essai qui fait fonctionner la SSTC (E6 en 24-48 V, puis E7 à E11 sur le secteur) se fait en
  présence d'un encadrant**, dans la zone balisée de 3 m : Dr Fathi Farah Fadoul, Mme Hamda Abdi
  Atteyeh, ou une personne qu'ils désignent. Même alimentée en 48 V, la bobine produit plusieurs
  kilovolts en haute fréquence au sommet (tension × Q) : c'est déjà de la haute tension au sens du
  dossier. Sans encadrant : on s'arrête aux essais sans haute tension (S0, E1, E2, E4, E5) et au slayer
  exciter (E3, 9-12 V, quelques kV à très faible énergie, néon tenu par une perche).
- La salle d'essai et la liaison à la terre doivent être **validées par les encadrants** : À compléter.
- Au moins **deux personnes** à chaque essai : un opérateur (interrupteur) et une personne responsable de
  l'arrêt d'urgence, qui ne fait rien d'autre.

### Risques et protections

| Risque | Gravité | Protection prévue |
|---|---|---|
| **Choc électrique par le bus 311 V** (condensateur 23 J) | **Mortel** | Capot isolant ; décharge 47 kΩ ; attendre 2 min et **mesurer < 30 V** avant de toucher ; transformateur d'isolement ; une main dans la poche pendant toute mesure ; jamais seul |
| Contact avec le secteur 220 V | Mortel | Câblage secteur sous capot, fiche avec terre, arrêt d'urgence bipolaire, fusible |
| **Arcs HF du sommet** (dizaines de kV) | Brûlures profondes (le courant HF brûle sous la peau même si on « ne sent rien ») | Zone de **3 m** balisée ; personne n'approche la bobine en marche ; néons tenus par une **perche isolante** ; jamais toucher un arc, même « petit » |
| Charge restante sur le topload | Choc, surprise | Décharge à la perche reliée à la terre avant toute manipulation |
| Incendie (arcs sur papier, bois, tissus) | Grave | Zone dégagée de tout combustible dans un rayon de 1 m ; extincteur CO₂ à portée ; socle sans copeaux |
| Explosion d'un condensateur ou d'un transistor | Projection | Capot, lunettes de protection pour les personnes proches lors de E6 et E7 |
| **Porteurs de stimulateur cardiaque, implants électroniques** | Grave | **Interdits dans la salle** pendant le fonctionnement (à annoncer avant toute démonstration) |
| Perturbation des appareils (téléphones, ordinateurs, instruments) | Moyenne | Appareils à ≥ 3 m ; PC sur batterie ; carte de commande dans une boîte métallique reliée à la terre ; interrupteur sur batterie et fibre |
| Ozone et oxydes d'azote produits par les arcs | Faible à moyenne | Salle ventilée, séances de fonctionnement courtes (quelques minutes) |
| Bruit des arcs | Faible | Séances courtes ; protections auditives disponibles pour les longues séances |
| Mesure à l'oscilloscope sur le bus non isolé | Court-circuit, destruction | Jamais de masse d'oscilloscope sur le bus ; mesures sur le bus uniquement à ≤ 48 V (E6) ; ensuite sondes posées à distance et transformateurs de courant |
| Chaleur (transistors, résistance de décharge) | Brûlure légère | Thermomètre infrarouge ; ne toucher qu'après coupure, décharge et refroidissement |

### Liste de contrôle avant chaque essai de la SSTC (E6 à E11)

- [ ] Encadrant présent (nom noté sur la fiche papier, pas dans ce dépôt)
- [ ] Zone de 3 m balisée, panneaux « Danger haute tension », combustibles retirés, extincteur CO₂ à portée
- [ ] Personne porteuse d'implant électronique dans la salle ? (non)
- [ ] Rôles attribués : opérateur, responsable de l'arrêt d'urgence
- [ ] Bouton coup-de-poing **testé** (il coupe bien) avant la première mise sous tension
- [ ] Variac (ou alimentation de labo) à zéro, interrupteur musical **désarmé** (clé), fibre branchée
- [ ] Terre HF branchée et vérifiée ; capot du bus en place
- [ ] Fusible T4A en place ; câbles sans défaut
- [ ] Après l'essai : variac à zéro, arrêt d'urgence enfoncé, prise débranchée, **2 min**, bus mesuré
  < 30 V, topload déchargé à la perche

## 14. Coût, énergie et impact

### Coût de fabrication

≈ **306 USD ≈ 54 400 FDJ** si le laboratoire prête variac, transformateur d'isolement et appareils de
mesure ; ≈ 542 USD ≈ 96 300 FDJ s'il faut les acheter (estimations, hors port et douane, détail dans
[`docs/materiel.md`](docs/materiel.md)). **Coût réel : À compléter.**

### Coût d'utilisation (estimation)

- Séance d'essai typique : ≈ **0,06 kWh** (bobine ≈ 60 W pendant 30 min cumulées + commande 15 W pendant
  2 h).
- À ≈ 0,28 USD/kWh (prix 2022, Africa Energy Portal) : ≈ **0,017 USD ≈ 3 FDJ par séance**.
- Démonstration de 10 min à 100 W : ≈ 0,017 kWh ≈ 1 FDJ.
- L'électricité est négligeable ; le poste de coût est le matériel (et les transistors détruits pendant la
  mise au point : 2 de rechange prévus).

### Service rendu et impact

- **Pédagogique :** montre la résonance LC, le facteur de qualité, la commutation de puissance et la
  modulation, avec des mesures chiffrées. Démonstration réutilisable chaque année pour le cours et les
  journées portes ouvertes.
- **Compétences pour les autres projets :** le demi-pont, le transformateur de grille et la mesure de
  puissance sont les mêmes briques que dans les onduleurs solaires, les chargeurs et les variateurs (U-04
  climatiseur hybride, U-09 banc photovoltaïque, P-00 robot à hydrogène).
- **À grande échelle à Djibouti :** ce n'est pas un projet qui économise de l'énergie ; son impact est
  d'**attirer des jeunes vers le génie électrique** et de diffuser une culture de la sécurité électrique.

## 15. Entretien et durabilité

| Point | Effet du climat de Djibouti | Mesure prévue |
|---|---|---|
| Secondaire | L'humidité saline abaisse l'isolement entre spires et favorise les arcs le long du tube | Vernis 2-4 couches ; ranger la bobine dans une housse avec sachets dessiccants ; ré-vernir si le vernis est rayé ; refaire E2 après une longue pause (Q doit rester > 80) |
| Topload | Le ruban alu s'oxyde et se décolle à la chaleur | Contrôle visuel avant chaque séance ; recoller, lisser |
| Transistors et radiateur | Chaleur ambiante de 40-45 °C | Ventilateur, pâte thermique renouvelée chaque année ; essais aux heures fraîches en été |
| Poussière | Encrasse le radiateur et le ventilateur ; chemins de fuite sur la carte | Capot, nettoyage à l'air sec avant chaque séance ; vernis de tropicalisation sur la carte de commande |
| Condensateur de bus (électrochimique) | Vieillit plus vite à la chaleur | Modèle 105 °C ; contrôle visuel (gonflement) ; remplacement en cas de doute |
| Pièces imprimées | Le PLA se déformerait | PETG |
| Pièces d'usure | Transistors (casse pendant la mise au point), fusibles, pointe de sortie d'arc (érosion) | 2 IRFP460, 5 fusibles et 1 UCC27425 de rechange |

## 16. Résultats et conclusion

**À compléter après les essais.** Aucun essai n'a encore été fait (décembre 2026).

À remplir ensuite :

- Ce qui marche, ce qui ne marche pas.
- Écart entre estimations et mesures (tableau de `docs/calculs.md` § 9) : f₀, Q, courant primaire, arcs,
  puissance, températures.
- Réponse à la question du dossier : les arcs suivent-ils la musique, et avec quelle fidélité (E10) ?

**Améliorations possibles (suite du projet) :** passage en **DRSSTC** (primaire accordé, détection de
surintensité) pour des arcs plus longs ; mesure de la tension au sommet par une méthode indirecte ;
interrupteur polyphonique plus riche ; enregistrement automatique de la puissance pendant un morceau.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 19/12/2026 | Dossier de conception créé : rapport (18 rubriques), calculs, nomenclature, fabrication, fiches d'essais. Aucun achat, aucune fabrication, aucun essai, aucun programme. |
| 19/12/2026 | Relecture du dossier : calculs refaits (aucune erreur sur f₀, Q, primaire, bus, TCG, énergie) ; corrigés : longueur de fil par bobine de 250 g (≈ 560 m), puissances estimées de E9 (bobine seule, hors pertes à vide), encadrant présent dès E6 (SSTC 24-48 V : plusieurs kV au sommet). Toujours aucun achat, aucun essai, aucun programme. |
| 25/12/2026 | Programme de l'interrupteur musical et outil de résonance écrits, avec leurs tests. Compilation ESP32-S3 (carte 4.0.0) réussie le 26/12/2026 : vraie utilisation 353 681 octets (26 %), essai sur table 341 529 (26 %), MIDI USB 430 301 (32 %) ; tests de la logique réussis. Aucun essai, aucun matériel. |
| À compléter | |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt (par le
coordinateur).

## 18. Références et licences

**Formules et théorie**

- H. A. Wheeler, « Simple Inductance Formulas for Radio Coils », *Proceedings of the IRE*, 1928
  (inductance d'une bobine à une couche).
- R. G. Medhurst, « H.F. Resistance and Self-Capacitance of Single-Layer Solenoids », *Wireless
  Engineer*, 1947 (capacité propre).
- Formule empirique de la capacité d'un tore et formule de Freau (longueur d'arc) : documentation
  publique de la communauté des constructeurs de bobines Tesla (valeurs indicatives, à confirmer par
  la mesure).
- Cours de circuits électriques de la promotion : résonance LC, facteur de qualité.

**Fiches techniques**

- Vishay, IRFP460 (MOSFET 500 V, 20 A).
- Texas Instruments, UCC27425 (double driver de grille 4 A).
- Fiches des circuits 74HC14, 74HC08, 74HC123 (Nexperia / Texas Instruments).
- Ferroxcube / TDK : tores ferrite (TX25/15/10, matériaux 3E25 / N30).
- Espressif, ESP32-S3 (fiche technique et documentation du cœur Arduino-ESP32).
- Modules optiques TOSLINK (Everlight PLT133 / PLR135 ou équivalents).

**Projets et pages consultés (pour les ordres de grandeur, aucun schéma repris tel quel)**

- Pages SSTC de Steve Ward, Kaizer Power Electronics, Loneoceans Laboratories (documentation publique ;
  vérifier la licence avant de reprendre un schéma ou un code).
- Kits éducatifs de bobines musicales (documentation publique, comparaison seulement).

**Contexte Djibouti**

- Africa Energy Portal : prix de l'électricité à Djibouti (≈ 28 cents de dollar le kWh, 2022).
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027 (fiche E-04).

**Licence du dossier :** celle du dépôt de la promotion (à préciser par le coordinateur).
