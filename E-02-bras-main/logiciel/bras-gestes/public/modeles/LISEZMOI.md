# Modèle de la main (MediaPipe)

La page charge `public/modeles/hand_landmarker.task` (≈ 7,8 Mo). Ce fichier binaire n'est **pas**
copié dans ce dépôt. Pour l'obtenir, une seule fois, depuis le dossier `logiciel/bras-gestes/` :

```bash
curl -L -o public/modeles/hand_landmarker.task https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/1/hand_landmarker.task
```

C'est le modèle officiel « Hand Landmarker » de Google MediaPipe (page de référence :
https://ai.google.dev/edge/mediapipe/solutions/vision/hand_landmarker). Le même fichier se trouve
aussi dans le dépôt d'origine (`bras-gestes/public/modeles/`, dépôt Engineering-Project, branche
`claude/projets-ingenierie`).

Le moteur MediaPipe (fichiers `.wasm`) est copié automatiquement dans `public/mediapipe/` par
`npm install` (script `scripts/copier-mediapipe.mjs`).
