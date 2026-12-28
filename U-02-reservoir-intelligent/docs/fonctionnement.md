# U-02 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  P["Panneau 100 W"] --> I["INA226<br/>tension, courant"] --> R{{"Relais"}} --> M["Pompe immergée<br/>dans la cuve basse"]
  M ==>|"eau, débitmètre 1"| H["Réservoir haut<br/>200 L"] ==>|"débitmètre 2"| B["Robinet"]
  B -.->|"boucle fermée pendant les essais"| M
  F["Flotteurs<br/>haut et bas"] -->|"coupure câblée"| R
  E(("ESP32")) -->|"commande"| R
  H -.->|"niveau, débits"| E
  E --> W["Page web,<br/>écran, alarme"]
```

Deux idées à retenir : **deux circuits séparés** (la pompe d'un côté, l'électronique de l'autre, chacun avec son panneau), et **deux niveaux de sécurité** (le
programme, puis les flotteurs câblés).

## 2. Pomper avec le soleil, sans batterie

**Simplement.** Plus il y a de soleil, plus la pompe tourne vite. Quand le soleil baisse, elle s'arrête. L'eau déjà montée reste disponible.

**En détail.** Monter 1 m³ d'eau d'un mètre demande 2,7 Wh. À 5 m, cela fait 13,6 Wh d'énergie utile. Une petite pompe n'en transforme qu'un quart
environ : il faut donc 55 Wh d'électricité par mètre cube, soit **18 000 litres par kWh**.

**Le piège de la tension.** Un panneau « 12 V » donne 22 V quand rien n'est branché. Une pompe limitée à 14 V serait détruite. La pompe choisie accepte 12 à 24 V.

**Savoir si le soleil suffit.** Pompe arrêtée, le boîtier lit la tension du panneau et tente un démarrage. Si la tension s'écroule, c'est que le soleil manque :
il attend 10 minutes, **sans considérer cela comme une panne**.

## 3. Mesurer le niveau

**Simplement.** Le capteur envoie un son très aigu vers l'eau et mesure le temps de l'écho, comme une chauve-souris.

**En détail.** Distance = vitesse du son × temps ÷ 2. Mais le son va plus vite dans l'air chaud : entre 20 et 40 °C, l'erreur atteint 3,5 cm sur un mètre. Une
sonde de température corrige. Le boîtier fait 7 mesures et garde la **médiane** : une vague ou un écho parasite ne compte pas.

Un centimètre d'eau représente 2,6 litres dans ce réservoir.

## 4. Commander la pompe

```mermaid
stateDiagram-v2
  state "Pas assez de soleil" as Nuit
  state "Essai de démarrage" as Essai
  state "Pause de 10 min" as Pause
  state "Défaut" as Defaut
  [*] --> Pause : allumage
  Nuit --> Essai : tension du panneau suffisante
  Essai --> Pompage : puissance et débit corrects
  Essai --> Pause : échec ou soleil trop faible
  Pompage --> Pause : 90 %, débit nul ou soleil trop faible
  Pause --> Nuit : 10 min passées
  Essai --> Defaut : 3 échecs de suite
  Pompage --> Defaut : cuve basse vide
  Defaut --> Pause : une personne acquitte
```

| Danger | Protection par le programme | Protection par le câblage |
|---|---|---|
| Débordement | Arrêt à 90 %, reprise sous 80 % | Flotteur haut |
| Marche à vide, cuve vide | Lit le flotteur bas | Flotteur bas : coupure en moins de 2 s |
| Marche à vide, tuyau bouché ou désamorcé | Débit nul pendant 10 s | — |
| Programme bloqué | Redémarrage après 15 s | Relais ouvert au redémarrage |

**Pourquoi 10 minutes de pause ?** Pour ne pas démarrer et arrêter la pompe sans cesse quand un nuage passe, ou quand le niveau hésite autour de 90 %.

## 5. Trouver une fuite : le bilan d'eau

**Simplement.** On compte ce qui entre et ce qui sort. Si le réservoir contient moins que prévu, l'eau est partie ailleurs.

```
eau perdue = litres pompés − litres distribués − variation du réservoir
```

**Exemple, une nuit :** pompé 0 L, distribué 0 L, et le réservoir passe de 150 à 144 L. Eau perdue : 6 L.

**Éviter les fausses alertes.** Le capteur de niveau a un bruit d'environ 1,3 L et le débitmètre 5 % d'erreur. Le programme n'alerte donc qu'au-delà de **4 litres,
plus 5 % de l'eau distribuée**, et si cela dure 3 minutes. Une fuite de 5 L/h se voit en 48 minutes, une fuite de 1 L/h en 4 heures environ.

**Limite :** une fuite **après** le second débitmètre (un robinet mal fermé) est comptée comme de l'eau distribuée. La nuit, un débit continu à la sortie en est le signe.

## 6. Montrer : téléphone, écran, fichiers

- Le boîtier crée son propre Wi-Fi, « Reservoir ». Page : `http://192.168.4.1`, avec mot de passe.
- `/bilans` donne un fichier pour Excel : litres, kWh, litres par kWh, heures à vide évitées, un jour par ligne. Il n'est jamais effacé.
- `/journal` donne les mesures minute par minute des 10 derniers jours.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Défaut « 3 échecs de suite » | Pompe désamorcée, tuyau plié, connecteur | Vérifier l'eau, le tuyau, puis acquitter |
| La pompe ne part jamais | Un flotteur ouvert, ou panneau à l'ombre | Lire l'état des flotteurs sur la page |
| Niveau qui saute | Condensation sur le capteur, tuyau dans son faisceau | Essuyer, déplacer le capteur |
| Alerte de fuite sans fuite | Débitmètre mal étalonné | Refaire l'essai E2 |
| Date fausse dans les fichiers | Pile de l'horloge | Page → mettre l'horloge à l'heure du téléphone |
| Coupure de courant du boîtier | Batterie vide | La pompe attend 10 minutes, puis repart seule |

## 8. Le programme, fichier par fichier

| Fichier (`firmware/reservoir/`) | À lire pour comprendre… |
|---|---|
| `pompe.h` | Les états de la pompe. **Commencer par lui** |
| `fuite.h` | Le bilan d'eau |
| `niveau.h` | De l'écho aux litres |
| `simulation.h` | Le réservoir imaginaire |
| `materiel.h` | Les broches et les capteurs |
| `journal.h`, `page.h` | Les fichiers et la page web |
| `reservoir.ino` | L'ordre des tâches |

On peut tout essayer avec un ESP32 seul : `MODE_SIMULATION true`, puis `f` pour une fuite, `v` pour une cuve vide, `n` pour des nuages.

## 9. Limites connues, et suites possibles

- Les débitmètres à turbine comptent mal sous 1 L/min environ : un très petit débit peut passer inaperçu.
- La page n'est visible que près du boîtier (portée du Wi-Fi).
- **Suites :** capteur de pression au fond du réservoir (pas gêné par la condensation) ; démarrage progressif de la pompe ; vanne motorisée qui coupe l'eau en
  cas de rupture ; second panneau pour un vrai réservoir de maison de 1 000 L.
