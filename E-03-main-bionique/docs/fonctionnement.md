# E-03 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

> **Règle n° 1 :** dès qu'une électrode touche une personne, le brassard est sur **batterie externe seulement**. Jamais en charge, aucun câble USB vers un PC.

## 1. Vue d'ensemble

```mermaid
flowchart LR
  EL["Électrodes<br/>sur l'avant-bras"] --> AM["Amplificateur<br/>× 1 000"] --> F["Filtre<br/>20 à 450 Hz"] --> N["ESP32 du brassard<br/>2 000 mesures par seconde"]
  N --> C["Reconnaît<br/>le geste"] -.->|"radio"| M["ESP32 de la main"] --> S["5 servos, fils"] --> D["Doigts"]
  D -.->|"force, courant"| M
```

Deux appareils **sans aucun fil entre eux** : c'est aussi une sécurité pour la personne.

## 2. Capter un signal minuscule

**Simplement.** Le signal du muscle fait un millième de volt. Le corps, lui, sert d'antenne au 50 Hz des prises, souvent bien plus fort. Il faut garder l'un et jeter l'autre.

**L'astuce : soustraire.** Deux électrodes sur le même muscle captent le même parasite, mais pas le même signal. On prend la différence : le parasite disparaît, le muscle reste.

**En détail.**

| Étage | Rôle | Valeur |
|---|---|---|
| Amplificateur d'instrumentation | La soustraction | × 5 |
| Second amplificateur | Rendre le signal lisible | × 201 |
| Filtre passe-haut | Enlever les mouvements de la peau et des câbles | 20 Hz |
| Filtre passe-bas | Enlever ce qui n'est pas du muscle | 450 Hz |
| Résistances de 220 kΩ | Limiter le courant à 7,5 µA, même en cas de panne | Sécurité |

**Pourquoi un premier gain si petit ?** Les électrodes créent aussi une tension fixe, jusqu'à 200 fois plus grande que le signal. Amplifiée trop tôt, elle saturerait tout.

## 3. Transformer un grésillement en décision

**Simplement.** On ne regarde pas la forme exacte du signal, qui change à chaque fois. On en tire quelques nombres qui le résument.

**En détail.** Toutes les 50 ms, sur les 200 dernières :

| Nombre | Question à laquelle il répond |
|---|---|
| MAV | Quelle force ? (amplitude moyenne) |
| WL | Le signal bouge-t-il beaucoup ? (longueur de la courbe) |
| ZC | Combien de fois passe-t-il par zéro ? (fréquence) |
| SSC | Combien de fois change-t-il de pente ? |

Quatre nombres × trois muscles = 12 nombres par décision.

**Deux façons de décider :**
1. **Sans apprentissage :** le muscle de devant ferme, celui de derrière ouvre. Simple et sûr.
2. **Avec apprentissage (LDA) :** chaque geste reçoit une note, somme pondérée des 12 nombres. La plus haute gagne. Cinq gestes possibles.

Un **vote** sur les trois dernières décisions évite les hésitations.

## 4. Apprendre honnêtement

```mermaid
flowchart LR
  A["Enregistrement guidé<br/>5 gestes × 10"] --> B["Mettre une répétition<br/>de côté"] --> C["Apprendre<br/>avec le reste"] --> D["Tester sur celle<br/>de côté"] --> B
  D --> E["Taux réel,<br/>puis export vers l'ESP32"]
```

**Ne jamais tester sur ce qu'on a appris.** Ce serait donner le corrigé avant l'examen. Un test du projet le vérifie : avec des étiquettes données au hasard, le taux retombe bien au niveau du hasard.

## 5. La main : serrer juste assez

| Situation | Réaction |
|---|---|
| Fermer | Serre jusqu'à la force demandée, de 3 à 15 N selon l'effort du muscle |
| Repos | **Garde sa position** : on peut se détendre sans lâcher la bouteille |
| Radio perdue 0,3 s, ou électrode décollée | Garde sa position |
| Courant trop fort pendant 0,2 s | Relâche un peu, ne resserre pas |

La mécanique est celle du projet [E-02](../../E-02-bras-main/docs/fonctionnement.md) : un fil et un servo par doigt.

## 6. Où passe le temps ?

| Étape | Durée estimée |
|---|---|
| Remplir la fenêtre de mesure | 100 à 200 ms |
| Vote, calcul, radio, départ du servo | 70 à 80 ms |
| **Total avant le mouvement** | **170 à 280 ms** |

Au-delà de 300 ms, on sent le retard. Une fenêtre plus courte irait plus vite, mais se tromperait davantage.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| LED fixe : « contact douteux » | Électrode sèche ou décollée | Nettoyer la peau à l'alcool, changer l'électrode |
| Signal plein de 50 Hz | Référence mal posée, chargeur proche | La placer sur l'os du coude, s'éloigner des prises |
| Calibration refusée | Contraction trop faible, mauvais muscle | Palper le muscle, déplacer les électrodes de 1 ou 2 cm |
| Bons résultats hier, mauvais aujourd'hui | Électrodes placées ailleurs | Marquer l'emplacement, refaire la calibration |
| Le taux baisse après 20 minutes | Sueur, fatigue | Pause, calibration |
| Main qui tremble autour d'une force | Gain trop fort | Refaire E5 |

## 8. Les programmes, fichier par fichier

| Fichier | À lire pour comprendre… |
|---|---|
| `firmware/brassard_emg/emg.h` | Filtres, nombres, décision. **Commencer par lui** |
| `firmware/brassard_emg/modele_lda.h` | Le modèle appris. Il est écrit par le PC |
| `firmware/main_bionique/doigts.h` | Le dosage de la force et les protections |
| `logiciel/enregistrer.py` | L'enregistrement guidé |
| `logiciel/entrainer.py` | L'apprentissage et le vrai taux |

Sans matériel, avec deux ESP32 : `MODE_SIMULATION true` dans les deux programmes, puis `e 60 5 0` sur le brassard fait fermer la main.

## 9. Limites connues, et suites possibles

- Le modèle appris sur une personne ne marche pas bien sur une autre : chacun fait son apprentissage.
- La main ne donne aucune sensation à la personne.
- Les personnes avec un stimulateur cardiaque ne participent pas.
- **Suites :** vibration qui indique la force de serrage ; davantage de muscles ; électrodes réutilisables ; essai avec un orthoprothésiste.
