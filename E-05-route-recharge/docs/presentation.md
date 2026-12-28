# E-05 en clair : la route qui recharge

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## La question

**Un véhicule électrique peut-il se recharger en roulant, sans jamais se brancher ?** Plus d'attente à la borne, une batterie plus petite, donc une voiture moins chère. Plusieurs pays l'essaient sur de vraies
routes.

## L'idée

Certains téléphones se rechargent posés sur un disque, sans fil. Imaginez des dizaines de ces disques **sous la route**, et un autre sous la voiture.

Le projet le fait en miniature : une piste de 1,2 m avec **8 bobines**, et un petit véhicule. Seule la bobine située sous le véhicule s'allume. Les autres dorment.

## Un passage sur la piste

| Position | Ce qui se passe |
|---|---|
| Avant la piste | Toutes les bobines sont éteintes |
| Un aimant, sous l'avant du véhicule, passe sur un capteur | La première bobine s'allume |
| Le véhicule avance | Elle s'éteint, la suivante s'allume : jamais deux à la fois |
| Bout de la piste | Tout s'éteint. L'écran affiche l'énergie reçue et le rendement |

## Ce que le projet cherche vraiment

Pas seulement « est-ce que ça marche ? », mais **« combien perd-on ? »**, selon :
- la **distance** entre la route et le véhicule ;
- le **décalage** quand on ne roule pas bien au milieu ;
- la **vitesse**.

## Questions fréquentes

**Le véhicule peut-il rouler sans fin ?** Notre calcul dit **non**, pas avec cette piste : il recevrait la moitié à trois quarts de ce qu'il dépense. C'est un résultat, pas un échec. Le projet dira quelle part de
la route il faudrait équiper.

**Pourquoi pas une batterie dans le véhicule ?** Il utilise des supercondensateurs : ils se remplissent en 40 secondes et supportent des milliers de recharges.

**Est-ce dangereux ?** La tension est faible, 15 V. Mais un objet en métal posé sur une bobine **chauffe fort** : pas de bague, pas de clé sur la piste.

**Combien ça coûte ?** Environ 415 $ avec les imprévus, hors transport (≈ 73 700 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Une seule bobine s'allume à la fois | **Vérifié** par des tests |
| Rendement de 50 à 65 %, bien centré, à 1 cm | **Calculé**, à mesurer (essai T3) |
| Recharge arrêtée au-delà de 1 à 1,5 cm de décalage | **Calculé**, à mesurer (essai T4) |
| Énergie reçue à chaque passage | **Simulé** : environ 4 joules à 0,3 m/s, à mesurer (essai T9) |

## Le projet en une phrase, pour le jury

> « La recharge en roulant marche. La vraie question est de savoir quelle part de la route équiper, et nous avons mesuré la réponse. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Induction** | Un courant qui varie dans une bobine en crée un dans une autre, sans contact |
| **Couplage** | La part du champ de la première qui traverse la seconde |
| **Rendement** | Énergie reçue ÷ énergie envoyée |
| **Résonance** | Les deux bobines vibrent au même rythme : l'énergie passe mieux |
| **Supercondensateur** | Réserve d'énergie plus petite qu'une batterie, mais très rapide |
