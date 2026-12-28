# U-01 en clair : fabriquer de l'eau douce avec le soleil

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

Djibouti a la mer, le soleil et un air souvent humide, mais très peu d'eau douce. Une grande usine de dessalement fonctionne à Doraleh, et elle sert la
ville. Un village loin du réseau, ou une famille sur la côte sans électricité fiable, n'en profite pas.

## L'idée

Le soleil fait déjà ce travail dans la nature : il évapore la mer, et la pluie retombe sans sel. Le projet le fait en petit, de **deux façons**, et compare :

| | Volet A : l'eau de la mer | Volet B : l'eau de l'air |
|---|---|---|
| Pour qui | Les habitants de la côte | Les villages de l'intérieur, sans mer ni puits |
| Principe | Chauffer l'eau de mer au soleil et récupérer la vapeur | Un matériau « éponge » boit l'humidité la nuit et la rend le jour, au soleil |
| Production visée, par jour | 1,5 à 3 litres pour un quart de mètre carré | 0,1 à 0,2 litre pour un demi mètre carré |
| Électricité du réseau | Aucune | Aucune |

*Valeurs calculées, à confirmer par les essais.*

## L'astuce du volet A : utiliser la même chaleur quatre fois

Dans un distillateur ordinaire, la vapeur se condense sous la vitre et sa chaleur est perdue. Ici, elle se condense sur une plaque dont l'autre face est
mouillée d'eau de mer. La chaleur rendue évapore donc encore de l'eau, et ainsi de suite sur **quatre étages**. C'est comme passer le même billet de main en
main : chaque étage s'en sert avant de le donner au suivant.

## Une journée avec l'installation

| Heure | Volet A | Volet B |
|---|---|---|
| 6 h | Début d'une nouvelle journée de mesure | On ferme le caisson, plein d'humidité |
| 12 h | Plaque du haut à environ 75 °C, les gouttes tombent dans la bouteille | Le matériau chauffe et rend sa vapeur, qui se condense à l'ombre |
| 18 h | La production ralentit, puis s'arrête dans la soirée | On ouvre le caisson |
| Nuit | On rince le sel | Un petit ventilateur fait entrer l'air humide |

Une station de mesure pèse l'eau en continu et note tout, chaque minute, sur une carte mémoire.

## Questions fréquentes

**Peut-on boire cette eau ?** **Non, pas avant l'analyse d'un laboratoire et l'accord des encadrants.** L'eau distillée doit être filtrée, enrichie en minéraux
puis désinfectée. Une eau claire n'est pas forcément une eau saine.

**Pourquoi si peu de litres ?** Le prototype est petit : un quart de mètre carré. Ce qui compte est la production **par mètre carré**, qu'on pourra multiplier.

**Pourquoi étudier l'air, s'il donne moins ?** Parce que c'est la seule source là où il n'y a rien d'autre. Le projet dira honnêtement si cela en vaut la peine.

**Est-ce dangereux ?** Le verre peut casser et les plaques brûlent. La lampe de désinfection abîme les yeux : elle ne s'allume que boîtier fermé.

**Combien ça coûte ?** Environ 860 $ avec les imprévus (≈ 153 000 FDJ), pour les deux volets et la station de mesure (estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme de mesure compte l'eau correctement | **Vérifié** en simulation, à environ 1 % près |
| Le programme compile | **Vérifié** le 25/12/2026 |
| Quatre étages donnent au moins deux fois plus qu'un distillateur simple | **Calculé**, à vérifier (essai A4) |
| L'air de Djibouti peut donner 0,1 litre par jour | **Calculé**, à vérifier (essai B2) |
| L'eau traitée est bonne à boire | À vérifier par un laboratoire (essai T2) |

## Le projet en une phrase, pour le jury

> « Deux façons de tirer de l'eau du soleil, mesurées côte à côte dans le climat de Djibouti : nous donnons des litres, pas des promesses. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Distillation** | Évaporer l'eau puis condenser la vapeur : le sel reste derrière |
| **Condensation** | La vapeur redevient liquide sur une surface plus froide, comme sur une bouteille sortie du frigo |
| **Dessiccant** | Matériau qui attire l'humidité, comme les petits sachets des boîtes à chaussures |
| **TDS** | Quantité de matières dissoutes, en mg par litre. Mer ≈ 38 000, objectif ici < 50 |
| **Saumure** | Eau de mer devenue plus salée, à rejeter diluée |
| **Reminéraliser** | Remettre un peu de minéraux : l'eau distillée pure n'est pas agréable ni souhaitable tous les jours |
