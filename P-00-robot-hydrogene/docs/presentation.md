# P-00 en clair : le robot autonome à hydrogène vert

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 6 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

> **Où en est-on ?** Le projet est conçu, calculé, et ses programmes sont écrits et testés en simulation. **Rien n'est encore construit.** L'hydrogène attend l'accord de l'université.

## La question

**Un robot peut-il vivre du soleil et du vent, et savoir tout seul quand rentrer faire le plein ?** C'est le projet principal de la promotion : toute la classe, pendant trois ans.

## L'idée

1. **Une station** transforme le soleil et le vent en électricité.
2. Cette électricité casse l'eau en deux gaz. On garde l'**hydrogène**.
3. L'hydrogène est rangé dans des **cartouches** remplies d'un métal qui l'absorbe, comme une éponge.
4. Dans le robot, une **pile à combustible** refait de l'électricité avec cet hydrogène. Elle ne rejette que de l'eau.
5. Le robot roule, évite les obstacles, porte des objets avec ses deux mains.
6. Quand il lui reste juste assez d'énergie pour rentrer, **il rentre, et change lui-même sa cartouche**.

## Une mission

| Moment | Ce que fait le robot |
|---|---|
| Départ | Une personne l'arme sur place, en tenant un bouton 3 secondes |
| Mission | Il va de point en point, à 0,5 m/s au plus, et contourne les obstacles |
| En permanence | Il compare l'énergie qui lui reste à l'énergie du retour |
| « Il est temps » | Il rentre, avec une réserve |
| À la station | Il s'aligne à 2 cm près, grâce à une image collée au mur |
| Plein | Une main retire la cartouche vide, puis met la pleine |

**En plus, une idée de la classe : « viens ».** On porte un gant, on tend le pouce et l'auriculaire : le robot cherche d'où vient le signal, avance en évitant les obstacles et s'arrête à un mètre. Main grande
ouverte : il s'arrête.

## Questions fréquentes

**L'hydrogène, n'est-ce pas dangereux ?** Il brûle très facilement. Le projet en garde donc peu, à basse pression, dans du métal, dehors ou sous un abri ouvert, avec des détecteurs. **Aucun essai sans encadrant ni
procédure signée.**

**Pourquoi pas une simple batterie ?** Une batterie rend 85 % de l'énergie, notre chaîne à hydrogène seulement 22 %. Mais l'hydrogène se garde longtemps et le plein prend 5 minutes. **Mesurer ce compromis est le but.**
Le robot a d'ailleurs aussi une petite batterie, pour les efforts brusques.

**Combien de temps roule-t-il ?** Environ 4 heures avec 4 cartouches. L'objectif promis est de 2 heures.

**Est-ce une intelligence artificielle qui décide ?** Non, pas pour la sécurité. Des règles simples et vérifiées, et plusieurs cartes qui savent s'arrêter seules.

**Combien ça coûte ?** Environ 13 700 $ avec transport et imprévus (≈ 2,4 millions FDJ, estimation), sur trois ans. L'électrolyseur, la pile et les cartouches pèsent lourd dans ce prix : ce sont des pièces rares et
sûres, que l'on ne fabrique pas soi-même.

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Une anomalie coupe l'hydrogène et reste verrouillée | **Vérifié** par des tests du programme |
| Le robot rentre toujours avec sa réserve | **Vérifié en simulation**, à prouver (essai N2) |
| Alignement à 2 cm | **Vérifié en simulation** : 100 sur 100. À prouver (essai N3) |
| « Viens » | **Vérifié en simulation** : 100 arrivées sur 100. Portée réelle inconnue (essai V1) |
| Production d'hydrogène, autonomie, rendement | **Calculés**, à mesurer (essais H2 à H5, R5) |

## Le projet en une phrase, pour le jury

> « Ce robot n'a pas de prise : il va chercher son énergie dans le soleil et le vent de Djibouti, et il sait quand rentrer. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Hydrogène vert** | Produit avec de l'électricité du soleil ou du vent |
| **Électrolyseur** | Sépare l'eau en hydrogène et oxygène |
| **Pile à combustible** | Fait l'inverse : hydrogène + air donnent électricité + eau |
| **Hydrure métallique** | Métal qui absorbe l'hydrogène, à basse pression |
| **LiDAR** | Laser tournant qui mesure les distances tout autour |
| **NL (litre normal)** | Un litre de gaz, à 0 °C et à la pression de l'air |
