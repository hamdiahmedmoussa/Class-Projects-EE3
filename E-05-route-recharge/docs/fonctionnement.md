# E-05 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  A["Alimentation 15 V"] --> U{{"Arrêt d'urgence"}} --> D["8 demi-ponts<br/>100 kHz"] --> L1["Bobine active<br/>de la piste"]
  H["8 capteurs Hall"] -->|"où est le véhicule ?"| E(("ESP32<br/>piste")) -->|"une seule à la fois"| D
  L1 ==>|"champ magnétique, 1 cm d'air"| L2["Bobine<br/>du véhicule"] --> R["Redresseur"] --> C["Chargeur 1 A"] --> S["Supercondensateurs"] --> M["Moteurs"]
  V(("ESP32-C3<br/>véhicule")) -.->|"puissance reçue, par radio"| E
```

## 2. Faire passer de l'énergie à travers l'air

**Simplement.** Un courant qui change sans cesse crée un champ magnétique qui change. Une bobine placée dans ce champ voit apparaître une tension.

**En détail.** Tension reçue = 2π × fréquence × M × courant. M dépend de la distance et du centrage. On le résume par un nombre entre 0 et 1, le **couplage k**.

| | Centré, 5 mm | Centré, 10 mm | Centré, 30 mm | 10 mm, décalé de 20 mm | 10 mm, décalé de 40 mm |
|---|---|---|---|---|---|
| k estimé | 0,66 | 0,46 | 0,15 | 0,28 | 0,05 |

**Pourquoi 100 kHz ?** Plus la fréquence est haute, plus la tension reçue est grande. Mais les fils et les transistors chauffent davantage. 100 kHz est un bon compromis.

**Pourquoi un fil spécial ?** À cette fréquence, le courant fuit le centre du fil. Le fil de **Litz**, fait de dizaines de brins isolés, l'oblige à utiliser tout le cuivre.

## 3. La résonance : annuler ce qui gêne

**Simplement.** Une bobine résiste aux courants rapides. Un condensateur bien choisi fait l'effet inverse, et les deux s'annulent.

```
fréquence = 1 ÷ ( 2π × √(L × C) )        17 µH et 150 nF : ≈ 100 kHz
```

**Le meilleur rendement possible** ne dépend que du couplage et de la qualité Q des bobines : 92 % pour k = 0,46, mais 46 % pour k = 0,05 (avec Q = 50). Le reste du circuit fait descendre à 50-65 % en
pratique.

## 4. Pourquoi un circuit « LCC » sur la route

**Simplement.** Que se passe-t-il quand une bobine est allumée et qu'aucun véhicule n'est là ? Avec le montage le plus simple, le courant s'envole et brûle tout. Avec le nôtre, il ne bouge pas.

**En détail.**

| Montage | Courant avec véhicule | Courant sans véhicule |
|---|---|---|
| Série-série, à 12 V | ≈ 1 à 10 A | ≈ **25 A** (calcul) : dangereux |
| **LCC (retenu)** | ≈ 1,9 A | ≈ **1,9 A** |

Le prix à payer : une bobine et un condensateur de plus par segment, soit 8 fois.

## 5. Allumer la bonne bobine

```mermaid
flowchart TD
  A["Un capteur voit l'aimant"] --> B{"Encore là ? Bon ordre ?<br/>Vitesse possible ?"}
  B -- non --> C["Suspect : ignoré"]
  B -- oui --> D["Éteindre l'ancienne,<br/>puis allumer la nouvelle"] --> E{"Puissance reçue ?"}
  E -- oui --> F["Continuer"]
  E -- "non, 0,45 s" --> G["Éteindre"]
```

**L'aimant est 4 cm en avant** de la bobine du véhicule, soit la moitié de l'espace entre deux bobines. Le changement se fait ainsi juste au milieu.

**Arrêts verrouillés :** bouton, courant de plus de 2,8 A, plus de 60 °C, capteur de courant muet. Il faut taper `r` pour repartir.

## 6. Dans le véhicule

- Quatre diodes rapides transforment l'alternatif en continu.
- Un module limite le courant à 1 A et la tension à 5,2 V.
- Deux supercondensateurs de 25 F gardent ≈ 144 J utiles : environ 76 secondes de route.
- Le véhicule envoie par radio ce qu'il reçoit. La piste réunit tout dans un seul fichier.

## 7. Le bilan d'un passage

```
rendement du passage = énergie reçue ÷ énergie prise au bus 15 V
bilan du véhicule    = énergie reçue − énergie dépensée
```

**Exemple, à 0,3 m/s sur 1,2 m :** dépensé 7,6 J, reçu 3,9 à 5,8 J. Il manque 2 à 4 J. Il faudrait des bobines sur **70 % de la route** dans le cas favorable ; dans le cas prudent, même 100 % ne suffiraient pas
sans améliorer le couplage.

**Ralentir aide-t-il ?** On reste plus longtemps au-dessus des bobines, donc on reçoit plus. Mais l'électronique du véhicule consomme aussi plus longtemps. L'essai T9 cherche la meilleure vitesse.

## 8. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Presque rien de reçu | Mauvaise fréquence, bobines écartées | Balayage à 6 V (T2), mesurer l'écart à la cale |
| Une bobine de la piste chauffe | Objet en métal, condensateur faux | Couper, chercher l'objet, mesurer le condensateur |
| Deux transistors brûlés | Ils ont conduit ensemble | Vérifier le pilote, toujours commencer à 6 V |
| La piste s'éteint en route | Aimant trop haut, vitesse trop faible | Régler sa hauteur à 5 mm environ |
| Étincelle au branchement | Supercondensateurs chargés | Les décharger dans une résistance, jamais avec un fil |
| Capteurs « suspects » nombreux | Parasites | Câbles courts, condensateur près de chaque capteur |

## 9. Le programme, fichier par fichier

| Fichier | À lire pour comprendre… |
|---|---|
| `firmware/piste/route.h` | Le choix de la bobine et les sécurités. **Commencer par lui** |
| `firmware/piste/simulation.h` | Le véhicule imaginaire |
| `firmware/vehicule/course.h` | La conduite |
| `paquet_route.h` | Le message radio, identique dans les deux dossiers |

Sans matériel : `MODE_SIMULATION true`, puis `v 0.3` fait passer un véhicule imaginaire et affiche le bilan.

## 10. Limites connues, et suites possibles

- Un seul sens de marche : l'aimant est devant.
- Le modèle de couplage est un peu optimiste, de 10 à 20 %.
- Une vraie route a 15 à 25 cm d'écart, des kilowatts et de grandes bobines : les chiffres ne se transposent pas directement, la méthode si.
- **Suites :** deux bobines allumées ensemble ; bobines rectangulaires ; feuille de ferrite sous la piste.
