# E-10 : comment ça marche, en détail

**Pour qui ?** Une équipe **encadrée** qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  P["Panneau solaire,<br/>ou alimentation 30 V"] --> AU{{"Arrêt d'urgence,<br/>fusible"}} --> K["Contacteur"] --> R["Relais statique"] --> F["Fil chauffant"] --> S["20 kg de sable<br/>jusqu'à 300 °C"]
  V["Soufflante"] --> T["Tube de cuivre<br/>en spirale"] --> A["Air chaud"]
  S --> T
  S -.->|"6 thermocouples"| E(("ESP32"))
  E --> R
  E --> V
  X["Thermostat indépendant"] --> K
```

**Deux gardiens séparés :** l'ESP32 commande le relais, le thermostat commande le contacteur. Si l'un tombe en panne, l'autre coupe quand même.

## 2. Combien de chaleur dans du sable ?

**Simplement.** Plus il y a de sable, et plus on le chauffe, plus on range d'énergie.

```
chaleur = masse × capacité × écart de température
tout le réservoir : 18 350 J par degré          300 °C : 18 350 × 265 = 4,9 MJ = 1,35 kWh
```

| Température du sable | 150 °C | 250 °C | 300 °C | 400 °C (bonus) |
|---|---|---|---|---|
| Énergie rangée | 0,59 kWh | 1,10 kWh | 1,35 kWh | 1,86 kWh |

**L'eau** en garderait cinq fois plus par kilo et par degré, mais elle bout à 100 °C. Le sable, non.

## 3. Pourquoi répartir le fil dans tout le sable

**Simplement.** Le sable conduit très mal la chaleur. C'est bien pour la garder, mais gênant pour la faire entrer.

| Épaisseur à traverser | Temps |
|---|---|
| 2,5 cm | ≈ 45 minutes |
| 14 cm, du centre au bord | ≈ 23 heures |

Un fil placé seulement au centre brûlerait pendant que le bord reste froid. On l'enroule donc sur une cage, à moins de 3 cm de chaque grain. Il est enfilé dans des perles de céramique : il ne touche jamais le métal.

## 4. Les pertes

**Simplement.** Un objet chaud perd d'autant plus vite qu'il est chaud. Il ne refroidit donc pas en ligne droite.

```
pertes (W) = UA × écart avec l'air          UA ≈ 0,45 W par degré : 120 W à 300 °C
température après t heures = 35 + 265 × e^(−t ÷ 11,3)
```

| Heures après la charge | 0 | 3 | 6 | 12 | 24 |
|---|---|---|---|---|---|
| Température calculée | 300 °C | 238 °C | 191 °C | 127 °C | 67 °C |

**Utiliser la chaleur le soir même** est donc bien plus efficace que le lendemain. **Un réservoir plus gros** garde bien mieux : son volume grandit plus vite que sa surface. C'est pourquoi les vraies batteries de sable
sont énormes.

## 5. Un cycle

```mermaid
stateDiagram-v2
  state "Attente" as A
  state "Charge" as C
  state "Maintien" as M
  state "Refroidissement mesuré" as F
  state "Restitution par l'air" as R
  state "Défaut : chauffe coupée" as D
  [*] --> A
  A --> C : consigne
  C --> M : température atteinte
  M --> F : mesurer les pertes
  M --> R : besoin de chaleur
  F --> A
  R --> A : sable refroidi, ou arrêt
  C --> D : sonde muette, surchauffe
  M --> D
  D --> A : cause disparue, puis reset
```

**La montée se fait par paliers :** 150, 250, 300, puis 400 °C, chacun après un essai réussi, avec l'encadrant. Le programme refuse toute consigne au-dessus de `CONSIGNE_MAX`.

## 6. Récupérer la chaleur

L'air traverse 3,6 m de tube dans le sable. Au début il ressort presque à la température du sable. Puis le sable **proche du tube** se refroidit, alors que le reste est encore chaud.

**Conséquence :** par petites séances, avec des pauses, on récupère mieux qu'en une seule fois.

**Air réglé :** `r 120` demande de l'air à 120 °C. La soufflante accélère ou ralentit pour le garder.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Vapeur au premier essai | Sable mal séché | Rester à 120-150 °C, évent ouvert, jusqu'à ce qu'elle cesse |
| Fumée à la première chauffe | Liant de la laine de roche | Normal, **dehors**, au vent. Pas ensuite |
| Le fil monte, pas le sable | Poche d'air autour du fil | Arrêter, laisser refroidir, tasser |
| Paroi trop chaude à un endroit | Isolant tassé ou absent | Refaire l'isolation à froid |
| « Relais collé » | Relais statique en panne | **Ouvrir le sectionneur** ; remplacer le relais |
| L'isolement baisse | Perle cassée | Ne plus chauffer, démonter à froid |

**Règles d'or :** couvercle jamais étanche ; ne jamais ouvrir ni déplacer à chaud ; masque pour tamiser le sable et couper l'isolant.

## 8. Le programme, fichier par fichier

| Fichier (`firmware/batterie_sable/`) | À lire pour comprendre… |
|---|---|
| `sable.h` | États, sécurités, énergies. **Commencer par lui** |
| `simulation.h` | Le sable imaginaire |
| `config.h` | `CONSIGNE_MAX` : 150 dans le dépôt, à garder |
| `batterie_sable.ino` | Capteurs, relais, journal, clavier |

Sans matériel : `MODE_SIMULATION true`, `c 150`, puis `i` pour suivre.

## 9. Limites connues, et suites possibles

- La chaleur ne redevient pas facilement de l'électricité : ce projet sert à chauffer.
- Le modèle considère tout le sable à la même température ; en vrai, il y a des écarts.
- **Suites :** comparer sable de plage, sable d'oued et basalte ; isolation de 15 cm ; brancher le [moteur Stirling E-08](../../E-08-stirling-solaire/README.md) ; un réservoir de 200 kg pour une
  cuisine partagée.
