# U-07 en clair : le réfrigérateur à vaccins sans batterie

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

> **Ce prototype est un travail d'étudiants. Il ne doit jamais contenir de vrais vaccins ni de médicaments.** Les essais se font avec des flacons d'eau. Un appareil
> médical doit être homologué.

## Le problème

Un vaccin doit rester **entre +2 et +8 °C**, du laboratoire jusqu'au bras du patient. Trop chaud, il perd son effet. Et le piège est là : **gelé, il peut être détruit
aussi, sans que cela se voie**.

Dans un poste de santé isolé, le courant se coupe et il fait 40 °C. Un réfrigérateur solaire ordinaire a besoin d'une batterie, et la chaleur use vite les batteries.

## L'idée : stocker du froid

Le jour, le soleil fait tourner le moteur du réfrigérateur, qui fabrique de la glace. La nuit, le moteur s'arrête et **la glace garde le froid**. Aucune batterie pour le
froid : rien à remplacer.

## L'astuce : l'eau à 4 °C

Mettre des vaccins contre de la glace les gèlerait. Or l'eau a une propriété étonnante : **elle est la plus lourde à 4 °C**. Dans un bac avec de la glace en haut, l'eau à
4 °C descend donc au fond et y reste.

On plonge le compartiment des vaccins dans ce fond. Il est entouré d'eau à 4 °C, exactement la bonne température, **sans aucun réglage électronique**. C'est la même raison
qui garde les poissons en vie sous un lac gelé.

## Une journée du réfrigérateur

| Moment | Ce qui se passe |
|---|---|
| 8 h | Le soleil suffit, le compresseur démarre et refait la glace fondue la nuit |
| Midi | Si la glace approche trop du compartiment, il s'arrête : jamais de gel |
| Le soir | Le compresseur s'arrête. L'eau à 4 °C prend le relais |
| La nuit | Un petit ordinateur se réveille toutes les 5 minutes, mesure, note, se rendort |
| Trois jours de nuages | La réserve doit tenir plus de deux jours sans soleil |

## Questions fréquentes

**Combien de temps tient-il sans soleil ?** Environ 58 à 70 heures d'après nos calculs. L'exigence est de 24 heures, et seul l'essai le dira.

**Pourquoi un ordinateur, si la physique suffit ?** Pour **prouver** que la température est restée bonne, et sonner si quelque chose va mal.

**L'ordinateur a besoin d'une pile ?** Oui, une petite, pour lui seul. Si elle est vide, le froid continue.

**Pouvez-vous fabriquer le circuit de gaz vous-mêmes ?** Non. Un frigoriste qualifié le monte et le remplit. C'est une règle de sécurité.

**Combien ça coûte ?** Environ 1 745 $ avec les imprévus (≈ 310 100 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme interdit le compresseur dès qu'il y a un risque de gel | **Vérifié** par des tests |
| Plus de 48 heures sans soleil | **Simulé** (48 à 90 h), à mesurer (essais E4 et E9) |
| Le fond du bac reste à 4 °C | **Principe connu**, à mesurer dans notre caisson (essai E3) |
| 100 % du temps entre 2 et 8 °C | À prouver pendant 7 jours (essai E8), puis en été (E11) |

## Le projet en une phrase, pour le jury

> « La batterie de notre réfrigérateur, c'est un bloc de glace, et son thermostat, c'est une loi de la physique. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Chaîne du froid** | Toutes les étapes où un vaccin doit rester froid, sans exception |
| **Compresseur** | Le moteur d'un réfrigérateur |
| **Autonomie** | Le temps passé entre 2 et 8 °C sans soleil |
| **Entraînement direct** | Le moteur est branché sur le panneau, sans batterie |
| **Fluide frigorigène** | Le gaz du circuit, réservé aux professionnels |
| **Isolant XPS** | Mousse rigide qui empêche la chaleur d'entrer |
