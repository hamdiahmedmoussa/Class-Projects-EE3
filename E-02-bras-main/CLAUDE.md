# Projet : Bras robotique (phase 1 : la main)

Projet E-02 du dossier de classe (promotion Electric Engineering 3, génie électrique et énergétique, Université de Djibouti). Dépôt public : pas de noms d'étudiants.
Langue de travail : **français**. Avancer **étape par étape**, avec des explications simples.

## Objectif
Construire un **bras robotique complet**, en commençant par la **main**.

| Phase | Partie | Statut |
|---|---|---|
| 1 | Main + avant-bras (5 doigts, à tendons) | **En cours** : code fait et testé sur Wokwi, matériel en commande |
| 2 | Poignet (rotation) | À faire |
| 3 | Coude (biceps), servo à fort couple ou moteur avec réducteur | À faire |
| 4 | Épaule (2 à 3 axes) | À faire |

## Décisions prises
- **Mécanique** : main à **tendons** (fil de pêche tressé, 20–30 kg) tirés par des servos placés dans l'avant-bras, avec un retour par élastique. Base de conception prévue : **InMoov** (open source, conçu pour le bras entier).
- **Fabrication** : accès à un **fablab** (alimentation, interrupteur, fils Dupont, fil de pêche et élastiques disponibles sur place). La présence d'une imprimante 3D au fablab **reste à confirmer**.
- **Microcontrôleur** : **ESP32** (Wi-Fi/Bluetooth, marge pour la suite).
- **Driver de servos** : **PCA9685** (16 canaux en I²C, suffit pour tout le bras).
- **Alimentation des servos** : séparée de l'ESP32, avec les **GND communs** et un **interrupteur d'arrêt d'urgence** sur le +.
- **Architecture du code** : la logique de la main fonctionne en **pourcentage** (0 % = doigt tendu, 100 % = plié). Une seule fonction parle aux servos : `ecrireServo()`. Le passage au PCA9685 ne modifie que cette fonction.
- **Pas de `delay()`** : tâche périodique avec `millis()` (20 ms) et mouvement fluide (position qui avance vers la cible à une `vitesse` en % par pas).

## Matériel
**À commander (validé) :**
- Kit ESP32 Elegoo (ESP32, breadboards, fils, 1 SG90, 1 potentiomètre 10 kΩ)
- Pack de 3 PCA9685 (une seule carte nécessaire)
- 6 servos diymore « 15 kg digital », engrenages métal, **180° avec des impulsions de 500 à 2500 µs**, 9 kg·cm à 4,8 V et 15 kg·cm à 6 V
- 10 potentiomètres **B10K linéaires** rotatifs, axe cranté de 6 mm (pattes à souder, pas compatibles breadboard)

**Alimentation envisagée :** TopChargeur **6 V / 6 A** (36 W), fiche **5,5 × 2,5 mm**. Acceptable pour la main si chaque doigt est bien calibré pour qu'aucun servo ne force en butée. Une 6 V / 10 A serait mieux. Il faudra plus de puissance pour le bras complet.
- Rejetés : chargeur de batterie de voiture (tension non régulée, mode repair) et Ledmo 12 V (grillerait les servos).
- L'adaptateur jack vers bornier doit être en **5,5 × 2,5 mm**.
- Ne jamais alimenter les servos avec le module d'alimentation pour breadboard du kit ni avec la pile 9 V.

**Plus tard :** 5 capteurs de flexion (gant), boutons pour potentiomètres, multimètre et fer à souder si besoin.

## Câblage

### Simulation Wokwi / premiers tests (servos directement sur l'ESP32)
| Doigt | Servo (signal) | Potentiomètre (SIG) |
|---|---|---|
| 0 Pouce | D13 | D32 |
| 1 Index | D14 | D33 |
| 2 Majeur | D25 | D34 |
| 3 Annulaire | D26 | D35 |
| 4 Auriculaire | D27 | VP (GPIO36) |

- Potentiomètres : VCC sur **3V3** (l'ADC de l'ESP32 accepte au maximum 3,3 V), GND sur GND.
- Les potentiomètres sont sur l'**ADC1**, parce que l'ADC2 ne fonctionne pas quand le Wi-Fi est actif.
- **D21 et D22 restent libres** pour l'I²C du PCA9685.
- Servos sur VIN dans la simulation uniquement. En vrai, ce branchement ne vaut que pour un SG90 en test.

### Montage réel avec le PCA9685
| PCA9685 | Branché sur |
|---|---|
| VCC | ESP32 3V3 |
| GND | ESP32 GND |
| SDA | ESP32 D21 |
| SCL | ESP32 D22 |
| Bornier V+ | Alimentation 6 V (+), via l'interrupteur d'arrêt d'urgence |
| Bornier GND | Alimentation (−), reliée aussi au GND de l'ESP32 |
| Canaux 0 à 4 | Servos du pouce à l'auriculaire |

## Code
- `firmware/main_robotique_wokwi/` : version de simulation (ESP32Servo, testée sur Wokwi) : 5 doigts, mode manuel par potentiomètres, gestes (ouverte, poing, pointer, paix, rock), mouvement fluide, vitesse `+`/`-`.
- `firmware/main_robotique_pca9685/` : version pour le montage réel (bibliothèque **Adafruit PWM Servo Driver**). En plus : filtre des potentiomètres (lissage + zone morte 2 %), démarrage main ouverte en mode gestes, calibration au clavier enregistrée en mémoire (Preferences), arrêt logiciel `x`, vérification de la présence du PCA9685. Canal 5 réservé au poignet.
- Commandes : `m` manuel, `g` gant, `o` ouverte, `f` poing, `p` pointer, `v` paix, `r` rock, `+`/`-` vitesse, `c` calibration, `i` infos, `x` relâcher. En calibration : `0`-`4` doigt, `a`/`z`/`e`/`r` = −5/−1/+1/+5°, `o` ouvert, `f` fermé, `w` sauvegarder, `q` quitter.
- Le rapport complet est dans `README.md` et `docs/`. Le mettre à jour à chaque avancée (journal, essais, photos).
- Canaux PCA9685 communs à tous les programmes (harmonisés le 19/12/2026) : 0-4 doigts, 5 poignet, 6 coude, 7 épaule, 8 base ; impulsions 500-2500 µs.

## Gant (conçu le 11/12/2026, compilé avec la carte ESP32 4.0.0, pas encore essayé)
- Détail : `docs/gant.md`. Programme : `firmware/gant_esp_now/`. Côté main : touche `g` dans `main_robotique_pca9685`.
- 2e ESP32 + 4 capteurs de flexion 4,5" (résistance fixe 15 kΩ) + 1 de 2,2" pour le pouce (47 kΩ), broches 32-36 (ADC1).
- ESP-NOW en **diffusion** (pas d'adresse MAC à configurer), paquet de 9 octets `PaquetGant`, filtré par un numéro `GROUPE` identique des deux côtés. La structure doit rester la même dans les deux programmes.
- Calibration du gant : bouton BOOT ou `c`, 5 s à ouvrir/fermer, min/max enregistrés en mémoire. Pas d'envoi tant que le gant n'est pas calibré.
- Sans paquet pendant 300 ms, la main **garde sa position** (ne lâche pas l'objet).

## Prochaines étapes possibles
1. **Gant** : essai G0 (gant seul sur Wokwi) réussi le 11/12/2026. Commander le matériel, puis essais G1 à G6.
2. **Modèle 3D d'un doigt** (Tinkercad ou Onshape), ou préparation de l'impression des fichiers InMoov si le fablab a une imprimante 3D.
3. À l'arrivée du matériel : tester 1 servo seul, sans fil ni doigt attaché, pour vérifier sa course réelle, puis calibrer `angleOuvert` et `angleFerme` doigt par doigt.

## Commande par caméra (ajouté le 19/12/2026)
- Code `bras-gestes` repris du dépôt `hamdiahmedmoussa/Engineering-Project` (branche `claude/projets-ingenierie`) :
  page web dans `logiciel/bras-gestes/` (Vite + React + MediaPipe + Three.js, Web Serial), firmware dans
  `firmware/bras_gestes/` (renommé avec `_` pour l'Arduino IDE), tests C++ dans `firmware/tests_bras_gestes/`.
- Seules adaptations : chemins (`#include` du test C++, `limites.h` dans `limites-identiques.test.ts`), un commentaire
  dans `reglages.ts`, une ligne `.gitignore`. Le modèle `hand_landmarker.task` (≈ 7,8 Mo) n'est **pas** copié :
  voir `logiciel/bras-gestes/public/modeles/LISEZMOI.md`.
- 9 angles, ordre du message USB : `A base épaule coude poignet pouce index majeur annulaire auriculaire`, `R` = repos.
  Filtre One Euro (`coupureMin` 1,2 Hz, `beta` 0,03, saut suspect > 45°), vitesse ≤ 300 °/s (page et ESP32),
  limites écrites dans `limites.h` **et** `reglages.ts` (test qui vérifie). Main perdue 300 ms → figé ; 3 s sans commande → ESP32 immobile.
- Rapport : README sections 3.2 (cahier des charges caméra), 4 (principe), 8 (câblage), 10.4 (programme), 10.5 (harmonisation), 12.2 (essais), 13 (sécurité) ; calculs : `docs/calculs.md` §6 ; essais C0-C7 dans `docs/essais.md`.
- Vérification du 19/12/2026 : compilation `arduino-cli` du firmware : **réussie** (318 905 octets, 24 %), refaite à la relecture, même résultat.
  16 tests de la page **réussis** avec Node 24 + mini-remplaçant de Vitest (`logiciel/verif_tests_sans_npm/`) ; vrai Vitest non lancé.
  Tests C++ du protocole **non vérifiés** (pas de g++ sur le poste). Copie comparée fichier par fichier au dépôt d'origine : conforme.

## Harmonisation des canaux (étapes 1 et 2 faites le 19/12/2026)
- **Avant** : `bras_gestes` utilisait les canaux 0 base, 1 épaule, 2 coude, 3 poignet, 4-8 doigts ; impulsions **500-2400 µs**.
- `main_robotique_pca9685` : canaux 0-4 doigts, 5 poignet ; impulsions **500-2500 µs**.
- Plan proposé (README §10.5) : garder la table de la main, ajouter 6 coude, 7 épaule, 8 base → dans `bras_gestes/limites.h`,
  `CANAUX = {8, 7, 6, 5, 0, 1, 2, 3, 4}` ; passer `ecrireAngle()` de `bras_gestes` à 500-2500 µs ; recopier les angles
  calibrés (E4) dans les limites ; essai C2 (9 servos sans rien d'attaché) après chaque changement ; à terme un seul firmware à 3 modes.
- **Fait** : `bras_gestes/limites.h` → `CANAUX = {8, 7, 6, 5, 0, 1, 2, 3, 4}`, `US_MIN = 500`, `US_MAX = 2500` (utilisés par `ecrireAngle()`).
  `main_robotique_pca9685` : code inchangé, commentaire de la table commune ajouté. Message USB et page web inchangés.
  Pas de `servos.h` commun (l'Arduino IDE ne compile pas hors du dossier du programme) : valeurs écrites aux deux endroits.
- **Reste** : étape 3 (limites des doigts après E4) et essai C2 avant d'attacher un fil ; firmware unique à 3 modes plus tard.

## Rubriques du modèle de la promotion
- 19/12/2026 : README réorganisé dans l'ordre des 18 rubriques de `MODELE_PROJET.md` (1 fiche d'identité … 18 références).
  Tout le texte d'origine (main, gant, essais E0/G0, décisions) est conservé mot pour mot, seulement rangé sous la bonne rubrique
  (ex. ancien « 1. Objectif » → 3.1, ancien « 6. Programme » → 10.1-10.3, ancien « 10. Journal » → 17).
- Calcul ajouté (`docs/calculs.md` §7, estimation) : coude ≈ 16 kg·cm, épaule ≈ 44 kg·cm pour porter une main de 0,9 kg ;
  un MG996R (≈ 10 kg·cm au blocage) ne suffit que pour la base et les essais à vide → servo plus fort + réduction,
  contrepoids ou motoréducteur à choisir en phase 3.
- Dépôt de classe public : pas de noms d'étudiants dans les ajouts ; encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
