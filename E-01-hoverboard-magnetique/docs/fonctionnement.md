# E-01 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  BA["Batterie 3S"] --> CB{{"Coupe-batterie"}} --> E1["Variateur 1"] --> M1["Moteur 1<br/>sens horaire"] --> R1["Disque à 8 aimants"]
  CB --> E2["Variateur 2"] --> M2["Moteur 2<br/>sens inverse"] --> R2["Disque à 8 aimants"]
  R1 ==>|"repousse"| P["Plaque d'aluminium ou de cuivre"]
  R2 ==>|"repousse"| P
  C(("ESP32")) -->|"vitesse"| E1
  C --> E2
  T["Télécommande<br/>homme mort"] --> C
  S["Vitesses, courant,<br/>températures, hauteur"] -.-> C
```

Le **banc** (étapes 1 à 5) n'a qu'un seul disque, fixe, au-dessus d'une balance. La **planche** (étapes 6 et 7) en a deux.

## 2. D'où vient la force ?

**Simplement.** Sous le disque, la plaque voit passer un pôle Nord, un pôle Sud, un pôle Nord… 330 fois par seconde. Des courants naissent dans le métal pour s'y opposer. Ils font de la
plaque une sorte d'aimant qui repousse toujours le disque.

**En détail.** Deux forces apparaissent :

| Force | Direction | Quand la vitesse augmente |
|---|---|---|
| Portance | Vers le haut | Augmente, puis se stabilise |
| Traînée | Freine le disque | Augmente, passe par un maximum, puis **diminue** |

```
portance = F0 × v² ÷ (v² + w²)
traînée  = F0 × v × w ÷ (v² + w²)
```

`v` est la vitesse des aimants. `w` est une vitesse propre à la plaque : 9 m/s pour 3 mm de cuivre, 15 m/s pour 3 mm d'aluminium. **Plus la plaque est épaisse et conductrice, plus w est
petit, et mieux c'est.**

| Tours par minute | 1 000 | 3 000 | 5 000 | 6 000 |
|---|---|---|---|---|
| Part de la force maximale, aluminium | 7 % | 41 % | 66 % | 73 % |
| Part de la force maximale, cuivre | 17 % | 66 % | 84 % | 88 % |

**Un résultat surprenant :** puissance perdue = portance × w. Porter un poids coûte donc la **même** puissance à toutes les vitesses. Pour consommer moins, il ne faut pas tourner plus
vite : il faut une meilleure plaque.

## 3. Hauteur et équilibre

**La hauteur se règle toute seule.** Si la planche monte, la force baisse et elle redescend. Si elle descend, la force augmente. La force est divisée par 1,8 tous les 3 mm.

**Ce que la physique ne tient pas :** la planche peut glisser de côté, et tourner sur elle-même. D'où les butées de l'arène, et un gyroscope qui corrige la rotation en ralentissant
légèrement l'un des disques.

**Et le théorème d'Earnshaw ?** Il dit que des aimants **fixes** ne peuvent pas flotter de façon stable. Les nôtres tournent et dépensent de l'énergie : il ne s'applique pas ici.

## 4. Le disque : la pièce critique

À 6 000 tours par minute, chaque aimant de 7,5 g tire vers l'extérieur comme un poids de **12 kg**. À la vitesse maximale à vide, 26 kg.

| Sécurité | Rôle |
|---|---|
| Anneau d'aluminium autour du disque | Retient les aimants. Obligatoire : un anneau en plastique ne suffit pas |
| Colle époxy et couvercle | Empêchent tout jeu |
| Carter en polycarbonate de 4 mm | Arrête un éclat |
| Essai de survitesse E2 | Prouve la solidité, **avant** toute autre expérience |
| Limite de 6 000 tr/min dans le programme | Garde une marge |

## 5. Armer, tourner, arrêter

```mermaid
stateDiagram-v2
  state "Désarmé" as D
  state "Armement, 3 s" as A
  state "Marche" as M
  state "Arrêt verrouillé" as X
  [*] --> D
  D --> A : a, si tout est normal
  A --> M
  M --> X : une anomalie, ou touche Entrée
  A --> X : une anomalie
  X --> D : r, disques immobiles et cause disparue
```

| Anomalie | Délai d'arrêt |
|---|---|
| Bouton d'arrêt, survitesse, surchauffe, batterie basse | Immédiat |
| Liaison perdue avec la télécommande | 0,2 s |
| Trop de courant | 0,15 s |
| Capteur de vitesse muet | 2 s |

**Le programme ne suffit pas.** Un variateur peut tomber en panne et rester en marche. Le **coupe-batterie** à portée de main est le vrai arrêt d'urgence.

## 6. Mesurer la courbe

La commande `b` fait six paliers de vitesse et écrit une ligne pour chacun : tours par minute, force, puissance, températures. On la copie dans un tableur et on la compare à la formule.
On recommence à 3, 5 et 8 mm, puis avec du cuivre.

**Ne pas confondre :** la balance est sous la plaque. Le disque pousse la plaque vers le bas exactement autant que la plaque le pousse vers le haut.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Vibration, bruit | Disque déséquilibré, aimant qui a bougé | **Arrêter**, examiner, refaire E2 |
| Force bien plus faible que prévu | Aimants dans le mauvais ordre (N S N S), hauteur trop grande | Vérifier les pôles à la boussole, mesurer à la cale |
| La balance dérive | La plaque chauffe | Laisser refroidir, faire la tare entre deux paliers |
| Arrêt « tachymètre muet » | Repère mal vu | Nettoyer, rapprocher le capteur |
| La planche tourne sur elle-même | Disques de forces différentes | Régler le gain (E6) |
| Batterie gonflée ou chaude | Batterie abîmée | L'isoler dehors, dans son sac ; ne plus l'utiliser |

## 8. Le programme, fichier par fichier

| Fichier | À lire pour comprendre… |
|---|---|
| `firmware/hoverboard_banc/rotors.h` | Les états et les 12 causes d'arrêt. **Commencer par lui** |
| `firmware/hoverboard_banc/simulation.h` | Le banc imaginaire |
| `firmware/hoverboard_banc/config.h` | Les limites. Remettre 6 000 tr/min après l'essai E2 |
| `firmware/telecommande/` | Le bouton homme mort |

Avec un ESP32 seul : `MODE_SIMULATION true`, puis `a`, et `b` pour une courbe complète.

## 9. Limites connues, et suites possibles

- Les formules supposent une plaque infinie. L'essai dira de combien elles se trompent.
- Le programme ne voit pas un aimant qui se décolle : seuls l'anneau et le carter protègent.
- L'arène d'aluminium est obligatoire : la planche ne flotte pas sur du carrelage.
- **Suites :** disposition des aimants dite « de Halbach », qui concentre le champ vers le bas ; avancer en inclinant les disques ; freinage magnétique d'un chariot.
