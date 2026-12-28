# Fiches d'essais · E-06 Le drone piloté par les doigts

Une fiche par essai. Remplir : date, montage, mesures, ce qui a marché, ce qui n'a pas marché,
conclusion. Ajouter photos et vidéos dans `docs/photos/` (**sans visage ni nom** des personnes : dépôt public ;
demander l'accord des participants avant de filmer).

Protocole écrit **avant** les essais, comme demandé par le dossier de présentation. Les valeurs visées
viennent du cahier des charges (README, rubrique 3) et de `docs/calculs.md`.

## Tableau récapitulatif

| N° | Essai | Critère de réussite | Statut |
|---|---|---|---|
| V0 | Tests automatiques de la logique | 19 tests sur 19 réussis | **Réussi** le 28/12/2026 (`npm test` et `npm run build`, serveurs de GitHub) |
| S0 | Installation et lancement du simulateur | Page affichée, caméra active, points de la main dessinés | À faire |
| S1 | Taux de gestes mal interprétés | ≤ 5 % par geste en lumière normale | À faire |
| S2 | Effet de l'éclairage et de la distance | Taux ≤ 10 % dans chaque condition testée | À faire |
| S3 | Temps de réponse en simulation | Moyenne < 0,5 s ; poing < 0,3 s | À faire |
| S4 | Main perdue | Atterrissage déclenché entre 0,8 et 1,0 s après la disparition, 10 fois sur 10 | À faire |
| S5 | Atterrissage d'urgence et priorités | Espace / bouton rouge prioritaire sur tout, 10 fois sur 10 | À faire |
| A0 | Réglementation et autorisation de la salle | Réponse écrite obtenue | À faire |
| D0 | Réception et inspection du drone | Drone et batteries en bon état, charge sans échauffement anormal | À faire |
| D0b | Briefing et exercice de sécurité | Répéter à sec (hélices démontées) arrêt d'urgence, incident LiPo, premiers secours | À faire |
| D1 | Passerelle au clavier, décollage/atterrissage | 10 décollages/atterrissages sans incident | À faire (réussi avec un faux drone) |
| D2 | Chien de garde de la passerelle | Le drone s'arrête en < 0,5 s et atterrit en < 1,5 s si le simulateur se tait | À faire (faux drone : 0,27 s et 0,98 s) |
| D3 | Gestes → vrai drone, vitesse limitée à 30 % | Toutes les commandes obéies, aucune sortie de zone | À faire |
| D4 | Temps de réponse avec le vrai drone | Moyenne < 0,8 s ; poing → descente < 0,5 s | À faire |
| D5 | Taux d'erreur en vol réel | ≤ 5 %, aucun décollage non voulu | À faire |
| D6 | Démonstration devant les encadrants | Parcours complet décollage → déplacements → atterrissage, sans intervention au clavier | À faire |

---

## V0 · Tests automatiques de la logique

- **But :** vérifier que la reconnaissance des gestes, la stabilisation et la simulation font ce qui est prévu.
- **Méthode prévue :** `npm install` puis `npm test` dans `logiciel/drone-gestes/` (vitest, 15 tests).
- **Lanceur sans npm :** `logiciel/drone-gestes/` n'en contient pas (seul `npm test` = vitest existe ; le seul script est
  `scripts/copier-mediapipe.mjs`).
- **Fait le 19/12/2026 (vérification partielle, relue) :** sans `npm install`, copie de `src/` dans un dossier de travail
  hors dépôt, avec un module `vitest` de remplacement qui réexporte `bun:test` ; commande `bun test src/gestes src/drone`
  avec **Bun 1.4.4** (Node.js 22.23.5 disponible ici, non utilisé). Le code du dépôt n'est pas modifié.
- **Résultat exact :** `15 pass, 0 fail, 35 expect() calls, 3 fichiers` ; **15 tests sur 15 réussis** (gestes de base, main inclinée, sens de l'inclinaison, zone morte,
  vitesse à 26° et au-delà de 40°, geste unique ignoré, confirmation, poing plus rapide, main perdue, décollage
  à 1 m, plafond et murs, priorité de l'atterrissage, inertie).
- **Non vérifié :** la compilation TypeScript complète (`npm run build`), l'interface React, la caméra et la
  scène 3D. Commande à lancer : `npm install && npm test && npm run build`.
- **Le 28/12/2026 :** `npm ci`, `npm test` (vitest, **19 tests sur 19**, dont 4 pour la liaison) et `npm run build` réussis sur les
  serveurs de GitHub. Restent à essayer à la main : l'interface, la caméra et la scène 3D (S0).
- **Conclusion :** la logique et la compilation sont bonnes. Les tests ne
  prouvent rien sur la caméra ni sur le vrai drone.

## S0 · Installation et lancement du simulateur

- **Date :** ___ **PC (processeur, carte graphique) :** ___ **Navigateur et version :** ___
- **Méthode :** suivre `docs/fabrication.md`, étape 1.
- **Mesures :** `npm test` : ___ / 15 ; `npm run build` sans erreur : oui / non ; caméra active : oui / non ;
  détection sur carte graphique (GPU) ou processeur (CPU) : ___ ; fluidité de la scène (images/s, outil du navigateur) : ___
- **Critère de réussite :** page affichée, points de la main dessinés, le drone décolle avec la main ouverte.
- **Conclusion :**

## S1 · Taux de gestes mal interprétés

- **But :** chiffrer la fiabilité de la reconnaissance (mesure promise dans le dossier).
- **Montage :** poste réglé comme dans `docs/fabrication.md` étape 2 ; main à 0,7 m ; lumière normale de la salle.
- **Méthode :** l'opérateur fait 50 fois chaque geste (ouverte, poing, index, deux doigts, main inclinée à environ 30°),
  dans un ordre tiré au sort, en tenant chaque geste 1 s puis en baissant la main. Un observateur note le geste
  affiché dans le tableau de bord. Au moins 2 opérateurs différents (aucun nom noté, seulement « opérateur A, B »).
- **Mesures (tableau de confusion, à remplir) :**

| Fait \ Reconnu | Ouverte | Poing | Index | Deux doigts | Inconnu | Aucun |
|---|---|---|---|---|---|---|
| Ouverte | | | | | | |
| Poing | | | | | | |
| Index | | | | | | |
| Deux doigts | | | | | | |
| Inclinée 30° (sens correct ?) | | | | | | |

- **Calcul :** taux d'erreur = erreurs / 50 par geste et global sur 250, avec la marge à 95 % (`docs/calculs.md` § 4).
- **Critère de réussite :** ≤ 5 % par geste ; **aucun « poing » manqué** (geste de sécurité).
- **Conclusion :**

## S2 · Éclairage et distance

- **Méthode :** refaire S1 en version courte (20 essais par geste) dans chaque condition :
  lumière du jour, néon seul, contre-jour (fenêtre derrière l'opérateur), main à 0,5 m, 1 m et 1,5 m.
- **Mesures :** taux d'erreur par condition : ___
- **Critère de réussite :** ≤ 10 % dans chaque condition ; sinon, noter la limite d'utilisation (ex. « pas de contre-jour »).
- **Conclusion :**

## S3 · Temps de réponse en simulation

- **But :** mesurer le temps entre le geste et le mouvement (mesure promise dans le dossier).
- **Montage :** téléphone au ralenti (240 images/s si possible) qui filme en même temps la main et l'écran.
- **Méthode :** 20 fois pour chacun : main ouverte → index (début de montée) ; index → deux doigts ;
  main droite → inclinée ; main ouverte → poing (début de descente). Compter les images entre le début
  du geste et le premier mouvement visible du drone.
- **Mesures :** images/s du téléphone : ___ ; moyenne : ___ s ; écart-type : ___ s ; maximum : ___ s (par geste)
- **Comparaison :** estimation 0,28-0,42 s (0,16-0,30 s pour le poing), `docs/calculs.md` § 3.
- **Critère de réussite :** moyenne < 0,5 s ; poing < 0,3 s.
- **Conclusion :**

## S4 · Main perdue

- **Méthode :** drone simulé en vol à 1,5 m ; retirer brusquement la main du champ (10 fois) ; puis cacher la main
  0,5 s seulement et la remettre (10 fois).
- **Mesures :** délai avant le début de l'atterrissage (vidéo au ralenti) : ___ s ; atterrissages non voulus
  quand la main est cachée 0,5 s : ___ / 10
- **Critère de réussite :** atterrissage entre 0,8 et 1,0 s, 10 fois sur 10 ; aucun atterrissage pour une absence de 0,5 s.
- **Conclusion :**

## S5 · Atterrissage d'urgence et priorités

- **Méthode :** en vol, tenir l'index levé (montée) puis appuyer sur Espace ; recommencer avec le bouton rouge ;
  puis avec une flèche du clavier enfoncée en même temps.
- **Mesures :** urgence obéie : ___ / 10 ; le drone redécolle-t-il tout seul après s'être posé ? oui / non
- **Critère de réussite :** urgence prioritaire sur la main et le clavier, 10 fois sur 10.
- **Remarque à vérifier :** dans `pilotage.ts`, une commande clavier passe **avant** la sécurité « main perdue »
  (choix volontaire : l'opérateur reprend la main au clavier). À garder ou non pour le vrai drone : décision à noter.
- **Conclusion :**

## A0 · Réglementation et salle

- **Démarches :** voir `docs/fabrication.md` étape 3.
- **Réponses obtenues :** autorité de l'aviation civile : ___ ; université (salle, horaires) : ___ ; encadrant qui valide les règles : ___
- **Critère de réussite :** autorisation ou réponse écrite indiquant qu'aucune démarche n'est nécessaire pour un vol en intérieur.

## D0 · Réception et inspection du drone

- **Mesures :** masse du drone avec batterie : ___ g ; état des 3 batteries (gonflement, chocs) : ___ ;
  température de la salle pendant la charge : ___ °C ; durée de charge : ___ min ; échauffement anormal : oui / non
- **Critère de réussite :** tout en bon état, charge sans échauffement.

## D0b · Briefing et exercice de sécurité

- **Méthode :** avant tout vol, avec l'encadrant : lire à voix haute les règles du README (rubrique 13) ; **hélices
  démontées**, chaque participant joue son rôle (pilote, personne à l'arrêt d'urgence, observateur de la zone) ;
  simuler une main qui fonce vers quelqu'un, une batterie qui gonfle (sac + seau de sable), une coupure de lèvre
  (trousse de premiers secours, qui appelle qui).
- **Mesures :** temps entre « stop » et appui sur la touche d'urgence : ___ s ; emplacement de la trousse et du numéro
  d'urgence connu de tous : oui / non ; encadrant présent : ___
- **Critère de réussite :** arrêt d'urgence enclenché en moins de 2 s ; chacun sait quoi faire ; règles signées par l'encadrant.
- **Conclusion :**

## D1 · Passerelle au clavier, décollage et atterrissage

- **Montage :** zone de vol préparée (`docs/fabrication.md` étape 4), protège-hélices montés, opérateur derrière la ligne à 2 m.
- **Méthode :** (a) hélices démontées : connexion, lecture de la batterie, commandes `rc` sans effet dangereux ;
  (b) hélices remontées : 10 cycles décollage → vol stationnaire 10 s → atterrissage au clavier.
- **Mesures :** batterie lue : ___ % ; dérive en stationnaire (cm en 10 s) : ___ ; incidents : ___
  ; vitesse réelle du Tello à `rc` 30 % (distance en 2 s au mètre ruban ÷ 2) : ___ m/s (hypothèse : 0,5 m/s, `docs/calculs.md` § 5)
- **Critère de réussite :** 10 cycles sans incident ; refus de décoller si batterie < 30 %.
- **Conclusion :**

## D2 · Chien de garde

- **Méthode :** drone en stationnaire ; (a) fermer l'onglet du simulateur ; (b) couper le Wi-Fi du PC ; (c) arrêter la passerelle.
- **Mesures :** délai avant arrêt (vitesse nulle) : ___ s ; délai avant atterrissage : ___ s, dans chaque cas.
- **Critère de réussite :** arrêt < 0,5 s et atterrissage < 1,5 s en (a) ; en (b) et (c), le Tello atterrit de lui-même
  (sécurité du constructeur après 15 s sans commande, à vérifier) : rester prêt à intervenir.
- **Conclusion :**

## D3 · Gestes → vrai drone (vitesse limitée)

- **Méthode :** vitesse `rc` limitée à 30 % ; suivre une séquence écrite : décoller, monter, aller à droite, à gauche,
  descendre, atterrir. Répéter 5 fois.
- **Mesures :** commandes obéies : ___ / 30 ; sorties de zone : ___ ; décollages non voulus : ___
- **Critère de réussite :** toutes les commandes obéies, aucune sortie de zone.
- **Conclusion :**

## D4 · Temps de réponse avec le vrai drone

- **Méthode :** comme S3, en filmant la main et le drone ; en parallèle, le fichier CSV de la passerelle donne l'heure de
  chaque commande reçue (part « vision » et part « drone »).
- **Mesures :** moyenne : ___ s ; maximum : ___ s ; part vision : ___ s ; part liaison + drone : ___ s
- **Comparaison :** estimation 0,4-0,8 s (`docs/calculs.md` § 3).
- **Critère de réussite :** moyenne < 0,8 s ; poing → début de descente < 0,5 s.
- **Conclusion :**

## D5 · Taux d'erreur en vol réel

- **Méthode :** S1 en version courte (20 essais par geste), drone en vol, bruit des hélices et mouvements dans la salle.
- **Mesures :** taux d'erreur global : ___ % ; décollages non voulus : ___
- **Critère de réussite :** ≤ 5 % ; aucun décollage non voulu.
- **Conclusion :**

## D6 · Démonstration

- **Date :** ___ **Encadrant(s) présent(s) :** ___
- **Déroulé :** présentation du simulateur, puis vol réel avec le parcours de D3, puis démonstration des sécurités
  (main perdue, poing, urgence).
- **Résultat :** ___
