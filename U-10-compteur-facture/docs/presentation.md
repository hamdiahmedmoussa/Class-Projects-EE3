# U-10 en clair : le compteur qui prédit la facture

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

La facture d'électricité arrive **à la fin du mois**, quand il est trop tard. Elle donne un seul chiffre. Est-ce la clim ? Le chauffe-eau ? Le vieux réfrigérateur ? Personne ne
le sait.

Imaginez un supermarché sans prix sur les étagères, avec le total annoncé un mois après. C'est ainsi que nous achetons l'électricité.

## L'idée

Une **pince** se referme autour du câble d'arrivée de la maison, sans rien couper. Un petit boîtier fait le reste :

1. il mesure la consommation, chaque seconde ;
2. il **reconnaît les appareils** à leur façon de s'allumer ;
3. il **annonce la facture du mois**, en francs, dès le milieu du mois ;
4. il prévient quand quelque chose est anormal.

Tout s'affiche sur le téléphone. Rien ne sort de la maison.

## Une journée avec le boîtier

| Heure | Ce qui se passe à la maison | Ce que montre le téléphone |
|---|---|---|
| 6 h 30 | On allume le chauffe-eau | « Chauffe-eau : allumé » |
| 10 h 30 | On a oublié de l'éteindre | Alerte : « allumé depuis longtemps » |
| 14 h | La clim démarre | La puissance grimpe d'un coup |
| 20 h | On regarde le bilan | « Aujourd'hui : 950 FDJ, dont 600 pour la clim » |
| Le 15 du mois | | « Facture prévue : 25 000 FDJ » |

*Montants inventés pour l'exemple.*

## Questions fréquentes

**Comment reconnaît-il les appareils ?** Chacun a sa marche d'escalier. Un chauffe-eau ajoute 1 500 W d'un coup, un réfrigérateur 100 à 200 W. Au début, on lui
présente chaque appareil : on l'allume et on l'éteint trois fois.

**Est-ce dangereux à installer ?** La pince ne touche aucun fil nu. Mais ouvrir un tableau électrique est dangereux : **un électricien la pose**. Les étudiants n'y mettent jamais
les mains.

**Remplace-t-il le compteur d'EdD ?** Non. Il aide à comprendre, il ne sert pas à facturer.

**Peut-on savoir ce que je fais chez moi ?** Ces données racontent votre vie : elles restent dans le boîtier, avec un mot de passe.

**Combien ça coûte ?** De 60 à 80 $ (≈ 10 700 à 14 200 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Les calculs de puissance et de facture sont justes | **Vérifié** par des tests |
| Les appareils sont reconnus | **Vérifié en simulation**, dans une maison imaginaire. À vérifier dans une vraie (essai T9) |
| La facture prévue est juste à 10 % près | À vérifier sur un mois complet (essai T11) |
| Le prix de 50 FDJ par kWh | **Estimation**. Il faut recopier la grille d'une vraie facture |

## Le projet en une phrase, pour le jury

> « Donnez-nous vingt jours, et nous vous dirons le montant de votre facture, et qui en est responsable. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Pince ampèremétrique** | Anneau qui mesure le courant d'un fil sans le toucher |
| **Watt (W)** | La puissance : ce que l'appareil consomme à cet instant |
| **Kilowattheure (kWh)** | L'énergie : 1 000 W pendant une heure. C'est ce qu'on paie |
| **Signature** | La marche que fait la puissance quand un appareil s'allume |
| **Facteur de puissance** | Un moteur fait circuler plus de courant qu'il n'en utilise : ce nombre corrige l'écart |
| **Tranche** | Partie de la consommation facturée à un certain prix |
