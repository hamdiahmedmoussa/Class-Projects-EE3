# E-07 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

> **Encadrant présent dès que le disque tourne** (essais E3 à E8). Personne dans le plan du disque.

## 1. Vue d'ensemble

```mermaid
flowchart TB
  R["Alimentation 24 V<br/>le « réseau »"] --> S{{"Interrupteur S1"}} --> B(["Bus 24 V"])
  B --> C["Contrôleur"] --> M["Moteur 190 KV"] <==> D["Disque d'acier<br/>5 kg, 3 000 tr/min"]
  M -->|"pendant la coupure"| P["Redresseur"] --> B
  B --> K["Convertisseur 12 V"] --> L["Lampe"]
  P --> F{{"Relais de frein<br/>fermé au repos"}} --> RF["Résistance 2,2 Ω"]
  E(("ESP32")) --> C
  E --> F
```

## 2. L'énergie dans la rotation

**Simplement.** Deux choses comptent : la masse, surtout au bord, et la vitesse. La vitesse compte double.

**En détail.**

```
inertie d'un disque plein   J = ½ × masse × rayon²          ½ × 4,93 × 0,1² = 0,0247 kg·m²
énergie                     E = ½ × J × ω²                   ½ × 0,0247 × 314² = 1 217 J
```

| Vitesse (tr/min) | 1 000 | 1 500 | 2 000 | 3 000 |
|---|---|---|---|---|
| Énergie | 135 J | 304 J | 541 J | 1 217 J |

**À mi-vitesse, il ne reste qu'un quart de l'énergie.** C'est pourquoi on arrête la récupération vers 1 520 tr/min : 74 % sont déjà sortis, et la tension devient trop faible.

## 3. Un moteur qui devient générateur

**Simplement.** Un moteur à aimants que l'on fait tourner produit une tension. Il n'y a rien à commuter : dès que le réseau disparaît, le disque prend le relais.

**En détail.** La tension est proportionnelle à la vitesse : 15,8 V à 3 000 tr/min, 8 V à 1 520. Le convertisseur en fait toujours 12 V. Des diodes choisissent la source la plus haute, sans intervention du programme.
**Deux gros condensateurs** couvrent les premières millisecondes.

## 4. Où part l'énergie ?

| Destination, pendant une décharge à 5 W | Énergie estimée |
|---|---|
| **La lampe** | **280 J** |
| Frottements des roulements, de l'air, du moteur | 315 J |
| Diodes et convertisseur | 160 J |
| Électronique du banc | 145 J |
| Reste dans le disque à la fin | 310 J |

Moins d'un quart arrive à la lampe. **C'est la leçon du projet** : un petit volant réagit vite, mais perd beaucoup. Un gros volant, dans le vide, perd bien moins.

**Comment mesurer les frottements ?** On coupe tout et on regarde le disque ralentir. La pente de la courbe donne directement le frottement (essai E5).

## 5. Ne jamais aller trop vite

**La contrainte dans l'acier** ne dépend pas de la masse, mais de la vitesse du bord et du matériau. À 3 000 tr/min, elle est 37 fois plus petite que la limite.

| Vitesse | Ce qu'elle représente |
|---|---|
| 1 000 tr/min | Phase 1 : moteur seul, sans disque |
| 1 500 tr/min | Phase 2 : premiers tours du disque |
| 3 000 tr/min | Phase 3 : service |
| 3 150 tr/min | Arrêt automatique |
| 4 560 tr/min | Maximum possible avec 24 V |
| 18 200 tr/min | Le disque commencerait à se déformer |

**L'équilibrage.** Un gramme de trop à 9 cm du centre tire de 9 N à 3 000 tr/min. Dix grammes : 89 N, et tout le banc vibre. On perce un petit trou du côté lourd, jusqu'à ce que le disque reste immobile dans toutes les
positions (essai E2).

## 6. Le cycle

```mermaid
stateDiagram-v2
  state "Arrêt : frein serré" as A
  state "Charge" as C
  state "Maintien" as M
  state "Coupure : le disque alimente" as X
  state "Freinage" as F
  [*] --> A
  A --> C : armer, démarrer
  C --> M : vitesse atteinte
  M --> X : réseau absent
  X --> F : 12 V trop bas, ou réseau revenu
  C --> F : défaut
  M --> F : défaut ou arrêt
  F --> A : disque immobile
```

**Le frein est serré quand il n'y a pas de courant.** Panne, fil coupé, ESP32 débranché : le disque freine. Il faut quand même **une minute** pour passer de 3 000 à 300 tr/min.

**Attention aux deux résistances de 1 kΩ** vers la masse, sur GPIO 25 et 26. Sans elles, un ESP32 débranché donnerait l'ordre « pleine vitesse ».

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Vibrations à une vitesse précise | Résonance du banc, balourd | Freiner, refaire E2, serrer les fixations |
| Bruit nouveau | Roulement, vis | **Freiner et attendre l'arrêt complet**, puis inspecter |
| Lampe tenue bien moins longtemps | Frottements trop forts | Aligner les paliers, refaire E5 |
| Défaut « consigne sans rotation » | Accouplement qui glisse, capteur mal placé | Vérifier les vis et l'écart du capteur |
| La lampe clignote à la coupure | Condensateurs, convertisseur | Regarder à l'oscilloscope |
| Résistance de frein très chaude | Freinages trop rapprochés | Attendre 5 minutes entre deux |

## 8. Le programme, fichier par fichier

| Fichier (`firmware/volant_banc/`) | À lire pour comprendre… |
|---|---|
| `banc.h` | États et sécurités. **Commencer par lui** |
| `simulation.h` | Le volant imaginaire |
| `config.h` | La **phase d'essai** : ne passer à la suivante qu'avec l'accord de l'encadrant |
| `volant_banc.ino` | Capteurs, clavier, journal |

Avec un ESP32 seul : `MODE_SIMULATION true`, `PHASE 3`, puis `a`, `+`, `d`, et `c` pour la coupure. Remettre `PHASE 1` ensuite.

## 9. Limites connues, et suites possibles

- La résistance du carter à un éclat n'est pas démontrée.
- 0,34 Wh, c'est très peu : le projet montre un principe, pas un produit.
- **Suites :** anneau au lieu d'un disque plein ; enceinte sous vide partiel ; roulements céramiques ; volant et panneau solaire, pour lisser le passage d'un nuage.
