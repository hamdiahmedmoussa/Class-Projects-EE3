# U-07 : planning et temps de fabrication

**Toutes les durées sont des estimations**, faites avant tout montage. L'équipe note le temps réel dans la dernière colonne : ce sera utile à la promotion suivante.

**Base du calcul :** une équipe de 4 étudiants, des séances de 3 heures, 2 séances par semaine.

## En bref

| Question | Réponse estimée |
|---|---|
| Temps de travail total | **34 séances, soit ≈ 102 heures** d'équipe, sans le travail du frigoriste |
| Preuve du principe, **sans compresseur** | **≈ 6 semaines** après réception des isolants |
| Réfrigérateur complet et mesuré | **≈ 18 semaines** |
| Essai en saison chaude | 2 à 3 semaines de plus, entre mai et septembre |
| Livraison du matériel | 3 à 6 semaines ; plus pour le compresseur |

## Étape par étape

| Étape | Ce qu'on fait | Séances | Fini quand… | Temps réel |
|---|---|---|---|---|
| 0 | Lire le dossier, **trouver un frigoriste**, commander | 1 | Frigoriste d'accord | |
| 1 | Programme en simulation sur un ESP32 | 1 | E0 | |
| 2 | Surveillance sur table, sondes étalonnées, puis sur un réfrigérateur existant | 4 | E1, E12 | |
| 3 | Caisson isolé, mesure de ses fuites | 5 | E2 | |
| 4 | Bain d'eau et glace de congélateur : l'eau à 4 °C | 3 | E3 | |
| 5 | Autonomie avec une masse de glace pesée | 2 | E4 | |
| 6 | Circuit frigorifique **par le frigoriste**, panneau | 3 | E5, E6 | |
| 7 | Relais, thermostat mécanique, alarmes | 3 | E7 | |
| 8 | Sept jours automatiques | 3 | E8 | |
| 9 | Autonomie sans soleil, recharge, ouvertures | 3 | E9, E10 | |
| 10 | Répétition en saison chaude | 3 | E11 | |
| 11 | Rapport, affiche, répétition de la soutenance | 3 | Dossier rendu | |
| | **Total** | **34** | | |

## Calendrier type, après réception du matériel

| Semaine | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Étape 2 : surveillance | ■ | ■ | | | | | | | | | | | | | | | | |
| Étape 3 : caisson | ■ | ■ | ■ | | | | | | | | | | | | | | | |
| Étape 4 : eau à 4 °C | | | | ■ | ■ | | | | | | | | | | | | | |
| Étape 5 : autonomie passive | | | | | | ■ | | | | | | | | | | | | |
| Étape 6 : frigoriste, panneau | | | | | | | ■ | ■ | ■ | ■ | | | | | | | | |
| Étape 7 : sécurités | | | | | | | | | | | ■ | ■ | | | | | | |
| Étape 8 : 7 jours | | | | | | | | | | | | | ■ | ■ | | | | |
| Étape 9 : sans soleil | | | | | | | | | | | | | | | ■ | ■ | | |
| Étape 11 : rapport | | | | | | | | | | | | | | | | | ■ | ■ |

Les étapes 0 et 1 se font pendant l'attente du matériel. L'étape 10 se place entre mai et septembre.

**Ce qui peut tout retarder :**
1. **Le frigoriste** : le contacter en premier. Sans lui, le projet s'arrête à l'étape 5.
2. **Le compresseur** et son unité « solaire », difficiles à trouver sur place.
3. **Un congélateur** pour faire 14 kg de glace : le réserver pour les étapes 4 et 5.
4. **Les essais longs** : l'autonomie peut durer trois jours et trois nuits. Prévoir un tour de garde.

**L'ordre protège le budget :** on vérifie l'isolation et l'autonomie (étapes 3 à 5) **avant** de payer le circuit frigorifique.

## Qui fait quoi

| Rôle | Étapes principales |
|---|---|
| Caisson et isolation | 3, 4, 5 : découpe, joints, étanchéité |
| Mesures | 2, 4, 5, 9 : étalonnage, glace pesée, tableaux |
| Énergie, avec le frigoriste | 6 : panneau, protections, fiche de suivi |
| Programme et alarmes | 1, 7, 8 : réglages, sécurités, page |

## Si le temps manque

| Temps disponible après réception | Ce qu'on peut montrer |
|---|---|
| 2 semaines | Un surveillant de réfrigérateur avec alarme, **utile dans n'importe quel dispensaire** |
| 6 semaines | L'eau à 4 °C et l'autonomie mesurée, avec de la glace de congélateur |
| 12 semaines | Le compresseur sur panneau, avec toutes ses sécurités |
| 18 semaines | Le réfrigérateur complet, ses 7 jours et son autonomie |

## Dates à remplir

| Jalon | Date prévue | Date réelle |
|---|---|---|
| Accord du frigoriste | À compléter | |
| Commande envoyée | À compléter | |
| Principe prouvé sans compresseur (étape 5) | À compléter | |
| Circuit chargé par le frigoriste (étape 6) | À compléter | |
| Sept jours entre 2 et 8 °C (étape 8) | À compléter | |
| Soutenance | À compléter | |
