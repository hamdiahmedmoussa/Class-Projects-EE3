# U-09 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart LR
  P["4 panneaux<br/>20 W"] --> I["4 INA219<br/>tension, courant"] --> R["Résistances<br/>15 Ω"]
  I --- M["4 MOSFET<br/>court-circuit 0,2 s"]
  C["Cellule de référence"] --> E(("ESP32"))
  I -.-> E
  T["Températures,<br/>air, horloge"] -.-> E
  E --> B["Brosse<br/>motorisée"]
  E --> S["Carte SD<br/>1 ligne par minute"]
  E --> W["Page web"]
  A["Panneau, batterie<br/>du boîtier"] --> E
```

## 2. Séparer la poussière de la chaleur

**Simplement.** Si un panneau produit moins, est-ce la poussière ou la chaleur ? Il faut deux mesures différentes, car les deux n'agissent pas au même endroit.

| | Agit sur… | Se mesure avec… |
|---|---|---|
| Poussière | La **lumière** qui entre, donc le courant | Le courant de court-circuit |
| Chaleur | La **tension** | La température au dos du panneau |

**Le court-circuit, sans danger ?** Oui, pour un panneau : son courant est limité par construction. Un transistor relie ses deux fils pendant 0,2 seconde, une fois par
minute. On lit alors un courant qui ne dépend presque que de la lumière.

**Pourquoi ne pas comparer simplement les watts ?** Avec une résistance fixe, 5 % de lumière en moins font 10 % de watts en moins le matin, et presque rien à midi par forte chaleur. La
poussière serait mal jugée.

## 3. Une comparaison honnête

**Simplement.** Deux panneaux « identiques » ne le sont jamais tout à fait. On les compare d'abord propres, pendant 7 jours, et on note leur écart.

**En détail.**
1. **Intercalibration** (essai E6) : pour chaque panneau, k = son courant ÷ celui de P1, tous propres.
2. **Chaque jour**, de 10 h à 14 h, quand le soleil dépasse 600 W/m² : on garde le rapport des courants, minute par minute.
3. **À 14 h**, on prend la **médiane**. Un nuage ou un oiseau n'y change rien.

```
perte due à la poussière = 1 − (courant de P2 ÷ courant de P1) ÷ k2
```

**Exemple :** k2 = 1,02. Aujourd'hui, le rapport vaut 0,97. Perte : 1 − 0,97 ÷ 1,02 = **4,9 %**.

Il faut au moins 30 minutes claires. Sinon, la journée n'est pas comptée.

## 4. Quand faire passer la brosse ?

```mermaid
flowchart TD
  A["14 h : bilan du jour"] --> C{"Journée claire ?"}
  C -- non --> Z["On ne compte pas ce jour"]
  C -- oui --> P{"P1 a perdu plus<br/>de 3 % ?"}
  P -- non --> R["Compteur remis à zéro"]
  P -- oui --> D{"Deuxième jour<br/>clair de suite ?"}
  D -- non --> Z2["Attendre demain"]
  D -- oui --> S["Au prochain bon soleil,<br/>entre 10 h et 14 h"] --> M1["3 mesures"] --> B["Passage de la brosse"] --> M2["3 mesures"] --> G["Gain du nettoyage"]
```

**Le gain est mesuré sans croire à la météo.** P2 n'est jamais brossé : s'il change de plus de 1 % entre avant et après, c'est que la lumière a bougé, et le résultat est refusé.

**La règle pour les installateurs.** Nettoyer coûte ; laisser sale aussi. Le meilleur intervalle est :

```
T = √( 2 × coût d'un nettoyage ÷ (perte par jour × énergie par jour × prix du kWh) )
```

Pour un toit de 3 kW, 1 000 FDJ par nettoyage et 0,3 % de perte par jour : **32 jours**. C'est une hypothèse que le banc remplacera par une mesure.

## 5. La brosse : un mécanisme surveillé

La brosse quitte sa place, traverse trois panneaux et revient. Une partie du programme ne fait que la surveiller, 100 fois par seconde.

| Situation | Réaction |
|---|---|
| Butée jamais atteinte | Arrêt après 25 s, alarme |
| Le chariot ne part pas | Alarme après 3 s |
| Fil d'une butée coupé | Lu comme « butée atteinte » : le moteur s'arrête |
| Coupure de courant en plein passage | Au retour, elle **attend une personne** |

Un bouton d'arrêt d'urgence coupe le moteur sans passer par le programme.

## 6. Vivre un an sur un toit

- **Énergie :** un panneau de 20 W et une batterie de 77 Wh, pour 17 à 24 Wh par jour. Batterie faible : le Wi-Fi s'éteint, les mesures continuent.
- **Mémoire :** une ligne par minute, environ 79 Mo par an. Le fichier est refermé à chaque ligne : une coupure en fait perdre une au plus.
- **Heure :** une horloge à pile, corrigée par internet s'il y en a.
- **Case vide = capteur muet.** Jamais un faux zéro.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Un panneau à 0 W | Fil, connecteur, résistance grillée | Comparer au multimètre |
| Perte négative (P2 meilleur que P1) | Intercalibration mal faite, ombre sur P1 | Chercher l'ombre, refaire E6 |
| « Pas de mesure » plusieurs jours | Ciel couvert, ou cellule de référence sale | Essuyer la cellule : à faire **chaque semaine** |
| Alarme de la brosse | Sable dans les rails, courroie | Couper l'arrêt d'urgence, nettoyer, puis ranger avec le bouton |
| Gain « non mesuré » | Nuage pendant le passage | Normal, attendre le suivant |
| Tout paraît propre après la pluie | Il a plu ! | Appuyer sur « Nettoyé à la main » |

## 8. Le programme, fichier par fichier

| Fichier (`firmware/suivi-banc/`) | À lire pour comprendre… |
|---|---|
| `analyse.h` | Tous les calculs. **Commencer par lui** |
| `decision.h` | Quand nettoyer |
| `brosse.h` | Les états et les sécurités de la brosse |
| `simulation.h` | Le banc inventé |
| `capteurs.h` | La lecture des capteurs |
| `suivi-banc.ino`, `page.h` | L'ordre des tâches et la page |

`firmware/suivi-solaire/` est la version simple, pour un seul panneau : l'idéal pour débuter.

Avec un ESP32 seul : `MODE_SIMULATION true`, une journée passe en 72 secondes.

## 9. Limites connues, et suites possibles

- Les résultats valent pour **ce** toit. À dix kilomètres, la poussière peut être différente.
- La cellule de référence se salit aussi. Sans essuyage chaque semaine, toute la mesure dérive.
- De petits panneaux de 20 W ne se comportent pas exactement comme des panneaux de 400 W.
- **Suites :** un second banc près de la mer ; une mesure de la courbe complète des panneaux ; un site web avec les données du jour.
