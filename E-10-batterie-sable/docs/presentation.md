# E-10 en clair : la batterie de sable

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## La question

**Le sable peut-il garder la chaleur du jour pour la nuit ?** Djibouti a deux choses en abondance : du soleil et du sable. Le soir, le soleil s'en va, mais on cuisine encore.

## L'idée

Marchez pieds nus sur une plage au coucher du soleil : le sable est encore chaud. Notre projet pousse l'idée beaucoup plus loin.

1. **Le jour**, l'électricité d'un panneau solaire chauffe un fil caché dans 20 kg de sable.
2. **Le sable monte jusqu'à 300 °C**, dans une marmite entourée de 10 cm d'isolant.
3. **Le soir**, un ventilateur pousse de l'air dans un tube qui traverse le sable. L'air ressort à plus de 150 °C : assez pour chauffer de l'eau, sécher, cuire.

En Finlande, une vraie batterie de sable chauffe déjà un quartier.

## Une journée

| Heure | Ce qui se passe |
|---|---|
| 9 h | Le panneau commence à chauffer le sable |
| 16 h | Le sable est chaud. On coupe |
| 19 h | On ouvre l'air : la chaleur sort, réglée par la vitesse du ventilateur |
| Le lendemain matin | S'il n'a pas servi, le sable parti de 300 °C est encore vers 127 °C |

*Températures calculées, à confirmer par les essais.*

## Questions fréquentes

**Combien d'énergie dans 20 kg de sable ?** Environ 1,35 kWh à 300 °C, à peu près une grosse batterie de voiture. Mais en **chaleur**, pas en électricité.

**Pourquoi pas une vraie batterie ?** Le sable ne coûte presque rien, ne s'use pas et ne contient aucun produit rare. En échange, il perd sa chaleur en une nuit.

**Un seul panneau suffit-il pour 300 °C ?** Probablement pas : plutôt 180 à 200 °C en une journée. Pour 300 °C, on utilise l'alimentation du laboratoire, ou deux panneaux.

**Est-ce dangereux ?** Oui, comme un four. L'extérieur reste sous 60 °C, mais on ne l'ouvre jamais chaud, on ne le laisse jamais sans surveillance pendant la chauffe, et un encadrant est présent au-dessus de
150 °C.

**Combien ça coûte ?** Environ 790 $ avec les imprévus si l'université prête l'alimentation et le panneau (≈ 140 400 FDJ), 1 000 $ sinon (≈ 177 200 FDJ). Hors transport, estimation.

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme coupe la chauffe au moindre défaut | **Vérifié** par des tests |
| 300 °C en 6 à 8 heures avec 300 W | **Calculé**, à mesurer (essai E7) |
| Encore 120 °C après 12 heures | **Calculé**, marge faible, à mesurer (essai E8) |
| De l'air à 150 °C pendant une heure | À mesurer (essai E9) |

## Le projet en une phrase, pour le jury

> « Ce midi, nous avons rangé du soleil dans du sable. Ce soir, il chauffe votre thé. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Capacité thermique** | L'énergie qu'il faut pour chauffer une matière d'un degré |
| **Isolant** | Une matière qui laisse très mal passer la chaleur |
| **Constante de temps** | Le temps pour perdre presque les deux tiers de l'écart avec l'air : 11 heures ici |
| **Effet Joule** | Un fil traversé par un courant chauffe |
| **Thermocouple** | Un thermomètre fait de deux fils, qui supporte le feu |
