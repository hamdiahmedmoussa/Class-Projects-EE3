# E-09 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  V["Vague"] --> F["Flotteur"] --> A["Pile de 16 aimants"] -->|"bouge dans"| B["6 bobines fixes"]
  B --> E["Écrêteur 24 V<br/>sécurité"] --> D["Pont de diodes"] --> M["INA226<br/>tension, courant"] --> L["Résistance, ou<br/>supercondensateur et LED"]
  U["Capteur à ultrasons"] -->|"hauteur d'eau"| C(("ESP32<br/>sur batterie"))
  M --> C --> S["Carte microSD"]
```

L'ESP32 a sa propre batterie. Ainsi, tout ce que produit le générateur est mesuré.

## 2. L'énergie d'une vague

**Simplement.** Une vague transporte de l'énergie, pas de l'eau. Sa hauteur compte deux fois.

**En détail**, pour un mètre de vague, en eau profonde :

```
vague régulière  : puissance (kW/m) ≈ 0,98 × hauteur² × période
mer réelle       : puissance (kW/m) ≈ 0,49 × hauteur significative² × période
```

| Situation | Hauteur | Période | Puissance |
|---|---|---|---|
| Notre bassin | 7 cm | 1 s | 4,7 W/m |
| Mer calme | 30 cm | 3 s | 130 W/m |
| Mer formée | 1 m | 5 s | 2 500 W/m |

## 3. Le générateur

**Simplement.** Plus l'aimant va vite, plus la tension est forte. En haut et en bas de la vague il s'arrête : la tension tombe à zéro.

**En détail.** Tension = K × vitesse. Notre estimation : K ≈ 74 volts pour 1 m/s, mesurée à l'essai E2.

- Les aimants sont empilés **tête contre tête** (N contre N), séparés par des rondelles d'acier : le champ sort sur les côtés, vers les bobines.
- Les bobines voisines sont enroulées en **sens contraire**, sinon leurs tensions s'annulent.
- **Écrêteur de 24 V** : une vague brusque donnerait 37 V. On reste loin de tout danger.

## 4. Trouver la bonne charge

**Simplement.** Trop de résistance : presque pas de courant. Pas assez : le générateur freine le flotteur, qui ne suit plus la vague. Entre les deux, il y a un maximum.

```
puissance = (K × vitesse)² × R ÷ (R interne + R)²        maximale quand R = R interne ≈ 42 Ω
```

| Résistance | 10 Ω | 22 Ω | 42 Ω | 100 Ω | 220 Ω |
|---|---|---|---|---|---|
| Part du maximum | 62 % | 90 % | 100 % | 83 % | 54 % |

C'est l'essai E3. **Ce freinage est utile** : c'est lui qui transforme la force de la vague en électricité.

## 5. Mesurer une vague

```mermaid
flowchart LR
  A["Distance à l'eau,<br/>10 fois par seconde"] --> B["Écarter les<br/>faux échos"] --> C["Repérer chaque montée<br/>au-dessus du niveau moyen"] --> D["Hauteur et période<br/>de chaque vague"] --> E["Puissance moyenne<br/>par classe de hauteur"]
```

Le résultat promis est ce dernier tableau : « pour des vagues de telle hauteur, tant de watts ». Si le capteur électrique se tait, ces instants **ne comptent pas** : on ne les confond jamais avec zéro watt.

## 6. L'eau salée, ennemi principal

| Problème | Parade |
|---|---|
| Le sel ronge les aimants | Aimants et bobines noyés dans la résine |
| L'acier rouille | PVC, PETG, visserie inox A4 |
| Deux métaux différents se rongent | Les isoler l'un de l'autre |
| L'humidité entre dans l'électronique | Boîtier étanche, à l'ombre, sur la jetée |

**Vérification :** 7 jours sous l'eau salée, puis plus de 20 mégohms entre les bobines et l'eau (E5).

## 7. Aller en mer

- Autorisation **écrite** du port. Encadrant présent, sa décision d'arrêt ne se discute pas.
- Tout s'installe depuis la jetée. Personne dans l'eau. Gilet pour chacun.
- Une corde retient chaque pièce. Rien ne reste sur place après la séance.
- En mode `MER`, le programme interdit le moteur.

## 8. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Tension presque nulle | Une bobine branchée à l'envers | Mesurer bobine par bobine, inverser |
| Le flotteur coince | Tube de guidage de travers | Aligner, rincer le sable |
| Tension plus faible qu'au début | Aimant décollé, course trop grande | Ouvrir, contrôler ; ajuster la hauteur du cadre |
| Vagues impossibles au capteur | Il est à moins de 22 cm de l'eau | Le remonter |
| Puissance faible en mer | Vagues lentes, marée | Régler la hauteur du cadre à l'étale |

**Attention aux aimants :** ils se sautent dessus et écrasent les doigts. Gants, gabarit, un seul à la fois. Loin des stimulateurs cardiaques.

## 9. Le programme, fichier par fichier

| Fichier (`firmware/houle_mesure/`) | À lire pour comprendre… |
|---|---|
| `vagues.h` | L'analyse des vagues. **Commencer par lui** |
| `config.h` | Réglages et étalonnage |
| `houle_mesure.ino` | Les trois modes : banc, bassin, mer |

Sans matériel : `MODE_SIMULATION true`, `s`, attendre une minute, `i` : environ 7 cm et 1 s.

## 10. Limites connues, et suites possibles

- Moins d'un watt : c'est un instrument, pas une centrale.
- Un bassin court renvoie les vagues : la plage au bout du canal les amortit mal.
- L'extrapolation à un grand appareil est un ordre de grandeur.
- **Suites :** accorder le flotteur au rythme des vagues ; laisser un capteur de vagues un mois en mer ; comparer avec le solaire et le vent au même endroit.
