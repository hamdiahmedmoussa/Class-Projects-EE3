# E-08 en clair : le moteur Stirling solaire

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

> **Danger pour les yeux et la peau.** Une parabole de miroirs peut rendre aveugle en un instant, sans douleur. **Aucun essai au soleil sans encadrant ni lunettes de soudage de teinte 10.**

## La question

**Peut-on produire de l'électricité avec le soleil, sans panneau solaire ?** Oui : avec sa chaleur, et un moteur inventé en 1816.

## L'idée

1. Une vieille **antenne parabolique**, recouverte de petits miroirs, rassemble la lumière en une tache de 3 à 4 cm.
2. Cette tache chauffe un tube d'acier jusqu'à 450 °C.
3. Dedans, de l'air enfermé passe sans cesse du chaud au froid. Chaud, il pousse un piston ; froid, il le laisse revenir.
4. Le piston fait tourner une roue, qui entraîne un petit générateur. Une LED s'allume.

Pas d'essence, pas d'explosion, pas de fumée : le moteur Stirling est presque silencieux.

## Une matinée d'essai

| Moment | Ce qui se passe |
|---|---|
| Avant le soleil fort | Zone fermée, lunettes, eau, extincteur. Les miroirs restent couverts |
| On découvre | La tache se pose sur la tête du moteur, qui chauffe |
| Lancement | Une impulsion à la main sur la roue : le moteur continue seul |
| Toutes les 2 à 3 minutes | On réoriente la parabole : le soleil avance |
| Fin, ou alarme | On **tourne la parabole hors du soleil**, puis on attend 30 minutes |

## Questions fréquentes

**Combien d'électricité ?** Très peu : **0,3 à 1 watt** espéré, de quoi allumer une LED. Un panneau de même surface donnerait cent fois plus.

**Alors, à quoi bon ?** À mesurer où part l'énergie, étape par étape. Les grandes centrales solaires à chaleur, elles, gardent leur chaleur pour la nuit : voir notre projet
[E-10](../../E-10-batterie-sable/README.md).

**Peut-il ne pas marcher ?** Oui, le risque est réel : le piston doit être ajusté au centième de millimètre. Nous le disons d'avance, et chaque partie donne un résultat même si le moteur ne tourne pas.

**Combien ça coûte ?** Environ 1 110 $ avec les imprévus, hors transport et usinage extérieur (≈ 197 200 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| L'enregistreur mesure juste et donne l'alarme | **Vérifié** par des tests, sans vrais capteurs |
| 210 W de chaleur au foyer | **Calculé**, à mesurer (essai E3) |
| Le moteur tourne seul | À prouver, d'abord sur une flamme (essai E9) |
| 0,3 W électriques au soleil | **Pas garanti** : le calcul donne 0,15 à 1,3 W (essai E14) |

## Le projet en une phrase, pour le jury

> « Une antenne de télévision, des miroirs et de l'air : nous avons suivi l'énergie du soleil, de la lumière jusqu'à la lampe, et mesuré chaque perte. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Foyer** | Le point où la parabole rassemble la lumière |
| **Défocaliser** | Détourner la parabole du soleil : c'est l'arrêt d'urgence |
| **Piston, déplaceur** | Le premier reçoit la poussée ; le second promène l'air du chaud au froid |
| **Rendement de Carnot** | La limite qu'aucun moteur à chaleur ne peut dépasser |
| **Diagramme p-V** | Une boucle dessinée par la pression et le volume : sa surface est le travail d'un tour |
