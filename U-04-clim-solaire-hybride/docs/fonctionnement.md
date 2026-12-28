# U-04 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble de la maquette

```mermaid
flowchart LR
  PV["2 panneaux<br/>100 W"] --> MP["Régulateur<br/>MPPT"] --> BUS(["Bus 12 V<br/>+ batterie 20 Ah"])
  R["Réseau 230 V"] --> RL{{"Relais"}} --> AL["Alimentation<br/>12 V"] --> DI["Diode"] --> BUS
  BUS --> G["Glacière à compresseur<br/>bac d'eau glycolée<br/>4 bouteilles à geler"]
  BUS --> PO["Pompe"]
  G ==>|"eau froide"| PO ==> RA["Radiateur<br/>dans la pièce"]
  RA ==>|"retour"| G
  E(("ESP32")) -.-> RL
  E -.-> G
  E -.-> PO
```

Deux circuits se croisent dans la glacière : **l'électricité** qui y entre, et **le froid** qui en sort.

## 2. L'énergie : le soleil d'abord, sans interrupteur

**Simplement.** Deux sources sont branchées ensemble. Celle dont la tension est la plus haute fournit le courant. On règle le réseau un peu plus bas : il n'agit que
lorsque la batterie descend.

**En détail.** L'alimentation du réseau passe par une **diode**, qui laisse sortir le courant mais pas entrer. Le passage se fait sans coupure, sans programme. Un
relais permet en plus à l'ESP32 d'**interdire** le réseau. Il est « fermé au repos » : si l'ESP32 tombe en panne, le réseau reste disponible.

**Pourquoi une batterie, puisqu'on veut l'éviter ?** Elle est petite (256 Wh). Elle lisse les nuages et le démarrage du compresseur. Le stock du soir, c'est la glace.

## 3. Le froid : trois réserves

| Réserve | Froid stocké (maquette) | Avantage | Limite |
|---|---|---|---|
| La pièce elle-même, refroidie de 26 à 22 °C | ≈ 14 Wh, soit 40 minutes | Ne coûte rien | Inconfort si on descend trop |
| Le liquide du bac, de −4 à +8 °C | ≈ 65 Wh | Toujours prêt | Volume |
| 1,5 kg de glace | ≈ 139 Wh | Beaucoup de froid dans peu de place | Coûte plus d'électricité à fabriquer |

**En détail.** Fondre 1 kg de glace absorbe 334 kJ, soit 93 Wh, à température constante. Le soir demande environ 113 Wh pour 3 heures : la réserve de 204 Wh suffit,
avec une marge de 1,8.

**Pourquoi la glace coûte-t-elle plus cher ?** Pour geler, le bac doit être à −4 °C. Plus on demande un froid profond, moins le compresseur est efficace : son COP
tombe à 1,2 ou 1,5. Bilan calculé : 480 Wh par jour au lieu de 330.

**Pourquoi de l'eau glycolée ?** Le liquide doit rester liquide à −4 °C pour circuler. Celle des bouteilles, sans glycol, gèle à 0 °C.

## 4. Décider : la journée de la machine

```mermaid
stateDiagram-v2
  state "Nuit : tout arrêté" as N
  state "Charge solaire : froid et glace" as C
  state "Pré-refroidissement : 23 °C" as P
  state "Restitution : la glace refroidit" as R
  state "Appoint : réseau autorisé" as A
  [*] --> N
  N --> C : soleil dès 8 h
  N --> R : 10 h sans soleil
  C --> P : 12 h à 15 h, plein soleil
  P --> C : 15 h ou nuage
  C --> R : 16 h ou 30 min sans soleil
  R --> C : le soleil revient avant 16 h
  R --> A : pièce trop chaude, glace épuisée
  R --> N : 21 h
  A --> N : 21 h
```

**Quatre règles qui ne changent jamais :**
1. **Jamais de glace avec le réseau.** Pendant qu'on fait de la glace, le relais interdit le réseau.
2. **Cinq minutes d'arrêt** au moins entre deux démarrages du compresseur. Sinon il force contre la pression restante et s'abîme.
3. **Batterie faible : on arrête le compresseur d'abord**, puis on appelle le réseau.
4. **Capteur perdu ou surchauffe : on arrête le froid**, et on prévient.

## 5. Mesurer honnêtement

**Le piège :** une journée fraîche consomme moins, sans que le projet y soit pour rien. On compare donc à température égale, avec les **degrés-heures** : chaque heure
compte pour l'écart entre la température dehors et 25 °C.

```
part solaire       = 1 − énergie du réseau ÷ énergie de toutes les charges
kWh achetés        = compteur côté 230 V
degrés-heures      = somme de (température dehors − 25 °C) × durée
```

**Exemple :** référence de 0,38 kWh achetés pour 100 degrés-heures. Notre journée : 0,08 kWh pour 110 degrés-heures. Ramenée à 100, elle vaut 0,073 kWh :
**81 % d'achats en moins**. *(Chiffres inventés pour montrer le calcul.)*

**Trois journées de référence au moins**, avec le mode « Journée de référence » de la page : réseau seul, thermostat simple à 25 °C, sans glace.

La batterie doit avoir la même charge matin et soir. Le programme note l'écart et le corrige.

## 6. De la maquette à la vraie pièce (phase 3)

| | Maquette | Pièce réelle |
|---|---|---|
| Machine à froid | Glacière 12 V | Climatiseur inverter, posé par un frigoriste |
| Panneaux | 200 W | ≈ 1 800 W |
| Commande | Directe | Télécommande infrarouge seulement : la clim garde ses protections |
| Froid du soir | Glace | Pré-refroidissement. La glace demanderait ≈ 65 kg et un groupe froid dédié |
| Qui câble | L'équipe, avec un encadrant | Un électricien et un frigoriste qualifiés |

Le programme de la pièce réelle n'est pas écrit : il dépend de la marque de la clim.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Le compresseur ne part pas | Les 5 minutes d'attente, ou batterie faible | Lire l'état sur la page |
| Pas de glace à 16 h | Panneaux sales, compresseur trop faible, eau glycolée trop chaude | Nettoyer, vérifier la température du bac |
| Alarme « relais collé » | Le réseau fournit alors qu'il est interdit | Débrancher la prise, changer le relais |
| Pièce humide, eau au sol | Condensation sous le radiateur | Vider le bac, l'agrandir |
| Batterie au-dessus de 45 °C | Boîtier au soleil | **Ouvrir le disjoncteur des panneaux à la main** : le programme ne peut pas le faire |
| Sifflement, odeur, glacière qui ne refroidit plus | Fuite possible de fluide | Débrancher, aérer, s'éloigner, prévenir. **Ne jamais ouvrir** |

## 8. Le programme, fichier par fichier

| Fichier (`firmware/clim_maquette/`) | À lire pour comprendre… |
|---|---|
| `froid.h` | Les états de la machine. **Commencer par lui** |
| `energie.h` | La batterie et l'estimation de la glace |
| `indicateurs.h` | Part solaire, degrés-heures, bilan du jour |
| `simulation.h` | La maquette imaginaire |
| `materiel.h` | Broches et capteurs |
| `journal.h`, `page.h` | Fichiers et page web |

Avec un ESP32 seul : `MODE_SIMULATION true`, une journée passe en 24 minutes. `n` envoie des nuages, `d` débranche un capteur.

## 9. Limites connues, et suites possibles

- La maquette est petite : le compresseur y tourne presque en continu, plus qu'une vraie clim.
- La glace affichée est une **estimation**. La vraie masse se pèse.
- L'économie en francs de la maquette est minuscule. C'est le **pourcentage** qui compte.
- **Suites :** la pièce réelle ; un matériau qui fond à 5 ou 10 °C, pour un meilleur COP ; des panneaux orientés vers l'ouest, pour l'après-midi.
