# bras-gestes : commande du bras et de la main par caméra

Page web (Chrome ou Edge sur ordinateur) : la webcam filme la main, **MediaPipe** repère ses 21 points,
la page calcule **9 angles** (base, épaule, coude, poignet, 5 doigts), les filtre (One Euro), limite leur
vitesse et les envoie par **câble USB** (Web Serial) à l'ESP32 du robot (`../../firmware/bras_gestes/`).
Sans robot branché, un robot en 3D copie déjà les gestes.

Documentation complète (principe, câblage, sécurité, essais, harmonisation des canaux) :
**[README du projet E-02](../../README.md)**, sections 3.2 (cahier des charges), 4 (principe), 8 (câblage),
[10.4](../../README.md#104-commande-par-caméra--origine-du-code-fichiers-et-commandes) (programme),
[10.5](../../README.md#105-incohérence-connue-et-plan-dharmonisation) (harmonisation), 12.2 (essais) et 13 (sécurité).

## Origine

Code repris du dépôt GitHub public `hamdiahmedmoussa/Engineering-Project`, branche
`claude/projets-ingenierie`, dossier `bras-gestes/` (copié le 19/12/2026). Adaptations : chemin de
`limites.h` dans `src/bras/limites-identiques.test.ts`, commentaire de chemin dans `src/bras/reglages.ts`,
une ligne ajoutée au `.gitignore`.

## Lancer

```bash
npm install          # dépendances + copie du moteur MediaPipe dans public/mediapipe
curl -L -o public/modeles/hand_landmarker.task https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/1/hand_landmarker.task
npm run dev          # http://localhost:5173 dans Chrome ou Edge
npm test             # tests Vitest
```

Le modèle `hand_landmarker.task` (≈ 7,8 Mo) n'est pas dans ce dépôt : voir
[`public/modeles/LISEZMOI.md`](public/modeles/LISEZMOI.md).

> **Harmonisé le 19/12/2026 :** le firmware `bras_gestes` utilise maintenant les mêmes canaux PCA9685 que
> `main_robotique_pca9685` (0-4 doigts, 5 poignet, 6 coude, 7 épaule, 8 base) et la même loi d'impulsion
> (500-2500 µs). La page web n'a pas changé. Voir la section 10.5 du README du projet.

État de vérification (19/12/2026) : les 16 tests (`src/bras/*.test.ts`) **passent** quand on les exécute avec
Node 24 et un mini-remplaçant de Vitest, sans `npm install` (voir [`../verif_tests_sans_npm/`](../verif_tests_sans_npm/)).
`npm install`, `npm test` (vrai Vitest), `npm run build` et la page elle-même : **non vérifiés ici**.
