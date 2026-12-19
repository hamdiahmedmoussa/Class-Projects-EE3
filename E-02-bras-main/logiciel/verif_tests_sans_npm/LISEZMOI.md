# Lancer les tests de la page sans `npm install`

Outil ajouté le 19/12/2026 (il ne vient pas du dépôt d'origine de `bras-gestes`). Il sert à vérifier vite
la logique de la page (angles, filtre, message USB, limites identiques à l'ESP32) sur un poste où l'on
ne veut pas installer les dépendances npm (React, Three.js, MediaPipe, Vitest…).

- `vitest-shim.mjs` : mini-remplaçant de Vitest (`describe`, `it`, `expect` avec `toBe`, `toEqual`,
  `toBeCloseTo`, `toBeGreaterThan`, `toBeLessThan`, et `not`).
- `hooks.mjs` + `register.mjs` : redirigent `import "vitest"` vers ce remplaçant et ajoutent l'extension
  `.ts` aux imports relatifs (`./reglages` → `./reglages.ts`).
- `lancer.mjs` : charge les fichiers de test donnés et affiche le résultat.

Il faut **Node.js 22.18 ou plus récent** (lecture directe des fichiers TypeScript). Depuis ce dossier :

```bash
node --import ./register.mjs lancer.mjs ../bras-gestes/src/bras/bras.test.ts ../bras-gestes/src/bras/filtre.test.ts ../bras-gestes/src/bras/limites-identiques.test.ts
```

Résultat attendu : « 16 réussis, 0 échoués, 16 au total ». Résultat obtenu le 19/12/2026 (Node 24.21.0,
Windows 11) : **16 réussis, 0 échoués**.

Limite : ce n'est pas Vitest lui-même. La vérification officielle reste
`cd ../bras-gestes && npm install && npm test`.
