# U-10 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  A["Pince sur le câble<br/>d'arrivée"] -->|"courant"| M["Mesure<br/>10 périodes par seconde"]
  B["Adaptateur 9 V alternatif<br/>sur une prise"] -->|"tension"| M
  M --> P["Puissance réelle,<br/>facteur de puissance"]
  P --> K["Énergie, kWh"] --> F["Prévision<br/>de la facture"]
  P --> S["Détection<br/>des sauts"] --> R["Reconnaissance<br/>des appareils"]
  F --> W["Page web, alertes,<br/>fichiers pour Excel"]
  R --> W
  H["Horloge"] --> F
```

## 2. Mesurer le courant sans toucher au fil

**Simplement.** Un courant alternatif crée autour du fil un champ magnétique qui change sans cesse. La pince le capte et le transforme en petite tension.

**En détail.** La pince est un transformateur : le câble fait un tour, la bobine 2 000. Le courant de sortie est donc 2 000 fois plus petit. Une résistance en fait une tension.

**L'erreur classique :** entourer tout le câble. Le courant de l'aller et celui du retour s'annulent, et l'on lit zéro. Il faut **un seul** conducteur.

**Lire un signal alternatif avec un ESP32.** Il ne connaît que les tensions positives. On décale donc le signal de 1,65 V, on prend 1 000 mesures en 200 ms (10 périodes entières), on
enlève le décalage, puis :

```
courant efficace = √( moyenne des carrés ) × réglage de la pince
```

## 3. Pourquoi mesurer aussi la tension

**Simplement.** Un moteur emprunte du courant et le rend aussitôt. EdD ne facture que ce qui est vraiment utilisé. Avec le courant seul, on surestime la clim **jusqu'à 25 %**.

**En détail.** La puissance réelle est la moyenne du produit tension × courant, instant par instant.

| Grandeur | Formule | Exemple : une clim |
|---|---|---|
| Puissance apparente | U × I | 220 V × 6 A = 1 320 VA |
| Puissance réelle | moyenne de u × i | 1 120 W |
| Facteur de puissance | réelle ÷ apparente | 0,85 |

La tension vient d'un adaptateur du commerce, isolé, à sortie **alternative** 9 V. Un chargeur ordinaire donne du continu et ne convient pas.

## 4. Reconnaître un appareil

**Simplement.** On regarde l'escalier de la puissance. Chaque marche a une hauteur, et chaque appareil a la sienne.

```mermaid
flowchart TD
  A["La puissance change"] --> B{"Stable depuis<br/>3 secondes ?"}
  B -- non --> A
  B -- oui --> C["Hauteur de la marche :<br/>puissance réelle et réactive"]
  C --> D{"Proche d'un appareil<br/>appris, à 15 % ?"}
  D -- oui --> E["Allumé ou éteint :<br/>on compte son énergie"]
  D -- non --> F{"Somme de deux<br/>appareils, à 6 % ?"}
  F -- oui --> E
  F -- non --> G["Rangé dans<br/>« Tout le reste »"]
```

**Le bon sens aide aussi.** Un appareil déjà allumé ne peut pas s'allumer une seconde fois. S'il manque une extinction, le programme s'en aperçoit et corrige après 10 secondes.

**Apprendre un appareil :** écrire son nom sur la page, puis l'allumer et l'éteindre 3 fois, 10 secondes à chaque fois, sans toucher aux autres.

| Bien reconnus | Mal reconnus |
|---|---|
| Chauffe-eau, fer, bouilloire, clim ordinaire, réfrigérateur | Clim **inverter** : sa puissance glisse, sans marche nette |
| | Moins de 60 W : lampes LED, chargeurs |

## 5. Prévoir la facture

**Simplement.** On prend ce qui est déjà consommé, et on suppose que la suite ressemblera à la dernière semaine.

```
énergie prévue = énergie depuis le dernier relevé + moyenne des 7 derniers jours × jours restants
facture prévue = tarif par tranches (énergie prévue) + abonnement + taxes
```

**Exemple :** 20 jours passés, 340 kWh. Moyenne de la semaine : 17 kWh par jour. Il reste 10 jours : 340 + 170 = 510 kWh. À 50 FDJ : **25 500 FDJ**.

**Pourquoi 7 jours ?** Une semaine contient les jours de travail et le repos, et suit la saison. Sur un jour, on serait trompé par une fête ; sur un mois, on ne verrait pas arriver l'été.

**Le tarif se saisit sur la page** : jusqu'à 4 tranches, un abonnement, des taxes. **À recopier d'une vraie facture**, sinon le montant n'est qu'une estimation.

## 6. Les alertes

| Alerte | Quand |
|---|---|
| Puissance trop forte | Pendant 1 minute |
| Appareil oublié | Allumé plus longtemps que prévu |
| Journée anormale | 1,5 fois plus que d'habitude |
| Heure inconnue | Horloge déréglée : les jours seraient faux |

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Toujours 0 A | La pince entoure tout le câble | Un seul conducteur (par l'électricien) |
| Quelques dixièmes d'ampère à vide | Pince mal fermée, bruit | Nettoyer les faces, refaire T3 |
| Facteur de puissance négatif | Pince à l'envers | La retourner |
| Valeur juste pour un fer, fausse pour la clim | Tension non mesurée | `AVEC_TENSION true`, refaire T6 et T7 |
| Appareil non reconnu | Appris pendant qu'un autre changeait | Recommencer l'apprentissage |
| Prévision absurde | Tarif ou date de relevé non saisis | Page Réglages |

**Danger particulier :** une pince à sortie courant (SCT-013-000) ne doit **jamais** rester ouverte autour d'un fil sous tension sans sa résistance : elle produit une surtension. La résistance
se soude avant la pose.

## 8. Le programme, fichier par fichier

| Fichier (`firmware/compteur-energie/`) | À lire pour comprendre… |
|---|---|
| `mesure.h` | Du signal aux watts. **Commencer par lui** |
| `signatures.h` | Les sauts et les appareils |
| `facture.h` | Le tarif, la prévision, les alertes, la maison imaginaire |
| `horloge.h`, `page.h` | L'heure et la page web |
| `securite.h` | Les mots de passe |

Avec un ESP32 seul : `MODE_SIMULATION true`, une maison imaginaire vit à une minute par seconde.

## 9. Limites connues, et suites possibles

- Maison en triphasé : il faudrait trois pinces. Le programme n'en lit qu'une.
- Après une coupure, il ne sait plus quels appareils sont allumés, jusqu'à leur prochain changement.
- Il n'est pas étalonné officiellement : aucune valeur devant EdD.
- **Suites :** version triphasée ; conseils chiffrés (« une heure de clim en moins = 50 FDJ ») ; comparaison anonyme entre foyers volontaires.
