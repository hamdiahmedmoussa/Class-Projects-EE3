# U-04 en clair : la climatisation qui suit le soleil

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

À Djibouti, la climatisation pèse lourd sur la facture d'électricité, à environ 50 FDJ le kWh. Pourtant, l'heure où l'on a le plus chaud est aussi celle où le
soleil donne le plus d'énergie. Ces deux choses devraient se rencontrer.

Il reste un obstacle : **le soir**. Il fait encore chaud, et le soleil est couché. La solution habituelle est une grosse batterie. Mais une batterie coûte cher et
vieillit vite à la chaleur.

## L'idée : garder du froid, pas de l'électricité

1. **Le soleil d'abord.** Les panneaux font tourner la clim ; le réseau n'aide que s'il le faut.
2. **Prendre de l'avance.** À midi, on refroidit un peu plus que nécessaire. Les murs gardent la fraîcheur.
3. **Fabriquer de la glace** avec le soleil en trop. Le soir, elle refroidit la pièce, **moteur arrêté**.

Un kilo de glace qui fond absorbe autant de chaleur que 80 kilos d'eau qui se réchauffent d'un degré.

## D'abord une maquette

Le projet commence en petit, sans toucher à une vraie clim : une **glacière à compresseur** du commerce joue le climatiseur, et une **boîte isolée** joue la pièce. Tout
est mesuré. Ensuite seulement, avec un partenaire et des professionnels, on équipe une vraie pièce.

## Une journée de la maquette

| Heure | Ce qui se passe |
|---|---|
| 8 h | Le soleil suffit : on refroidit la boîte et on commence la glace |
| 12 h à 15 h | Plein soleil : la boîte descend à 23 °C, pour prendre de l'avance |
| 16 h | La réserve de glace est faite, environ 1,5 kg |
| 18 h | Le compresseur s'arrête. L'eau glacée continue de circuler |
| 21 h | La pièce est encore à moins de 27 °C, sans un seul kWh acheté |

*Valeurs visées et simulées, à confirmer par les essais.*

## Questions fréquentes

**La glace, est-ce vraiment économique ?** Pas toujours, et nous le disons. Faire de la glace demande **environ 45 % d'énergie en plus** que refroidir directement. Cela
ne vaut la peine que si cette énergie est du soleil qui aurait été perdu. Le programme interdit donc de faire de la glace avec le réseau.

**Pourquoi ne pas ouvrir une vraie clim ?** Le gaz qu'elle contient est dangereux et nocif pour le climat. Seul un frigoriste a le droit d'y toucher.

**Et s'il fait gris ?** Le réseau prend le relais tout seul, sans coupure.

**Combien ça coûte ?** La maquette : environ 1 225 $ avec les imprévus (≈ 217 700 FDJ). La pièce réelle : environ 1 940 $ de plus, sans la clim ni la pose
(estimations).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme ne fait jamais de glace avec le réseau | **Vérifié** par des tests, seconde par seconde, sur deux journées simulées |
| Le compresseur est protégé contre les démarrages trop rapprochés | **Vérifié** par des tests |
| 1,5 kg de glace par jour de soleil | **Simulé**, à peser (essai E5) |
| Trois heures de fraîcheur le soir sans moteur | **Calculé**, à vérifier (essai E6) |
| Au moins 70 % de kWh achetés en moins | À mesurer, face à des journées de référence (essais E4 et E8) |

## Le projet en une phrase, pour le jury

> « Une batterie craint la chaleur ; la glace, elle, attend le soir. Nous mesurons honnêtement quand cela vaut la peine. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Compresseur** | Le moteur de la clim : il pousse la chaleur dehors |
| **COP** | Froid obtenu pour 1 d'électricité dépensée. COP 3 = 3 fois plus de froid que d'électricité |
| **Appoint** | L'aide du réseau quand le soleil ne suffit pas |
| **Part solaire** | Le pourcentage d'énergie venu des panneaux |
| **Journée de référence** | Une journée sans nos astuces, pour comparer |
| **Fluide frigorigène** | Le gaz de la clim, réservé aux professionnels |
