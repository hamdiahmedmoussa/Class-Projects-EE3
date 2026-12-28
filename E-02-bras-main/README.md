# E-02 · Bras et main robotiques — phase 1 : la main

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py e02`.*

Rapport de projet. Promotion Electric Engineering 3, Université de Djibouti (2026-2027).
Projet E-02 du dossier de classe : bras et main robotiques.

| Phase | Partie | Statut |
|---|---|---|
| **1** | **Main + avant-bras** (5 doigts à tendons) | **En cours** : code écrit et testé sur Wokwi, matériel en commande |
| 2 | Poignet (rotation) | À faire. Le canal 5 du PCA9685 lui est déjà réservé. |
| 3 | Coude | À faire |
| 4 | Épaule (2 à 3 axes) | À faire |

La main est conçue comme un **module** qui se fixera plus tard sur le bras : elle n'a besoin que de
4 fils pour fonctionner (6 V, masse, SDA, SCL).

Le rapport suit les **18 rubriques** de [`MODELE_PROJET.md`](../MODELE_PROJET.md), dans l'ordre. Le texte
d'origine de la phase 1 (main à tendons, potentiomètres, gant) et celui de la commande par caméra
(`bras-gestes`) sont conservés tels quels ; ils ont seulement été rangés sous la bonne rubrique
(réorganisation du 19/12/2026).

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
4. [Principe de fonctionnement](#4-principe-de-fonctionnement) (détail : [`docs/fonctionnement.md`](docs/fonctionnement.md) ; gant : [`docs/gant.md`](docs/gant.md))
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel (nomenclature)](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
8. [Alimentation et câblage](#8-alimentation-et-câblage)
9. [Fabrication et mécanique](#9-fabrication-et-mécanique) (détail : [`docs/fabrication.md`](docs/fabrication.md))
10. [Programme](#10-programme) (code : [`firmware/`](firmware/), [`logiciel/bras-gestes/`](logiciel/bras-gestes/))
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
| Code et titre | **E-02 · Le bras et la main robotiques** |
| Catégorie | II : projets d'exploration scientifique |
| Question posée | Une machine peut-elle reproduire les gestes de la main humaine, doigt par doigt ? |
| Promotion | Electric Engineering 3, Université de Djibouti, 2026-2027 |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Statut | Conception en cours (dossier de présentation) ; phase 1 (main) en cours, voir le tableau des phases en tête du rapport |
| Faisabilité annoncée | Élevée : logiciel, modèle 3D et programme embarqué déjà réalisés. Précision : le « modèle 3D » est le robot 3D de la page web (`Bras3D.tsx`) et la mécanique InMoov choisie ; **aucune pièce n'est encore imprimée** et rien n'a été essayé sur le matériel (section 16) |
| Date de début | 2026 (date exacte : **à compléter**) |
| Date visée de fin | **À compléter** (dates de présentation et de soutenance à fournir par le coordinateur) |
| Budget estimé | ≈ 150 à 275 USD, soit ≈ 27 000 à 49 000 FDJ (**estimation**, détail en section 14) ; budget réel : **à compléter** |

## 2. Problème et contexte

**Le problème.** Reproduire un geste humain avec une machine demande deux savoir-faire à la fois :
**commander des moteurs** finement (neuf servomoteurs qui bougent ensemble, sans à-coups ni geste
dangereux) et **comprendre une image** (repérer une main et ses doigts en temps réel). Ce sont les deux
briques dont aura besoin le projet principal de la promotion (le robot autonome à hydrogène vert),
qui aura lui aussi des bras.

**Pourquoi à Djibouti.** Les pièces de robotique s'achètent surtout en ligne. Le projet est donc conçu
avec des composants **courants et bon marché** (ESP32, PCA9685, servos de modélisme, impression 3D) et
doit supporter le climat :
- **chaleur** : pièces en **PETG** (le PLA ramollit vers 55-60 °C, température qu'un local fermé ou un
  coffre de voiture peut atteindre en été) ;
- **poussière et air salin** : électronique sous capot, contacts à surveiller (section 15) ;
- **électricité chère** : ≈ 28 cents de dollar le kWh en 2022 (source : Africa Energy Portal), contre
  ≈ 5 cents en Éthiopie : on chiffre la consommation (section 14), même si elle reste faible.

**Ce qui existe déjà.**

| Solution | Ce qu'elle apporte | Limite pour nous |
|---|---|---|
| **InMoov** (robot humanoïde open source, Gaël Langevin) | Main et avant-bras à tendons imprimables, très documentés | Licence non commerciale ; pièces nombreuses ; commande à écrire nous-mêmes |
| Mains robotiques en kit (métal ou plastique, 5 servos) | Prêtes à monter | Peu adaptables, qualité variable, rien sur la commande par caméra |
| Bras de bureau type « MeArm » (servos SG90) | Très bon marché | Trop faibles pour porter une main |
| **MediaPipe Hand Landmarker** (Google, licence Apache 2.0) | Repère 21 points de la main dans une image, sur un simple ordinateur | Ne commande rien : il faut calculer les angles, filtrer et sécuriser |
| Gants à capteurs de flexion (projets amateurs) | Commande directe des doigts | Ne donnent pas la position du bras |

**Ce que le projet apporte** : une même main commandée de **trois façons** (potentiomètres, gant,
caméra), avec des **limites de sécurité vérifiées des deux côtés** (page web et ESP32), et des
**mesures chiffrées** (retard, précision des angles, images par seconde) promises dans le dossier.

## 3. Objectif et cahier des charges

### 3.1 La main (phase 1)

Construire une main robotique à 5 doigts, de la taille d'une main d'adulte, commandée d'abord par
des potentiomètres puis par un gant, et qui servira de main au futur bras robotique.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Doigts | 5 doigts de 3 phalanges, comme une vraie main | Visuelle |
| Moteurs | 5 servos (un par doigt) + 1 pour le poignet plus tard | — |
| Fluidité | Mise à jour à 50 Hz, pas de saccade visible ni de tremblement au repos | Essai E3 |
| Vitesse | Main ouverte → poing en 1 s environ (réglable) | Essai E3 |
| Charge | Tenir une bouteille de 0,5 L (500 g) en prise enveloppante | Essai E5 |
| Masse main + avant-bras | 900 g au maximum (ce que portera le bras) | Pesée |
| Climat de Djibouti | Pièces en **PETG** (le PLA ramollit vers 55-60 °C) | — |
| Sécurité | Interrupteur d'arrêt d'urgence + arrêt logiciel (touche `x`) | Essai E1 |

### 3.2 Le mode caméra promis dans le dossier (9 angles)

Le dossier de présentation promet : une caméra analyse la main de l'opérateur, un logiciel calcule
neuf angles transmis à un bras doté d'une main à cinq doigts, un filtre lisse les mouvements et des
limites protègent la mécanique. Mesures promises : **retard main → robot, précision des angles,
images traitées par seconde**. Points de vigilance annoncés : calibration de chaque doigt,
alimentation séparée des servomoteurs.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Suivre la main en temps réel | ≥ 15 images/s traitées (≈ 30 visé) | Affichage de la page, essai C4 |
| Retard main → robot | ≤ 200 ms en mouvement (**objectif à confirmer** ; estimation ≈ 90 à 150 ms, voir `docs/calculs.md` §6) | Essai C5 (vidéo) |
| Précision des angles | Écart ≤ 10° entre l'angle demandé et l'angle mesuré sur le robot (**objectif à confirmer**) | Essai C6 (rapporteur) |
| Neuf servomoteurs | Base, épaule, coude, poignet + 5 doigts | Essai C2 |
| Refuser tout mouvement hors limites | 100 % des lignes hors limites refusées par l'ESP32 | Essais C0, C1 |
| Sans à-coups | Vitesse limitée à 300 °/s (page **et** ESP32), filtre One Euro | Essais C3, C5 |
| Main perdue / page fermée | Le bras se fige (300 ms côté page, 3 s sans commande côté ESP32) | Essai C7 |

### 3.3 Contraintes

| Contrainte | Valeur | Source / statut |
|---|---|---|
| Budget | ≈ 150 à 275 USD (**estimation**, section 14) | Budget réel et financeur : **à compléter** |
| Masse main + avant-bras | ≤ 900 g | Cahier des charges 3.1 ; pesée à faire |
| Couple du bras | L'épaule et le coude doivent porter la main (≈ 16 et ≈ 44 kg·cm, **estimation**) | Section 6 et [`docs/calculs.md`](docs/calculs.md) §7 |
| Climat | Chaleur (PETG), poussière, air salin | Sections 2 et 15 |
| Sécurité | Arrêt d'urgence matériel + arrêts logiciels, alimentation des servos séparée | Section 13 |
| Délai | Démonstration devant les encadrants | Dates : **à compléter** |

## 4. Principe de fonctionnement

### Les doigts : des tendons, comme une vraie main

Chaque doigt a **3 phalanges** reliées par **3 articulations** (des charnières imprimées en 3D).
Un **fil de pêche tressé** passe dans un canal à l'intérieur du doigt et s'accroche au bout.
L'autre extrémité s'enroule sur la poulie d'un **servo placé dans l'avant-bras**. Quand le servo
tourne, il tire le fil et le doigt se plie, comme nos muscles de l'avant-bras qui tirent sur nos tendons.

**Un seul servo plie les 3 articulations d'un doigt en même temps.** On ne peut pas plier une phalange
seule. C'est un avantage pour saisir : si une phalange touche l'objet, les autres continuent de se
fermer et le doigt **s'enroule tout seul autour de l'objet**. On dit que la main est sous-actionnée.

### Le retour : élastique ou deuxième fil

| | Élastique (choix actuel) | 2 fils par doigt (méthode InMoov) |
|---|---|---|
| Principe | Un élastique sur le dessus du doigt le ramène tendu | Un fil ferme, un autre ouvre, enroulés en sens inverse sur la même poulie |
| Simplicité | Très simple | Réglage de la tension plus délicat |
| Force disponible | Le servo perd une partie de sa force à étirer l'élastique | Toute la force sert à serrer |
| Servo au repos | Force en permanence | Ne force pas |
| Chaleur | L'élastique fatigue | Pas de problème |

**Recommandation : passer aux 2 fils** (prévus dans les pièces InMoov). Le programme ne change pas.

### La commande

```
 Potentiomètres / gant ──► ESP32 ──(I²C)──► PCA9685 ──► 5 servos ──► fils ──► doigts
                            ▲
 Moniteur série (gestes, calibration, arrêt)
```

Le programme raisonne en **pourcentage** : 0 % = doigt tendu, 100 % = doigt plié. Chaque doigt a sa
propre calibration (angle du servo pour 0 % et pour 100 %), réglée au clavier et gardée en mémoire.

Le **gant** (capteurs de flexion, liaison ESP-NOW) est décrit dans [`docs/gant.md`](docs/gant.md).

### Commande par caméra : de la main filmée aux 9 angles

```
 Webcam ──► MediaPipe (dans Chrome/Edge) ──► 21 points de la main (image + 3D)
                                                  │
                         angles.ts : 9 angles bruts (base, épaule, coude, poignet, 5 doigts)
                                                  │
                         filtre.ts : filtre One Euro + rejet des erreurs d'une image
                                                  │
                         limiterVitesse() : ≤ 300 °/s, borné aux limites de chaque servo
                                                  │
              USB (Web Serial, 115 200 bauds) : « A 90 90 90 90 20 20 20 20 20 »  (≈ 50 fois/s au plus)
                                                  │
                         ESP32 : vérifie la ligne, refuse tout angle hors limites,
                                 avance d'au plus 3° toutes les 10 ms
                                                  │
                         PCA9685 (I²C, 50 Hz) ──► 9 servomoteurs
```

**Les 9 angles.** MediaPipe donne deux séries de 21 points : dans l'image (x, y de 0 à 1) et « monde »
(en mètres, centrée sur la main). La position de la main pilote le bras ; la forme de la main pilote
le poignet et les doigts.

| Angle | Ce qu'on mesure sur la main | Plage de mesure (réglable, `PLAGES` dans `angles.ts`) |
|---|---|---|
| Base | Position gauche-droite du centre de la paume (image en miroir) | 15 % → 85 % de la largeur |
| Épaule | Position haut-bas du centre de la paume | 85 % → 20 % de la hauteur |
| Coude | Taille apparente de la main (distance poignet → base du majeur) : main proche = coude tendu | 0,10 → 0,28 |
| Poignet | Rotation « poignée de porte » : inclinaison en profondeur de la ligne base de l'index → base de l'auriculaire, θ = atan2(Δz, \|Δx\|) | −60° → +60° |
| Chaque doigt | **Somme des angles entre phalanges successives** (en 3D) | Doigts 25° (tendu) → 190° (poing) ; pouce 15° → 80° |

Chaque mesure est ramenée entre 0 et 1, puis convertie en angle de servo entre ses limites `min` et
`max` (avec l'option `inverse` si le servo est monté à l'envers).

**Le filtre One Euro** (Casiez, Roussel et Vogel, 2012). La détection tremble un peu à chaque image. Un
filtre passe-bas simple obligerait à choisir entre « stable mais en retard » et « réactif mais
tremblant ». Le filtre One Euro **adapte sa fréquence de coupure à la vitesse** :

- coefficient de lissage : α = 1 / (1 + 1 / (2π · f_c · Δt)) ;
- fréquence de coupure : f_c = f_min + β · |vitesse filtrée|, avec **f_min = 1,2 Hz** et **β = 0,03** (vitesse en °/s) ;
- main immobile : f_c ≈ 1,2 Hz → lissage fort, plus de tremblement ;
- main rapide (300 °/s) : f_c ≈ 1,2 + 0,03 × 300 ≈ 10 Hz → presque pas de retard.

En plus, un **garde-fou** : un saut de plus de **45°** entre deux images est mis de côté ; il n'est accepté
que si l'image suivante le confirme (à 15° près). Une erreur de détection d'une seule image est donc
ignorée. Quand la main disparaît puis revient, le filtre repart de zéro.

**Les limites (sécurité mécanique)**, écrites **deux fois** : dans la page (`src/bras/reglages.ts`) et dans
l'ESP32 (`firmware/bras_gestes/limites.h`). Un test automatique (`limites-identiques.test.ts`) vérifie
qu'elles sont identiques. Valeurs actuelles (provisoires, à refaire à la calibration) :

| Servo | Base | Épaule | Coude | Poignet | Pouce | Index | Majeur | Annulaire | Auriculaire |
|---|---|---|---|---|---|---|---|---|---|
| Min (°) | 10 | 40 | 40 | 30 | 20 | 20 | 20 | 20 | 20 |
| Max (°) | 170 | 150 | 150 | 150 | 150 | 160 | 160 | 160 | 160 |
| Repos (°) | 90 | 90 | 90 | 90 | 20 | 20 | 20 | 20 | 20 |

Pour un doigt : min = ouvert (tendu), max = fermé (plié). La page **borne** les angles ; l'ESP32
**refuse** toute la ligne si un seul angle sort des limites (il ne la corrige pas : un message abîmé ne
fait jamais bouger le bras).

### Comparaison des trois modes de commande

| | Potentiomètres | Gant (ESP-NOW) | Caméra (`bras-gestes`) |
|---|---|---|---|
| Programme côté robot | `main_robotique_pca9685` (touche `m`) | `main_robotique_pca9685` (touche `g`) + `gant_esp_now` | `bras_gestes` (programme séparé) |
| Servos commandés | 5 doigts | 5 doigts | **9** : base, épaule, coude, poignet, 5 doigts |
| Liaison | Fils (ADC1) | Radio ESP-NOW | Câble USB (Web Serial) |
| Unité | % (0 = tendu, 100 = plié) + calibration en mémoire | % | Angle de servo (°) entre limites min/max |
| Filtre | Passe-bas + zone morte 2 % | Lissage côté gant | One Euro + rejet des sauts d'une image |
| Perte de commande | — | La main garde sa position après 300 ms | Le bras se fige (300 ms page, 3 s ESP32) |
| Matériel en plus | 5 potentiomètres | 2ᵉ ESP32, 5 capteurs de flexion | Ordinateur + webcam, Chrome ou Edge |
| Statut | Simulé (E0) | Gant simulé (G0) | Code repris, compilation et tests de la page vérifiés (voir 12.2) ; pas essayé sur le matériel |

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Mécanique des doigts | Servo dans chaque phalange ; tendons tirés depuis l'avant-bras | **Tendons** (InMoov) | Doigts légers et fins, un servo par doigt, prise qui s'enroule seule autour de l'objet (section 4) |
| Retour du doigt | Élastique ; 2ᵉ fil | Élastique d'abord, **2 fils recommandés** | Simplicité d'abord ; 2 fils = plus de force et pas de fatigue à la chaleur |
| Microcontrôleur | Arduino Uno/Nano ; ESP32 | **ESP32** | ESP-NOW pour le gant, ADC, mémoire, même carte pour les autres projets |
| Signaux des servos | Broches de l'ESP32 ; PCA9685 | **PCA9685** | 16 sorties en I²C (assez pour tout le bras), signaux générés par la carte |
| Matière des pièces | PLA ; PETG ; ABS | **PETG** | Le PLA ramollit vers 55-60 °C ; l'ABS dégage des vapeurs et se déforme à l'impression |
| Commande | Potentiomètres ; gant ; caméra | **Les trois**, dans cet ordre | Du plus simple au plus complet ; la caméra est celle promise dans le dossier (9 angles) |
| Vision | Traitement d'image classique (OpenCV) ; MediaPipe Hand Landmarker | **MediaPipe** dans le navigateur | 21 points 3D de la main sans entraîner de modèle, tourne sur un ordinateur ordinaire |
| Liaison page → ESP32 | Wi-Fi (WebSocket) ; Bluetooth ; câble USB | **USB (Web Serial)** | Le plus simple et le plus fiable : pas de réseau ni de mot de passe, retard faible |
| Filtre | Moyenne glissante ; passe-bas fixe ; One Euro | **One Euro** | Stable au repos **et** peu de retard en mouvement |
| Sécurité des angles | Côté page seulement ; côté ESP32 seulement ; les deux | **Les deux** | La page borne, l'ESP32 refuse : un bug ou un message abîmé ne fait pas bouger le bras |
| Servos du bras | SG90/MG90S ; MG996R | **MG996R** pour les premiers essais ; plus fort pour l'épaule et le coude | Les petits servos ne portent pas une main de ≈ 900 g. **Attention** : un MG996R (≈ 10 kg·cm au blocage) ne suffit pas non plus pour l'épaule ni le coude du bras complet (section 6) |

**Écarté (ne pas reposer la question) :** alimentation 12 V et chargeur de voiture (voir
[`docs/materiel.md`](docs/materiel.md)), bras « MeArm » en SG90 (trop faible), alimentation des servos par
l'ESP32 ou le module de breadboard (courant insuffisant).

## 6. Dimensionnement et calculs

Détail et hypothèses : [`docs/calculs.md`](docs/calculs.md).

- **Fluidité :** 50 mises à jour par seconde, pas de 3,6° ; résolution du PCA9685 ≈ 0,44°. Le mouvement
  est fluide pour l'œil ; la limite sera le frottement des fils.
- **Force dans un fil :** ≈ 40 N utilisables (servo à 6 kg·cm en usage continu, poulie de 1,5 cm).
- **Force au bout d'un doigt :** ≈ 2 à 3 N (pertes par frottement + bras de levier des articulations).
- **Charge estimée :**

| Prise | Charge réaliste |
|---|---|
| Enveloppante (bouteille, tube) | 300 à 500 g |
| Pince pouce-index | 100 à 200 g |
| Objet suspendu aux doigts recourbés | jusqu'à ~1 kg |

Ces valeurs sont des **estimations** ; l'essai E5 donnera les vraies.

**Commande par caméra** (détail : [`docs/calculs.md`](docs/calculs.md) §6, **estimations**) :

- **Retard main → robot :** somme des étapes ≈ 65 à 170 ms, valeur probable ≈ 90 à 150 ms ; objectif proposé ≤ 200 ms (essai C5).
- **Vitesse limitée à 300 °/s :** un doigt va de 20° à 160° en ≈ 0,47 s au minimum.
- **Écart d'impulsions** entre les deux programmes (500-2400 µs contre 500-2500 µs) : ≈ 9° d'erreur à 180° ; **corrigé le 19/12/2026**, les deux programmes utilisent 500-2500 µs (section 10.5).
- **Courant de 9 servos :** pics de ≈ 7,5 A pour trois MG996R qui démarrent ensemble → alimentation 6 V / 10 A.

**Couple du bras complet** (détail : [`docs/calculs.md`](docs/calculs.md) §7, **estimations**, longueurs
InMoov à mesurer) : avec une main + avant-bras de 0,9 kg dont le centre de gravité est à ≈ 18 cm du coude,
le coude doit tenir ≈ 0,9 × 18 ≈ **16 kg·cm** ; bras horizontal, l'épaule doit tenir ≈ 0,9 × 43 + 0,4 × 12,5 ≈
**44 kg·cm**. Un MG996R donne ≈ 10 kg·cm au blocage (≈ 4 kg·cm en continu) : il convient pour la base et
pour des essais à vide, **pas** pour porter la main au coude ni à l'épaule. Il faudra un servo plus fort
(≈ 35 kg·cm et plus) avec réducteur, ou un contrepoids / ressort, ou un motoréducteur avec capteur de
position comme InMoov. À décider à la phase 3.

## 7. Matériel (nomenclature)

| Pièce | Quantité | Rôle | Statut |
|---|---|---|---|
| Kit ESP32 Elegoo (ESP32, breadboards, fils, 1 SG90, 1 potentiomètre) | 1 | Cerveau + premiers essais | À commander (validé) |
| PCA9685 (pack de 3) | 1 utilisée | Génère les signaux des 16 servos | À commander (validé) |
| Servos diymore « 15 kg digital », engrenages métal, 180°, 500-2500 µs | 6 | 5 doigts + poignet | À commander (validé) |
| Potentiomètres B10K linéaires, axe 6 mm | 10 | Commande manuelle des doigts | À commander (validé) |
| Alimentation **6 V / 6 A** (fiche 5,5 × 2,5 mm) | 1 | Alimente les servos | Envisagée (6 V / 10 A serait mieux) |
| Adaptateur jack 5,5 × 2,5 mm vers bornier | 1 | Relie l'alimentation au PCA9685 | À prévoir |
| Condensateur 1000 µF / 10 V | 1 | Absorbe les pics de courant sur le bornier V+ / GND du PCA9685 | À prévoir |
| Interrupteur (arrêt d'urgence) | 1 | Coupe le + des servos | Fablab |
| Fil de pêche tressé 20-30 kg | ~5 m | Tendons | Fablab |
| Élastiques (ou 2ᵉ fil) | — | Retour des doigts | Fablab |
| Fils Dupont | — | Câblage | Fablab |
| Filament PETG | ~1 kg | Pièces de la main et de l'avant-bras | À prévoir (imprimante du fablab à confirmer) |
| Gant : 2ᵉ ESP32, 4 capteurs de flexion 4,5" + 1 de 2,2", résistances 15 kΩ et 47 kΩ, batterie USB | — | Gant de commande | À commander (liste : [`docs/gant.md`](docs/gant.md)) |

Matériel refusé et pourquoi, prix et caractéristiques : [`docs/materiel.md`](docs/materiel.md).

### Matériel en plus pour le mode caméra

Prix **indicatifs** repris du README d'origine (estimations, aucun achat fait) :

| Pièce | Rôle | Prix estimé |
|---|---|---|
| Ordinateur avec webcam, Chrome ou Edge | Vision (MediaPipe) et page de commande | Matériel existant (à confirmer) |
| 3 servos **MG996R** (couple élevé) | Base, épaule, coude (un MG90S est trop faible pour porter la main ; un MG996R aussi pour l'épaule et le coude chargés, voir section 6) | ≈ 20 à 40 USD le lot (**estimation**) |
| Servo du poignet | Déjà prévu : 6ᵉ servo diymore 15 kg (canal 5 réservé) | Déjà compté |
| Alimentation **6 V / 10 A** | 9 servos : l'alimentation 6 V / 6 A ne suffit plus | ≈ 10 à 20 USD (**estimation**) |
| Câble USB de données (pas seulement de charge) | Liaison page ↔ ESP32 | ≈ 2 à 5 USD (**estimation**) |
| Filament PETG en plus | Pièces du bras | Voir section 14 |

Fournisseurs à Djibouti et prix payés : **à compléter**.

**Budget total** estimé : ≈ 150 à 275 USD (section 14). Budget réel : **à compléter** à la réception des factures.

## 8. Alimentation et câblage

### Règles

- Les servos ne sont **jamais** alimentés par l'ESP32, ni par le module d'alimentation pour
  breadboard du kit, ni par une pile 9 V.
- **Masses communes** : le − de l'alimentation, le GND du PCA9685 et le GND de l'ESP32 sont reliés.
- **Interrupteur d'arrêt d'urgence** sur le + de l'alimentation des servos.
- Potentiomètres sur **3V3** (l'ADC de l'ESP32 accepte 3,3 V au maximum) et sur l'**ADC1**
  (l'ADC2 ne marche pas quand le Wi-Fi est actif).

### Montage réel (PCA9685)

| PCA9685 | Branché sur |
|---|---|
| VCC | ESP32 3V3 |
| GND | ESP32 GND |
| SDA | ESP32 D21 |
| SCL | ESP32 D22 |
| Bornier V+ | Alimentation 6 V (+), via l'interrupteur d'arrêt d'urgence |
| Bornier GND | Alimentation (−), reliée aussi au GND de l'ESP32 |
| Canaux 0 à 4 | Pouce, index, majeur, annulaire, auriculaire |
| Canal 5 | Réservé au poignet |

Un condensateur de **1000 µF / 10 V** sur le bornier V+ / GND absorbe les pics de courant des servos.

### Potentiomètres (commande manuelle)

| Doigt | Potentiomètre (curseur) | Servo (Wokwi seulement) |
|---|---|---|
| 0 Pouce | D32 | D13 |
| 1 Index | D33 | D14 |
| 2 Majeur | D34 | D25 |
| 3 Annulaire | D35 | D26 |
| 4 Auriculaire | VP (GPIO36) | D27 |

Bornes extrêmes des potentiomètres : 3V3 et GND.

### Câblage du mode caméra

```
  ESP32           PCA9685
  3,3 V   ──────  VCC        (logique de la carte)
  GND     ──────  GND
  GPIO21  ──────  SDA
  GPIO22  ──────  SCL

  Alimentation 6 V (+) ── interrupteur d'arrêt d'urgence ── V+ (bornier) ── (+) condensateur 1000 µF
  Alimentation 6 V (−) ── GND (bornier) ── (−) condensateur ── GND de l'ESP32 (masse commune)

  Sorties PCA9685 (table commune à tous les modes depuis le 19/12/2026) :
    0 pouce  1 index    2 majeur  3 annulaire  4 auriculaire
    5 poignet           6 coude   7 épaule     8 base      (9 et 10 libres)

  ESP32 ── câble USB ── ordinateur (Chrome ou Edge)
```

> **Harmonisé le 19/12/2026 :** ces numéros de sorties sont maintenant **les mêmes** que ceux de
> `main_robotique_pca9685` (le programme d'origine `bras-gestes` utilisait 0-3 pour le bras et 4-8 pour les
> doigts). Avant de téléverser `bras_gestes` sur la main câblée, faire quand même l'essai C2 (servos sans
> rien d'attaché) : voir la [section 10.5](#105-incohérence-connue-et-plan-dharmonisation).

L'interrupteur d'arrêt d'urgence n'apparaît pas dans le schéma d'origine de `bras-gestes` ; il est
**obligatoire** ici, comme pour les autres modes (section 13).

## 9. Fabrication et mécanique

La mécanique part de la main et de l'avant-bras **InMoov** (robot open source de Gaël Langevin,
licence Creative Commons BY-NC : usage non commercial, en citant l'auteur). Les pièces se téléchargent
sur le site d'InMoov, partie main et avant-bras.

Résumé des étapes (procédure complète et réglages d'impression : [`docs/fabrication.md`](docs/fabrication.md)) :

1. Imprimer les doigts, la paume et l'avant-bras en PETG.
2. Assembler les phalanges avec leurs axes et vérifier que chaque doigt plie **sans frottement**.
3. Fixer les 5 servos dans l'avant-bras.
4. **Calibrer les servos sans fil attaché** (aucun servo ne doit forcer).
5. Passer les fils dans les doigts, les attacher aux poulies, régler la tension.
6. Calibrer chaque doigt avec le fil attaché (touche `c` du programme).

> **Statut :** la fabrication n'a pas commencé. La présence d'une imprimante 3D au fablab reste à confirmer.
> Les photos de chaque étape iront dans `docs/photos/`.

## 10. Programme

### 10.1 Programmes de la main et du gant

| Fichier | Rôle |
|---|---|
| [`firmware/main_robotique_wokwi/`](firmware/main_robotique_wokwi/main_robotique_wokwi.ino) | Version de simulation (servos directement sur l'ESP32, bibliothèque ESP32Servo). Testée sur Wokwi. |
| [`firmware/main_robotique_pca9685/`](firmware/main_robotique_pca9685/main_robotique_pca9685.ino) | **Version pour le montage réel** (PCA9685), avec le mode gant (réception ESP-NOW). Compilation vérifiée (carte ESP32 4.0.0), à essayer sur le matériel. |
| [`firmware/gant_esp_now/`](firmware/gant_esp_now/gant_esp_now.ino) | Programme du **gant** (2ᵉ ESP32) : 5 capteurs de flexion, calibration, envoi ESP-NOW. Détail : [`docs/gant.md`](docs/gant.md). |

Bibliothèque à installer pour la version réelle : **Adafruit PWM Servo Driver Library**.

### 10.2 Commandes (moniteur série, 115200 bauds)

| Touche | Action |
|---|---|
| `m` | Mode manuel (potentiomètres) |
| `g` | Mode gant (le gant envoie par ESP-NOW ; sans nouvelles pendant 300 ms, la main garde sa position) |
| `o` `f` `p` `v` `r` | Gestes : ouverte, poing, pointer, paix, rock |
| `+` / `-` | Vitesse |
| `c` | Calibration (voir ci-dessous) |
| `i` | Afficher la calibration et les paquets du gant reçus / perdus |
| `x` | Relâcher tous les servos (arrêt logiciel) |

**En calibration :** `0`-`4` choisit le doigt, `a`/`z`/`e`/`r` = −5°/−1°/+1°/+5°, `o` enregistre
l'angle « ouvert », `f` l'angle « fermé », `w` sauvegarde en mémoire, `q` quitte.

### 10.3 Choix de conception du code

- **Une seule fonction parle aux servos** (`ecrireAngle()`) : passer de Wokwi au PCA9685, ou à un
  autre driver, ne touche qu'elle.
- **Pas de `delay()`** : une tâche toutes les 20 ms avec `millis()`, le clavier reste réactif.
- **Mouvement fluide** : chaque doigt avance vers sa cible de `vitesse` % par pas.
- **Filtre des potentiomètres** : lissage (passe-bas) + zone morte de 2 %, contre les tremblements dus
  au bruit de l'ADC.
- **Démarrage main ouverte**, en mode gestes : la main ne bouge pas toute seule à l'allumage.
- **Calibration en mémoire** (bibliothèque Preferences de l'ESP32) : pas besoin de reprogrammer.

### 10.4 Commande par caméra : origine du code, fichiers et commandes

**Origine du code.** Ce mode reprend le projet `bras-gestes/` du dépôt public GitHub
`hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`, écrit pour ce projet.
Il a été copié ici le 19/12/2026 :

| Dépôt d'origine | Ici | Modification |
|---|---|---|
| `bras-gestes/firmware/bras-gestes/` | [`firmware/bras_gestes/`](firmware/bras_gestes/) | Dossier et fichier `.ino` renommés `bras_gestes` (l'Arduino IDE exige que le dossier porte le nom du `.ino`). Code identique. |
| `bras-gestes/firmware/tests/test_protocole.cpp` | [`firmware/tests_bras_gestes/`](firmware/tests_bras_gestes/test_protocole.cpp) | Chemin de l'`#include` adapté. |
| `bras-gestes/` (page web : `src/`, `scripts/`, `package.json`…) | [`logiciel/bras-gestes/`](logiciel/bras-gestes/) | Chemin vers `limites.h` adapté dans `src/bras/limites-identiques.test.ts` ; commentaire de chemin dans `reglages.ts` ; ligne ajoutée au `.gitignore` pour le modèle `.task`. Code identique par ailleurs. |
| `bras-gestes/public/modeles/hand_landmarker.task` (≈ 7,8 Mo) | **non copié** | À télécharger : voir [`logiciel/bras-gestes/public/modeles/LISEZMOI.md`](logiciel/bras-gestes/public/modeles/LISEZMOI.md). |

Le projet n'utilise ni mot de passe ni `config.h` (liaison par câble USB, pas de Wi-Fi) : il n'y a donc
pas de `config.exemple.h` à fournir. Le code ne dépend pas du dossier `commun/` du dépôt d'origine.

| Fichier | Rôle |
|---|---|
| `logiciel/bras-gestes/src/bras/angles.ts` | Main → 9 angles, vitesse limitée (`limiterVitesse`) |
| `logiciel/bras-gestes/src/bras/filtre.ts` | Filtre One Euro + rejet des erreurs d'une image (`FILTRE`) |
| `logiciel/bras-gestes/src/bras/reglages.ts` | Limites des 9 servos, repos, servos inversés, `VITESSE_MAX = 300` °/s |
| `logiciel/bras-gestes/src/bras/protocole.ts` | Ligne envoyée : `A base épaule coude poignet pouce index majeur annulaire auriculaire` ; `R` = repos ; envoi seulement si un angle change d'au moins 1° |
| `logiciel/bras-gestes/src/bras/useLienUsb.ts` | Connexion USB (Web Serial, 115 200 bauds) |
| `logiciel/bras-gestes/src/bras/Bras3D.tsx` | Robot en 3D (Three.js) qui copie les gestes même sans robot branché |
| `logiciel/bras-gestes/src/useCamera.ts` | Webcam + MediaPipe |
| `logiciel/bras-gestes/src/App.tsx` | Boucle principale, pause (<kbd>Espace</kbd>), affichage des images/s |
| `firmware/bras_gestes/protocole.h` | Lecture et vérification de chaque ligne (testable sur ordinateur) |
| `firmware/bras_gestes/limites.h` | Canaux, limites, repos des 9 servos |
| `firmware/bras_gestes/bras_gestes.ino` | 9 servos via PCA9685, au plus 3° toutes les 10 ms, 500-2500 µs (`US_MIN`/`US_MAX` de `limites.h`) |
| `firmware/tests_bras_gestes/test_protocole.cpp` | Tests du protocole (C++ sur ordinateur) |

**Installer et lancer la page** (Chrome ou Edge sur ordinateur, Node.js installé) :

```bash
cd E-02-bras-main/logiciel/bras-gestes
npm install          # installe les dépendances et copie le moteur MediaPipe dans public/mediapipe
curl -L -o public/modeles/hand_landmarker.task https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/1/hand_landmarker.task
npm run dev          # puis ouvrir http://localhost:5173
npm test             # tests Vitest : doigts, poignet, bras, filtre, vitesse, message, limites identiques
# sans npm install (Node ≥ 22.18) : voir logiciel/verif_tests_sans_npm/LISEZMOI.md
```

**Firmware** : Arduino IDE ou `arduino-cli`, carte « ESP32 Dev Module », bibliothèque
**Adafruit PWM Servo Driver Library** (version 3.0.3 utilisée pour la compilation de vérification).

```bash
# depuis E-02-bras-main/
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/bras_gestes
g++ -std=c++17 -o test firmware/tests_bras_gestes/test_protocole.cpp && ./test
```

**Commandes au Moniteur série** (115 200 bauds, fin de ligne « Nouvelle ligne ») :

| Envoi | Effet |
|---|---|
| `A 90 90 90 90 20 20 20 20 20` | 9 angles (ordre : base, épaule, coude, poignet, pouce, index, majeur, annulaire, auriculaire) |
| `R` | Retour en position de repos |
| Toute autre ligne, ou un angle hors limites | « Commande refusée », rien ne bouge |

**Étapes d'utilisation (d'après le README d'origine) :**
1. **Page seule**, sans matériel : activer la caméra, le dessin et le robot 3D suivent la main.
2. **ESP32 + PCA9685 + un seul servo, rien d'attaché** : `A 90 90 90 90 20 120 20 20 20` doit faire tourner
   le servo de l'index ; `A 90 90 90 90 20 200 20 20 20` doit être **refusé**.
3. **Calibrer chaque doigt** : `R` (doigts à 20°), attacher le fil doigt droit, augmenter l'angle petit à
   petit jusqu'au doigt **fermé sans forcer**, noter ce max ; recopier les limites dans `limites.h`
   **et** `reglages.ts` (le test vérifie), téléverser de nouveau.
4. **Piloter** : fermer le Moniteur série (un seul programme peut ouvrir le port USB), « Connecter le
   bras (USB) », main paume face à la caméra à ≈ 50 cm, bien éclairée.

Réglages : `FILTRE.coupureMin` plus bas = plus stable au repos ; `FILTRE.beta` plus haut = moins de retard
en mouvement ; `PLAGES` pour adapter les mesures à la main et à la distance de la caméra.

### 10.5 Incohérence connue et plan d'harmonisation

**Les deux programmes de la carte PCA9685 ne parlaient pas le même « câblage ».** Le tableau ci-dessous
décrit la situation **avant** l'harmonisation (code d'origine de `bras-gestes`). Les étapes 1 et 2 du plan
ont été faites le 19/12/2026 (voir « État de l'harmonisation » plus bas).

| Point | `firmware/main_robotique_pca9685` (main, potentiomètres, gant) | `firmware/bras_gestes` (caméra) |
|---|---|---|
| Doigts | Canaux **0 à 4** (pouce → auriculaire), tableau `CANAL` | Canaux **4 à 8** (pouce → auriculaire), tableau `CANAUX` |
| Poignet | Canal **5** (réservé) | Canal **3** |
| Base, épaule, coude | Pas encore prévus | Canaux **0, 1, 2** |
| Impulsions | **500-2500 µs** pour 180° (`US_MIN`, `US_MAX`), comme la fiche des servos diymore | **500-2400 µs** (`500 + angle/180 × 1900` dans `ecrireAngle`) |
| Unité des doigts | % + calibration (angle ouvert / fermé) en mémoire Preferences | Angle de servo entre `LIMITE_MIN` et `LIMITE_MAX` écrits dans le code |
| Douceur | `vitesse` en % par pas de 20 ms | 3° toutes les 10 ms (300 °/s) |

**Ce qui se passerait sans harmonisation** (main câblée pour les potentiomètres, programme caméra
téléversé) : la commande « base » ferait bouger le **pouce**, « épaule » l'index, « coude » le majeur,
« poignet » l'annulaire, « pouce » l'auriculaire, et « index » le **poignet** ; les limites de sécurité
seraient appliquées aux mauvais servos (par exemple la plage 10-170° de la base appliquée au pouce, qui
peut tirer un doigt en butée et casser le fil). L'écart d'impulsions ajoute une erreur d'angle qui
grandit avec l'angle : à 180° demandé, 2400 µs au lieu de 2500 µs, soit ≈ 9° de moins
(calcul : [`docs/calculs.md`](docs/calculs.md) §6).

**Plan proposé (à valider par l'équipe, puis à faire dans cet ordre) :**

1. **Une seule table de canaux pour tout le bras**, en gardant celle de la main, déjà câblée et
   documentée : 0-4 doigts, 5 poignet, puis **6 coude, 7 épaule, 8 base** (9 et 10 libres pour une
   épaule à 2-3 axes). Dans `bras_gestes`, seule la ligne `CANAUX` de `limites.h` change :
   `{8, 7, 6, 5, 0, 1, 2, 3, 4}`. L'ordre des angles dans le message USB **ne change pas** (la page
   n'est pas touchée), grâce à cette table d'indirection déjà prévue dans le code.
2. **Une seule loi d'impulsion : 500-2500 µs**, celle des servos achetés. Dans `bras_gestes.ino`,
   `ecrireAngle()` deviendrait `500 + angle / 180 × 2000`. Vérifier la course réelle à l'essai E1 et
   garder la même valeur dans les deux programmes (idéalement dans un petit fichier commun `servos.h`).
   Les MG996R du bras ont souvent une course différente : la vérifier aussi.
3. **Mêmes limites des doigts** : après l'essai E4 (calibration fil attaché), recopier les angles
   « ouvert » et « fermé » de chaque doigt dans `LIMITE_MIN` / `LIMITE_MAX` de `limites.h` **et** dans
   `reglages.ts` (le test `limites-identiques` le vérifie). Si un doigt a un angle « ouvert » plus grand
   que l'angle « fermé », mettre `inverse: true` pour lui dans `reglages.ts`.
4. **Essai C2 après chaque changement** : 9 servos **sans rien d'attaché**, envoyer un angle à la fois au
   Moniteur série et vérifier que c'est le bon servo qui bouge, dans le bon sens.
5. **À terme : un seul firmware à trois modes** (`m` potentiomètres, `g` gant, et un mode caméra qui lit
   les lignes `A …` / `R`), en réutilisant `protocole.h`. On évite ainsi de reflasher l'ESP32 et de se
   tromper de programme. À décider quand le bras (phases 2 à 4) sera monté.

**État de l'harmonisation (19/12/2026) :**

| Étape | État |
|---|---|
| 1. Table de canaux commune | **Fait** : `CANAUX = {8, 7, 6, 5, 0, 1, 2, 3, 4}` dans `firmware/bras_gestes/limites.h` ; commentaire de la table complète ajouté dans `main_robotique_pca9685` (son code n'a pas changé : doigts 0-4, poignet 5). Message USB et page web inchangés. |
| 2. Loi d'impulsion commune 500-2500 µs | **Fait** : `US_MIN = 500` et `US_MAX = 2500` dans `limites.h`, utilisés par `ecrireAngle()` ; mêmes valeurs que dans `main_robotique_pca9685`. Pas de fichier `servos.h` commun : l'Arduino IDE ne compile pas un fichier situé hors du dossier du programme ; les valeurs sont donc écrites aux deux endroits, avec un commentaire qui le rappelle. |
| 3. Mêmes limites des doigts | **À faire** après l'essai E4 (calibration fil attaché). |
| 4. Essai C2 | **À faire** à l'arrivée du matériel, avant de brancher le moindre fil sur un doigt. |
| 5. Firmware unique à trois modes | À décider en phase 2-4. |

Compilation de `bras_gestes` après le changement : voir la section 12.2.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Durées : **estimations** à ajuster par l'équipe ; dates réelles **à compléter**.

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 1 | Simulation Wokwi (main, gant) | E0, G0 | — | **Fait** |
| 2 | Page caméra seule, sans robot | La page suit la main ; C4 noté (images/s) | 1 séance | Ordinateur + webcam |
| 3 | Réception du matériel, 1 servo | E1, C1 | 1 séance | Commande du matériel |
| 4 | 5 servos de la main, alimentation | E2 | 1 séance | Étape 3 |
| 5 | Impression et montage de la main (PETG) | Doigts qui plient sans frottement | 2 à 4 semaines | Imprimante 3D (à confirmer) |
| 6 | Calibration fil attaché | E4 | 1 séance | Étape 5 |
| 7 | Fluidité, charge, endurance (potentiomètres) | E3, E5, E6 | 2 séances | Étape 6 |
| 8 | Gant | G1 à G6 | 2 à 3 semaines | Capteurs de flexion, 2ᵉ ESP32 |
| 9 | **Harmonisation** des programmes (section 10.5) | C2 réussi | 1 séance | Étape 6 (angles calibrés) |
| 10 | Caméra → main | C3, C5, C6, C7 sur les doigts et le poignet | 1 à 2 séances | Étape 9 |
| 11 | Poignet, coude, épaule (phases 2 à 4) | Bras complet qui suit la main | ≈ 1 à 2 mois | MG996R, alimentation 6 V / 10 A |
| 12 | Mesures finales et démonstration | Tableau des mesures promises rempli | 2 séances | Étape 11 |

Jalons : démonstration devant les encadrants (date **à compléter**).

## 12. Essais

### 12.1 Main et gant

| N° | Essai | Résultat attendu | Statut |
|---|---|---|---|
| E0 | Simulation Wokwi : gestes, manuel, vitesse | Tout fonctionne | **Fait** |
| E1 | 1 servo seul, sans fil : course réelle, arrêt `x` | 180° pour 500-2500 µs, arrêt immédiat | À faire |
| E2 | 5 servos sans fil, alimentation 6 V : courant | Pas de chute de tension, ESP32 stable | À faire |
| E3 | Fluidité : gestes et potentiomètres | Pas de saccade, pas de tremblement au repos | À faire |
| E4 | Calibration de chaque doigt, fil attaché | Doigt tendu à 0 %, plié à 100 %, servo silencieux | À faire |
| E5 | Charge : masses croissantes | Mesurer la charge maximale par type de prise | À faire |
| E6 | Endurance : 100 cycles ouvert / fermé | Pas de fil qui glisse, servos tièdes | À faire |
| G0 | Gant seul sur Wokwi (potentiomètres) : calibration, mesures en % | 0 / 50 / 100 % aux bonnes positions | **Fait** |
| G1-G6 | Gant : capteurs, calibration, liaison ESP-NOW, gant + main, perte du gant | Voir [`docs/gant.md`](docs/gant.md) | À faire |

Fiches à remplir : [`docs/essais.md`](docs/essais.md).

### 12.2 Commande par caméra (C0 à C7)

| N° | Essai | Résultat attendu | Statut |
|---|---|---|---|
| C0 | Vérifications logicielles : compilation du firmware, tests du protocole, tests de la page | Compile ; tous les tests passent | **Partiel** : compilation du firmware **réussie** le 19/12/2026, refaite le même jour avec le même résultat (318 905 octets, 24 % de la mémoire programme) ; 16 tests de la page **réussis** avec Node 24 et un mini-remplaçant de Vitest ([`logiciel/verif_tests_sans_npm/`](logiciel/verif_tests_sans_npm/)), vrai Vitest non lancé ; tests C++ du protocole **non exécutés** (pas de g++ pour ordinateur sur le poste). **Après l'harmonisation (19/12/2026)** : compilation de nouveau **réussie** (318 905 octets, 24 % ; 24 864 octets de RAM, 7 %) ; le test du protocole compile (syntaxe vérifiée avec le compilateur de l'ESP32), sans être exécuté (détail : [`docs/essais.md`](docs/essais.md)) |
| C1 | 1 servo seul, Moniteur série : commandes valides et refusées | Mouvement doux ; « Commande refusée » hors limites | À faire |
| C2 | 9 servos sans rien d'attaché : chaque angle va au bon servo | Bonne correspondance avec la table commune : 0-4 doigts, 5 poignet, 6 coude, 7 épaule, 8 base (section 10.5) | À faire |
| C3 | Fluidité au repos et en mouvement | Pas de tremblement main immobile, pas de saccade | À faire |
| C4 | Images traitées par seconde | ≥ 15 images/s ; noter la valeur et l'ordinateur | À faire |
| C5 | Retard main → robot (vidéo) | Mesuré ; objectif ≤ 200 ms | À faire |
| C6 | Précision des angles (rapporteur) | Écart ≤ 10° par servo | À faire |
| C7 | Main perdue, pause, câble débranché | Le bras se fige à chaque fois | À faire |

## 13. Sécurité

- Interrupteur d'arrêt d'urgence sur le + des servos, toujours à portée de main.
- Touche `x` : coupe le signal de tous les servos.
- Calibrer **avant** d'attacher les fils : un servo qui tire un doigt déjà fermé force, chauffe et peut
  casser le fil ou ses engrenages.
- Ne pas mettre ses doigts dans la main robot pendant les essais.
- Jamais d'alimentation 12 V sur les servos (ils grilleraient).

### Sécurité propre au mode caméra

- <kbd>Espace</kbd> : pause, le bras reste immobile. Main hors de l'image plus de 300 ms : le bras se fige.
  Plus aucune commande pendant 3 s : l'ESP32 l'annonce et le bras reste immobile.
- Ces arrêts sont **logiciels** : l'interrupteur d'arrêt d'urgence sur le + des servos reste obligatoire
  et à portée de main de l'opérateur, qui regarde l'écran **et** le robot.
- Le bras complet (base, épaule, coude) bouge plus vite et plus fort que la main seule : zone dégagée
  autour du robot (rayon : longueur du bras + 20 cm), personne dans cette zone pendant les essais.
- Avant toute connexion, vérifier que le programme téléversé correspond au câblage (section 10.5).
- Au démarrage, l'ESP32 envoie **immédiatement** la position de repos à tous les servos : la première
  mise sous tension se fait **palonniers démontés** ou fils non attachés.

## 14. Coût, énergie et impact

**Coût de fabrication (estimation, aucun prix payé n'est encore connu).** 1 USD ≈ 177,7 FDJ.

| Poste | Estimation (USD) | Estimation (FDJ) |
|---|---|---|
| Électronique de la main (kit ESP32, PCA9685, 6 servos 15 kg, potentiomètres, condensateur) | ≈ 60 à 100 | ≈ 10 700 à 17 800 |
| Alimentation 6 V / 10 A + adaptateur + interrupteur | ≈ 12 à 25 | ≈ 2 100 à 4 400 |
| Mécanique (PETG ≈ 1 à 1,5 kg, fil, vis) | ≈ 25 à 45 | ≈ 4 400 à 8 000 |
| Gant (2ᵉ ESP32, 5 capteurs de flexion, résistances, gant, batterie) | ≈ 35 à 60 | ≈ 6 200 à 10 700 |
| Bras pour le mode caméra (3 MG996R, câble USB) | ≈ 22 à 45 | ≈ 3 900 à 8 000 |
| **Total** | **≈ 150 à 275** | **≈ 27 000 à 49 000** |

Ces fourchettes sont des ordres de grandeur de prix en ligne, **hors frais de port et de douane** vers
Djibouti. Budget réel et fournisseurs : **à compléter** (voir [`docs/materiel.md`](docs/materiel.md)).

**Coût d'utilisation (estimation).** Une séance de 2 h en mode caméra : servos ≈ 15 W en moyenne
(6 V × ≈ 2,5 A) + ordinateur portable ≈ 45 W → ≈ 60 W × 2 h ≈ **0,12 kWh**, soit ≈ 0,12 × 0,28 ≈
0,034 USD ≈ **6 FDJ** par séance au tarif de 2022. L'énergie n'est pas un frein ; le vrai coût est
le matériel et le temps de mise au point.

**Impact.** Projet d'exploration : pas d'économie d'énergie attendue. Ce qu'il apporte :
- une formation concrète à la commande de moteurs, à la vision par ordinateur et à la sécurité des
  systèmes en mouvement, directement réutilisée pour les bras du projet principal ;
- une main à bas coût réparable sur place (pièces imprimées, servos standard) ;
- à plus grande échelle, la même chaîne « caméra → angles → servos » sert à la téléopération (manipuler
  à distance dans un lieu chaud ou dangereux), à la rééducation ou à l'enseignement de la langue des
  signes : ce sont des **pistes**, pas des résultats du projet.

## 15. Entretien et durabilité

| Contrainte | Effet attendu | Parade prévue |
|---|---|---|
| Chaleur (local fermé très chaud en été) | PLA qui ramollit, élastiques qui fatiguent, servos qui chauffent | Pièces en PETG ; passer aux 2 fils ; aucun servo en butée (calibration) ; pause si un servo est chaud au toucher |
| Poussière | Frottement dans les articulations et les canaux des fils, objectif de la webcam sale | Housse quand le robot ne sert pas ; nettoyage au pinceau sec ; essuyer la webcam |
| Air salin | Oxydation des contacts Dupont, du bornier, des vis | Stockage à l'intérieur ; bornier à vis plutôt que Dupont pour la puissance ; vis inox si possible ; contrôle visuel mensuel |
| Usure | Fils de pêche (frottement), élastiques, engrenages des servos | Remplacer un fil effiloché ; garder un servo et 5 m de fil de rechange ; endurance contrôlée par E6 |
| Électronique | Faux contacts, condensateur | Vérifier le serrage du bornier et la masse commune avant chaque séance |

Entretien proposé : avant chaque séance, contrôle visuel des fils et du câblage, essai `R` palonniers
libres si quelque chose a été démonté ; chaque mois, tension des fils et état des élastiques.
Fréquences à ajuster après les essais (**à compléter**).

## 16. Résultats et conclusion

**Ce qui est fait :** la mécanique est choisie, les programmes de la main (simulation et PCA9685), du gant
et de la commande par caméra sont écrits ; la simulation Wokwi de la main (E0) et du gant (G0) a réussi ;
le firmware caméra a été compilé et les 16 tests de la page passent (C0, résultat exact et limites de cette
vérification dans [`docs/essais.md`](docs/essais.md)).

**Ce qui n'est pas encore fait :** aucun essai sur le matériel (pas encore reçu), aucune pièce imprimée,
pas de mesure du retard, de la précision des angles ni des images par seconde. Les valeurs chiffrées
du rapport sont donc toutes des **estimations**.

**Écart estimations / mesures :** **à compléter** après les essais E1 à E6, G1 à G6 et C1 à C7.

**Suite :** canaux et impulsions harmonisés le 19/12/2026 (section 10.5) ; essai C2, puis relier la caméra à la main avant de
construire le bras. Pistes du README d'origine : saisir un objet en surveillant le courant du servo
(capteur INA219) pour ne pas l'écraser, enregistrer et rejouer un geste, faire « dire » des lettres de
la langue des signes à la main.

## 17. Journal d'avancement

| Date | Avancement |
|---|---|
| 2026 | Choix de la mécanique (tendons, InMoov), de l'ESP32 et du PCA9685 |
| 2026 | Programme écrit et testé sur Wokwi (5 doigts, gestes, manuel, vitesse) |
| 2026 | Matériel choisi et validé ; alimentation 12 V et chargeur de voiture écartés |
| Déc. 2026 | Version PCA9685 : filtre, calibration en mémoire, arrêt logiciel ; rapport du projet |
| 11/12/2026 | Gant conçu ([`docs/gant.md`](docs/gant.md)) : programme du gant et mode gant de la main écrits et compilés, pas encore essayés |
| 19/12/2026 | Commande par caméra (`bras-gestes`) reprise dans ce dossier (`logiciel/bras-gestes/`, `firmware/bras_gestes/`), incohérence de canaux signalée et plan d'harmonisation ; rubriques du modèle ajoutées. Programmes existants inchangés. Puis rapport rangé dans l'ordre des 18 rubriques du modèle (caméra : sections 3.2, 4, 10.4 ; harmonisation : 10.5) ; tests de la page exécutés (16/16, voir 12.2) ; calcul du couple du bras ajouté (section 6). |
| 19/12/2026 | **Harmonisation** des canaux et des impulsions (section 10.5, étapes 1 et 2) : `bras_gestes` utilise la table commune (0-4 doigts, 5 poignet, 6 coude, 7 épaule, 8 base) et 500-2500 µs. Compilation réussie. Restent l'étape 3 (limites après E4) et l'essai C2. |

**Prochaines étapes :**

1. Confirmer l'imprimante 3D du fablab et imprimer un premier doigt.
2. À l'arrivée du matériel : essais E1 et E2, puis calibration (E4).
3. Gant : commander les capteurs de flexion et le 2ᵉ ESP32, tester le programme du gant seul sur Wokwi, puis essais G1 à G6.
4. Poignet (canal 5), puis coude et épaule. Voir aussi [`bras-gestes` dans le dépôt personnel](https://github.com/hamdiahmedmoussa/engineering-project/tree/claude/projets-ingenierie/bras-gestes)
   (même bras, piloté par webcam) : numéros de canaux harmonisés le 19/12/2026 (section 10.5).

> **Note (19/12/2026) :** le code `bras-gestes` est maintenant copié dans ce dossier :
> [`logiciel/bras-gestes/`](logiciel/bras-gestes/) (page web) et [`firmware/bras_gestes/`](firmware/bras_gestes/)
> (ESP32). Voir les sections 3.2, 4, 10.4 et 10.5.

## 18. Références et licences

| Référence | Usage | Licence / remarque |
|---|---|---|
| Code `bras-gestes` : dépôt GitHub public `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`, dossier `bras-gestes/` | Commande par caméra (sections 3.2, 4, 10.4) | Écrit pour ce projet ; licence du dépôt : **à compléter** |
| InMoov, Gaël Langevin (inmoov.fr) | Main et avant-bras à tendons | Creative Commons BY-NC (non commercial, citer l'auteur) |
| Google MediaPipe Hand Landmarker (ai.google.dev/edge/mediapipe/solutions/vision/hand_landmarker) et paquet `@mediapipe/tasks-vision` | Repérage des 21 points de la main, modèle `hand_landmarker.task` | Apache 2.0 |
| G. Casiez, N. Roussel, D. Vogel, « 1 € Filter: A Simple Speed-based Low-pass Filter for Noisy Input in Interactive Systems », CHI 2012 | Filtre des angles | Article scientifique |
| Adafruit PWM Servo Driver Library | Commande du PCA9685 | BSD |
| NXP, fiche technique du PCA9685 | Résolution 12 bits, fréquence, adresse I²C | — |
| Espressif, documentation ESP32 / ESP-NOW | Microcontrôleur, liaison du gant | — |
| React, Three.js, @react-three/fiber, Vite, Vitest | Page web et robot 3D | MIT |
| Web Serial API (Chrome, Edge) | Liaison USB page → ESP32 | Fonction du navigateur |
| Africa Energy Portal | Prix du kWh à Djibouti (≈ 28 cents de dollar, 2022) | — |
| Fiches des servos diymore 15 kg et MG996R (vendeurs) | Couple, course 500-2500 µs | Valeurs vendeur, à vérifier à l'essai E1 |
