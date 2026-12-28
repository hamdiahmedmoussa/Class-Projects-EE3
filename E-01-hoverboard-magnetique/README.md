# E-01 · Le hoverboard magnétique

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py e01`.*

Rapport de projet. Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (projets d'exploration scientifique).

> **Question posée :** peut-on faire léviter un objet par le seul effet de l'induction ?

Tous les chiffres de ce rapport sont des **estimations** tant qu'un essai ne les a pas confirmés.
Les rubriques qui dépendent d'informations de l'équipe portent la mention **« À compléter »**.

> **Important :** ce projet fait tourner des aimants néodyme à plusieurs milliers de tours par minute,
> avec des batteries LiPo et des courants de 10 à 30 A. **Aucun essai en rotation sans carter de
> protection et sans la présence d'un encadrant** (rubrique 13).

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
| Code | **E-01** |
| Titre | Le hoverboard magnétique |
| Catégorie | II : projets d'exploration scientifique |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | **Bonne** : réalisable avec des moteurs et contrôleurs de drone ; l'essai commence par un seul rotor sur un banc fixe |
| Points de vigilance (dossier) | **Fixation des aimants**, **carter de protection**, **sécurité de la batterie** |
| Date de début | À compléter |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 740 USD ≈ 131 100 FDJ ; ≈ 850 USD ≈ 151 000 FDJ avec 15 % d'imprévus, **frais de port et de douane non compris** ; + ≈ 150 USD si la plaque de l'arène est en cuivre (rubrique 7) |
| Budget réel | À compléter (factures) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Conception, calculs, protocole de mesure | **En cours** (ce dossier) |
| 1 | Démonstrations de Lenz sans moteur ; banc moteur sans aimants | À faire |
| 2 | **Un seul rotor sur banc fixe** : courbe portance / vitesse avec une balance, puissance | À faire |
| 3 | Planche à 2 rotors contrarotatifs, **guidée** verticalement | À faire |
| 4 | Planche libre dans l'arène, stabilité en lacet, télécommande « homme mort » | À faire |
| 5 | Déplacement par inclinaison des rotors | À faire (bonus) |

## 2. Problème et contexte

### Ce que le projet cherche à montrer

Les lois de **Faraday** (un champ magnétique qui varie crée une tension, donc des courants dans un
conducteur) et de **Lenz** (ces courants s'opposent à la cause qui les a créés) sont au programme,
mais on les voit rarement agir avec une force qu'on peut **sentir et peser**. Ce projet en fait une
démonstration mesurée : une planche qui flotte au-dessus d'une plaque de cuivre ou d'aluminium, alors
qu'aucun de ces deux métaux n'est attiré par un aimant.

Pour qui : les étudiants (cours d'électromagnétisme et de machines électriques), les journées portes
ouvertes de l'université, et les élèves du secondaire qui découvrent l'électricité.

### Pourquoi à Djibouti

- C'est un projet **pédagogique** : il ne résout pas un problème du pays, il rend visible une loi
  physique (catégorie II du dossier).
- Il forme à des techniques utiles ailleurs dans le pays : moteurs brushless et contrôleurs (drones,
  ventilateurs, pompes solaires), courants de Foucault (freins de poids lourds, chauffage par induction,
  détection des métaux), mesure de puissance, sécurité des batteries lithium.
- Le climat compte dans la conception : chaleur (pièces en **PETG**, pas en PLA ; aimants néodyme qui
  perdent leur force au-delà de ≈ 80 °C ; LiPo à ne pas charger au soleil), poussière (moteurs à
  roulements, à nettoyer) et air salin (aimants revêtus nickel, visserie inox, cuivre qui s'oxyde).
- L'électricité est chère (≈ 28 cents de dollar le kWh en 2022, source Africa Energy Portal), mais la
  consommation du projet reste très faible (rubrique 14).

### Ce qui existe déjà

| Existant | Principe | Ce qu'on en retient |
|---|---|---|
| **Hendo Hoverboard** (Arx Pax, Kickstarter 2014) | Rotors d'aimants tournant au-dessus d'une surface en cuivre, même principe que ce projet | Preuve que le principe marche ; leur version porte une personne, la nôtre vise ≈ 1 kg |
| Trains maglev à induction (Japon, SCMaglev) et **Inductrack** (Post et Ryutov, LLNL) | Aimants en mouvement au-dessus de conducteurs : la portance apparaît avec la vitesse | Même physique, mais c'est le train qui bouge, pas un rotor |
| Expériences de lycée : aimant qui tombe lentement dans un tube de cuivre, anneau de Thomson | Courants de Foucault et loi de Lenz | Bonne première étape (essai E0) |
| Vidéos d'amateurs : disque d'aimants sur une perceuse au-dessus d'une plaque d'aluminium | Rotor seul | Pas de mesures publiées sérieuses ; notre apport est la **courbe mesurée** |

**Apport du projet :** un banc de mesure simple (balance, tachymètre, wattmètre) qui trace la portance
et la puissance en fonction de la vitesse, comparées à une formule connue (modèle de Reitz, rubrique 4),
puis une planche qui lévite réellement.

## 3. Objectif et cahier des charges

**Objectif :** faire léviter de façon stable, sans contact, une planche d'environ 1 kg à quelques
millimètres au-dessus d'une plaque conductrice, grâce à deux rotors d'aimants contrarotatifs, et tracer
la courbe de portance en fonction de la vitesse.

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X1 | Portance d'un rotor seul sur banc | ≥ 6 N à 3 mm de hauteur ; objectif ≥ 9 N (marge 1,5) | E3 |
| X2 | Courbe portance / vitesse | ≥ 6 vitesses de 1 000 à 6 000 tr/min, à 3 hauteurs | E3 |
| X3 | Hauteur de lévitation de la planche | ≥ 3 mm (« quelques millimètres ») | E6, E7 |
| X4 | Masse de la planche complète | ≤ 1,2 kg (estimation actuelle ≈ 1,1 kg) | Pesée |
| X5 | Stabilité | Pas de contact avec la plaque pendant 30 s ; rotation propre (lacet) < 30°/s | E6, E7 |
| X6 | Puissance consommée | Mesurée à chaque point de la courbe (estimation pour la planche : ≈ 240 W sur l'arène en aluminium, ≈ 150 W sur du cuivre) | E3, E5, E7 |
| X7 | Autonomie de la planche | Mesurée ; estimation avec une LiPo 3S 2 200 mAh : ≈ 5 min sur aluminium, ≈ 8 min sur cuivre | E7 |
| X8 | Vitesse de rotation | **≤ 6 000 tr/min** en service (limite logicielle) ; rotor éprouvé à la vitesse maximale à vide | E1, E2 |
| X9 | Températures | Plaque < 60 °C, aimants < 60 °C, moteurs < 80 °C | E4 |
| X10 | Sécurité | Coupure en < 0,5 s par bouton, par perte de liaison et par le coupe-batterie | E1, E7 |
| X11 | Déplacement (bonus) | Poussée mesurable en inclinant les rotors | E8 |

**Contraintes :**

- Budget : à compléter (le dossier indique une marge suffisante pour au moins onze projets).
- Taille : planche ≈ 300 × 140 mm ; plaque de l'arène ≈ 500 × 500 mm (aluminium), plaques de banc 250 × 250 mm.
- Climat : chaleur (PETG, aimants ≤ 80 °C, LiPo), poussière, sel (rubrique 15).
- Sécurité : carter obligatoire, encadrant présent, batterie surveillée (rubrique 13).
- Délai : à compléter.

## 4. Principe de fonctionnement

### En une image

```
        moteur brushless  (tourne à ≈ 5 000 tr/min)
              │
     ┌────────┴────────┐   disque garni d'aimants N S N S N S N S
     │ N │ S │ N │ S │ │   (pôles alternés vers le bas)
     └─────────────────┘
          ↑  ↑  ↑  ↑        force de répulsion (portance)
   ~~~~~~~~~~~~~~~~~~~~~~   courants de Foucault induits
   ══════════════════════   plaque de cuivre ou d'aluminium (non magnétique)
```

### Étape par étape

1. **Faraday :** sous le disque, chaque point de la plaque voit passer N, puis S, puis N… Le champ
   magnétique varie très vite (≈ 330 fois par seconde à 5 000 tr/min avec 8 aimants). Un champ qui
   varie crée une tension dans le métal, donc des courants qui tournent en boucle : les **courants de
   Foucault**.
2. **Lenz :** ces courants créent leur propre champ, orienté pour **s'opposer** à la variation qui les a
   créés. Vu des aimants, la plaque se comporte comme un « miroir magnétique » qui les **repousse**.
   C'est la portance.
3. **Le prix à payer :** les courants chauffent la plaque (effet Joule). Cette énergie vient du moteur,
   qui doit vaincre une **force de traînée** qui freine le rotor.
4. **Il faut de la vitesse :** à basse vitesse, les courants ont le temps de s'affaiblir (résistance du
   métal) et la répulsion est faible ; à grande vitesse, la plaque se rapproche d'un miroir parfait.

### Les formules utiles (modèle de la plaque mince, Reitz 1970)

Pour un aimant qui défile à la vitesse `v` au-dessus d'une plaque d'épaisseur `d` et de conductivité `σ` :

```
vitesse caractéristique     w = 2 / (μ0 · σ · d)
portance                    F_L = F_0 · v² / (v² + w²)
traînée                     F_D = F_0 · v·w / (v² + w²)       →  F_D / F_L = w / v
puissance perdue            P   = F_D · v = F_L · w
```

- `F_0` est la répulsion maximale (plaque parfaite) ; elle dépend des aimants et de la hauteur.
- `μ0 = 4π × 10⁻⁷ H/m` ; cuivre `σ ≈ 5,8 × 10⁷ S/m` ; aluminium pur (1050) `σ ≈ 3,5 × 10⁷ S/m`.
- Cuivre de 3 mm : `w ≈ 9 m/s` ; aluminium 1050 de 3 mm : `w ≈ 15 m/s`.
- **Résultat clé :** dans ce modèle, `P = F_L × w` exactement : la puissance pour porter un poids `F_L`
  est **la même à toutes les vitesses**. Pour porter 12 N sur du cuivre de 3 mm, il faut donc
  ≈ 110 W dissipés dans la plaque (estimation).
- La force diminue vite avec la hauteur : `F_0 ∝ e^(−2·k·g)` avec `k = 2π/λ` (λ = longueur d'une paire
  de pôles, ≈ 63 mm ici) et `g` l'entrefer. Monter de 3 mm divise la force par ≈ 1,8.

Ces formules sont une **approximation** (plaque infinie, aimant ponctuel, épaisseur faible devant la
profondeur de pénétration). Le banc de mesure (E3) dira à quel point elles collent à la réalité.

### Lévitation et théorème d'Earnshaw

Le théorème d'Earnshaw dit qu'avec des aimants permanents **fixes**, on ne peut pas obtenir un équilibre
stable dans les trois directions. Ici le rotor **tourne** et des courants induits circulent dans la plaque :
le système est dissipatif et alimenté par le moteur, donc le théorème ne s'applique pas. La stabilité
**verticale** vient de ce que la portance baisse quand on monte (raideur ≈ 1 200 N/m par rotor, estimation) ;
le **roulis** est tenu par l'écartement des rotors. En revanche, la position **horizontale** et le **lacet**
ne sont pas stabilisés par la physique : butées de l'arène et régulation par gyroscope (détail :
[`docs/calculs.md`](docs/calculs.md), paragraphe 4).

### Pourquoi deux rotors contrarotatifs

La traînée freine chaque rotor ; par réaction, chaque rotor **fait tourner la planche** dans le sens
de sa propre rotation (couple de lacet). Deux rotors identiques tournant **en sens inverse** annulent
ce couple ; un petit écart de vitesse entre les deux permet même de corriger la rotation de la planche.
**Incliner** un rotor rend la traînée dissymétrique : une partie devient une poussée horizontale, qui
fait avancer la planche (principe utilisé par Hendo).

### Schéma bloc

```
 ENTRÉES                       TRAITEMENT                    SORTIES
 Télécommande (ESP-NOW) ──►┐
 Bouton d'arrêt ───────────►│                              ┌──► ESC 1 ──► moteur 1 (horaire)
 Tachymètres (2) ──────────►│   ESP32 de la planche        ├──► ESC 2 ──► moteur 2 (anti-horaire)
 INA226 (tension, courant) ►│   - consigne de vitesse      ├──► servos d'inclinaison (phase 5)
 MPU-6050 (rotation) ──────►│   - limite 6 000 tr/min      ├──► LED / buzzer d'état
 Sondes de température ────►│   - coupures de sécurité     └──► journal CSV (port série / Wi-Fi)
 VL6180X (hauteur) ────────►┘   - correction du lacet
 Balance / HX711 (banc) ───►
```

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Plaque | Cuivre, aluminium pur, alliage d'aluminium, acier | **Aluminium 1050 de 3 mm** (banc et arène), **cuivre de 3 mm** sur le banc pour comparer ; arène en cuivre seulement si E5 le justifie | L'aluminium est ≈ 5 fois moins cher et suffit pour le banc ; le cuivre demande ≈ 40 % de puissance en moins. L'acier est attiré par les aimants : il ne marche pas. Les alliages (5083, 6061) conduisent 1,5 à 2 fois moins bien |
| Disposition des aimants | Pôles alternés (8 aimants), Halbach (16 aimants), alternés + fer arrière | **8 aimants alternés**, fer arrière à tester, Halbach en amélioration | Le plus simple à monter ; le Halbach renforce le champ vers la plaque mais l'assemblage est dangereux (aimants qui se repoussent violemment) |
| Aimants | Blocs N42 20 × 10 × 5 mm, disques, ferrite | **Blocs N42 20 × 10 × 5 mm nickelés** | Bon champ pour leur masse (7,5 g) ; la ferrite est ≈ 3 fois plus faible ; le nickel protège de l'air salin |
| Corps du rotor | PETG seul, aluminium usiné, PETG + frette aluminium | **PETG 100 % de remplissage + frette en aluminium + couvercle** | Le PETG seul a une marge trop faible à la vitesse maximale (rubrique 6) ; l'aluminium usiné demande un tour, disponibilité à confirmer |
| Moteur | Moteur de drone 2212 ≈ 920 KV, moteur 2814 / 3508 ≈ 700 KV, moteur à balais | **Brushless 2814 ou 3508, 600 à 800 KV** | Couple nécessaire ≈ 0,15 N·m à 5 000 tr/min : le 2212 serait à sa limite ; le moteur à balais s'use et fait des étincelles |
| Contrôleur (ESC) | BLHeli_S 30 A, BLHeli_32 / AM32 40 A | **40 A, BLHeli_32 ou AM32 si possible** | Marge de courant ; frein moteur réglable (à couper) |
| Batterie | LiPo 3S, LiPo 4S, alimentation secteur | **Alimentation 12 V / 30 A sur le banc, LiPo 3S 2 200 mAh sur la planche** | Le 4S ferait tourner trop vite à vide ; le secteur évite les risques LiPo pendant les longues mesures |
| Microcontrôleur | Arduino Uno, ESP32 | **ESP32** | Deux PWM, I²C, interruptions pour les tachymètres, ESP-NOW pour la télécommande, comme les autres projets du dépôt |
| Mesure de la portance | Balance de cuisine, capteur de force + HX711 | **Balance** (demandé par le dossier), **HX711** pour l'enregistrement automatique | La balance est simple et fiable ; le HX711 permet de tracer la courbe en continu |
| Mesure de la vitesse | Tachymètre laser, capteur infrarouge, télémétrie de l'ESC | **Capteur infrarouge TCRT5000** + tachymètre laser pour vérifier | Lecture par l'ESP32 ; contrôle croisé |
| Mesure de la puissance | INA219, INA226 + shunt externe, wattmètre RC | **INA226 + shunt 50 A / 75 mV**, wattmètre RC pour vérifier | Le module INA219 courant est limité à ≈ 3,2 A |
| Mesure de la hauteur | Cales et pied à coulisse, VL53L0X, VL6180X | **Cales sur le banc, VL6180X sur la planche** | Le VL6180X mesure de 0 à 100 mm au millimètre près (précision réelle à vérifier, viser une pastille mate) |
| Démarrage | Rotor posé sur la plaque, plaque abaissée | **Plaque sur un élévateur de laboratoire** : le rotor démarre loin de la plaque, puis on remonte la plaque | Au contact, la traînée au démarrage serait énorme (plusieurs dizaines de newtons) ; voir rubrique 6 |
| Nombre de rotors | 2, 4 | **2** (dossier), 4 en amélioration | Deux disques assez larges donnent une stabilité en roulis si le centre de gravité est bas (calcul dans `docs/calculs.md`) |

**Écarté (pour ne pas reposer la question) :**

- **Plaque en acier ou en tôle galvanisée** : ferromagnétique, les aimants s'y collent.
- **Supraconducteurs** : demandent de l'azote liquide, hors budget et hors sujet (le dossier parle d'induction).
- **Électroaimants alimentés en courant alternatif** (lévitation par induction fixe) : possible, mais
  ce n'est pas la solution promise, et la puissance est bien plus élevée.
- **Aimants seulement collés** : la force centrifuge atteint plusieurs centaines de newtons par aimant à la
  vitesse maximale ; la colle seule ne tient pas (rubrique 6).
- **Moteurs de plus de 1 000 KV** : vitesse à vide trop élevée pour le rotor.

## 6. Dimensionnement et calculs

Détail des hypothèses et des formules : [`docs/calculs.md`](docs/calculs.md). **Toutes les valeurs
sont des estimations**, à remplacer par les mesures des essais.

### Rotor

| Grandeur | Valeur estimée |
|---|---|
| Disque | Ø 100 mm (Ø 106 mm avec la frette), 8 aimants au rayon moyen 40 mm |
| Longueur d'onde magnétique λ | ≈ 63 mm (4 paires de pôles sur 251 mm) |
| Fréquence vue par la plaque | ≈ 333 Hz à 5 000 tr/min |
| Profondeur de pénétration à 333 Hz | cuivre ≈ 3,6 mm ; aluminium ≈ 4,7 mm (la plaque de 3 mm est bien utilisée) |
| Vitesse des aimants | ≈ 21 m/s à 5 000 tr/min ; ≈ 25 m/s à 6 000 tr/min |
| Masse d'un rotor complet | ≈ 185 g (disque PETG ≈ 70 g, aimants 60 g, frette ≈ 22 g, couvercle ≈ 32 g) |

### Portance attendue (part de la portance maximale F_0, modèle de Reitz)

| Vitesse (tr/min) | 1 000 | 2 000 | 3 000 | 4 000 | 5 000 | 6 000 |
|---|---|---|---|---|---|---|
| v des aimants (m/s) | 4,2 | 8,4 | 12,6 | 16,8 | 20,9 | 25,1 |
| Cuivre 3 mm (w ≈ 9,2 m/s) | 17 % | 46 % | 66 % | 77 % | 84 % | 88 % |
| Aluminium 3 mm (w ≈ 15,2 m/s) | 7 % | 23 % | 41 % | 55 % | 66 % | 73 % |

`F_0` à 3 mm de hauteur est estimé entre ≈ 15 et 30 N par rotor (un calcul idéal donne ≈ 45 N, mais
les bords de l'anneau d'aimants réduisent fortement la force). Il faut ≥ 6 N par rotor : la marge
semble confortable, **l'essai E3 le confirmera ou non**.

### Masse portée et hauteur d'équilibre (estimations)

Masse portée = portance ÷ g. Avec 10 à 20 N par rotor (aluminium, 5 000 tr/min, 3 mm), deux rotors portent
≈ 2,0 à 4,0 kg (cuivre : ≈ 2,6 à 5,1 kg), donc une charge utile de ≈ 0,9 à 2,9 kg en plus de la planche. La planche
de ≈ 1,15 kg n'a besoin que de ≈ 5,6 N par rotor : elle flotte donc **plus haut que 3 mm** (≈ 6 à 9 mm sur
aluminium). Chaque kilogramme de plus coûte ≈ 150 W dans la plaque d'aluminium (≈ 90 W sur cuivre). Tableau
complet : [`docs/calculs.md`](docs/calculs.md), paragraphe 4. À confirmer en E3 et E6.

### Bilan de masse et de puissance de la planche

| Poste | Estimation |
|---|---|
| Masse totale | ≈ 1,1 kg (2 rotors 370 g, 2 moteurs 200 g, batterie 185 g, ESC 70 g, châssis 150 g, protections 80 g, électronique 40 g, câbles 50 g) |
| Poids à porter | ≈ 11 à 12 N, soit ≈ 6 N par rotor |
| Puissance perdue dans la plaque (`P = F_L · w`) | cuivre ≈ 103 W ; aluminium ≈ 170 W |
| Puissance électrique (moteurs + ESC ≈ 75 %, + 10 W) | cuivre ≈ 150 W ; aluminium ≈ 240 W |
| Courant batterie 3S (11,1 V) | cuivre ≈ 13 A ; aluminium ≈ 21 A |
| Autonomie (2 200 mAh, 80 % utilisés) | cuivre ≈ 8 min ; aluminium ≈ 5 min |
| Couple par rotor à 5 000 tr/min | ≈ 0,1 à 0,15 N·m |

### Marges de sécurité mécaniques

| Grandeur | À 6 000 tr/min (service) | À ≈ 8 800 tr/min (vitesse maximale à vide, batterie pleine) |
|---|---|---|
| Force centrifuge sur un aimant de 7,5 g à r = 40 mm | ≈ 120 N (12 kg) | ≈ 255 N (26 kg) |
| Contrainte dans une frette aluminium 3 × 8 mm | ≈ 9 MPa | ≈ 20 MPa (marge > 10 avec du 6061) |
| Même frette en PETG | ≈ 8 MPa | ≈ 16 MPa (marge ≈ 1,5 seulement, et moins à chaud) |
| Énergie d'un aimant éjecté | ≈ 2,4 J | ≈ 5 J |

D'où les décisions : **frette en aluminium obligatoire**, **essai de survitesse E2** à la vitesse maximale
à vide, dans le carter, avant tout autre essai, et **limite logicielle à 6 000 tr/min**.

## 7. Matériel (nomenclature)

Nomenclature complète (caractéristiques, prix estimés, matériel à éviter) :
[`docs/materiel.md`](docs/materiel.md). Résumé :

| Poste | Contenu principal | Prix estimé | Statut |
|---|---|---|---|
| Électronique | 2 ESP32, INA226 + shunt 50 A, VL6180X, MPU-6050, 2 TCRT5000, 3 DS18B20, HX711 + capteur 5 kg, régulateurs 5 V | ≈ 56 USD | À commander |
| Propulsion | 3 moteurs brushless 2814/3508 ≈ 700 KV, 3 ESC 40 A | ≈ 135 USD | À commander |
| Aimants | 24 aimants N42 20 × 10 × 5 mm nickelés | ≈ 30 USD | À commander |
| Plaques | Aluminium 1050 3 mm 1 000 × 500 (arène 500 × 500 + plaque de banc 250 × 250) ; cuivre 3 mm 250 × 250 (banc) | ≈ 90 USD | À commander |
| Énergie | 2 LiPo 3S 2 200 mAh, chargeur équilibreur, sac ignifugé, alimentation 12 V / 30 A, coupe-batterie, fusible, XT60 | ≈ 167 USD | À commander |
| Mécanique | PETG, tube aluminium pour frettes, polycarbonate du carter, profilés, élévateur de laboratoire, visserie inox, époxy | ≈ 175 USD | À commander |
| Mesure et sécurité | Balance, tachymètre laser, wattmètre RC, thermomètre infrarouge, lunettes, seau de sable | ≈ 77 USD | À commander |
| Phase 5 | 2 servos MG90S | ≈ 8 USD | À commander |
| **Total** | | **≈ 740 USD ≈ 131 100 FDJ** | |
| **Total avec 15 % d'imprévus** | | **≈ 850 USD ≈ 151 000 FDJ** | |
| Option : plaque d'arène en cuivre 3 mm 500 × 400 (≈ 5,4 kg) | | ≈ 150 USD ≈ 26 700 FDJ | Après E5, si le budget le permet |

- Prix = **estimations** de vente en ligne, **hors frais de port et de douane** (à compléter). Le cuivre
  de l'arène (≈ 150 USD) n'est acheté que si l'essai E5 montre un vrai gain.
- Où acheter à Djibouti : **à compléter** (aucun fournisseur local vérifié). Les tôles de cuivre et
  d'aluminium sont peut-être disponibles chez un ferrailleur ou un atelier de chaudronnerie : à vérifier.
- Outillage : imprimante 3D (PETG), fer à souder ≥ 60 W (câbles 12 AWG), multimètre, scie à métaux ou
  tronçonneuse pour le tube de frette, perceuse, pied à coulisse, cales d'épaisseur. **Disponibilité au
  fablab : à compléter.**
- Budget réel : à compléter.

## 8. Alimentation et câblage

### Sources d'énergie

| Montage | Source | Tension | Courant |
|---|---|---|---|
| Banc (phases 1-2) | Alimentation à découpage 12 V / 30 A (360 W) | 12 V | ≤ 25 A |
| Planche (phases 3-5) | LiPo 3S 2 200 mAh ≥ 30C | 11,1 V nominal (12,6 V plein, 9,9 V vide) | ≈ 13 à 25 A |
| ESP32 et capteurs | Régulateur 5 V (MP1584 ou équivalent) depuis la source principale, ou USB du PC sur le banc | 5 V → 3,3 V | < 0,3 A |

### Chaîne de puissance (dans l'ordre)

```
 Source ─► coupe-batterie (100 A) ─► fusible 40 A ─► shunt 50 A/75 mV (INA226) ─┬─► ESC 1 ─► moteur 1
                                                                              ├─► ESC 2 ─► moteur 2
                                                                              └─► régulateur 5 V ─► ESP32
 Masse commune : − source, GND des ESC, GND du régulateur, GND de l'ESP32.
```

### Protections

- **Fusible 40 A** (type lame ATC/MIDI) au plus près du + de la batterie.
- **Coupe-batterie** à manette sur le banc ; **cavalier XT60 amovible** (« clé d'armement ») sur la planche.
- **Condensateur** 1 000 µF / 25 V low ESR à l'entrée de chaque ESC si les fils dépassent 15 cm.
- Câbles silicone **12 AWG** pour la puissance, **14 AWG** vers chaque ESC.
- Frein moteur des ESC **désactivé** (sinon l'énergie du rotor revient vers l'alimentation et peut la
  faire disjoncter ou l'abîmer).
- Shunt placé côté **−** ou côté **+** selon le montage choisi pour l'INA226 (mode « high side » possible
  jusqu'à 36 V) : vérifier le schéma du module avant de câbler.

### Tableau des broches de l'ESP32 (prévu, à valider en E1)

| Fonction | Broche ESP32 | Remarque |
|---|---|---|
| Signal ESC 1 (moteur horaire) | GPIO 25 | PWM 50 Hz, 1 000 à 2 000 µs (LEDC) |
| Signal ESC 2 (moteur anti-horaire) | GPIO 26 | idem |
| SDA (INA226, VL6180X, MPU-6050) | GPIO 21 | bus I²C 3,3 V |
| SCL | GPIO 22 | |
| Tachymètre rotor 1 (TCRT5000, sortie numérique) | GPIO 34 | entrée seulement, interruption |
| Tachymètre rotor 2 | GPIO 35 | entrée seulement, interruption |
| Sondes DS18B20 (bus 1-Wire) | GPIO 4 | résistance de rappel 4,7 kΩ vers 3,3 V |
| HX711 DT / SCK (banc) | GPIO 16 / GPIO 17 | |
| Bouton d'arrêt (contact NF vers GND) | GPIO 27 | rappel interne ; fil coupé = arrêt |
| Servos d'inclinaison (phase 5) | GPIO 18 / GPIO 19 | alimentés en 5 V par un régulateur séparé |
| LED d'état / buzzer | GPIO 2 / GPIO 23 | |

Les ESC à « opto » (sans BEC) n'alimentent pas l'ESP32 : ne relier que le **signal** et la **masse**.
Schéma électrique complet : à dessiner dans `plans/` (à compléter).

## 9. Fabrication et mécanique

Procédure détaillée, réglages d'impression et plans : [`docs/fabrication.md`](docs/fabrication.md).

Pièces à fabriquer :

1. **Rotors (×2 + 1 de rechange)** : disque PETG Ø 100 × 7 mm, imprimé à 100 % de remplissage, avec
   8 logements d'aimants ouverts vers le haut et un fond de 0,8 mm ; frette en tube d'aluminium ;
   couvercle aluminium 1,5 mm (ou acier si l'essai du fer arrière est concluant) qui ferme les logements et
   se visse sur le moteur.
2. **Banc de mesure** : cadre rigide (profilés aluminium ou bois dur) qui tient le moteur tête en bas ;
   plaque posée sur la balance, elle-même posée sur l'élévateur de laboratoire ; carter en polycarbonate.
3. **Planche** : châssis PETG ou contreplaqué 5 mm ≈ 300 × 140 mm, deux supports moteur, anneaux de
   protection autour des rotors, batterie **au plus bas** entre les rotors.
4. **Arène** : la plaque entourée d'un carter en polycarbonate de 4 mm (≥ 15 cm de haut), avec des
   butées en bois pour que la planche ne sorte pas de la plaque.

Ordre de montage du rotor (résumé) : imprimer → contrôler les logements → marquer les pôles → coller les
aimants **un par un** en alternant N/S (époxy) → poser la frette à l'époxy → visser le couvercle →
équilibrer → essai de survitesse E2.

> **Statut :** rien n'est fabriqué. Photos de chaque étape dans `docs/photos/`.

## 10. Programme

Les programmes sont **écrits** (25/12/2026). Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : banc 446 999 octets (34 %), planche 1 021 703 (77 %), simulation 431 131 (32 %), télécommande 962 129 (73 %) ; tests de la logique réussis.
Ils n'ont **jamais tourné sur une vraie carte ni avec un vrai moteur**.

| Programme | Carte | Rôle |
|---|---|---|
| [`firmware/hoverboard_banc/`](firmware/hoverboard_banc/) | ESP32 du banc ou de la planche (`MODE_PLANCHE`) | Rotors, mesures, arrêts de sécurité, courbe portance / vitesse |
| [`firmware/telecommande/`](firmware/telecommande/) (phase 4) | 2ᵉ ESP32 | Bouton « homme mort », bouton « armer », potentiomètre de vitesse (GPIO 32, 33, 34) |

### Sécurité dans le programme

```
 DESARME ─(a : tout est normal, consigne 0)─► ARMEMENT (3 s à 1 000 µs) ─► MARCHE
    ▲                                                     │ la moindre anomalie, x, ou touche Entrée
    └──(r : rotors immobiles et cause disparue)── ARRET ◄─┘
```

| Cause d'arrêt | Délai dans le programme |
|---|---|
| Bouton d'arrêt ou fil coupé, vitesse > 6 000 tr/min, plaque > 60 °C, moteur > 80 °C, tension < 10,5 V | Immédiat (vérifié toutes les 5 ms) |
| Planche : liaison perdue, ou homme mort lâché | 200 ms de silence, ou immédiat |
| Courant > 35 A | 150 ms |
| Les deux rotors diffèrent de plus de 25 % (planche) | 0,5 s |
| Tachymètre muet alors que le rotor est commandé | 2 s |
| INA226 ou sonde de température absents | 3 s, et armement refusé |

La consigne monte de 200 tr/min par seconde au plus et ne dépasse jamais 95 % de la limite. **Le coupe-batterie reste indispensable** : un ESC
peut tomber en panne sans que l'ESP32 n'y puisse rien.

### Mise en route

1. Bibliothèques : `OneWire`, `DallasTemperature`, `Adafruit VL6180X`. INA226, HX711 et MPU-6050 sont lus directement.
2. `MODE_SIMULATION true` : un ESP32 seul suffit, les ESC restent à l'arrêt (essai S0). Taper `a`, attendre 3 s, puis `v 3000` ou `b`.
   `z 1` bouton d'arrêt, `z 2` tachymètre coupé, `z 3` plaque chaude, `z 4` survitesse.
3. Banc : `MODE_SIMULATION false`, attribuer les sondes (`l`, `p`), tare et étalonnage de la balance (`t`, `c 500`).
4. **E1 :** `LIMITE_TOURS_MIN 3000` pour vérifier la coupure ; relever la table avec `u 1100`, `u 1200`… et la recopier dans `TABLE_ESC`.
5. **E2 :** `LIMITE_TOURS_MIN 9500`, **puis remettre 6000**. Le programme affiche un avertissement tant que la limite est relevée.
6. **E3 :** `b` fait 6 paliers de 1 000 tr/min à 95 % de la limite et écrit une ligne `PALIER;…` par vitesse, à copier dans un tableur.

| Commande | Effet |
|---|---|
| **Entrée** ou `x` | **Arrêt** |
| `a` / `r` | Armer / réarmer après un arrêt |
| `v 3000`, `+`, `-` | Vitesse |
| `b` | Courbe portance / vitesse automatique |
| `u 1200` | Impulsion imposée (E1, E2), par pas de 100 µs |
| `i` / `j` | Infos / journal CSV chaque seconde |

### Limites connues

- La vitesse est commandée **sans correction** : en charge, le rotor tourne moins vite que la consigne. La courbe utilise la vitesse **mesurée**.
- Le programme ne détecte pas un aimant qui se détache d'un rotor seul : c'est le rôle du carter et de l'essai E2.
- Les gains du lacet sont à régler en E6. L'inclinaison par servos (E8) n'est pas écrite.

### Tests de la logique

`tests/test_hoverboard.cpp`, exécutés **par le compilateur** (`static_assert`) : les 12 causes d'arrêt avec leur délai, le verrouillage, la rampe,
le lacet et un balayage complet sur un banc imaginaire. **Les relancer après toute modification de `rotors.h`.**

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. **Une étape n'est terminée que si son essai passe.** Durées = estimations
pour une équipe disponible quelques heures par semaine ; dates réelles à compléter.

| Étape | Contenu | Prouvé par | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Démonstrations de Lenz : aimant qui tombe dans un tube de cuivre ou d'aluminium, aimant sur plaque inclinée | **E0** | 1 semaine | Aimants, tube, plaque alu |
| 1 | Programme écrit et simulé sur Wokwi ; banc moteur **sans aimants** (disque nu) : armement, rampe, vitesse, puissance à vide, arrêts | **E1** (+ simulation S0) | 2 à 3 semaines | ESP32, moteur, ESC, alimentation |
| 2 | Fabrication des rotors ; **essai de survitesse** dans le carter, sans plaque | **E2** | 2 semaines | Imprimante 3D, frette, carter |
| 3 | Banc fixe, **un seul rotor**, plaque d'aluminium sur la balance : courbe portance / vitesse à 3 hauteurs, puissance | **E3** | 2 semaines | E2 réussi, élévateur, balance |
| 4 | Échauffement (plaque, aimants, moteur) en fonctionnement prolongé | **E4** | 1 semaine | E3 |
| 5 | Plaque de cuivre ; option fer arrière (et Halbach si le temps le permet) | **E5** | 2 semaines | E3, cuivre reçu |
| 6 | Planche à 2 rotors contrarotatifs, **guidée** verticalement : hauteur, couple résiduel | **E6** | 3 semaines | E3 à E5, LiPo, 2ᵉ rotor |
| 7 | Planche **libre** dans l'arène : régulation du lacet, télécommande homme mort, autonomie | **E7** | 3 semaines | E6, MPU-6050, 2ᵉ ESP32 |
| 8 | Déplacement par inclinaison des rotors (bonus) | **E8** | 2 semaines | E7 |

Jalons proposés : fin de l'étape 3 = **premier résultat scientifique** (la courbe promise dans le
dossier) ; fin de l'étape 6 = **première lévitation**. Dates des jalons : à compléter.

## 12. Essais

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| S0 | Simulation Wokwi du programme | ESC remplacés par des servos, vitesse par un potentiomètre | Rampe, limites et arrêts conformes | À faire |
| E0 | Démonstrations de Lenz | Chronométrer la chute d'un aimant dans un tube de cuivre, d'aluminium, de PVC | Chute nettement ralentie dans les métaux | À faire |
| E1 | Commande et arrêts, rotor sans aimants | Armement, rampe, table PWM → tr/min, coupure par bouton, coupe-batterie | Arrêt de la consigne < 0,5 s ; vitesse lue = tachymètre laser ± 2 % | À faire |
| E2 | Survitesse du rotor aimanté | Plein gaz à vide, dans le carter fermé, 60 s, personne dans le plan du rotor | Aucun déplacement d'aimant, aucune fissure, vibrations faibles | À faire |
| E3 | Courbe portance / vitesse (aluminium) | Plaque sur balance, paliers de 1 000 à 6 000 tr/min, hauteurs 3, 5 et 8 mm | Portance ≥ 6 N à 3 mm ; forme proche du modèle | À faire |
| E4 | Échauffement | 3 min à 5 000 tr/min, 3 mm ; thermomètre IR et DS18B20 | Plaque < 60 °C, aimants < 60 °C, moteur < 80 °C | À faire |
| E5 | Cuivre contre aluminium (et fer arrière) | Même protocole que E3 | Portance plus forte et puissance plus faible sur cuivre | À faire |
| E6 | Planche guidée | 2 rotors contrarotatifs, guides verticaux, plaque remontée par l'élévateur | Décollage, hauteur ≥ 3 mm, couple de lacet faible | À faire |
| E7 | Planche libre | Arène fermée, régulation du lacet, télécommande, perte volontaire de liaison | 30 s sans contact, coupure en < 0,5 s si liaison perdue, autonomie mesurée | À faire |
| E8 | Déplacement par inclinaison | Inclinaison de 2 à 5°, poussée mesurée au dynamomètre | Poussée mesurable, planche qui avance | À faire |

Fiches détaillées à remplir : [`docs/essais.md`](docs/essais.md). **Aucun essai n'a été fait** (11/12/2026).

## 13. Sécurité

Ce projet cumule **rotation rapide**, **aimants néodyme puissants**, **batteries LiPo** et **courants
forts**. Les règles suivantes sont **obligatoires**, comme le demandent les points de vigilance du
dossier (fixation des aimants, carter, batterie).

### Encadrement

- **Tout essai avec un rotor aimanté en rotation (E2 à E8) se fait en présence d'un encadrant**
  (Dr Fathi Farah Fadoul ou Mme Hamda Abdi Atteyeh) ou d'une personne qu'ils désignent, dans un lieu
  qu'ils ont validé (lieu : à compléter).
- Chaque séance d'essai commence par la lecture de la fiche d'essai et de la liste de contrôle ci-dessous.

### Risques et protections

| Risque | Gravité | Protections |
|---|---|---|
| **Éjection d'un aimant ou d'un morceau de rotor** (≈ 2 à 5 J, comme un projectile) | Grave (yeux) | Frette aluminium + époxy ; essai de survitesse E2 avant tout ; **carter polycarbonate 4 mm** fermé pendant la rotation ; lunettes de protection pour tous ; personne dans le **plan du rotor** ; distance ≥ 1,5 m ; limite logicielle 6 000 tr/min |
| Aimants qui se collent entre eux ou à un outil | Doigts pincés, aimant éclaté | Manipuler un aimant à la fois ; cales en bois entre les aimants ; garder les aimants loin des outils en acier ; gants fins |
| Aimants et appareils | Stimulateurs cardiaques, cartes bancaires, téléphones, disques durs | Personne porteuse d'un stimulateur cardiaque : rester à ≥ 1 m ; panneau d'avertissement |
| **Batterie LiPo** : incendie, gonflement | Grave | Charge avec un chargeur **équilibreur**, dans un **sac ignifugé**, sur une surface non combustible, **jamais sans surveillance** ; jamais au soleil ni dans une voiture (chaleur de Djibouti) ; charge seulement entre 10 et 40 °C ; stockage à 3,8 V par élément ; batterie gonflée ou percée = mise au rebut ; seau de sable à portée de main ; coupure à 3,5 V/élément |
| Courts-circuits et courants forts (jusqu'à 30 A) | Brûlure, incendie | Fusible 40 A ; câbles 12-14 AWG ; connecteurs XT60 ; coupe-batterie ; pas de bague ni de montre pendant le câblage |
| Pièces chaudes | Brûlure | Plaque, moteur et aimants mesurés à chaque essai ; arrêt si > 60 °C (plaque, aimants) ou > 80 °C (moteur) |
| Démarrage intempestif | Coupure, projection | Clé d'armement XT60 retirée tant qu'on manipule ; ESC calibrés **sans rotor monté** ; armement seulement consigne à zéro |
| Perte de contrôle de la planche | Choc | Arène fermée avec butées ; télécommande « homme mort » (relâcher = arrêt) ; coupure si liaison perdue > 200 ms |

### Liste de contrôle avant chaque essai en rotation

1. Encadrant présent, lunettes portées, personne dans le plan du rotor.
2. Rotor inspecté : aucun aimant qui dépasse, frette en place, vis serrées (frein filet).
3. Carter fermé, clé d'armement retirée jusqu'au dernier moment.
4. Batterie contrôlée (tension par élément, pas de gonflement), fusible en place.
5. Arrêt d'urgence testé à vide.
6. Extincteur ou seau de sable à portée de main.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 740 USD ≈ 131 100 FDJ estimés (≈ 850 USD avec imprévus, + ≈ 150 USD pour une arène en cuivre), hors port et douane ; détail dans
[`docs/materiel.md`](docs/materiel.md). Coût réel : à compléter.

### Coût d'utilisation (estimation)

| Usage | Énergie | Coût à ≈ 0,28 USD/kWh |
|---|---|---|
| Une charge de LiPo 3S 2 200 mAh (≈ 24 Wh, chargeur ≈ 80 %) | ≈ 0,03 kWh | ≈ 0,01 USD ≈ 1,5 FDJ |
| Une séance de banc (1 h d'alimentation, ≈ 20 min de rotation à ≈ 200 W) | ≈ 0,08 kWh | ≈ 0,02 USD ≈ 4 FDJ |
| Toute l'année de projet (≈ 50 séances + 200 charges) | ≈ 10 kWh | ≈ 3 USD ≈ 500 FDJ |

### Service rendu et impact

- **Pédagogique :** une démonstration qui se pèse (portance en newtons, puissance en watts) des lois de
  Faraday et de Lenz, réutilisable chaque année en cours et lors des portes ouvertes.
- **Honnêteté sur l'efficacité :** la planche consomme ≈ 130 à 210 W par kilogramme porté (estimation).
  Une roue fait beaucoup mieux : la lévitation par induction n'est **pas** une solution de transport à
  petite échelle. Elle n'a d'intérêt qu'à grande vitesse (trains maglev), là où `v` devient très grand
  devant `w` et où l'absence de frottement compte.
- **À grande échelle à Djibouti :** l'intérêt n'est pas de multiplier les hoverboards, mais de former
  des techniciens aux moteurs brushless, aux courants de Foucault (freinage, chauffage par induction,
  contrôle non destructif) et à la sécurité des batteries lithium, de plus en plus présentes dans le pays.

## 15. Entretien et durabilité

| Facteur | Effet | Ce qu'on prévoit |
|---|---|---|
| Chaleur (jusqu'à ≈ 45 °C à l'ombre l'été) | Aimants N42 affaiblis au-delà de ≈ 80 °C ; PETG qui ramollit vers 80 °C ; LiPo dangereuse à chaud ; conductivité du cuivre qui baisse (≈ −8 % entre 20 et 40 °C, donc puissance en hausse) | Essais le matin ou en salle climatisée ; PETG ; surveillance des températures ; noter la température ambiante à chaque essai |
| Poussière | Roulements des moteurs, plaque rayée, capteurs IR masqués | Moteurs soufflés à l'air sec après chaque séance ; plaque couverte quand elle ne sert pas ; capteurs nettoyés |
| Air salin | Oxydation du cuivre (peu gênante électriquement en surface), rouille de la visserie acier, corrosion des aimants | Aimants **nickelés** ; visserie **inox** ou laiton ; plaque essuyée et rangée sèche ; électronique dans un boîtier |
| Usure | Roulements des moteurs, vis du rotor, connecteurs XT60, cycles de la LiPo (≈ 200 à 300) | Contrôle du jeu des roulements, frein filet, remplacement de la LiPo dès qu'elle gonfle ou perd de la capacité |
| Fatigue du rotor | Fissures du PETG, décollement d'un aimant | Inspection visuelle avant chaque essai ; nouvel essai de survitesse après tout choc ou démontage |

## 16. Résultats et conclusion

**À compléter.** Aucun essai n'a encore été réalisé (11/12/2026).

À remplir après les essais :

- la courbe portance / vitesse mesurée (aluminium et cuivre), superposée au modèle de Reitz ;
- l'écart entre les estimations (`F_0`, `w`, puissance, autonomie) et les mesures, et son explication ;
- la hauteur de lévitation obtenue, la stabilité, l'autonomie réelle ;
- ce qui ne marche pas et pourquoi.

Améliorations possibles déjà identifiées : rotor en **Halbach** (champ plus fort vers la plaque),
**4 rotors** pour une meilleure stabilité, plaque de cuivre plus épaisse, rotor en aluminium usiné,
télémétrie de vitesse par l'ESC (DShot) au lieu du capteur infrarouge.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 2026 | Proposition du projet dans le dossier de présentation (catégorie II, faisabilité « bonne ») |
| 11/12/2026 | Dossier de conception rédigé (README + `docs/`) : principe, calculs, nomenclature, plan, sécurité, fiches d'essais. Rien de commandé, rien de fabriqué, aucun programme écrit |
| 19 décembre 2026 | Relu et corrigé : calculs refaits (python3). F_0 idéal 48 → ≈ 45 N (B_s = 0,156 T) et valeurs à 5, 8, 20 mm ; puissance électrique 160/250 W → ≈ 150/240 W, courants ≈ 13/21 A, autonomie 7/4,5 min → ≈ 8/5 min (README et `calculs.md` alignés) ; `P = F_L·w` est exact (pas seulement pour v ≫ w) ; ajout du théorème d'Earnshaw, de la masse portée, de la hauteur d'équilibre (≈ 6 à 9 mm) et de la force entre aimants. Aucun code dans ce projet : rien à compiler ni à tester |
| 25/12/2026 | Programmes du banc et de la télécommande écrits, avec leurs tests. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : banc 446 999 octets (34 %), planche 1 021 703 (77 %), simulation 431 131 (32 %), télécommande 962 129 (73 %) ; tests de la logique réussis. Aucun essai, aucun matériel |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine du dépôt.

## 18. Références et licences

- **J. R. Reitz, « Forces on moving magnets due to eddy currents », Journal of Applied Physics
  41, 2067 (1970)** : modèle de la plaque mince utilisé ici.
- R. F. Post, D. D. Ryutov, « The Inductrack: a simpler approach to magnetic levitation », IEEE
  Transactions on Applied Superconductivity 10 (2000) : lévitation par aimants permanents et conducteurs passifs.
- Arx Pax, **Hendo Hoverboard** (2014) : démonstration publique du même principe (« Magnetic Field
  Architecture »). Aucune pièce ni aucun plan n'en est repris.
- Fiches techniques : Espressif **ESP32** ; Texas Instruments **INA226** ; STMicroelectronics
  **VL6180X** ; TDK InvenSense **MPU-6050** ; Maxim **DS18B20** ; Avia **HX711** ; Vishay **TCRT5000**.
- Conductivités : cuivre recuit ≈ 5,8 × 10⁷ S/m (100 % IACS) ; aluminium 1050 ≈ 61 % IACS ; valeurs
  courantes des tables de matériaux (à vérifier sur la fiche du fournisseur de la tôle).
- Prix de l'électricité : Africa Energy Portal (≈ 0,28 USD/kWh, 2022). Taux : 1 USD ≈ 177,7 FDJ (franc
  arrimé au dollar).
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027, fiche E-01.
- Licences : ce dossier ne réutilise aucun code ni aucun fichier 3D extérieur. Les bibliothèques Arduino
  prévues sont sous licences libres (MIT, BSD ou LGPL selon la bibliothèque) : à noter au moment de
  les installer. Licence du dépôt : à compléter par le coordinateur.
