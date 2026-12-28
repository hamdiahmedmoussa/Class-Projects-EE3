# U-04 : planning et temps de fabrication

**Toutes les durées sont des estimations**, faites avant tout montage. L'équipe note le temps réel dans la dernière colonne : ce sera utile à la promotion suivante.

**Base du calcul :** une équipe de 4 étudiants, des séances de 3 heures, 2 séances par semaine.

## En bref

| Question | Réponse estimée |
|---|---|
| Temps de travail, maquette | **32 séances, soit ≈ 96 heures** d'équipe |
| Première soirée refroidie par la glace | **≈ 9 semaines** après réception du matériel |
| Maquette complète, avec comparaison et rapport | **≈ 16 semaines** après réception |
| Pièce réelle, ensuite | 8 à 10 semaines de plus, avec un partenaire : plutôt **l'année suivante** |
| Livraison du matériel | 3 à 6 semaines ; la glacière à compresseur est la pièce la plus longue à trouver |

## Étape par étape : la maquette

| Étape | Ce qu'on fait | Séances | Fini quand… | Temps réel |
|---|---|---|---|---|
| 0 | Lire le dossier, commander, choisir l'emplacement des panneaux | 1 | Commande envoyée | |
| 1 | Programme en simulation sur un ESP32 | 1 | E0 | |
| 2 | Capteurs seuls sur table, étalonnage | 3 | E1 | |
| 3 | Panneaux, batterie, réseau, bascule. **230 V vérifié par un encadrant** | 4 | E7 | |
| 4 | Glacière seule pendant 24 h | 2 | E2 | |
| 5 | Pièce maquette isolée, mesure de ses pertes | 4 | E3 | |
| 6 | Boucle d'eau, journées de référence | 4 | E4 : 3 journées | |
| 7 | Glace au solaire, puis restitution le soir | 4 | E5, E6 | |
| 8 | Journées automatiques comparées aux références | 4 | E8 : 3 journées | |
| 9 | Endurance de 7 jours, températures | 2 | E9, E10 | |
| 10 | Rapport, affiche, répétition de la soutenance | 3 | Dossier rendu | |
| | **Total** | **32** | | |

## Calendrier type, après réception du matériel

| Semaine | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Étape 2 : capteurs | ■ | ■ | | | | | | | | | | | | | | |
| Étape 5 : pièce maquette | ■ | ■ | | | | | | | | | | | | | | |
| Étape 3 : énergie | | | ■ | ■ | | | | | | | | | | | | |
| Étape 4 : glacière | | | | ■ | | | | | | | | | | | | |
| Étape 6 : références | | | | | ■ | ■ | | | | | | | | | | |
| Étape 7 : glace | | | | | | | ■ | ■ | ■ | | | | | | | |
| Étape 8 : automatique | | | | | | | | | | ■ | ■ | ■ | | | | |
| Étape 9 : endurance | | | | | | | | | | | | | ■ | ■ | | |
| Étape 10 : rapport | | | | | | | | | | | | | | | ■ | ■ |

Les étapes 0 et 1 se font pendant l'attente du matériel, ainsi que la découpe de l'isolant de l'étape 5.

**Ce qui peut tout retarder :**
1. **La glacière à compresseur** : ne pas la confondre avec une glacière à effet Peltier, moins chère mais inutilisable ici.
2. **Les fuites d'eau** : essayer la boucle une nuit entière avant d'approcher l'électronique.
3. **La météo** : il faut 3 journées de référence et 3 journées automatiques de temps comparable.
4. **Des essais jusqu'à 21 h** : prévoir l'accès à la salle et une rotation dans l'équipe.

## Ensuite : la pièce réelle

| Étape | Durée | Qui |
|---|---|---|
| Trouver le partenaire et la pièce, devis | 1 mois ou plus | Équipe et encadrants |
| Semaine de référence (R1) | 1 semaine | Équipe |
| Pose de l'onduleur, des panneaux, de la clim | 1 semaine | **Électricien et frigoriste** |
| Télécommande infrarouge, priorité solaire (R2, R3) | 2 semaines | Équipe |
| Pré-refroidissement et 30 jours de mesure (R4, R5) | 5 semaines | Équipe |

## Qui fait quoi

| Rôle | Étapes principales |
|---|---|
| Énergie | 3 : panneaux, batterie, protections |
| Froid et mécanique | 4, 5, 6, 7 : glacière, pièce, boucle d'eau |
| Mesures | 2, 6, 8 : étalonnage, références, tableaux |
| Programme | 1, 8, 9 : réglages, page, bilans |

## Si le temps manque

| Temps disponible après réception | Ce qu'on peut montrer |
|---|---|
| 2 semaines | La simulation, et une pièce maquette dont on connaît les pertes |
| 6 semaines | La glacière qui climatise la pièce, avec ses journées de référence |
| 9 semaines | **Une soirée refroidie par de la glace faite au soleil** |
| 16 semaines | La comparaison complète, avec le pourcentage d'économie |

## Dates à remplir

| Jalon | Date prévue | Date réelle |
|---|---|---|
| Commande envoyée | À compléter | |
| Partie 230 V vérifiée par un encadrant | À compléter | |
| Journées de référence finies (étape 6) | À compléter | |
| Première soirée à la glace (étape 7) | À compléter | |
| Comparaison finie (étape 8) | À compléter | |
| Soutenance | À compléter | |
