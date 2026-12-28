# E-06 · Le drone piloté par les doigts

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py e06`.*

Rapport de projet · Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie II (exploration scientifique) du dossier de présentation.

> **Question posée :** peut-on piloter un appareil volant d'un simple geste de la main ?

| Phase | Partie | Statut |
|---|---|---|
| **1** | **Simulateur 3D** piloté par la webcam (vision MediaPipe + simulation) | **Réalisé en logiciel** (code repris, logique vérifiée 15/15) ; essais de mesure à faire |
| 2 | Passerelle PC → mini-drone réel (DJI Tello) | **Écrite** le 28/12/2026, essayée avec un faux drone ; jamais avec un vrai Tello |
| 3 | Gestes → vrai drone, mesures en vol, démonstration | À faire (après vérification de la réglementation) |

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
9. [Fabrication et mise en œuvre](#9-fabrication-et-mise-en-œuvre) (détail : [`docs/fabrication.md`](docs/fabrication.md))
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
| Code et titre | **E-06 · Le drone piloté par les doigts** |
| Catégorie | II · Projets d'exploration scientifique |
| Statut dans le dossier | « Conception en cours » ; faisabilité **élevée** (« simulateur déjà réalisé ») |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Date de début | Simulateur déjà réalisé avant la rédaction du dossier ; date exacte **à compléter** |
| Date visée de fin | **À compléter** (dates de présentation et de soutenance) |
| Budget estimé | ≈ 250-290 $, soit ≈ 44 000-51 500 FDJ (estimation, [`docs/materiel.md`](docs/materiel.md)) |
| Budget réel | **À compléter** |
| Origine du code | Dossier `drone-gestes/` du dépôt public `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`, copié dans [`logiciel/drone-gestes/`](logiciel/drone-gestes/) le 19/12/2026 |

## 2. Problème et contexte

**Le défi** (dossier de présentation) : reconnaître les gestes de façon fiable et garantir la sécurité du vol.

Piloter un drone demande d'habitude une radiocommande à deux manches et un apprentissage. Une commande
**sans contact**, par gestes, est plus intuitive et sert dans des cas où l'on ne peut pas tenir une
télécommande (mains occupées, gants, démonstration au public). Mais elle pose deux vraies questions
d'ingénieur, que ce projet veut **mesurer** :

1. **La fiabilité** : une caméra peut mal lire un doigt (main floue, contre-jour). Un geste mal compris
   peut faire monter un drone au lieu de le poser.
2. **Le temps de réponse** de toute la chaîne caméra → logiciel → liaison radio → moteurs. Trop lent,
   le drone continue sa course et devient dangereux.

**Pourquoi à Djibouti** : c'est un projet d'exploration (catégorie II) qui transforme une notion du cours
(chaîne d'acquisition, traitement du signal, asservissement, temps de réponse d'un système) en
démonstration mesurée, avec très peu de matériel. Il a été choisi aussi pour son coût faible : l'essentiel
se fait sur un PC, et l'électricité consommée est négligeable (≈ 4,5 FDJ par séance, rubrique 14) alors que
le kWh coûte ≈ 28 cents de dollar à Djibouti (Africa Energy Portal, 2022). Le contexte local impose aussi
des contraintes : chaleur (batteries LiPo), poussière (moteurs), et une réglementation des drones à vérifier
dans une ville qui accueille un aéroport international et plusieurs bases militaires.

**Ce qui existe déjà**

| Existant | Ce qu'il fait | Ce que le projet apporte |
|---|---|---|
| Drones grand public avec « gestes » (selfie, paume) | Quelques gestes fixes, sans mesure ni réglage | Chaîne ouverte, réglable, mesurée (temps de réponse, taux d'erreur) |
| Démonstrations open source MediaPipe + Tello (GitHub) | Pilotage par gestes, souvent sans sécurités | Règles de sécurité explicites (poing prioritaire, main perdue, urgence), simulateur pour s'entraîner sans risque |
| Simulateurs de vol (Gazebo, AirSim) | Physique réaliste, mais lourds à installer | Simulateur léger dans le navigateur, testé automatiquement |

## 3. Objectif et cahier des charges

**Objectif :** piloter un mini-drone (décoller, se déplacer, atterrir) par des gestes de la main filmés par
une webcam, après validation dans un simulateur 3D, et mesurer le temps de réponse et le taux de gestes mal
interprétés.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Gestes reconnus | 5 : main ouverte (décoller / rester), main inclinée (gauche / droite), index (monter), deux doigts (descendre), poing (atterrir) | Essai S1 |
| Taux de gestes mal interprétés | ≤ 5 % par geste en lumière normale ; aucun poing manqué | Essais S1, S2, D5 |
| Temps de réponse geste → mouvement | < 0,5 s en simulation ; < 0,8 s avec le vrai drone (estimations : 0,28-0,42 s et 0,4-0,8 s) | Essais S3, D4 |
| Geste de sécurité (poing → atterrir) | Confirmé en 0,08 s ; début de descente < 0,3 s en simulation, < 0,5 s en vrai | Essais S3, D4 |
| Main perdue | Atterrissage automatique après 0,8 s sans main | Essai S4 |
| Arrêt d'urgence | Touche Espace / bouton rouge, prioritaire sur tout | Essais S5, D2 |
| Entraînement sans risque | Simulateur 3D qui obéit aux mêmes commandes que le vrai drone | Essai S0 |
| Vie privée | L'image de la caméra reste sur le PC (rien n'est envoyé sur internet) | Lecture du code (`useCamera.ts`) |

**Contraintes**
- **Budget** : faible (≈ 250-290 $ estimés), le simulateur ne coûte rien si un PC et une webcam sont disponibles.
- **Masse du drone** : moins de 250 g (Tello ≈ 80 g).
- **Lieu** : vol **en intérieur uniquement**, salle fermée et climatisée d'au moins 4 m × 4 m.
- **Climat** : chaleur (batteries chargées et utilisées en dessous de 40 °C), poussière (nettoyage des moteurs).
- **Sécurité** : protège-hélices, distances, encadrement (rubrique 13).
- **Réglementation** : vérifier les règles des drones à Djibouti **avant l'achat** (point de vigilance du dossier).
- **Délai** : à compléter.

## 4. Principe de fonctionnement

### Schéma bloc

```
 Main de l'opérateur
        │  (lumière)
        ▼
 Webcam 30 images/s ──► MediaPipe Hand Landmarker ──► 21 points de la main (x, y)
                                                          │
                                                          ▼
                                   reconnaitre.ts : doigts tendus ? inclinaison ?
                                                          │  geste brut (à chaque image)
                                                          ▼
                              stabiliser.ts : confirmation 0,2 s (poing 0,08 s), main perdue 0,8 s
                                                          │  geste confirmé → commande (vertical, latéral, décoller, atterrir)
                                                          ▼
           Clavier / bouton d'urgence ──► pilotage.ts : priorités (urgence > clavier > main perdue > main)
                                                          │  commande finale
                                  ┌───────────────────────┴───────────────────────┐
                                  ▼                                               ▼
                 simulateur.ts + Scene.tsx (phase 1)               passerelle Python (phase 2)
                 drone 3D avec inertie, pièce limitée              WebSocket → règles → Wi-Fi UDP → Tello
```

### La vision : 21 points de la main

MediaPipe (Google) est un réseau de neurones déjà entraîné qui trouve, sur chaque image, 21 points de la main :
le poignet (0), puis 4 points par doigt (base, deux articulations, bout). Le programme n'utilise pas
d'intelligence artificielle de plus : il fait de la **géométrie** sur ces points.

- **Doigt tendu** si le bout est nettement plus loin du poignet que l'articulation du milieu
  (`d(poignet, bout) > 1,15 × d(poignet, PIP)`). Le pouce n'est pas utilisé (difficile à lire de face).
- **Geste** selon le nombre de doigts tendus : 4 → main ouverte ; 0 → poing ; index seul → index ;
  index + majeur → deux doigts ; autre → « inconnu » (le drone reste sur place).
- **Inclinaison** : angle de la ligne poignet → base du majeur. Zone morte de 12° (pas de dérive quand la main
  tremble), vitesse maximale à 40°.

### Stabilisation : ne pas obéir à une seule image

La caméra fournit ≈ 30 images par seconde ; sur une image, la détection peut se tromper. Un nouveau geste
n'est accepté que s'il est vu **0,2 s sans interruption** (≈ 6 images). Le poing, geste de sécurité, est
accepté en **0,08 s**. Si aucune main n'est vue pendant **0,8 s**, l'atterrissage est demandé. C'est un filtre
temporel simple, un compromis entre temps de réponse et fiabilité, que les essais doivent chiffrer.

### Le drone simulé

Quatre phases : posé → décollage (jusqu'à 1 m) → en vol → atterrissage → posé. La vitesse ne suit pas la
consigne instantanément : elle la rejoint comme un **système du premier ordre**,

```
v(t + dt) = v(t) + (v_consigne − v(t)) × (1 − e^(−k·dt)),   k = 4 s⁻¹, soit τ = 0,25 s
```

ce qui imite l'inertie d'un vrai drone. Le drone reste dans une pièce de 6 m × 2,5 m.

### Le vrai drone (phase 2)

Le Tello reçoit des commandes texte en UDP par son propre Wi-Fi (`takeoff`, `land`, `emergency`,
`rc gauche/droite avant/arrière haut/bas rotation`, chaque valeur entre −100 et 100). Il tient sa position seul
grâce à un capteur de flux optique et à sa centrale inertielle. Le navigateur ne pouvant pas envoyer d'UDP,
une petite passerelle Python fera le lien (rubrique 10).

## 5. Choix de conception

| Question | Options étudiées | Critères | Retenu | Pourquoi |
|---|---|---|---|---|
| Détection de la main | MediaPipe Hand Landmarker ; OpenCV (couleur de peau, contours) ; gant à capteurs | Fiabilité, coût, sans contact | **MediaPipe** | Modèle entraîné fiable, gratuit, fonctionne hors ligne, aucun matériel en plus ; OpenCV « couleur de peau » échoue selon la lumière et la couleur de peau ; un gant n'est plus « sans contact » |
| Où tourne la vision | Navigateur (JavaScript) ; Python sur PC ; carte embarquée (Raspberry Pi) | Simplicité, vie privée, affichage 3D | **Navigateur** | Pas d'installation pour l'utilisateur, affichage 3D facile (Three.js), image jamais envoyée sur internet, tests automatiques |
| Reconnaissance du geste | Règles géométriques ; classifieur appris | Explicable, testable | **Règles géométriques** | Chaque décision s'explique et se teste ; suffit pour 5 gestes |
| Anti-erreurs | Obéir à chaque image ; vote sur N images ; durée de confirmation | Simplicité, temps de réponse connu | **Durée de confirmation** (0,2 s, poing 0,08 s) | Retard connu et réglable, sécurité privilégiée pour le poing |
| Simulateur | Gazebo / AirSim ; simulateur maison dans le navigateur | Installation, légèreté | **Maison (Three.js)** | Tourne sur n'importe quel PC, testé automatiquement, mêmes commandes que le vrai drone |
| Mini-drone | DJI Tello ; Crazyflie 2.1 ; ESP-Drone (ESP32) ; drone > 250 g | Sécurité, prix, programmable, tient sa position | **DJI Tello** | ≈ 80 g, protégé, SDK simple, se stabilise seul en intérieur, ≈ 100-130 $ (comparaison dans [`docs/materiel.md`](docs/materiel.md)) |
| Liaison navigateur → drone | WebSocket vers passerelle Python ; tout réécrire en Python | Réutiliser le code testé | **Passerelle Python** (sans bibliothèque) | Les modules `gestes/` se réutilisent tels quels ; la passerelle reste petite et ajoute ses propres sécurités |

**Écarté (pour ne pas reposer la question)** : vol à l'extérieur (vent, chaleur, réglementation) ;
drones de course FPV (trop rapides) ; gant à capteurs de flexion (déjà étudié dans le projet E-02, et ne répond
pas à la question « sans contact ») ; commande du pouce (mal vu de face).

## 6. Dimensionnement et calculs

Résumé ; détail, hypothèses et formules dans [`docs/calculs.md`](docs/calculs.md). **Toutes ces valeurs sont des estimations.**

| Grandeur | Estimation | Commentaire |
|---|---|---|
| Temps de réponse en simulation | ≈ 0,28-0,42 s (poing ≈ 0,16-0,30 s) | Dominé par la confirmation volontaire de 0,2 s |
| Temps de réponse avec le Tello | ≈ 0,4-0,8 s | + envoi toutes les 50 ms, Wi-Fi, réaction des moteurs |
| Vitesse latérale à 26° d'inclinaison | 50 % de la vitesse maximale | `(26 − 12) / (40 − 12)` |
| Distance d'arrêt, simulateur à pleine vitesse | ≈ 0,8 m | `v × L + v × τ` |
| Distance d'arrêt, Tello limité à 30 % | ≈ 0,45 m | D'où opérateur à 2 m et zone de 4 m × 4 m |
| Nombre de gestes pour mesurer un taux de 5 % ± 3 % | ≈ 203 par condition → 250 retenus | Marge à 95 % |
| Énergie d'une batterie Tello | ≈ 4,2 Wh, ≈ 19 W en vol | 3 batteries pour une séance de 2 h |
| Coût électrique d'une séance de 2 h | ≈ 4,5 FDJ | PC 45 W + recharges |

## 7. Matériel (nomenclature)

Détail (caractéristiques, rôle, alternatives, matériel à éviter) : [`docs/materiel.md`](docs/materiel.md).

| Pièce | Qté | Rôle | Prix estimé | Où acheter | Statut |
|---|---|---|---|---|---|
| PC avec navigateur récent | 1 | Vision + simulateur + passerelle | 0 (existant) | — | À compléter : PC du fablab ou personnel |
| Webcam 640 × 480, 30 images/s | 1 | Filme la main | 0 à ≈ 30 $ | À compléter | À commander si pas de webcam intégrée |
| Mini-drone Ryze/DJI Tello | 1 | Drone piloté | ≈ 100-130 $ | À compléter (Djibouti ou en ligne) | À commander après la réglementation |
| Batteries Tello 1100 mAh | 2 | Rechange | ≈ 40 $ | À compléter | À commander |
| Lampe LED d'appoint (facultatif) | 1 | Lumière devant l'opérateur | ≈ 10 $ | À compléter | Facultatif |
| Hub de charge | 1 | Recharge | ≈ 15-20 $ | À compléter | À commander |
| Hélices et protège-hélices de rechange | 1 + 1 jeu | Pièces d'usure, sécurité | ≈ 16 $ | À compléter | À commander |
| Sac ignifugé LiPo | 1 | Charge et rangement sûrs | ≈ 12 $ | À compléter | À commander |
| Filet de protection ≈ 4 m × 3 m | 1 | Sépare l'opérateur de la zone de vol | ≈ 40 $ | À compléter | À compléter (disponible à l'université ?) |
| Ruban de marquage, seau de sable | 1 + 1 | Zone de vol, incendie de batterie | ≈ 5 $ | Fablab ? | À compléter |

**Outillage** : téléphone qui filme au ralenti (120-240 images/s), mètre ruban, thermomètre.

**Budget total estimé : ≈ 250-290 $ (≈ 44 000-51 500 FDJ). Budget réel : à compléter.**

**Matériel refusé** : drones de plus de 250 g, drones de course FPV et batteries 3S/4S, drones jouets sans SDK,
batteries et chargeurs de marque inconnue (raisons dans [`docs/materiel.md`](docs/materiel.md)).

## 8. Alimentation et câblage

Il n'y a pas de circuit électronique à câbler dans ce projet : tout passe par des appareils du commerce.

| Élément | Alimentation | Liaison | Protection |
|---|---|---|---|
| PC | Secteur ou batterie du portable | — | Prise avec terre |
| Webcam | USB 5 V du PC | USB | — |
| Tello | Batterie LiPo 1 cellule 3,8 V, 1100 mAh (≈ 4,2 Wh) | Wi-Fi 2,4 GHz, le PC se connecte au réseau `TELLO-XXXXXX` ; UDP port 8889 (commandes), 8890 (état), 11111 (vidéo, non utilisée) | Batterie d'origine, protège-hélices, commande `emergency` (coupe les moteurs) |
| Hub de charge | USB 5 V | — | Sac ignifugé, salle climatisée, surveillance |

**Arrêts d'urgence prévus (de la plus douce à la plus brutale)** :
1. Poing fermé → atterrissage.
2. Touche **Espace** ou bouton rouge du simulateur → atterrissage prioritaire sur tout.
3. Touche d'urgence de la passerelle (**Échap**) → commande `land` envoyée directement.
4. Deuxième appui sur la touche d'urgence → commande `emergency` : **les moteurs s'arrêtent net et le drone tombe**
   (à réserver au cas où le drone fonce vers une personne ; il ne pèse que ≈ 80 g).

Remarque : quand le PC est connecté au Wi-Fi du Tello, il n'a plus internet. Installer les bibliothèques et le
modèle MediaPipe **avant**, ou utiliser un PC avec deux cartes réseau.

## 9. Fabrication et mise en œuvre

Détail des étapes et réglages : [`docs/fabrication.md`](docs/fabrication.md).

Aucune pièce mécanique n'est à fabriquer pour la première démonstration. Les étapes sont :
1. installer et lancer le simulateur (Node.js 20.19+ ou 22.12+, `npm install`, modèle MediaPipe) ;
2. régler le poste de pilotage (distance 0,5-1 m, lumière devant l'opérateur, fond uni) ;
3. démarches avant l'achat (réglementation, salle, validation de la sécurité) ;
4. préparer la zone de vol (4 m × 4 m, ligne à 2 m, filet, sol texturé pour le capteur de flux optique) ;
5. préparer le drone (inspection, mise à jour, charge en salle climatisée) ;
6. préparer la passerelle Python (rien à installer à part Python).

**Pièce imprimée possible plus tard** : un support de webcam réglable en hauteur, à imprimer en **PETG**
(le PLA ramollit vers 55-60 °C, température atteinte dans une voiture ou au soleil à Djibouti). Plans : à faire
dans `plans/` si besoin.

Photos de chaque étape : `docs/photos/` (à compléter).

## 10. Programme

### Ce qui existe : le simulateur (`logiciel/drone-gestes/`)

Code repris du dépôt `hamdiahmedmoussa/Engineering-Project` (dossier `drone-gestes/`). Technologies :
React 19, TypeScript, Vite, Three.js (`@react-three/fiber`, `drei`), MediaPipe Hand Landmarker
(`@mediapipe/tasks-vision`). Tout tourne dans le navigateur.

| Fichier | Rôle |
|---|---|
| `src/gestes/reconnaitre.ts` | 21 points → geste → commande (doigts tendus, inclinaison, zone morte) |
| `src/gestes/stabiliser.ts` | Confirmation des gestes dans le temps, détection de la main perdue |
| `src/gestes/useCamera.ts` | Webcam + MediaPipe (carte graphique, sinon processeur), dessin des points de la main |
| `src/drone/simulateur.ts` | Le drone : phases, inertie, limites de la pièce |
| `src/pilotage.ts` | État partagé et **règles de priorité** : urgence > clavier > main perdue > main |
| `src/scene/Scene.tsx` | La pièce et le drone en 3D (voyant de couleur selon la phase, ombre au sol) |
| `src/useClavier.ts` | Clavier : secours et tests sans caméra |
| `src/App.tsx`, `src/styles.css` | Écran : tableau de bord, aide des gestes, caméra en miroir |
| `src/drone/liaison.ts` | Envoi des commandes à la passerelle, état du vrai drone |
| `src/**/*.test.ts` | 19 tests automatiques (vitest) |
| `scripts/copier-mediapipe.mjs` | Copie le moteur MediaPipe (`.wasm`) dans `public/mediapipe` après `npm install` |

**Gestes et commandes**

| Geste | Action |
|---|---|
| Main ouverte | Décoller, puis rester sur place |
| Main ouverte inclinée (plus de 12°) | Aller à gauche ou à droite (vitesse maximale à 40°) |
| Index levé | Monter |
| Deux doigts (V) | Descendre |
| Poing fermé | Atterrir |
| Autre position | Rester sur place |

Clavier : `Entrée` décoller, flèches pour se déplacer, **`Espace` = atterrissage d'urgence**.

**Lancer** (dans `logiciel/drone-gestes/`) :

```bash
npm install          # bibliothèques + copie du moteur MediaPipe
# télécharger le modèle (≈ 7,8 Mo, non publié dans ce dépôt) :
curl -L -o public/modeles/hand_landmarker.task \
  https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/latest/hand_landmarker.task
npm test             # 19 tests
npm run dev          # http://localhost:5173, puis « Activer la caméra »
```

Les réglages (angles, délais, vitesses) sont des constantes en haut de chaque fichier. Aucun mot de passe ni
fichier de configuration secret n'est nécessaire (pas de `config.h` dans ce projet).

**Vérification faite le 19/12/2026** : le dossier ne contient pas de lanceur sans npm (seul `npm test` existe).
Sans `npm install`, les 3 fichiers de tests ont été lancés par `bun test` (Bun 1.4.4) sur une copie de `src/` hors
dépôt, avec un module `vitest` de remplacement qui réexporte `bun:test` : **15 pass, 0 fail** (35 vérifications).
`npm test` (vitest), la compilation complète (`npm run build`), l'interface, la caméra, la scène 3D : **non lancés ici**.
**Depuis le 28/12/2026**, `npm ci`, `npm test` (19 tests) et `npm run build` réussissent sur les serveurs de GitHub, à chaque envoi.
La caméra, la scène 3D et le bouton « Relier la passerelle » n'ont pas encore été essayés à la main. Aucun vol réel.

**Modifications par rapport au code d'origine** : nom d'étudiant retiré de la balise `description` de
`index.html` (dépôt public) ; ligne `public/modeles/*.task` ajoutée au `.gitignore` ; fichier
`public/modeles/LISEZMOI.md` ajouté (comment obtenir le modèle). Rien d'autre n'a été changé.

### La passerelle vers le vrai drone (écrite le 28/12/2026, jamais essayée avec un vrai Tello)

Dossier `logiciel/passerelle_tello/`. Python 3.10 ou plus, **aucune bibliothèque à installer**.

```
 Navigateur                                          PC : passerelle Python                 Tello
 commandeFinale() toutes les 50 ms  ──WebSocket──►  vérifie, limite, décide  ──UDP 8889──►  rc / takeoff / land
 (ws://localhost:8765, ce PC seulement)              chien de garde, journal  ◄──UDP 8890──  batterie, hauteur, température
```

| Fichier | Rôle |
|---|---|
| `passerelle.py` | Relie la page et le drone ; clavier de l'opérateur ; journal CSV |
| `regles.py` | Toutes les règles de sécurité, sans réseau, donc faciles à tester |
| `lien_web.py` | Petit serveur WebSocket ; refuse toute page qui n'est pas notre simulateur |
| `faux_tello.py` | Un faux drone, pour s'entraîner sans danger |
| `tests/` | 22 essais, dont 6 avec de vrais échanges réseau |

**S'entraîner sans drone**

```bash
cd logiciel/passerelle_tello
python passerelle.py            # faux drone
# dans une autre fenêtre, dossier drone-gestes : npm run dev, ouvrir http://localhost:5173, puis « Relier la passerelle »
```

**Voler** (seulement après A0, D0 et D0b, encadrant présent)

1. Drone au centre de la zone, protège-hélices montés. L'allumer, connecter le PC au Wi-Fi `TELLO-XXXXXX`.
2. `python passerelle.py --voler`, puis « Relier la passerelle » dans la page. Vérifier la batterie affichée.
3. Dans la fenêtre de la passerelle, l'opérateur appuie sur **A** : un seul décollage est autorisé, pendant 30 secondes.
4. Fermer le poing, puis ouvrir la main : le drone décolle.

**Les règles de sécurité** (les valeurs sont en haut de `regles.py`)

| Situation | Ce que fait la passerelle |
|---|---|
| Pas d'autorisation, batterie < 30 %, drone trop chaud ou muet | Refuse de décoller et dit pourquoi |
| Main déjà ouverte au moment de l'autorisation | Ne décolle pas : il faut d'abord fermer la main |
| Vitesse | 30 % au plus ; `--vitesse` permet d'aller jusqu'à 60 %, jamais au-delà |
| Hauteur > 1,8 m, ou < 0,4 m | N'obéit plus à « monter », ou à « descendre » |
| Page muette depuis 0,3 s (onglet fermé ou caché) | Arrêt sur place ; atterrissage après 1 s |
| Batterie < 20 %, drone trop chaud, drone muet depuis 3 s | Atterrissage |
| Ordre d'atterrir perdu sur le Wi-Fi | Répété chaque seconde jusqu'à ce que la hauteur mesurée soit nulle |
| **Échap** (page ou passerelle) | Atterrissage. **Deuxième appui : moteurs coupés, le drone tombe** |
| Ctrl+C dans la passerelle | Fait atterrir avant de quitter |
| Autre site ouvert dans le navigateur | Connexion refusée |

**Mesuré avec le faux drone, sur les serveurs de GitHub :** page fermée → arrêt après 0,27 s, ordre d'atterrir après 0,98 s ; la passerelle
ajoute environ 50 ms au temps de réponse. Le Wi-Fi et l'inertie du vrai drone s'y ajouteront (essais D2 et D4).

**Journal :** un fichier CSV par vol dans `journaux/` (non publié) : heure du geste, de réception et d'envoi, ordre, batterie, hauteur. Il sert à D4.

**À vérifier sur le vrai Tello :** la limite de température (85 °C, hypothèse), la hauteur annoncée près du sol, la vitesse réelle à 30 %.

**Limites :** la passerelle ne voit ni les murs ni les personnes. Si le Wi-Fi est coupé, plus aucun ordre ne passe : le Tello doit alors se poser
seul (sécurité du constructeur, à vérifier en D2).

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet ; chaque étape est finie quand son essai passe. Durées : **estimations**.

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Logique du simulateur (déjà écrite) | V0 : 19 tests sur 19 (réussi le 28/12/2026) | — | — |
| 1 | Installer et lancer le simulateur, régler le poste | S0 réussi | 1 séance | PC, webcam |
| 2 | Mesurer la fiabilité des gestes (lumière, distance) ; ajuster les réglages | S1 et S2 réussis | 2 séances | 1 |
| 3 | Mesurer le temps de réponse ; tester main perdue et urgence | S3, S4, S5 réussis | 1-2 séances | 1 |
| 4 | Réglementation, salle, validation de la sécurité ; achat du drone | A0 : réponses écrites ; D0 : drone inspecté | 2-6 semaines (délais administratifs et livraison, à compléter) | — (en parallèle des étapes 1-3) |
| 5 | Passerelle Python au clavier ; décollage/atterrissage ; chien de garde | D1 et D2 réussis | 2-3 séances | 4 |
| 6 | Gestes → vrai drone à 30 % de vitesse | D3 réussi | 1-2 séances | 3, 5 |
| 7 | Mesures en vol réel (temps de réponse, erreurs) | D4 et D5 réussis | 2 séances | 6 |
| 8 | Démonstration et rapport chiffré | D6 ; rubrique 16 remplie avec les mesures | 1 séance + rédaction | 7 |

Jalons : **J1** simulateur mesuré (fin de l'étape 3) ; **J2** drone autorisé et reçu (étape 4) ;
**J3** premier vol par gestes (étape 6) ; **J4** démonstration (étape 8). Dates : à compléter.

## 12. Essais

Fiches détaillées et à remplir : [`docs/essais.md`](docs/essais.md).

| N° | Essai | Méthode | Résultat attendu | Statut |
|---|---|---|---|---|
| V0 | Tests automatiques | `npm test` (vitest) | 19/19 | **Réussi** le 28/12/2026 (GitHub) |
| S0 | Lancement du simulateur | Installation complète, caméra | Points de la main affichés, drone obéit | À faire |
| S1 | Gestes mal interprétés | 5 gestes × 50, tableau de confusion | ≤ 5 % par geste, aucun poing manqué | À faire |
| S2 | Éclairage et distance | 20 essais par geste et par condition | ≤ 10 % par condition | À faire |
| S3 | Temps de réponse (simulation) | Vidéo au ralenti, 20 mesures par geste | < 0,5 s ; poing < 0,3 s | À faire |
| S4 | Main perdue | Retrait de la main, 10 fois | Atterrissage entre 0,8 et 1,0 s | À faire |
| S5 | Urgence et priorités | Espace / bouton pendant d'autres commandes | Prioritaire 10 fois sur 10 | À faire |
| A0 | Réglementation et salle | Démarches écrites | Autorisation obtenue | À faire |
| D0 | Réception du drone | Inspection, charge | Bon état | À faire |
| D0b | Briefing et exercice de sécurité | Répéter à sec (hélices démontées) arrêt d'urgence, incident LiPo, premiers secours | Chaque rôle sait quoi faire ; arrêt d'urgence < 2 s | À faire |
| D1 | Passerelle au clavier | 10 cycles décollage/atterrissage | Sans incident | À faire |
| D2 | Chien de garde | Couper le simulateur, le Wi-Fi, la passerelle | Arrêt < 0,5 s, atterrissage < 1,5 s | À faire |
| D3 | Gestes → drone (30 %) | Séquence écrite × 5 | Tout obéi, aucune sortie de zone | À faire |
| D4 | Temps de réponse (réel) | Vidéo + journal CSV | < 0,8 s ; poing < 0,5 s | À faire |
| D5 | Erreurs en vol réel | 20 essais par geste | ≤ 5 %, aucun décollage non voulu | À faire |
| D6 | Démonstration | Parcours complet devant les encadrants | Réussi sans clavier | À faire |

Essais déjà faits par l'équipe sur le simulateur (avant ce dossier) : **à compléter** (le dossier indique
« simulateur déjà réalisé », sans mesure chiffrée publiée).

## 13. Sécurité

Projet **à risque** dès la phase 2 : **pièces en rotation rapide** (hélices) et **batteries LiPo**.
Le vol réel se fait **uniquement en présence d'un encadrant** (Dr Fathi Farah Fadoul ou Mme Hamda Abdi Atteyeh,
ou une personne qu'ils désignent), après validation écrite de ces règles. Le simulateur, lui, est sans risque :
c'est là qu'on s'entraîne d'abord (exigence du dossier : « s'entraîner sans risque en simulation »).

| Risque | Conséquence possible | Protection prévue |
|---|---|---|
| Hélices en rotation | Coupure des doigts, blessure à l'œil | Protège-hélices toujours montés ; personne dans la zone de vol ; opérateur et public derrière la ligne à 2 m (et le filet) ; **lunettes de protection** pour toute personne à moins de 3 m ; ne jamais attraper le drone en vol ; hélices démontées pour les essais de commandes au sol |
| Geste mal compris, drone qui part dans une mauvaise direction | Choc contre une personne ou un mur | Vitesse limitée à 30 % jusqu'à l'essai D5 ; zone de 4 m × 4 m ; poing prioritaire ; arrêt d'urgence clavier ; chien de garde de la passerelle |
| Perte de la main ou du programme | Drone incontrôlé | Main perdue → atterrissage (0,8 s) ; chien de garde 300 ms / 1 s ; sécurité propre du Tello (atterrissage après 15 s sans commande, à vérifier) |
| Batterie LiPo | Incendie, fumées toxiques | Batteries et chargeur d'origine uniquement ; charge **sous surveillance** dans un sac ignifugé, en salle climatisée (< 30 °C conseillé) ; jamais de charge la nuit ou sans personne ; batterie gonflée, percée ou tombée → mise à l'écart dans le seau de sable ; laisser refroidir 15 min entre vol et charge ; stockage à mi-charge, à l'abri du soleil |
| Chaleur | Batterie qui chauffe, drone qui se coupe | Vols en salle climatisée ; arrêt si la salle dépasse 35 °C ; pas de vol prolongé batterie chaude |
| Vol au-dessus des personnes | Chute sur la tête | Interdit ; public assis derrière le filet pendant la démonstration |
| Réglementation | Infraction, saisie du drone | Vérification **avant l'achat** (essai A0) ; vol en intérieur uniquement ; jamais à l'extérieur (aéroport et bases militaires proches) |
| Vie privée (caméra) | Images de personnes diffusées | L'image reste sur le PC ; vidéos d'essai sans visage ; accord des participants ; aucun nom dans le dépôt |

### Hélices : rotation rapide (détail)

Ordre de grandeur (estimation, `docs/calculs.md` § 8) : à ≈ 15 000 tr/min (hypothèse), le bout d'une pale de 38 mm
de rayon va à ≈ 60 m/s. L'énergie est faible mais suffit pour couper la peau ou blesser un œil.

1. **Montage / démontage** : batterie **retirée** et drone éteint avant de toucher aux hélices ou aux protège-hélices ;
   respecter le sens (hélices horaires et anti-horaires marquées, ne jamais les inverser : le drone se retournerait au décollage) ;
   changer **toute** hélice fendue, tordue ou ébréchée ; ne jamais piloter sans protège-hélices.
2. **Au sol, batterie branchée** : le drone est considéré comme « armé ». Aucune main, aucun câble, aucun cheveu près des hélices ;
   le poser sur une surface plane, à l'écart du bord de la table ; ne pas le porter allumé.
3. **Personnes** : cheveux longs attachés, pas d'écharpe, de bracelet ni de manche flottante près de la zone ;
   lunettes de protection à moins de 3 m ; aucun enfant ni spectateur dans la zone ; opérateur et public derrière la ligne à 2 m.
4. **Interdit** : attraper ou arrêter le drone en vol avec la main ; décoller « à la main » (lancer) ; voler au-dessus de quelqu'un ;
   réessayer un décollage si le drone est bloqué (couper d'abord).
5. **Arrêt** : la commande `land` pose le drone (arrêt normal) ; la commande `emergency` coupe les moteurs net, donc le drone
   tombe : à utiliser seulement s'il fonce vers une personne ou s'il est coincé. Hélices immobiles avant de s'approcher.
6. **Le Tello garde sa dernière consigne `rc`** tant qu'il n'en reçoit pas une nouvelle : si le programme se fige, il continue
   donc sur sa lancée. C'est pourquoi le chien de garde de la passerelle (300 ms) est obligatoire (essai D2), et la
   passerelle doit envoyer `rc 0 0 0 0` à l'arrêt.
7. **En cas de blessure** : couper le drone, comprimer la plaie avec un linge propre, prévenir l'encadrant ; blessure à l'œil :
   ne pas frotter, rincer à l'eau propre et consulter immédiatement. Trousse de premiers secours dans la salle et numéro
   d'urgence affiché (**à compléter** : numéro et centre de santé les plus proches).
8. **Répétition** : l'essai D0b (briefing et exercice, hélices démontées) précède tout vol.

**Règles pendant chaque vol (à afficher dans la salle)**
1. Encadrant présent, salle fermée, ventilateurs de plafond arrêtés.
2. Annoncer « décollage » à voix haute ; vérifier que la zone est vide.
3. Une seule personne pilote ; une deuxième garde la main sur la touche d'urgence.
4. Batterie > 30 % au décollage, atterrissage à 20 %.
5. Après un choc : atterrir, inspecter hélices et batterie avant de repartir.
6. Lunettes de protection portées par toute personne à moins de 3 m ; hélices à l'arrêt avant d'approcher le drone.
7. Premier vol de la journée : vérification à vide (hélices, protège-hélices, batterie, sol dégagé) cochée par l'encadrant.

## 14. Coût, énergie et impact

- **Coût de fabrication** : ≈ 250-290 $ (≈ 44 000-51 500 FDJ) estimés, presque tout pour le drone et la sécurité.
  Réel : à compléter.
- **Coût d'utilisation** : une recharge de batterie ≈ 4,9 Wh, soit ≈ 0,24 FDJ ; une séance de 2 h avec le PC
  ≈ 4,5 FDJ ; 20 séances ≈ 100 FDJ (estimations, `docs/calculs.md` § 7). L'énergie n'est pas un enjeu ici.
- **Service rendu** : démonstration mesurée de la notion de **temps de réponse d'une chaîne d'acquisition et
  de commande**, et des règles de sécurité d'un appareil piloté sans contact. Le simulateur peut servir de
  support de cours (gratuit, fonctionne hors ligne sur les PC de l'université).
- **À plus grande échelle à Djibouti** : la même chaîne (caméra + MediaPipe + règles de sécurité) peut commander
  d'autres machines sans contact : bras robotique du projet E-02, machines en milieu poussiéreux ou pour des
  personnes à mobilité réduite. Les drones d'inspection (lignes électriques, panneaux solaires, port) sont un
  débouché professionnel, à condition de respecter la réglementation locale.

## 15. Entretien et durabilité

| Élément | Risque à Djibouti | Entretien prévu |
|---|---|---|
| Batteries LiPo | Chaleur : vieillissement rapide, gonflement | Stockage à mi-charge (≈ 3,8 V) en salle fraîche ; contrôle visuel avant chaque charge ; remplacement après ≈ 200-300 cycles ou au moindre gonflement (estimation) |
| Moteurs et hélices | Poussière et sable dans les moteurs | Souffler les moteurs (air sec) après chaque séance ; hélices remplacées si fendues ou déformées ; ranger le drone dans sa boîte |
| Capteur de flux optique (sous le drone) | Poussière : dérive en stationnaire | Nettoyer la vitre avec un chiffon doux |
| Air salin | Corrosion des contacts | Ranger à l'intérieur, dans une boîte avec un sachet déshydratant |
| Logiciel | Bibliothèques qui évoluent | Versions fixées par `package-lock.json` ; garder le modèle MediaPipe dans `public/modeles/` sur le PC de démonstration |
| Webcam | Poussière sur l'objectif | Nettoyer avant chaque séance de mesure (influence le taux d'erreur) |

## 16. Résultats et conclusion

**Ce qui marche (vérifié)** : la logique du simulateur (reconnaissance des 5 gestes, inclinaison, zone morte,
stabilisation, main perdue, phases du drone, inertie, limites de la pièce) passe ses 19 tests automatiques
(`npm test`, le 28/12/2026). La passerelle passe ses 22 essais avec un faux drone, et un vrai navigateur l'a pilotée de bout en bout.

**Ce qui n'est pas encore vérifié** : l'application complète avec la caméra, les mesures promises (temps de
réponse, taux de gestes mal interprétés), le vol réel. Écart estimations / mesures : **à compléter** après les
essais S1 à S5 et D1 à D6.

**Améliorations possibles** :
- gestes « avancer / reculer » (taille apparente de la main ou main en profondeur) et rotation ;
- utilisation de la coordonnée de profondeur fournie par MediaPipe ;
- confirmation adaptative (plus rapide quand la détection est très sûre) ;
- version embarquée (ESP-Drone) pour travailler aussi le contrôleur de vol ;
- relier la même vision au bras robotique E-02.

**Conclusion** : à rédiger avec les mesures.

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| Avant 12/2026 (date exacte à compléter) | Simulateur 3D réalisé (dépôt `Engineering-Project`, dossier `drone-gestes/`) ; projet présenté dans le dossier comme « conception en cours », faisabilité élevée |
| 19/12/2026 | Dossier E-06 créé selon `MODELE_PROJET.md` ; code du simulateur copié dans `logiciel/drone-gestes/` (sans le modèle MediaPipe de 7,8 Mo) ; tests de logique exécutés : 15/15 ; architecture de la passerelle Tello définie ; protocole d'essais écrit |
| 19 décembre 2026 | Relu et corrigé : tests relancés avec Bun 1.4.4 (15 pass, 0 fail) à la place de la mention « Node 24 » non reproductible ; calcul des 20 séances corrigé (0,59 $ ≈ 104 FDJ au lieu de 0,55 $ ≈ 100 FDJ) ; vitesse du Tello à 100 % corrigée (jusqu'à 8 m/s annoncés, et non 1,5-2 m/s) avec ligne à 60 % et mesure de la vitesse réelle à l'essai D1 ; ajout du calcul de vitesse de bout de pale (docs/calculs.md § 8) ; sécurité hélices détaillée (rubrique 13) et essai D0b ; Node.js 20.19+/22.12+ (exigence de Vite) ; lampe LED ajoutée à la nomenclature |
| 28 décembre 2026 | Passerelle vers le Tello écrite (`logiciel/passerelle_tello/`) et reliée à la page ; 22 essais avec un faux drone et 19 tests de l'application réussis. Jamais essayée avec un vrai drone. |

## 18. Références et licences

**Code d'origine** : dépôt public `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`,
dossier `drone-gestes/` (même auteur que la coordination de ce dépôt). Ce dépôt d'origine n'indique pas de
fichier de licence : **à compléter** (choisir une licence, par exemple MIT, pour le code du projet).

**Bibliothèques utilisées**

| Bibliothèque | Licence | Lien |
|---|---|---|
| MediaPipe Tasks Vision (Hand Landmarker) et modèle `hand_landmarker.task` | Apache 2.0 | https://ai.google.dev/edge/mediapipe/solutions/vision/hand_landmarker |
| React, React DOM | MIT | https://react.dev |
| Three.js | MIT | https://threejs.org |
| @react-three/fiber, @react-three/drei | MIT | https://github.com/pmndrs |
| Vite, Vitest | MIT | https://vite.dev, https://vitest.dev |
| TypeScript | Apache 2.0 | https://www.typescriptlang.org |
| Protocole du Tello (« Tello SDK ») : la passerelle le parle directement, sans djitellopy | — | Guide du constructeur, à relire avec le drone reçu |

**Documentation technique**
- Ryze Tech, *Tello SDK User Guide* (versions 1.3 et 2.0) : commandes UDP `command`, `takeoff`, `land`,
  `emergency`, `rc a b c d`, port 8889.
- Ryze Tech / DJI, fiche technique du Tello (masse, batterie, autonomie, température de fonctionnement).
- Bitcraze, documentation du Crazyflie 2.1 ; Espressif, projet ESP-Drone (alternatives).
- Google, documentation MediaPipe Hand Landmarker (21 points de la main).

**Contexte**
- Africa Energy Portal : prix du kWh à Djibouti (≈ 0,28 $ en 2022).
- Dossier de propositions de projets, Electric Engineering 3, 2026-2027, fiche E-06.
- Réglementation des drones à Djibouti : **à compléter** (source officielle à obtenir, essai A0).
