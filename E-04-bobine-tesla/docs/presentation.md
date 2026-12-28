# E-04 en clair : la bobine Tesla musicale

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

> **Danger mortel.** Ce projet utilise la tension du secteur et des arcs électriques. **Personne ne le construit ni ne l'allume sans un enseignant présent.** Ce document explique, il ne
> remplace pas la procédure de sécurité du [rapport](../README.md#13-sécurité).

## La question

**Peut-on faire jouer une mélodie à des éclairs ?** Pas avec un haut-parleur : c'est l'arc électrique lui-même qui chante.

## L'idée

Un éclair claque parce qu'il chauffe l'air d'un coup. Un claquement, c'est un bruit. Mais **440 claquements par seconde, bien réguliers, c'est un la**.

La bobine Tesla fabrique des arcs de plus de 10 cm. Un petit ordinateur décide de l'instant de chacun. En changeant leur rythme, il joue une mélodie.

## L'image pour comprendre : la balançoire

Pousser une balançoire une seule fois ne donne pas grand-chose. La pousser un peu, **toujours au bon moment**, l'envoie très haut. La bobine fait pareil avec l'électricité : elle est
poussée 300 000 fois par seconde, exactement à son rythme, et la tension monte à des dizaines de milliers de volts.

## Une démonstration

| Moment | Ce qui se passe |
|---|---|
| Avant | Le public est à plus de 3 m, derrière une barrière. Les personnes avec un stimulateur cardiaque sortent de la salle |
| Clé tournée | L'opérateur, relié à la bobine par une simple fibre de lumière, arme le système |
| Musique | Les arcs jouent une gamme, puis « Frère Jacques » |
| 3 minutes au plus | Arrêt automatique, pour laisser refroidir |
| Après | On attend, on mesure, on décharge. Alors seulement, on s'approche |

## Questions fréquentes

**Pourquoi une fibre de lumière et pas un fil ?** Un fil pourrait conduire un arc jusqu'à l'opérateur. La lumière, non.

**Peut-on toucher les arcs, comme dans certaines vidéos ?** **Non, jamais.** À cette fréquence, le courant peut brûler sous la peau sans qu'on le sente tout de suite.

**Est-ce que ça joue n'importe quelle chanson ?** Une ou deux notes à la fois, entre 65 et 1 047 vibrations par seconde. Une mélodie simple sonne très bien, un orchestre non.

**À quoi ça sert ?** À comprendre la résonance, qui est partout : radio, recharge sans fil, imagerie médicale.

**Combien ça coûte ?** Environ 352 $ avec les imprévus si le laboratoire prête ses appareils (≈ 62 500 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme ne dépasse jamais ses limites, quoi qu'on lui demande | **Vérifié** par des tests |
| Les notes sont justes | **Vérifié** par le calcul, à moins de 1 % |
| La bobine résonne vers 310 kHz | **Calculé**, à mesurer (essai E2) |
| Des arcs de 10 cm | **Objectif**, à mesurer (essai E8) |

## Le projet en une phrase, pour le jury

> « Ce que vous entendez n'est pas un haut-parleur. C'est l'air, frappé par des éclairs, au rythme d'une partition. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Résonance** | Pousser au bon rythme pour obtenir un grand effet |
| **Primaire, secondaire** | La petite bobine qui pousse, la grande qui monte en tension |
| **Rafale** | Le très court instant où la bobine est allumée : 150 millionièmes de seconde au plus |
| **Rapport cyclique** | La part du temps où elle est allumée : 10 % au plus |
| **Topload** | L'anneau de métal au sommet, d'où partent les arcs |
