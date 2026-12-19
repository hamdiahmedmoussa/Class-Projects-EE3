# Modèle de détection de la main (non publié dans ce dépôt)

Placer ici le fichier `hand_landmarker.task` (≈ 7,8 Mo), modèle officiel de Google MediaPipe
(licence Apache 2.0). Il n'est pas copié dans le dépôt parce que c'est un gros fichier binaire.

Téléchargement (depuis ce dossier `logiciel/drone-gestes/`) :

```bash
curl -L -o public/modeles/hand_landmarker.task \
  https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/latest/hand_landmarker.task
```

Le programme le charge à l'adresse `/modeles/hand_landmarker.task` (voir `src/gestes/useCamera.ts`).
Le moteur MediaPipe (fichiers `.wasm`) est copié automatiquement dans `public/mediapipe/` par `npm install`.
