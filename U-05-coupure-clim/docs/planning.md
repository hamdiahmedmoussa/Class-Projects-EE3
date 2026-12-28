# U-05 : planning et temps de fabrication

**Toutes les durées sont des estimations**, faites avant tout montage. L'équipe note le temps réel dans la dernière colonne : ce sera utile à la promotion suivante.

**Base du calcul :** une équipe de 3 étudiants, des séances de 3 heures, 2 séances par semaine.

## En bref

| Question | Réponse estimée |
|---|---|
| Temps de travail total | **24 séances, soit ≈ 72 heures** d'équipe |
| Avoir un boîtier fini, prêt pour une salle | 14 séances, **≈ 7 semaines** après réception du matériel |
| Projet complet, avec la semaine de référence et le mois de mesure | **≈ 15 semaines** après réception |
| Livraison du matériel | 3 à 6 semaines, à commander **tout de suite** |
| Refaire un boîtier de plus, une fois le premier réussi | ≈ 2 séances |

## Étape par étape

| Étape | Ce qu'on fait | Séances | Fini quand… | Temps réel |
|---|---|---|---|---|
| 0 | Lire le dossier, visiter la salle, relever la marque de la clim, commander, **demander l'autorisation** | 1 | Commande et lettre envoyées | |
| 1 | ESP32 seul, en mode simulation, page sur le téléphone | 1 | T2 | |
| 2 | Récepteur infrarouge : trouver le protocole de la clim | 1 | T3 | |
| 3 | LED infrarouge : allumer et éteindre la clim, mesurer la portée | 2 | T4 : 10 sur 10 | |
| 4 | Radar : personne immobile, fausses présences, réglages | 2 | T5 et T6 | |
| 5 | Capteur de température | 1 | T7 | |
| 6 | Tout ensemble sur la plaque d'essai, consommation | 2 | T8 et T9 | |
| 7 | Soudure, boîtier imprimé, étiquette | 3 | Le boîtier fermé repasse T8 | |
| 8 | Arrêt programmé, buzzer, bouton « prolonger » (programme déjà écrit) | 1 | T14 | |
| 9 | Pose dans la salle pilote, mesure de la clim | 1 | T10 | |
| 10 | Semaine de référence puis mois actif : un relevé par semaine | 3 | T11 et T12 | |
| 11 | Deuxième boîtier et page centrale | 3 | T13, deux salles sur une page | |
| 12 | Rapport, affiche, répétition de la soutenance | 3 | Dossier rendu | |
| | **Total** | **24** | | |

## Calendrier type, après réception du matériel

| Semaine | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Étapes 0 à 3 : simulation, infrarouge | ■ | ■ | ■ | | | | | | | | | | | | |
| Étapes 4 à 6 : radar, température, ensemble | | | ■ | ■ | ■ | | | | | | | | | | |
| Étapes 7 et 8 : boîtier fini | | | | | | ■ | ■ | | | | | | | | |
| Étape 9 : pose dans la salle | | | | | | | | ■ | | | | | | | |
| Étape 10 : semaine de référence | | | | | | | | | ■ | | | | | | |
| Étape 10 : mois actif | | | | | | | | | | ■ | ■ | ■ | ■ | | |
| Étape 11 : deuxième salle | | | | | | | | | | | ■ | ■ | | | |
| Étape 12 : rapport et soutenance | | | | | | | | | | | | | | ■ | ■ |

**Ce qui peut tout retarder :**
1. **L'autorisation de l'administration.** Sans elle, rien après l'étape 8. La demander à l'étape 0.
2. **La livraison.** En attendant, l'étape 1 ne demande qu'un ESP32.
3. **Le mois de mesure ne se raccourcit pas**, et il doit tomber en période de cours, pas pendant les vacances ni les examens.
4. L'imprimante 3D : sinon, prendre un boîtier électrique du commerce.

## Qui fait quoi, dans une équipe de 3

| Rôle | Étapes principales |
|---|---|
| Électronique | 2, 3, 7 : câblage, soudure, boîtier |
| Programme | 1, 8, 11 : réglages, page, PC central |
| Mesures et contacts | 0, 4, 5, 9, 10 : essais, administration, service technique, relevés |

Chacun passe au moins une séance dans chaque rôle : à la soutenance, tout le monde doit savoir répondre.

## Si le temps manque

| Temps disponible après réception | Ce qu'on peut montrer |
|---|---|
| 1 semaine | Simulation sur un vrai ESP32 et page web (étape 1) |
| 5 semaines | Boîtier complet sur plaque d'essai, qui éteint une vraie clim (étape 6) |
| 9 semaines | Boîtier posé dans une salle, avec la semaine de référence |
| 15 semaines | Le projet complet, avec l'économie mesurée en francs |

## Dates à remplir

| Jalon | Date prévue | Date réelle |
|---|---|---|
| Commande envoyée | À compléter | |
| Autorisation obtenue | À compléter | |
| Clim pilotée au laboratoire (étape 6) | À compléter | |
| Boîtier posé (étape 9) | À compléter | |
| Fin du mois de mesure (étape 10) | À compléter | |
| Soutenance | À compléter | |
