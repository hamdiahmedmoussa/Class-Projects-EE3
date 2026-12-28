# E-01 en clair : le hoverboard magnétique

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## La question

**Peut-on faire flotter un objet au-dessus d'une plaque d'aluminium, sans le toucher ?** L'aluminium n'est pourtant pas attiré par les aimants.

La réponse est oui, à une condition : que les aimants **bougent vite**.

## Une expérience à faire en deux minutes

Laissez tomber un aimant dans un tube de cuivre. Il descend lentement, comme dans du miel, alors que le cuivre ne l'attire pas. L'aimant en mouvement crée des courants dans le
métal, et ces courants le repoussent.

Notre projet utilise la même force, mais au lieu de laisser tomber l'aimant, on le fait **tourner**.

## L'idée

Un disque porte 8 aimants puissants et tourne à 5 000 tours par minute, à quelques millimètres d'une plaque d'aluminium. La plaque le repousse. Deux disques sous une petite planche,
et elle flotte.

**Ce n'est pas une planche pour monter dessus.** Elle pèse environ 1 kg et flotte à quelques millimètres. Le but est de **comprendre et de mesurer**.

## Les étapes de l'aventure

| Étape | Ce qu'on voit |
|---|---|
| 1 | L'aimant qui tombe au ralenti dans un tube |
| 2 | Un seul disque, sur un banc, au-dessus d'une balance : elle affiche la force |
| 3 | La première courbe : plus ça tourne, plus ça pousse |
| 4 | Une planche à deux disques, guidée, qui se soulève |
| 5 | La planche libre, qui flotte 30 secondes dans son arène fermée |

## Questions fréquentes

**Pourquoi deux disques, et en sens inverse ?** Avec un seul, la planche se mettrait à tourner dans l'autre sens, comme un hélicoptère sans rotor de queue.

**Pourquoi seulement 5 à 8 minutes ?** Les courants chauffent la plaque. Porter un kilo ainsi demande 150 à 240 W en permanence.

**Est-ce dangereux ?** **Oui, c'est l'un des projets les plus dangereux du dossier.** Un aimant arraché partirait comme un projectile. Un anneau d'aluminium les retient, un carter transparent
entoure tout, et un encadrant est toujours présent. Les personnes qui portent un stimulateur cardiaque restent à distance.

**À quoi ça sert ?** Le même effet freine des trains et des montagnes russes sans frottement, et trie l'aluminium dans les centres de recyclage.

**Combien ça coûte ?** Environ 850 $ avec les imprévus, hors transport (≈ 151 000 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme coupe les moteurs dans les 12 cas de danger prévus | **Vérifié** par des tests |
| Le phénomène existe | **Connu** depuis le XIXᵉ siècle |
| Notre disque pousse au moins 6 N | **Calculé** (10 à 20 N), à mesurer (essai E3) |
| Les aimants tiennent | À prouver **avant tout le reste**, dans le carter (essai E2) |
| La planche flotte 30 secondes | À démontrer (essai E7) |

## Le projet en une phrase, pour le jury

> « L'aluminium n'est pas magnétique. Pourtant, il va porter cette planche. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Induction** | Un aimant qui bouge crée une tension dans un métal |
| **Courants de Foucault** | Les courants qui tournent alors dans la plaque |
| **Loi de Lenz** | Ces courants s'opposent toujours à ce qui les a créés |
| **Portance** | La force vers le haut |
| **Traînée** | La force qui freine le disque : c'est le prix à payer |
| **Homme mort** | Bouton à tenir appuyé : si on le lâche, tout s'arrête |
