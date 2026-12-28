# U-02 en clair : le réservoir intelligent

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

Beaucoup de maisons ont un réservoir sur le toit et une pompe. Quatre ennuis reviennent toujours :
- la pompe tourne **à vide** et finit par griller ;
- le réservoir **déborde** parce que personne n'a coupé à temps ;
- une **fuite** coule des semaines sans que personne ne la voie ;
- l'**électricité** du pompage coûte cher.

## L'idée

1. **Pomper avec le soleil**, directement : un panneau, une pompe, pas de batterie pour la pompe.
2. **Garder l'eau en haut** plutôt que l'électricité dans une batterie. La nuit, l'eau descend toute seule.
3. **Surveiller** : un petit ordinateur mesure le niveau et le débit, coupe la pompe au bon moment et prévient en cas de fuite.

Le téléphone affiche tout : litres, énergie, alarmes. Aucune application à installer, aucun internet nécessaire.

## Une journée avec le réservoir

| Heure | Ce qui se passe |
|---|---|
| 7 h | Le soleil est encore faible : le boîtier attend |
| 9 h | La pompe démarre seule. Un petit réservoir de 200 L se remplit en un quart d'heure environ |
| 9 h 15 | 90 % : la pompe s'arrête. Pas de débordement |
| 14 h | On a utilisé de l'eau, le niveau a baissé : elle repart |
| Nuit | Personne n'ouvre de robinet, et pourtant le niveau baisse : **alerte fuite** |
| Le matin | Le bilan est prêt : litres pompés, énergie, litres par kWh |

## Questions fréquentes

**Et si l'ordinateur tombe en panne ?** Deux flotteurs coupent la pompe **par le câblage**, sans passer par lui. Ni débordement, ni marche à vide.

**Et s'il n'y a pas de soleil ?** La pompe s'arrête, mais l'eau du réservoir reste disponible. La surveillance continue environ 3 jours sur sa petite batterie.

**Quelle fuite peut-il voir ?** L'objectif : 5 litres par heure en moins d'une heure, et 1 litre par heure (un robinet qui goutte fort) en une nuit.

**Est-ce dangereux ?** Le vrai danger n'est pas l'électricité, c'est le **poids** : 200 litres d'eau pèsent 200 kg. Le support doit être validé par un encadrant
avant d'être rempli.

**Et les moustiques ?** Le réservoir est fermé, avec une moustiquaire sur l'évent et le trop-plein.

**Combien ça coûte ?** Environ 693 $ avec les imprévus (≈ 123 200 FDJ), démonstrateur et mesures compris (estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme arrête la pompe dans tous les cas prévus | **Vérifié** par des tests automatiques |
| Il voit une fuite de 5 L/h en moins d'une heure | **Vérifié en simulation**, à vérifier avec de l'eau (essai E6) |
| Les flotteurs coupent la pompe sans l'ordinateur | Prévu dans le câblage, à vérifier (essai E5) |
| Environ 18 000 litres pompés par kWh | **Calculé**, à mesurer (essai E4) |

## Le projet en une phrase, pour le jury

> « Nous stockons l'eau en hauteur au lieu de stocker l'électricité, et nous savons où va chaque litre. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Marche à vide** | La pompe tourne sans eau : elle chauffe et s'use très vite |
| **Flotteur** | Interrupteur qui monte ou descend avec l'eau |
| **Débitmètre** | Petite turbine qui compte les litres |
| **Bilan d'eau** | Ce qui entre moins ce qui sort. Si le niveau ne suit pas, il y a une fuite |
| **Hauteur manométrique** | L'effort total de la pompe : monter l'eau et vaincre les frottements du tuyau |
| **Relais** | Interrupteur commandé par l'ordinateur |
