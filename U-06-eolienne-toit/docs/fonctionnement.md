# U-06 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  V["Vent"] --> R["Rotor Savonius<br/>1 m × 1 m"] -->|"courroie 1:6"| G["Générateur<br/>triphasé"] --> P["Pont de diodes"]
  P --> F{{"Frein MOSFET<br/>serré par défaut"}}
  P --> H["Régulateur hybride"]
  S["Panneau 100 W"] --> H
  H --> B["Batterie<br/>12,8 V 50 Ah"]
  H --> D["Résistance<br/>de délestage"]
  B --> C1["Charge prioritaire<br/>éclairage, téléphones"]
  B --> C2["Charge secondaire<br/>ventilateur"]
  E(("ESP32")) -->|"desserre seulement<br/>si tout va bien"| F
  A["Anémomètre, girouette,<br/>vitesse du rotor"] -.-> E
```

## 2. Le vent : tout dépend de lui

**Simplement.** Si le vent double, la puissance est multipliée par **huit**. Un toit moyennement venté et un toit très venté n'ont rien à voir.

**En détail.** Puissance du vent = ½ × densité de l'air × surface × vitesse³.

| Vent | Puissance dans le vent (1 m²) | Électricité attendue |
|---|---|---|
| 4 m/s, feuilles qui bougent | 37 W | ≈ 3 W |
| 5 m/s | 72 W | ≈ 6 W |
| 8 m/s, petits arbres agités | 294 W | ≈ 25 W |
| 10 m/s | 575 W | ≈ 50 W |
| 12 m/s, parapluie difficile à tenir | 994 W | ≈ 85 W |

**Où part le reste ?** Aucune éolienne ne peut prendre plus de 59 % : l'air doit ressortir. Un Savonius en prend environ 15 %. La courroie, le générateur et
l'électronique perdent encore un peu moins de la moitié.

**Pourquoi trois mois de mesure ?** Une erreur de 20 % sur le vent moyen donne une erreur de 70 % sur l'énergie. Une semaine de mesure tromperait tout le monde.

## 3. Le rotor : lent et têtu

**Simplement.** Deux demi-tonneaux. Le vent pousse plus fort dans le creux que sur le dos : ça tourne, d'où que vienne le vent.

**En détail.** Le bout du rotor va à environ 0,8 fois la vitesse du vent, soit **15 tours par minute pour chaque m/s**. À 10 m/s : 150 tours par minute. C'est trop
lent pour le générateur ; une courroie crantée multiplie par 6.

**Le compromis de la courroie :** rapport trop petit, la tension ne dépasse pas celle de la batterie et rien ne charge. Trop grand, le générateur freine le rotor par vent
faible. L'essai E4 tranche.

## 4. Le frein : la partie la plus importante

**Simplement.** Relier les fils du générateur entre eux le rend très dur à tourner. C'est notre frein. Et il est **serré quand rien ne fonctionne**.

**En détail.** Un transistor court-circuite le générateur. Il conduit par défaut : l'ESP32 doit agir en permanence pour le desserrer. Carte en panne, fil coupé, arrêt
d'urgence enfoncé : le frein se serre.

```mermaid
stateDiagram-v2
  state "Démarrage : frein serré" as D
  state "Marche : frein desserré" as M
  state "Vent fort : serré" as V
  state "Survitesse : serré" as S
  state "Tension : serré" as T
  state "Défaut : serré, réarmement manuel" as X
  [*] --> D
  D --> M : capteurs corrects 30 s
  M --> V : plus de 15 m/s en moyenne ou rafale de 20 m/s
  V --> M : calme pendant 10 min
  M --> S : plus de 250 tr/min
  S --> M : après 30 min
  S --> X : 3 fois dans la journée
  M --> T : plus de 40 V ou batterie pleine
  T --> M : normal pendant 5 min
  M --> X : capteur perdu
  X --> D : une personne réarme
```

**Trois freins au total :** celui-ci, celui du régulateur du commerce, et un frein à disque de vélo pour l'entretien.

**Ne jamais laisser une éolienne « à vide ».** Sans charge, rien ne la retient et elle s'emballe. C'est pourquoi l'énergie en trop part dans une résistance quand la
batterie est pleine.

## 5. Partager l'énergie

| Charge de la batterie | Charge prioritaire | Charge secondaire |
|---|---|---|
| Plus de 50 % | alimentée | alimentée |
| De 15 à 50 % | alimentée | coupée |
| Moins de 15 % | coupée | coupée |

*Une marge évite que les charges s'allument et s'éteignent sans cesse autour d'un seuil.*

## 6. Mesurer : la courbe de puissance

Chaque minute, une ligne sur la carte SD : vent, rafale, direction, puissances, état du frein. Sur ordinateur :

```
python logiciel/analyse_vent.py CARTE_SD/2026-*.csv --bilans CARTE_SD/bilans.csv
```

Le programme range les minutes par tranches de 0,5 m/s et calcule la puissance moyenne de chacune : c'est la **courbe de puissance**. Il donne aussi l'énergie de chaque
nuit, avec la valeur médiane et celle qu'on dépasse 8 nuits sur 10.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Le rotor tourne, aucune puissance | Vent trop faible, courroie détendue, diode | Mesurer la tension avant le régulateur |
| Le rotor ne démarre pas | Frein serré, roulement dur, courroie trop tendue | Lire l'état ; le rotor doit tourner à la main, frein ouvert |
| Vibrations | Déséquilibre, vis desserrée | **Arrêter**, refaire l'équilibrage (E6) |
| Alarme « tourne malgré le frein » | Frein électrique défaillant | Frein à disque, puis contrôle. Ne pas s'approcher du rotor en mouvement |
| État « défaut » | Anémomètre bloqué par la poussière, câble | Nettoyer, réparer, réarmer |
| Trous dans les mesures | Carte SD pleine ou batterie vide | Relever la carte chaque mois |

**Règle absolue :** personne ne s'approche avant l'arrêt complet, frein à disque serré.

## 8. Le programme, fichier par fichier

| Fichier (`firmware/eolienne_toit/`) | À lire pour comprendre… |
|---|---|
| `frein.h` | Les états et les seuils. **Commencer par lui** |
| `vent.h` | Rafales, moyennes, girouette |
| `energie.h` | Batterie, priorités, bilan jour et nuit |
| `simulation.h` | L'éolienne imaginaire |
| `materiel.h`, `journal.h` | Capteurs et fichiers |

Avec un ESP32 seul : `MODE_SIMULATION true`, puis `w 18` pour une tempête et `w 6` pour le calme. Avec `STATION_SEULE true`, le même programme devient la station de vent.

## 9. Limites connues, et suites possibles

- Un Savonius est peu efficace. Il est choisi pour sa robustesse, pas pour ses watts.
- Le vent change d'une année à l'autre : trois mois ne disent pas tout.
- L'ESP32 ne sait pas quand l'arrêt d'urgence est enfoncé. Sans danger, mais l'état affiché est alors faux.
- **Suites :** rotor en hélice, plus régulier ; comparaison de deux toits ; publication des données de vent pour les architectes et les installateurs.
