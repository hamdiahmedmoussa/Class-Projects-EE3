# E-04 : comment ça marche, en détail

**Pour qui ?** Une équipe **encadrée** qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md) · [sécurité](../README.md#13-sécurité).

> **Danger mortel.** Le bus continu de 311 V peut tuer, même débranché, tant que son condensateur n'est pas vide. Encadrant présent, une seule main, mesurer avant de toucher.

## 1. Vue d'ensemble

```mermaid
flowchart TB
  T["Téléphone, mélodies"] --> E["ESP32-S3<br/>sur batterie"] -.->|"fibre optique, 5 m"| C["Carte de commande<br/>limiteur 200 µs"]
  C --> M["2 transistors"] --> P["Primaire<br/>8 spires"]
  S["Secteur"] --> I["Isolement, variac,<br/>arrêt d'urgence, fusible"] --> B["Bus 311 V"] --> M
  P ==>|"champ magnétique"| N["Secondaire<br/>1 070 spires"] ==> A["Arcs"]
  N -.->|"courant mesuré à la base"| C
```

Deux mondes séparés : à gauche de la fibre, la musique et l'opérateur, sur batterie ; à droite, la puissance.

## 2. La résonance

**Simplement.** Une bobine et un condensateur s'échangent leur énergie, comme une balançoire échange hauteur et vitesse. Ils ont un rythme préféré.

**En détail.**

```
fréquence = 1 ÷ ( 2π × √(L × C) )
```

L est la grande bobine (19 mH). C est la capacité entre l'anneau du sommet et la pièce : environ 14 pF, presque rien. Résultat : **310 000 oscillations par seconde**.

**Le facteur Q** dit combien de poussées s'additionnent avant que les pertes ne les mangent. Le nôtre est estimé à 190. Il faut environ 190 millionièmes de seconde pour monter.

**Conséquences pratiques :**
- approcher la main ou un objet change C, donc le rythme ;
- le nombre de spires se compte une fois, soigneusement : il fixe tout le reste.

## 3. Rester au bon rythme : la rétroaction

**Simplement.** Au lieu de deviner le rythme, la carte **écoute** la bobine et la pousse quand elle le demande.

**En détail.** Un petit transformateur autour du fil du bas mesure le courant du secondaire. Ce signal commande directement les transistors. Si la fréquence glisse, la poussée suit.

## 4. Les transistors

Deux transistors relient tour à tour le primaire au plus et au moins, 310 000 fois par seconde. Ils ne doivent **jamais** conduire ensemble : ce serait un court-circuit.

| Protection | Rôle |
|---|---|
| Transformateur de grille | Commande chaque transistor sans contact électrique |
| Limiteur matériel | Coupe après 200 µs, même si l'ordinateur se trompe |
| Radiateur ventilé | Garde les transistors sous 60 °C environ |
| Fusible, transformateur d'isolement | Limitent les conséquences d'une panne |

## 5. Faire de la musique

**Simplement.** Une rafale = un claquement. La note est le nombre de claquements par seconde.

```
fréquence de la note = 440 × 2^((numéro − 69) ÷ 12)        numéro MIDI ; 69 = la
```

| Note | do | mi | sol | la | do aigu |
|---|---|---|---|---|---|
| Rafales par seconde | 262 | 330 | 392 | 440 | 523 |

**La durée de chaque rafale** règle la force, pas la note. Plus aigu veut dire plus de rafales : le programme les raccourcit pour ne jamais dépasser 10 % du temps.

**Exemple :** la à 440 Hz avec 150 µs : 440 × 0,00015 = 6,6 % du temps. Permis. À 1 047 Hz, il faut descendre à 95 µs.

## 6. Quatre barrières pour chaque rafale

```mermaid
flowchart TB
  A["Note demandée"] --> B["1. Durée limitée<br/>à 150 µs et 10 %"] --> C["2. Réservoir de temps :<br/>jamais trop en moyenne"] --> D["3. Minuterie de la puce :<br/>s'éteint même si<br/>le programme se bloque"] --> E["4. Limiteur matériel<br/>de 200 µs, côté bobine"] --> F["Rafale"]
```

**L'armement :** il faut tourner une clé. Allumer la carte avec la clé déjà tournée ne suffit pas. Bouton d'arrêt ou fil coupé : silence en 2 millièmes de seconde.

## 7. Monter en puissance, par étapes

| Étape | Tension | Ce qu'on vérifie |
|---|---|---|
| Petite bobine d'entraînement | 9 à 12 V | Une lampe néon s'allume sans fil |
| Mesure de la résonance | Quelques volts | f₀ et Q |
| Commande sans puissance | 0 V sur le bus | Les signaux des transistors |
| Première marche | 24 puis 48 V | La bobine tient son rythme |
| Secteur, au variac | Paliers jusqu'à 220 V | Courant, chaleur, arcs |

**Ne jamais sauter une étape.** Un transistor détruit à 24 V fait une odeur ; à 311 V, il explose.

## 8. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Pas d'oscillation | Rétroaction branchée à l'envers | Hors tension, inverser les deux fils du capteur |
| Fréquence très loin du calcul | Spires mal comptées, topload absent | Refaire E1 et E2 |
| Transistors brûlants à vide | Mauvais accord, commande déformée | Arrêter, revenir à E5 |
| Arc entre primaire et secondaire | Trop proches, humidité | Écarter, sécher, revernir |
| L'ESP32 redémarre | Parasites | L'éloigner, rester sur batterie |
| Notes fausses avec le téléphone | Plusieurs notes à la fois | Une voix ou une flûte seule |

## 9. Le programme, fichier par fichier

| Fichier | À lire pour comprendre… |
|---|---|
| `firmware/interrupteur_musical/limites.h` | Les barrières. **Commencer par lui, et ne pas augmenter les valeurs** |
| `firmware/interrupteur_musical/musique.h` | Les notes et les morceaux |
| `logiciel/resonance.py` | Trouver f₀ et Q à partir des mesures |

Sans bobine : laisser `ESSAI_SUR_TABLE true`. La note va sur une LED, la fibre reste éteinte.

## 10. Limites connues, et suites possibles

- La tension du sommet ne se mesure pas directement : on la déduit.
- Les arcs perturbent les appareils proches et produisent de l'ozone : séances courtes, salle aérée.
- **Suites :** comparer plusieurs toploads ; mesurer la longueur des arcs selon la puissance ; jouer à deux bobines.
