# E-06 en clair : le drone piloté par les doigts

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## La question

**Peut-on piloter un drone sans manette, avec une main devant une caméra ?** Une manette demande des heures d'entraînement. Montrer une direction de la main, tout le monde sait le faire.

## L'idée

Une webcam regarde la main. L'ordinateur repère 21 points : le poignet, les articulations, le bout des doigts. Il en déduit le geste et l'envoie au drone.

| Geste | Le drone… |
|---|---|
| ✋ Main ouverte | décolle, puis reste sur place |
| Main ouverte, penchée | va à gauche ou à droite |
| ☝️ Index levé | monte |
| ✌️ Deux doigts | descend |
| ✊ Poing fermé | atterrit |

## D'abord dans l'ordinateur, ensuite en vrai

1. **Un drone en 3D** à l'écran. On peut se tromper sans rien casser. **Il marche déjà.**
2. **Un faux drone** qui répond comme le vrai, pour vérifier les sécurités.
3. **Un vrai petit drone** de 80 g, en salle, avec des protections autour des hélices.

## Questions fréquentes

**Que se passe-t-il si la main sort de l'image ?** Le drone atterrit au bout de 0,8 seconde.

**Et si l'ordinateur se bloque ?** Une passerelle surveille. Sans nouvelles depuis 0,3 seconde, elle arrête le drone sur place ; après 1 seconde, elle le pose.

**Peut-il partir tout seul ?** Non. Une personne doit appuyer sur une touche avant **chaque** décollage.

**Évite-t-il les obstacles ?** Non. Ce petit drone n'a pas de capteurs pour cela. On vole dans une zone vide de 4 m sur 4.

**Peut-il venir jusqu'à moi ?** Pas ce drone. Mais notre [robot P-00](../../P-00-robot-hydrogene/README.md) a reçu cette idée, avec un gant.

**La caméra m'enregistre-t-elle ?** Non. L'image reste dans l'ordinateur.

**Peut-on voler dehors ?** Pas dans ce projet. Et avant même d'acheter le drone, il faut **vérifier la réglementation à Djibouti**.

**Combien ça coûte ?** De 250 à 290 $ (≈ 44 000 à 51 500 FDJ, estimation), presque uniquement pour le drone.

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Les cinq gestes sont compris par le programme | **Vérifié** par des tests, à mesurer avec de vraies mains (essai S1) |
| Le drone s'arrête et se pose si la page se ferme | **Vérifié avec un faux drone** : 0,3 s et 1 s |
| Réponse en moins de 0,8 seconde | **Calculé**, à filmer (essai D4) |
| Moins de 5 % de gestes mal compris | À mesurer (essais S1 et D5) |

## Le projet en une phrase, pour le jury

> « Aucune manette, aucun gant : montrez-lui votre main. Et si vous la baissez, il se pose. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Vision par ordinateur** | Apprendre à une machine à comprendre une image |
| **MediaPipe** | Programme libre de Google qui repère les 21 points de la main |
| **Passerelle** | Le programme qui relie la page web au drone, et qui le protège |
| **Latence** | Le temps entre le geste et le mouvement |
| **Stationnaire** | Le drone vole sans avancer |
