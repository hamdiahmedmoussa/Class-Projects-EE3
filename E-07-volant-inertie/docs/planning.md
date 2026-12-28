# E-07 : planning et temps de fabrication

**Toutes les durées sont des estimations**, faites avant tout montage. L'équipe note le temps réel dans la dernière colonne : ce sera utile à la promotion suivante.

**Base du calcul :** une équipe de 4 étudiants, des séances de 3 heures, 2 séances par semaine. **Encadrant présent à partir de l'étape 5.**

## En bref

| Question | Réponse estimée |
|---|---|
| Temps de travail total | **30 séances, soit ≈ 90 heures** d'équipe, sans l'usinage par l'atelier |
| Le disque tourne à 3 000 tr/min | **≈ 8 semaines** après réception du matériel |
| La lampe qui ne s'éteint pas | **≈ 12 semaines** |
| Projet complet, avec la batterie | **≈ 16 semaines** |
| La pièce qui commande tout | **Le disque usiné**, à faire faire dans un atelier |

## Étape par étape

| Étape | Ce qu'on fait | Séances | Fini quand… | Temps réel |
|---|---|---|---|---|
| 0 | Relire calculs et sécurité avec les encadrants, choisir le lieu, commander | 1 | Validation écrite | |
| 1 | Programme en simulation sur un ESP32 | 1 | S0 | |
| 2 | Moteur **sans disque**, frein, arrêt d'urgence, 12 V | 4 | E1 | |
| 3 | Disque : dessin pour l'atelier, contrôle, pesée | 3 | E0 | |
| 4 | Équilibrage | 1 | E2 | |
| 5 | Banc et carter, paliers jusqu'à 1 500 tr/min | 4 | E3 | |
| 6 | Paliers jusqu'à 3 000 tr/min, arrêts d'urgence | 3 | E4 | |
| 7 | Pertes : trois ralentissements complets | 2 | E5 | |
| 8 | Énergie stockée | 2 | E6 | |
| 9 | Coupure simulée, oscilloscope | 3 | E7 | |
| 10 | Batterie sur le même banc | 3 | E8 | |
| 11 | Rapport, affiche, répétition de la démonstration | 3 | Dossier rendu | |
| | **Total** | **30** | | |

## Calendrier type, après réception du matériel

| Semaine | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Étape 2 : moteur seul | ■ | ■ | | | | | | | | | | | | | | |
| Étape 3 : disque, atelier | ■ | ■ | ■ | | | | | | | | | | | | | |
| Étape 4 : équilibrage | | | | ■ | | | | | | | | | | | | |
| Étape 5 : 1 500 tr/min | | | | | ■ | ■ | | | | | | | | | | |
| Étape 6 : 3 000 tr/min | | | | | | | ■ | ■ | | | | | | | | |
| Étape 7 : pertes | | | | | | | | | ■ | | | | | | | |
| Étape 8 : énergie | | | | | | | | | | ■ | | | | | | |
| Étape 9 : coupure | | | | | | | | | | | ■ | ■ | | | | |
| Étape 10 : batterie | | | | | | | | | | | | | ■ | ■ | | |
| Étape 11 : rapport | | | | | | | | | | | | | | | ■ | ■ |

Les étapes 0 et 1 se font pendant l'attente du matériel.

**Ce qui peut tout retarder :**
1. **L'atelier d'usinage** : porter le dessin coté dès l'étape 0. Un alésage mal centré rend le disque inutilisable.
2. **L'encadrant**, nécessaire à toutes les séances de rotation.
3. **Le lieu** : un sol solide, un mur d'un côté, personne dans le plan du disque.
4. **L'autodécharge de la batterie** se mesure sur 7 jours : la lancer tôt, en parallèle.

**Règle :** on ne passe à la vitesse suivante que si l'essai précédent est réussi **et** signé.

## Qui fait quoi

| Rôle | Étapes principales |
|---|---|
| Mécanique | 3, 4, 5 : disque, paliers, carter |
| Électronique | 2, 9 : moteur, frein, convertisseur |
| Mesures | 7, 8, 10 : courbes, énergies, batterie |
| Responsable sécurité | 5 à 10 : carter fermé, zone vide, arrêt d'urgence en main |

## Si le temps manque

| Temps disponible après réception | Ce qu'on peut montrer |
|---|---|
| 2 semaines | Le moteur qui devient générateur quand on le fait tourner à la main |
| 6 semaines | Le disque à 1 500 tr/min, et le quart de l'énergie |
| 9 semaines | Les pertes mesurées |
| 12 semaines | **La lampe qui ne s'éteint pas** |
| 16 semaines | La comparaison complète avec une batterie |

## Dates à remplir

| Jalon | Date prévue | Date réelle |
|---|---|---|
| Validation écrite des encadrants | À compléter | |
| Dessin du disque remis à l'atelier | À compléter | |
| Premier tour du disque (étape 5) | À compléter | |
| 3 000 tr/min (étape 6) | À compléter | |
| Coupure réussie (étape 9) | À compléter | |
| Soutenance | À compléter | |
