# Fiches d'essais

Remplir une fiche par essai : date, montage, mesures, ce qui a marché, ce qui n'a pas marché.
Ajouter une photo ou une vidéo dans `docs/photos/` quand c'est possible.

## E0 : simulation Wokwi

- **Statut :** fait.
- **Résultat :** les gestes (ouverte, poing, pointer, paix, rock), le mode manuel par potentiomètres et le
  réglage de la vitesse fonctionnent avec la version `main_robotique_wokwi`.

## E1 : un servo seul, sans fil

- **But :** vérifier la course réelle (500-2500 µs ↔ 0-180°) et l'arrêt `x`.
- **Montage :** 1 servo sur le canal 0 du PCA9685, alimentation 6 V, rien d'attaché au servo.
- **Méthode :** `c`, `0`, puis `a`/`r` jusqu'aux extrémités ; noter les angles où le servo arrête de tourner ; tester `x`.
- **Mesures :** angle min réel : ___ ; angle max réel : ___ ; arrêt `x` immédiat : oui / non
- **Conclusion :**

## E2 : 5 servos sans fil, courant

- **But :** vérifier que l'alimentation tient et que l'ESP32 ne redémarre pas.
- **Méthode :** multimètre en série sur le + ; gestes `f` / `o` en boucle, vitesse maximale (`+`).
- **Mesures :** courant au repos : ___ A ; courant en mouvement : ___ A ; tension mini aux bornes : ___ V
- **Conclusion :**

## E3 : fluidité

- **Méthode :** gestes à plusieurs vitesses ; mode manuel, potentiomètres immobiles pendant 30 s.
- **Observations :** saccades : oui / non ; tremblement au repos : oui / non
- **Réglages retenus :** `LISSAGE` = ___ ; `ZONE_MORTE` = ___
- **Conclusion :**

## E4 : calibration, fil attaché

| Doigt | Angle ouvert | Angle fermé | Servo silencieux aux deux positions |
|---|---|---|---|
| Pouce | | | |
| Index | | | |
| Majeur | | | |
| Annulaire | | | |
| Auriculaire | | | |

## E5 : charge

- **Méthode :** bouteille remplie d'eau petit à petit (peser avec une balance) jusqu'à ce que la main lâche.

| Prise | Charge maximale mesurée | Estimation (calculs.md) |
|---|---|---|
| Enveloppante | | 300 à 500 g |
| Pince pouce-index | | 100 à 200 g |
| Suspendue | | ~1 kg |

## E6 : endurance

- **Méthode :** 100 cycles ouvert / fermé ; toucher les servos à la fin ; vérifier les nœuds des fils.
- **Observations :**
- **Conclusion :**

---

# Essais du gant (G1 à G6)

But et résultats attendus : [`gant.md`](gant.md), section 8.

## G0 : gant seul sur Wokwi (potentiomètres à la place des capteurs)

- **Date :** 11/12/2026. **Statut :** fait.
- **Montage :** `firmware/gant_esp_now/` avec son `diagram.json` (5 potentiomètres à glissière sur
  D32, D33, D34, D35 et VP), carte ESP32 DevKit C v4.
- **Résultats :**
  - Démarrage sans erreur, ESP-NOW démarre, message « Gant pas encore calibré ».
  - Calibration (`c`) **sans bouger** les glissières : refusée (« a peu bougé, écart 0 »), rien
    d'enregistré. Le contrôle de sécurité marche.
  - Calibration en bougeant les 5 glissières : « Calibration enregistrée ».
  - Affichage `s` : glissières à min / max / milieu / max / min → **0 % / 100 % / 50 % / 100 % / 0 %**.
  - Envois ESP-NOW ratés : **0** (le gant envoie même sans main pour recevoir).
- **Non testé ici :** le bouton BOOT, la mémoire après redémarrage, la réception par la main
  (Wokwi ne simule qu'une carte).
- **Remarque :** la simulation tourne lentement (2 à 11 % du temps réel, à cause de la radio
  simulée) : les 5 s de calibration durent plusieurs minutes. Il faut bouger les glissières
  pendant tout ce temps.
- **Conclusion :** la mesure, la calibration et l'envoi du gant fonctionnent en simulation.

## G1 : capteurs à l'ohmmètre

| Doigt | Capteur | R tendu (kΩ) | R plié à 90° (kΩ) | Estimation |
|---|---|---|---|---|
| Pouce | 2,2" | | | ≈ 25 → 70 |
| Index | 4,5" | | | ≈ 10 → 20 |
| Majeur | 4,5" | | | ≈ 10 → 20 |
| Annulaire | 4,5" | | | ≈ 10 → 20 |
| Auriculaire | 4,5" | | | ≈ 10 → 20 |

## G2 : gant seul après calibration

- **Méthode :** calibrer (BOOT), puis `s` ; main ouverte, poing, chaque doigt seul.
- **Valeurs `i` (ouvert / fermé) :** ___
- **Observations :** 0 % main ouverte : oui / non ; ≈ 100 % au poing : oui / non ; un doigt fait bouger les autres : oui / non
- **Conclusion :**

## G3 : liaison ESP-NOW

| Distance | Durée | Paquets reçus | Paquets perdus | % perdus |
|---|---|---|---|---|
| 1 m | 5 min | | | |
| 5 m | 5 min | | | |
| 10 m | 5 min | | | |

## G4 : gant + main, servos sans fil

- **Observations :** chaque servo suit le bon doigt : oui / non ; bon sens : oui / non
- **Conclusion :**

## G5 : gant + main complète

- **Réglages retenus :** vitesse de la main = ___ ; `LISSAGE` du gant = ___
- **Observations :** délai ressenti ; tremblements ; prise d'un objet
- **Conclusion :**

## G6 : perte du gant

- **Méthode :** débrancher la batterie du gant pendant que la main est à moitié fermée.
- **Observations :** la main garde sa position : oui / non ; message « Gant perdu » : oui / non ; reprise au rebranchement : oui / non

---

# Essais de la commande par caméra (C0 à C7)

Code : `logiciel/bras-gestes/` (page web) et `firmware/bras_gestes/` (ESP32), repris du dépôt
`hamdiahmedmoussa/Engineering-Project` (branche `claude/projets-ingenierie`). Voir README, sections 3.2, 4, 10.4, 10.5 et 12.2.

> **Avant C1 à C7 sur la main câblée :** depuis le 19/12/2026, `bras_gestes` utilise les mêmes canaux que
> `main_robotique_pca9685` (0-4 doigts, 5 poignet, 6 coude, 7 épaule, 8 base) et 500-2500 µs (README,
> section 10.5). L'essai C2 (servos sans rien d'attaché) reste obligatoire avant d'attacher un fil.

## C0 : vérifications logicielles (sur ordinateur)

- **Date :** 19/12/2026.
- **Compilation du firmware** `firmware/bras_gestes/` avec `arduino-cli compile --fqbn esp32:esp32:esp32`
  (carte esp32:esp32 4.0.0, bibliothèque Adafruit PWM Servo Driver Library 3.0.3) :
  **réussie** (code de sortie 0). Programme : 318 905 octets (24 % de 1 310 720) ; variables globales :
  24 864 octets (7 % de 327 680). Compilation **refaite** le même jour lors de la relecture du dossier :
  même résultat (code de sortie 0, 318 905 octets). Cela prouve que le code se compile, pas qu'il
  fonctionne sur le matériel.
- **Copie conforme :** les fichiers copiés ont été comparés un par un au dépôt d'origine (19/12/2026) :
  identiques, sauf les adaptations de chemin annoncées (`.gitignore`, `#include` du test C++,
  `limites-identiques.test.ts`, commentaire de `reglages.ts`) ; `package-lock.json` identique (même empreinte git).
- **Tests C++ du protocole** (`firmware/tests_bras_gestes/test_protocole.cpp`) : **non vérifiés ici**,
  aucun compilateur C++ pour ordinateur (g++) n'est installé sur le poste utilisé. Commande à lancer
  depuis `E-02-bras-main/` :
  `g++ -std=c++17 -o test firmware/tests_bras_gestes/test_protocole.cpp && ./test`
  (résultat attendu : « Tous les tests passent. »).
- **Tests de la page** : les 3 fichiers `src/bras/*.test.ts` (16 tests) ont été exécutés le 19/12/2026 avec
  Node 24.21.0 et un **mini-remplaçant de Vitest** (sans `npm install`, outil :
  [`../logiciel/verif_tests_sans_npm/`](../logiciel/verif_tests_sans_npm/LISEZMOI.md)) :
  **16 réussis, 0 échoué**, y compris `limites-identiques` (le chemin adapté vers
  `firmware/bras_gestes/limites.h` fonctionne et les limites de la page et de l'ESP32 sont identiques).
  Le remplaçant a été contrôlé avec un test volontairement faux (bien signalé en échec).
  **Non vérifié ici :** le vrai Vitest (`cd logiciel/bras-gestes && npm install && npm test`), la
  compilation TypeScript (`npm run build`) et la page dans le navigateur (caméra, MediaPipe, Web Serial).
- **Essais déjà faits dans le dépôt d'origine :** le README d'origine annonce 16 tests Vitest et des
  tests C++ du protocole ; aucun compte rendu d'essai sur le matériel n'y figure. Résultat à
  reconfirmer ici.
- **Conclusion :** le firmware compile et la logique de la page (angles, filtre, message, limites) passe ses
  tests. Restent à faire : tests C++ du protocole (avec g++), `npm test` avec le vrai Vitest, puis C1 sur le matériel.
- **Après l'harmonisation des canaux (19/12/2026)** : `limites.h` modifié (table `CANAUX`, `US_MIN`/`US_MAX`) et
  `ecrireAngle()` passé à 500-2500 µs. Compilation **refaite : réussie** (code de sortie 0, 318 905 octets, 24 % ;
  24 864 octets de RAM, 7 %). `test_protocole.cpp` compile (vérification de syntaxe avec `xtensa-esp32-elf-g++`),
  mais n'a **pas été exécuté** (pas de g++ pour ordinateur). Les limites n'ont pas changé : le test
  `limites-identiques` reste valable.

## C1 : un servo seul, au Moniteur série

- **Montage :** ESP32 + PCA9685 + **un** servo sur la sortie 1 (index, table commune depuis le 19/12/2026 ;
  c'était la sortie 5 avant l'harmonisation), rien d'attaché ; alimentation 6 V avec
  interrupteur d'arrêt d'urgence ; masse commune.
- **Méthode :** 115 200 bauds, « Nouvelle ligne ». Envoyer `A 90 90 90 90 20 20 20 20 20`, puis
  `A 90 90 90 90 20 120 20 20 20`, puis `A 90 90 90 90 20 200 20 20 20` et `R`.
- **Mesures :** mouvement doux : oui / non ; « Commande refusée » pour 200 : oui / non ; `R` ramène à 20° : oui / non
- **Conclusion :**

## C2 : 9 servos, correspondance des canaux

Table commune depuis le 19/12/2026 (README, section 10.5). L'ordre des angles dans le message reste
`A base épaule coude poignet pouce index majeur annulaire auriculaire`.

| Angle envoyé (un seul à la fois) | Servo qui doit bouger (sortie PCA9685) | Servo qui a bougé | Bon sens ? |
|---|---|---|---|
| Base | Sortie 8 | | |
| Épaule | Sortie 7 | | |
| Coude | Sortie 6 | | |
| Poignet | Sortie 5 | | |
| Pouce | Sortie 0 | | |
| Index | Sortie 1 | | |
| Majeur | Sortie 2 | | |
| Annulaire | Sortie 3 | | |
| Auriculaire | Sortie 4 | | |

- **Courant** (multimètre en série sur le + 6 V) : repos ___ A ; mouvement ___ A ; tension mini ___ V

## C3 : fluidité

- **Méthode :** main immobile 30 s devant la caméra ; puis mouvements lents et rapides.
- **Observations :** tremblement au repos : oui / non ; saccades en mouvement : oui / non
- **Réglages retenus :** `FILTRE.coupureMin` = ___ ; `FILTRE.beta` = ___
- **Conclusion :**

## C4 : images traitées par seconde

| Ordinateur (modèle, processeur) | Navigateur | Éclairage | Images/s affichées |
|---|---|---|---|
| | | | |

## C5 : retard main → robot

- **Méthode :** voir `calculs.md` §6.1 (vidéo de la main et du robot dans la même image).

| Essai | Fréquence vidéo (images/s) | Images de décalage | Retard (ms) |
|---|---|---|---|
| 1 | | | |
| 2 | | | |
| 3 | | | |
| Moyenne | | | Estimation : ≈ 90 à 150 ms |

## C6 : précision des angles

- **Méthode :** envoyer des angles connus au Moniteur série (30°, 60°, 90°, 120°, 150°), mesurer l'angle
  du palonnier au rapporteur.

| Servo | Demandé (°) | Mesuré (°) | Écart (°) |
|---|---|---|---|
| | | | |

## C7 : sécurité (main perdue, pause, câble)

- **Observations :** main sortie de l'image → bras figé : oui / non ; <kbd>Espace</kbd> → pause : oui / non ;
  câble USB débranché → message « Plus de commande » après 3 s et bras immobile : oui / non
- **Conclusion :**
