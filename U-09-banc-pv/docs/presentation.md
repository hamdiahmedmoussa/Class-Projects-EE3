# U-09 en clair : le solaire à l'épreuve du climat

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

Un panneau solaire est vendu avec une puissance mesurée en laboratoire : panneau propre, à 25 °C. À Djibouti, il est à 65 °C et couvert de poussière. Combien perd-il vraiment ?
**Personne ne peut répondre avec des chiffres d'ici.** Alors chacun nettoie trop, ou pas assez, et choisit ses panneaux au hasard.

## L'idée

Mettre **quatre panneaux côte à côte**, sous le même soleil, avec une seule différence entre eux, et les mesurer pendant un an.

| Panneau | Sa particularité | La question à laquelle il répond |
|---|---|---|
| P1 | Nettoyé par une brosse automatique | C'est la référence |
| P2 | **Jamais** nettoyé | Combien coûte la poussière ? |
| P3 | Refroidi par des ailettes au dos | Refroidir, est-ce utile ? |
| P4 | Une autre technologie | Quel panneau acheter ? |

Une brosse passe **à sec** : on ne gaspille pas d'eau dans un pays qui en manque.

## Une journée du banc

| Heure | Ce qui se passe |
|---|---|
| 6 h | Les panneaux commencent à produire, les mesures sont prises chaque seconde |
| 10 h à 14 h | Le soleil est haut : c'est l'heure des mesures de poussière |
| 11 h | Si la référence a trop perdu depuis deux jours clairs, la brosse passe. On mesure juste avant et juste après |
| 14 h | Bilan du jour : poussière, chaleur, technologies |
| La nuit | Le banc vit sur sa petite batterie et garde tout sur une carte mémoire |

## Questions fréquentes

**Pourquoi un an ?** La poussière de juillet, avec le Khamsin, n'est pas celle de janvier. Un mois de mesure donnerait une réponse fausse.

**Que gagne un particulier ?** Une règle simple : « nettoyez vos panneaux tous les tant de jours ». Avec nos hypothèses, le calcul donne 32 jours pour un toit de 3 kW. Le banc
donnera le vrai chiffre.

**La chaleur, c'est grave ?** Oui : environ 16 % de production en moins sur une journée de juillet, d'après le calcul.

**À qui seront les données ?** À tout le monde. Elles seront publiées, gratuitement.

**Est-ce dangereux ?** La tension est faible. Les vrais risques sont le toit, le vent sur les panneaux et la brosse qui peut pincer un doigt.

**Combien ça coûte ?** Environ 590 $ avec les imprévus (≈ 104 000 FDJ, estimation).

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Le programme retrouve la bonne perte due à la poussière | **Vérifié en simulation**, à 0,03 point près sur 90 jours |
| La brosse s'arrête si elle est bloquée | **Vérifié en simulation**, à vérifier sur le vrai mécanisme (E11) |
| La poussière coûte 0,3 % par jour | **Simple hypothèse** : c'est exactement ce que le banc doit mesurer (E16) |
| Une brosse sèche nettoie bien | À vérifier (E12) |

## Le projet en une phrase, pour le jury

> « Nous remplaçons les avis par une année de mesures, faites ici et ouvertes à tous. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **Courant de court-circuit (Isc)** | Le plus grand courant du panneau. Il dit combien de lumière traverse la vitre |
| **Éclairement** | La puissance du soleil, en watts par mètre carré. Plein soleil : ≈ 1 000 |
| **Cellule de référence** | Un petit panneau toujours propre, qui sert de juge |
| **Médiane** | La valeur du milieu : la moitié des mesures est au-dessus, l'autre au-dessous |
| **Monocristallin, polycristallin** | Deux façons de fabriquer les cellules |
| **Khamsin** | Vent d'été chaud, chargé de poussière |
