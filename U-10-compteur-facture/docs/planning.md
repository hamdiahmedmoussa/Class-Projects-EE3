# U-10 : planning et temps de fabrication

**Toutes les durées sont des estimations**, faites avant tout montage. L'équipe note le temps réel dans la dernière colonne : ce sera utile à la promotion suivante.

**Base du calcul :** une équipe de 3 étudiants, des séances de 3 heures, 2 séances par semaine.

## En bref

| Question | Réponse estimée |
|---|---|
| Temps de travail total | **22 séances, soit ≈ 66 heures** d'équipe |
| Mesure juste d'un appareil | **≈ 3 semaines** après réception du matériel |
| Maison entière mesurée | **≈ 7 semaines** |
| Projet complet, avec une vraie facture | **≈ 15 semaines** |
| Livraison du matériel | 3 à 6 semaines |

Tout le programme est déjà écrit : le temps va aux mesures.

## Étape par étape

| Étape | Ce qu'on fait | Séances | Fini quand… | Temps réel |
|---|---|---|---|---|
| 0 | Lire le dossier, commander, trouver l'**électricien** et le **logement pilote** | 1 | Accords obtenus | |
| 1 | Simulation sur un ESP32, page sur le téléphone | 1 | T2 | |
| 2 | Pince sur une rallonge préparée par l'électricien, étalonnage | 2 | T3, T4 | |
| 3 | Plusieurs appareils, de 60 W à 2 kW | 1 | T5 | |
| 4 | Horloge et coupures de courant | 1 | T10 | |
| 5 | Tension et facteur de puissance | 2 | T6, T7 | |
| 6 | Soudure, boîtier imprimé | 3 | T3 refait, boîtier fermé | |
| 7 | **Pose par l'électricien**, 24 heures de mesure | 1 | T8 | |
| 8 | Apprentissage des appareils, 20 allumages chacun | 3 | T9 : 80 % | |
| 9 | Vraie grille d'EdD, alertes | 1 | T12 | |
| 10 | Un cycle de facturation : un relevé par semaine | 3 | T11, T13 | |
| 11 | Rapport, affiche, répétition de la soutenance | 3 | Dossier rendu | |
| | **Total** | **22** | | |

## Calendrier type, après réception du matériel

| Semaine | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Étapes 1 et 2 : simulation, pince | ■ | ■ | | | | | | | | | | | | | |
| Étapes 3 et 4 : appareils, mémoire | | | ■ | | | | | | | | | | | | |
| Étape 5 : tension | | | | ■ | | | | | | | | | | | |
| Étape 6 : boîtier | | | | | ■ | ■ | | | | | | | | | |
| Étape 7 : pose dans la maison | | | | | | | ■ | | | | | | | | |
| Étapes 8 et 9 : appareils, tarif | | | | | | | | ■ | ■ | | | | | | |
| Étape 10 : un mois complet | | | | | | | | | | ■ | ■ | ■ | ■ | ■ | |
| Étape 11 : rapport | | | | | | | | | | | | | | ■ | ■ |

**Ce qui peut tout retarder :**
1. **La date du relevé d'EdD.** Le mois de mesure doit commencer le jour d'un relevé : la noter, et poser le boîtier avant.
2. **L'électricien**, nécessaire deux fois : pour la rallonge de l'étape 2 et pour la pose.
3. **Une vraie facture** pour connaître le tarif. La demander tout de suite, nom et numéro de client cachés.
4. **Le foyer pilote** : il doit accepter qu'on enregistre sa consommation. Un accord écrit, court et clair.

## Qui fait quoi

| Rôle | Étapes principales |
|---|---|
| Mesure et électronique | 2, 3, 5, 6 : pince, étalonnage, boîtier |
| Programme et données | 1, 4, 8, 9 : appareils, tarif, fichiers |
| Relation avec le foyer et l'électricien | 0, 7, 10 : accords, pose, relevés |

## Si le temps manque

| Temps disponible après réception | Ce qu'on peut montrer |
|---|---|
| 1 semaine | La maison imaginaire, avec sa facture prévue sur un téléphone |
| 3 semaines | Un appareil réel mesuré à 3 % près |
| 7 semaines | Une maison entière comparée au compteur d'EdD |
| 9 semaines | **Les appareils reconnus dans une vraie maison** |
| 15 semaines | La facture prévue, comparée à la vraie |

## Dates à remplir

| Jalon | Date prévue | Date réelle |
|---|---|---|
| Accord du foyer et de l'électricien | À compléter | |
| Commande envoyée | À compléter | |
| Pince posée (étape 7) | À compléter | |
| Relevé d'EdD : début du mois de mesure | À compléter | |
| Facture reçue et comparée (étape 10) | À compléter | |
| Soutenance | À compléter | |
