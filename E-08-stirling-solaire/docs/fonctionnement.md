# E-08 : comment ça marche, en détail

**Pour qui ?** Une équipe **encadrée** qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md) · [sécurité](../README.md#13-sécurité).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  S["Soleil<br/>360 W reçus"] --> P["Parabole et miroirs"] --> F["Tache au foyer<br/>210 W"] --> T["Tête chaude<br/>450 °C"]
  T --> G["Air enfermé<br/>100 W"] --> M["Piston, volant<br/>≈ 1 W"] --> E["Courroie, génératrice"] --> L["LED<br/>≈ 0,65 W"]
  G --> R["Côté froid<br/>eau, 100 W rejetés"]
  T -.-> C(("ESP32<br/>mesures, alarmes"))
  M -.-> C
  E -.-> C
```

*Tous les nombres sont des estimations.* L'ESP32 ne commande rien : quand il sonne, **une personne** détourne la parabole.

## 2. Concentrer la lumière

**Simplement.** Une parabole renvoie tous les rayons parallèles vers un seul point.

**En détail.** L'antenne est « offset » : son foyer est sur le côté, là où se trouvait la tête de réception. Le moteur ne fait donc pas d'ombre.

| Perte | Part qui reste |
|---|---|
| Antenne pas entièrement couverte de miroirs | 85 % |
| Miroirs imparfaits | 85 % |
| Poussière | 95 % |
| Lumière à côté de la cible | 85 % |
| **Au total** | **58 %** : 360 W deviennent 210 W |

**Le soleil avance :** la tache dérive de 2,6 mm par minute. On corrige à la main toutes les 2 à 3 minutes.

## 3. Le cycle de Stirling

**Simplement.** L'air chaud pousse fort, l'air froid pousse peu. En chauffant l'air juste avant qu'il pousse, et en le refroidissant juste avant qu'on le comprime, on gagne à chaque tour.

```mermaid
flowchart LR
  A["1. L'air va<br/>au chaud"] --> B["2. Il pousse<br/>le piston"] --> C["3. L'air va<br/>au froid"] --> D["4. Le piston<br/>revient facilement"] --> A
```

**Qui promène l'air ?** Le **déplaceur**, un cylindre léger. Il a **90° d'avance** sur le piston : un quart de tour. Mal réglé, le moteur ne démarre pas, ou tourne à l'envers.

**Pourquoi « gamma » ?** Le piston est dans un cylindre séparé, du côté froid. Il ne se dilate presque pas : on peut l'ajuster serré.

**La puissance espérée**, par une formule de moteurs réels :

```
puissance ≈ 0,25 × pression moyenne × tours par seconde × volume × (Tchaud − Tfroid) ÷ (Tchaud + Tfroid)
```

Elle donne environ 2,3 W au mieux ; un moteur d'atelier donne souvent bien moins. Nous comptons sur 0,3 à 1,2 W.

## 4. Le cœur du problème : étanche et libre à la fois

| Trop de jeu | Trop serré |
|---|---|
| L'air s'échappe, pas de pression | Le frottement mange toute la puissance |

**Jeu visé :** 0,06 mm au plus, sur le diamètre. **L'essai de chute** (E6) le mesure sans appareil : cylindre bouché, le piston doit mettre au moins 60 secondes à descendre de 2 cm. Cylindre ouvert, il
tombe librement.

Pas d'huile : elle encrasse la partie chaude. Un peu de graphite sec.

## 5. Mesurer ce que fait le moteur

| Mesure | Avec quoi | Ce qu'on en tire |
|---|---|---|
| Températures | Thermocouples, DS18B20 | Limite de Carnot, chaleur rejetée |
| Pression et angle, 2 000 fois par seconde | MPX4250AP, AS5600 | La boucle p-V : le travail de chaque tour |
| Couple | Ficelle et deux pesons | La puissance sur l'arbre |
| Tension et courant | INA219 | La puissance électrique |

**Chaque écart raconte une perte :** entre la boucle et l'arbre, le frottement ; entre l'arbre et la LED, la courroie et la génératrice.

## 6. La sécurité, en pratique

- **D'abord détourner la parabole**, puis réfléchir. Moins de 10 secondes.
- Ne jamais la laisser découverte sans surveillance : la tache se promène et met le feu.
- Alarme à 500 °C, ou si la sonde se tait pendant la chauffe, ou au-dessus de 1 200 tr/min.
- L'eau passe **autour** du cylindre, jamais dedans.
- Pas d'essai avec plus de 8 m/s de vent.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Le moteur ne démarre pas | Fuite, frottement, calage | Refaire E6, E7, puis vérifier les 90° |
| Il démarre puis s'arrête | Le côté froid se réchauffe | Vérifier le débit d'eau |
| Il tourne sur flamme, pas au soleil | Tache mal placée, vent, miroirs sales | Recentrer, abriter la tête, nettoyer |
| Boucle p-V aplatie | Fuite, tube de liaison trop long | Eau savonneuse sous faible pression |
| Le programme refuse la boucle | AS5600 pas relié à l'I²C | Vérifier SDA 21 et SCL 22 |

## 8. Le programme, fichier par fichier

| Fichier | À lire pour comprendre… |
|---|---|
| `firmware/stirling_mesures/mesures.h` | Tous les calculs et les alarmes. **Commencer par lui** |
| `firmware/stirling_mesures/config.h` | Longueurs, numéros des sondes |
| `logiciel/trace_pv.py` | Dessiner la boucle |
| `logiciel/calculs_e08.py` | Refaire les calculs du dossier |

Sans matériel : `MODE_SIMULATION true`, puis `p`. Le travail affiché doit être proche de 1 J par tour.

## 9. Limites connues, et suites possibles

- Rendement global estimé : 0,2 %, contre 20 % pour un panneau.
- Pas de suivi automatique du soleil : il n'est pas écrit.
- **Suites :** ajouter un régénérateur (de la paille d'acier qui garde la chaleur) ; suivre le soleil avec deux moteurs ; chauffer le moteur avec la batterie de sable.
