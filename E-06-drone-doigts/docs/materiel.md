# Matériel · E-06 Le drone piloté par les doigts

Tous les prix sont des **estimations** (prix courants en ligne, fin 2026), convertis avec
1 $ ≈ 177,7 FDJ. Aucun fournisseur à Djibouti n'est encore identifié : colonnes « Où » et
« Prix payé » **à compléter** à l'achat. Le statut est « À commander » tant que rien n'est acheté.

## 1. Partie simulateur (phase 1, déjà réalisée en logiciel)

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut |
|---|---|---|---|---|---|
| Ordinateur (portable ou fixe) | 1 | Navigateur récent (Chrome, Edge ou Firefox), Node.js 20.19+ ou 22.12+ pour le développement (exigence de Vite, à vérifier) ; carte graphique conseillée (MediaPipe plus rapide) | Fait tourner la vision et le simulateur 3D | 0 (PC existant, à confirmer) | À compléter : PC du fablab ou personnel ? |
| Webcam | 1 | 640 × 480 minimum, 30 images/s, ≈ 70° de champ | Filme la main | 0 si webcam intégrée ; sinon ≈ 20-30 $ (≈ 3 600-5 300 FDJ) | À commander si besoin |
| Lampe d'appoint (LED) | 1 | Lumière diffuse devant l'opérateur | Réduit les erreurs en contre-jour | ≈ 10 $ (≈ 1 800 FDJ) | Facultatif |

## 2. Partie drone réel (phase 2)

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut |
|---|---|---|---|---|---|
| Mini-drone **Ryze/DJI Tello** | 1 | ≈ 80 g (moins de 250 g), 4 hélices avec protections, Wi-Fi, SDK officiel (commandes texte en UDP : `takeoff`, `land`, `rc`, `emergency`), capteur de flux optique pour tenir sa position en intérieur, atterrissage automatique sans commande pendant 15 s | Le drone piloté | ≈ 100-130 $ (≈ 17 800-23 100 FDJ) | À commander **après** vérification de la réglementation |
| Batterie Tello d'origine 1100 mAh, 3,8 V | 2 | LiPo 1 cellule, ≈ 13 min de vol | Rechange (3 batteries au total) | ≈ 20 $ pièce, 40 $ (≈ 7 100 FDJ) | À commander |
| Chargeur multiple (hub) pour batteries Tello | 1 | Charge 3 batteries, alimenté en USB | Recharge entre les vols | ≈ 15-20 $ (≈ 3 100 FDJ) | À commander |
| Hélices de rechange Tello (jeu) | 1 | Sens horaire et anti-horaire, outil de démontage | Remplacer les hélices abîmées | ≈ 8 $ (≈ 1 400 FDJ) | À commander |
| Protège-hélices de rechange | 1 jeu | Souvent fournis avec le drone (à vérifier) | Protéger les personnes et les hélices | ≈ 8 $ (≈ 1 400 FDJ) | À commander si non fournis |
| Sac ignifugé pour LiPo | 1 | Taille « batterie de téléphone » | Charger et ranger les batteries | ≈ 12 $ (≈ 2 100 FDJ) | À commander |
| Filet de protection (type filet de sport) | 1 | Environ 4 m × 3 m, mailles fines | Sépare l'opérateur et le public de la zone de vol | ≈ 40 $ (≈ 7 100 FDJ) | À compléter : filet disponible à l'université ? |
| Ruban adhésif de couleur (marquage au sol) | 1 | — | Zone de vol, point de décollage, ligne de sécurité à 2 m | ≈ 5 $ (≈ 900 FDJ) | Fablab ? |
| Seau de sable | 1 | — | En cas de batterie qui chauffe ou gonfle | ≈ 0 (fablab) | À compléter |

### Logiciels (gratuits)

| Logiciel | Version | Licence | Rôle |
|---|---|---|---|
| Node.js + npm | 20.19+ ou 22.12+ | MIT | Installer et lancer le simulateur |
| React, Vite, TypeScript, Three.js, @react-three/fiber et drei | Versions fixées dans `logiciel/drone-gestes/package.json` | MIT / Apache 2.0 | Interface et scène 3D |
| MediaPipe Tasks Vision + modèle `hand_landmarker.task` | `@mediapipe/tasks-vision` ^1.2.3 | Apache 2.0 | Détection des 21 points de la main |
| Python 3 + `djitellopy` + `websockets` | À fixer au moment d'écrire la passerelle | MIT / BSD | Passerelle vers le Tello (phase 2, pas encore écrite) |

## 3. Outillage

- PC avec accès à internet pour la première installation (`npm install`, téléchargement du modèle).
- Téléphone capable de filmer au ralenti (120 ou 240 images/s) pour mesurer le temps de réponse.
- Mètre ruban (distances de sécurité, altitude), chronomètre.
- Thermomètre (température de la salle pendant la charge et les vols).

## 4. Budget estimé

| Poste | Estimation |
|---|---|
| Simulateur (si PC et webcam déjà disponibles) | 0 $ |
| Drone + 2 batteries + chargeur + hélices | ≈ 185 $ |
| Sécurité (sac LiPo, protège-hélices, filet, ruban) | ≈ 65 $ |
| Webcam et lampe (si nécessaires) | ≈ 35 $ |
| **Total estimé** | **≈ 250-290 $, soit ≈ 44 000-51 500 FDJ** |
| **Total réel** | **À compléter** (factures) |

Qui paie : **à compléter** (le dossier indique que le budget de la promotion couvre au moins onze projets).

## 5. Alternatives étudiées

| Drone | Avantages | Inconvénients | Décision |
|---|---|---|---|
| **Ryze/DJI Tello** | Léger, protégé, tient sa position seul en intérieur, SDK simple, bibliothèque Python `djitellopy` | Code du drone fermé ; disponibilité à vérifier (production réduite selon les vendeurs) | **Retenu** (déjà prévu par le code d'origine) |
| Bitcraze Crazyflie 2.1 | Entièrement open source, 27 g, très utilisé en recherche, API Python | Plus cher (≈ 225 $ + radio Crazyradio ≈ 40 $ + module de flux optique ≈ 50 $), plus fragile | Plan B si le Tello est introuvable |
| ESP-Drone (Espressif, ESP32-S2/S3) | Open source, on programme le contrôleur de vol soi-même : très formateur en génie électrique | Réglages des asservissements délicats, ne tient pas sa position sans capteur supplémentaire | Possible suite du projet, pas pour la première démonstration |

## 6. Matériel à éviter

| Matériel | Pourquoi |
|---|---|
| Drone de plus de 250 g (DJI Mini, Mavic…) | Plus dangereux, règles plus strictes dans la plupart des pays, SDK réservé aux applications mobiles |
| Drone de course FPV, batteries LiPo 3S ou 4S | Très rapides et puissants, hélices non protégées : dangereux en salle |
| Drone « jouet » sans SDK | Impossible de le commander depuis un programme |
| Batteries ou chargeurs non d'origine, de marque inconnue | Risque de surcharge et d'incendie |
| Batterie gonflée, percée ou tombée | Risque de feu : la mettre de côté dans le sable et l'éliminer selon les règles |
| Vol à l'extérieur | Vent, chaleur, réglementation (aéroport et bases militaires proches de la ville) : hors du cadre du projet |
