# E-03 en clair : la main bionique

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## La question

**Peut-on commander une main artificielle avec ses muscles ?** Quand vous serrez le poing, vos muscles produisent une minuscule électricité. On peut la lire à travers la peau, sans aiguille ni
douleur.

Une personne amputée d'une main a souvent gardé les muscles de l'avant-bras. Ils continuent de recevoir les ordres du cerveau. Voilà pourquoi cette idée change des vies.

## L'idée

1. Un **brassard** écoute deux ou trois muscles de l'avant-bras.
2. Un petit programme **reconnaît le geste voulu** : ouvrir, fermer, pincer, pointer.
3. Une **main imprimée en 3D** l'exécute aussitôt, sans fil, et serre plus ou moins fort selon l'effort.

## Ce qui se passe quand on serre le poing

| Temps | |
|---|---|
| 0 | Le cerveau envoie l'ordre au muscle |
| Quelques millièmes de seconde | Le muscle produit une tension : de 50 millionièmes à 5 millièmes de volt |
| Un cinquième de seconde environ | Le programme a reconnu le geste |
| Moins d'une seconde | La main est fermée |

*Durées calculées, à mesurer.*

## Questions fréquentes

**Est-ce qu'on envoie du courant dans le corps ?** **Non.** On écoute seulement. Et le brassard fonctionne sur batterie, jamais branché au secteur quand quelqu'un le porte : c'est la règle la plus
importante du projet.

**Faut-il apprendre à s'en servir ?** Oui, quelques minutes. Le programme apprend aussi : on répète chaque geste une dizaine de fois.

**Pourquoi se trompe-t-il parfois ?** Le signal ressemble à un grésillement, il change avec la sueur et la position des électrodes. Notre but est de 80 % de gestes reconnus parmi cinq.

**Est-ce une vraie prothèse ?** Non. La main reste posée sur une table. C'est un projet d'étude, pas un appareil médical.

**Que deviennent les enregistrements ?** Les volontaires ont un code (V01, V02…). Aucun nom, aucun visage, rien n'est publié.

**Combien ça coûte ?** Environ 435 $ avec les imprévus, hors transport (≈ 77 300 FDJ, estimation). Une prothèse du commerce coûte des dizaines de milliers de dollars.

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Les programmes calculent juste | **Vérifié** par des tests |
| L'apprentissage reconnaît des gestes | **Vérifié** sur des signaux **inventés**. À vérifier sur de vrais muscles (essais E9 et E10) |
| La main garde sa prise si la radio se coupe | **Vérifié** par des tests |
| Elle serre à 15 N | **Calculé**, à mesurer (essai E5) |
| Réaction en moins de 0,3 s | **Calculé**, à filmer (essai E11) |

## Le projet en une phrase, pour le jury

> « Pensez à fermer la main. Elle se ferme. Entre les deux, il n'y a que vos muscles et un programme que nous avons écrit. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **EMG** (électromyogramme) | L'enregistrement de l'électricité des muscles |
| **Électrode** | Pastille collante qui capte le signal sur la peau |
| **Référence** | Troisième électrode, sur un os : elle sert de zéro |
| **Classifieur** | Programme qui range un signal dans une catégorie : ici, un geste |
| **Calibration** | Mesurer le repos et l'effort maximal de chaque personne |
| **Fantôme** | Faux bras électrique, pour essayer le circuit sans personne |
