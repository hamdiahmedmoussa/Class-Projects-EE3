# E-07 en clair : le volant d'inertie

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## La question

**Peut-on ranger de l'électricité dans un objet qui tourne ?** Lancez une toupie : vous lui donnez de l'énergie, et elle la garde un moment. Un lourd disque d'acier fait pareil, en beaucoup plus
grand.

## L'idée

1. Tant qu'il y a du courant, un moteur fait tourner un disque de **5 kg à 3 000 tours par minute**.
2. **Coupure !** Le disque continue sur son élan. Le même moteur, entraîné par le disque, devient un générateur.
3. La lampe **ne s'éteint pas**. Elle reste allumée environ une minute.

Une batterie fait mieux en durée. Mais le volant réagit instantanément, ne craint pas la chaleur et ne s'use presque pas. Notre projet compare les deux, honnêtement, avec la même lampe.

## Une démonstration

| Moment | Ce qu'on voit |
|---|---|
| Départ | Le disque accélère derrière son carter, en 90 secondes environ |
| À pleine vitesse | Un léger souffle. La lampe est alimentée par la prise |
| On coupe | Rien ne se passe… et c'est justement le résultat : la lampe reste allumée |
| Une minute plus tard | La lampe s'éteint. Le disque tourne encore |
| Frein | Il faut une minute de plus pour l'arrêter |

*Durées calculées, à confirmer par les essais.*

## Questions fréquentes

**Combien d'énergie y a-t-il dedans ?** Autant qu'un objet de 5 kg tombant de 25 m. C'est beaucoup pour la sécurité, et peu pour l'électricité : 0,34 Wh, moins qu'une pile de télécommande.

**Est-ce dangereux ?** Oui. Le bord du disque va à 113 km/h. Il tourne dans un carter fermé, avec un encadrant, et on monte en vitesse par étapes. Le disque lui-même casserait seulement à six fois cette
vitesse.

**Perd-il son énergie tout seul ?** Oui, vite : la moitié en moins de deux minutes, à cause des frottements. Les grands volants industriels tournent dans le vide, sur des paliers magnétiques.

**À quoi cela sert-il dans la réalité ?** À secourir des hôpitaux et des centres informatiques pendant les quelques secondes où un groupe électrogène démarre.

**Combien ça coûte ?** Environ 575 $ avec les imprévus, hors transport (≈ 102 200 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme freine au moindre défaut | **Vérifié** par des tests |
| Lampe de 5 W tenue 57 secondes | **Calculé**, à mesurer (essai E7) |
| Aucune interruption visible | À vérifier à l'oscilloscope (essai E7) |
| 20 % seulement de l'énergie récupérée | **Calculé**, à mesurer (essai E6) |
| Le carter arrête un éclat | **Non démontré** : c'est pourquoi personne ne se tient dans le plan du disque |

## Le projet en une phrase, pour le jury

> « Nous venons de couper le courant. Vous n'avez rien vu : la lampe est alimentée par un disque d'acier. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Énergie cinétique** | L'énergie d'un objet en mouvement |
| **Moment d'inertie** | Ce qui rend un objet difficile à lancer et à arrêter. La masse au bord compte le plus |
| **Balourd** | Un côté plus lourd que l'autre : tout vibre |
| **Générateur** | Un moteur entraîné de l'extérieur : il donne du courant |
| **Carter** | L'enveloppe d'acier qui protège les personnes |
