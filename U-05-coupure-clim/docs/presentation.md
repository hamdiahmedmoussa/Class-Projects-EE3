# U-05 en clair : la clim qui s'éteint quand la salle est vide

**Pour qui ?** Toute personne qui découvre le projet. Aucune connaissance technique nécessaire. Lecture : 5 minutes.
Suite conseillée : [comment ça marche](fonctionnement.md), puis [le planning](planning.md).

![Planche de simulation](images/planche-simulation.png)

## Le problème

À la fin d'un cours, les étudiants sortent et la climatisation reste allumée. Personne n'est en faute : la télécommande est loin, ou perdue, ou chacun
pense que quelqu'un d'autre va l'éteindre. La salle reste froide et vide pendant des heures.

À Djibouti, l'électricité coûte environ 50 FDJ le kWh. Une clim de salle consomme à peu près 1 kWh par heure. Deux heures inutiles par jour, dans une
seule salle, font environ **2 100 FDJ par mois** (estimation). Une université a des dizaines de salles.

## L'idée

Un petit boîtier, fixé au mur, fait trois choses :

1. **Il sait s'il y a quelqu'un**, même assis sans bouger, grâce à un radar.
2. **Il éteint la clim** au bout de 15 minutes sans personne, avec le même signal que la télécommande.
3. **Il compte** les heures, l'énergie et les francs économisés.

Il ne touche à aucun fil de 220 V. On le branche sur un chargeur de téléphone.

## Une journée avec le boîtier

| Heure | Dans la salle | Ce que fait le boîtier |
|---|---|---|
| 8 h | Le cours commence, on allume la clim à 18 °C | Il remonte la consigne à 24 °C, une seule fois. Si quelqu'un la rebaisse, il respecte ce choix |
| 9 h | Examen silencieux, personne ne bouge | Le radar voit les respirations : la clim continue |
| 10 h | Pause de 10 minutes | Rien : il attend 15 minutes avant d'agir |
| 12 h | Tout le monde part | À 12 h 15, il éteint la clim |
| 17 h 50 | Un groupe travaille encore | Il sonne : « arrêt dans 10 minutes » |
| 17 h 55 | Quelqu'un appuie sur « prolonger » | 30 minutes de plus |

## Questions fréquentes

**Est-ce qu'il nous filme ?** Non. Le radar ne fait aucune image. Il sait seulement « quelqu'un » ou « personne ».

**Et si je veux rallumer ?** La télécommande marche comme avant, et elle reste prioritaire.

**Peut-il éteindre pendant un cours ?** C'est l'erreur à éviter absolument. Tout est réglé pour préférer une clim allumée pour rien à une clim coupée
devant des étudiants. L'essai T5 le vérifie avec une personne immobile.

**Est-ce dangereux ?** Le boîtier travaille en 5 V, comme un téléphone. Une règle ne se discute pas : on n'ouvre jamais la clim ni sa prise.

**Combien ça coûte ?** Environ 25 $ par boîtier (estimation). Dans une salle où 2 heures par jour sont évitées, il serait remboursé en 2 à 3 mois.

## Ce qui est prouvé, et ce qui ne l'est pas encore

| Affirmation | Où on en est |
|---|---|
| Les règles prennent les bonnes décisions | **Vérifié** par des tests automatiques |
| Le programme est complet et compile | **Vérifié** le 28/12/2026 |
| Le radar voit une personne immobile dans une vraie salle | À vérifier (essais T5 et T6) |
| La clim de l'université obéit au signal | À vérifier (T3 et T4) |
| L'économie en francs | **Estimation** : c'est justement ce que le projet doit mesurer (T11 et T12) |

## Le projet en une phrase, pour le jury

> « Nous ne supposons pas l'économie, nous la mesurons : une semaine sans agir, puis un mois avec le boîtier, dans la même salle. »

## Les mots à connaître

| Mot | Sens |
|---|---|
| **ESP32** | Petit ordinateur à 6 $, avec le Wi-Fi. C'est le cerveau du boîtier |
| **Radar de présence** | Capteur qui envoie des ondes radio et écoute l'écho, comme une chauve-souris avec le son |
| **Infrarouge** | Lumière invisible à l'œil, celle des télécommandes |
| **Consigne** | Température demandée à la clim |
| **kWh** | Unité d'énergie de la facture : 1 000 W pendant une heure |
| **Tableau de bord** | La page web du boîtier, à ouvrir sur un téléphone |
