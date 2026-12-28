# U-03 : planning et temps de fabrication

**Toutes les durées sont des estimations**, faites avant tout montage. L'équipe note le temps réel dans la dernière colonne : ce sera utile à la promotion suivante.

**Base du calcul :** une équipe de 3 ou 4 étudiants, des séances de 3 heures, 2 séances par semaine.

## En bref

| Question | Réponse estimée |
|---|---|
| Temps de travail total | **24 séances, soit ≈ 72 heures** d'équipe |
| Une maquette qui se répare seule | **≈ 8 semaines** après réception du matériel |
| Projet complet, avec les attaques et le rapport | **≈ 12 semaines** après réception |
| Livraison du matériel | 3 à 6 semaines |
| Ce qu'on peut faire **sans aucun matériel** | Toute la simulation, tout de suite, sur un PC |

## Étape par étape

| Étape | Ce qu'on fait | Séances | Fini quand… | Temps réel |
|---|---|---|---|---|
| 0 | Lire le dossier, commander, obtenir l'accord écrit pour les essais d'attaque | 1 | Commande envoyée | |
| 1 | Lancer la ville simulée, comprendre `flisr.py`, refaire les essais | 1 | T0, T2 | |
| 2 | Laboratoire : un ESP32 et 3 LED, attaque avec et sans pare-feu | 2 | T1 | |
| 3 | Un seul tronçon réel : relais, capteur, résistance de défaut | 3 | T3, T4 | |
| 4 | Plateau de la ville, câblage complet | 6 | Les 5 organes obéissent un par un | |
| 5 | Trois automates, contrôleur, auto-réparation | 4 | T5 : 20 sur 20, T6 | |
| 6 | Pare-feu et attaques, avec un encadrant | 3 | T7, T8 | |
| 7 | Endurance : 2 heures, 20 défauts | 1 | T9 | |
| 8 | Rapport, affiche, répétition de la démonstration | 3 | Dossier rendu | |
| | **Total** | **24** | | |

## Calendrier type, après réception du matériel

| Semaine | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Étape 2 : laboratoire, 3 LED | ■ | | | | | | | | | | | |
| Étape 3 : un tronçon | | ■ | ■ | | | | | | | | | |
| Étape 4 : plateau et câblage | | | | ■ | ■ | ■ | | | | | | |
| Étape 5 : auto-réparation | | | | | | | ■ | ■ | | | | |
| Étape 6 : attaques | | | | | | | | | ■ | ■ | | |
| Étape 7 : endurance | | | | | | | | | | ■ | | |
| Étape 8 : rapport et démonstration | | | | | | | | | | | ■ | ■ |

Les étapes 0 et 1 se font pendant l'attente du matériel.

**Ce qui peut tout retarder :**
1. **Le câblage**, la partie la plus longue. Étiqueter chaque fil aux deux bouts : une heure gagnée à chaque panne.
2. **Les adresses des INA219**, à souder sur chaque module : les vérifier un par un avant de tout monter.
3. **Le Wi-Fi** du jour de la démonstration : apporter son propre point d'accès.
4. **L'accord écrit** pour les essais d'attaque : sans lui, pas d'étape 6.

## Qui fait quoi

| Rôle | Étapes principales |
|---|---|
| Électricité et câblage | 3, 4 : relais, capteurs, fusibles |
| Maquette | 4 : plateau, quartiers, éclairage, étiquettes |
| Programme et réseau | 1, 2, 5 : automates, contrôleur, page |
| Sécurité informatique | 6 : règles, scénarios, journal des attaques |

## Si le temps manque

| Temps disponible | Ce qu'on peut montrer |
|---|---|
| 1 jour, sans matériel | La ville simulée, qui se répare à l'écran |
| 1 semaine après réception | Le laboratoire à 3 LED, attaqué puis protégé |
| 3 semaines | Un vrai tronçon qui se coupe en 10 ms |
| 8 semaines | **La maquette qui se répare seule** |
| 12 semaines | Le projet complet, avec les attaques |

**Pour la soutenance :** garder la simulation ouverte sur un PC. Si un relais lâche, la démonstration continue.

## Dates à remplir

| Jalon | Date prévue | Date réelle |
|---|---|---|
| Commande envoyée | À compléter | |
| Accord écrit pour les essais d'attaque | À compléter | |
| Premier tronçon protégé (étape 3) | À compléter | |
| La maquette se répare seule (étape 5) | À compléter | |
| La maquette résiste à l'attaque (étape 6) | À compléter | |
| Soutenance | À compléter | |
