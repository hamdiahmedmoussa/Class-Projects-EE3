# Projet E-06 : Le drone piloté par les doigts

Projet de classe Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie II.
Langue de travail : **français**, explications simples, étape par étape. Dépôt public : aucun nom d'étudiant.
Encadrants : Dr Fathi Farah Fadoul, **Mme** Hamda Abdi Atteyeh.

## Promesse du dossier de présentation
Une caméra reconnaît la main et traduit chaque geste en commande ; validation dans un simulateur 3D, puis
mini-drone réel. Mesures : **temps de réponse geste → mouvement** et **taux de gestes mal interprétés**.
Vigilance : **vérifier la réglementation des drones à Djibouti avant l'achat**.

| Phase | Partie | Statut |
|---|---|---|
| 1 | Simulateur 3D (webcam + MediaPipe, navigateur) | Code repris dans `logiciel/drone-gestes/` ; `npm test` 19/19 et `npm run build` réussis (28/12/2026, GitHub) ; essais S0-S5 à faire |
| 2 | Passerelle Python → DJI Tello | Écrite le 28/12/2026 (`logiciel/passerelle_tello/`), 22 essais avec un faux drone ; jamais essayée en vrai |
| 3 | Gestes → vrai drone, mesures, démonstration | À faire |

## Décisions prises
- Vision : **MediaPipe Hand Landmarker** dans le navigateur (React + TypeScript + Vite + Three.js). Image jamais envoyée sur internet.
- Gestes (règles géométriques, pouce ignoré) : ouverte = décoller/rester, inclinée = gauche/droite (zone morte 12°, max 40°), index = monter, deux doigts = descendre, poing = atterrir.
- Stabilisation : confirmation 0,2 s (poing 0,08 s) ; main perdue 0,8 s → atterrissage.
- Priorités (`pilotage.ts`) : urgence (Espace / bouton) > clavier > main perdue > main.
- Simulateur : inertie du premier ordre k = 4 s⁻¹ (τ = 0,25 s), pièce ± 3 m, plafond 2,5 m, décollage à 1 m.
- Drone réel : **Ryze/DJI Tello** (≈ 80 g). Plan B : Crazyflie 2.1. Plus tard possible : ESP-Drone.
- Liaison : navigateur → WebSocket `localhost:8765` → passerelle Python (sans bibliothèque) → UDP. Envoi 20 fois/s, vitesse `rc` limitée à 30 % au début, chien de garde 300 ms (arrêt) / 1 s (atterrissage), batterie < 30 % refus de décoller, < 20 % atterrissage, Échap = `land`, 2e appui = `emergency`, journal CSV pour mesurer la latence.
- Hélices : protège-hélices toujours, lunettes < 3 m, jamais attraper le drone en vol, `emergency` = chute (voir README rubrique 13) ; le Tello garde sa dernière consigne `rc` → chien de garde obligatoire ; vitesse réelle à mesurer (D1).
- Vol **en intérieur seulement**, salle climatisée ≥ 4 m × 4 m, opérateur à 2 m, encadrant présent, protège-hélices, lunettes, LiPo chargées sous surveillance en sac ignifugé.

## Fichiers
- `README.md` : rapport (18 rubriques). `docs/` : materiel, calculs, fabrication, essais. `docs/photos/` vide.
- `logiciel/drone-gestes/` : code d'origine (dépôt `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`, dossier `drone-gestes/`). Modifié seulement : nom retiré de `index.html`, `public/modeles/*.task` dans `.gitignore`, `public/modeles/LISEZMOI.md`.
- `logiciel/passerelle_tello/` : `regles.py` (toutes les sécurités, pures), `lien_web.py` (vérifie l'origine), `faux_tello.py`, `passerelle.py`.
  Vrai drone seulement avec `--voler` **et** la touche A avant chaque décollage : ne jamais retirer ces deux barrières.
- `src/drone/liaison.ts` + `pilotage.ts` : l'urgence reste active tant que le **vrai** drone vole (`finUrgence()`).
- Le modèle `hand_landmarker.task` (7,8 Mo) **n'est pas dans le dépôt** : le télécharger (commande dans le README, rubrique 10).

## Vérifications
- 19/12/2026 : `bun test` (Bun 1.4.4) sur une copie de `src/` avec un module `vitest` qui réexporte `bun:test` : 15 pass, 0 fail. Pas de lanceur sans npm dans le dossier. `npm install`, `npm test`, `npm run build`, interface, caméra : **non vérifiés ici**.

## Estimations clés (docs/calculs.md)
- Temps de réponse : ≈ 0,28-0,42 s en simulation, ≈ 0,4-0,8 s avec le Tello. Objectifs < 0,5 s et < 0,8 s.
- Taux d'erreur : 250 gestes par condition (5 × 50). Objectif ≤ 5 %, aucun poing manqué.
- Budget ≈ 250-290 $ (≈ 44 000-51 500 FDJ).

## À compléter (équipe / coordinateur)
Réglementation drones à Djibouti et salle autorisée ; budget réel et qui paie ; PC et webcam disponibles ; fournisseur
et prix du Tello ; dates (présentation, soutenance) ; mesures déjà faites sur le simulateur ; licence du code d'origine.

## Prochaines étapes
1. Sur un PC avec internet : `npm install`, télécharger le modèle, `npm test`, `npm run build`, `npm run dev` (essai S0).
2. Essais S1 à S5 (fiabilité, latence, sécurités) et ajustement des réglages.
3. En parallèle : démarches réglementation + salle (A0), puis achat du drone.
4. S'entraîner avec le faux drone, puis essais D1-D2 hélices démontées puis montées.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
