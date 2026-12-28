# U-08 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart LR
  V["Véhicule<br/>choc + GPS"] ==>|"LoRa<br/>≤ 2,5 km"| B1["Borne 1<br/>solaire"] ==>|"LoRa<br/>≈ 5 km"| B2["Borne 2<br/>solaire"] ==>|"LoRa<br/>≈ 5 km"| P["Passerelle"] ==>|"SMS"| T["Téléphone"]
  P -.->|"accusé : alerte reçue"| V
```

Quatre appareils, **un seul programme** : le rôle se choisit dans `config.h`.

## 2. Reconnaître un accident

**Simplement.** On ne regarde pas *à quel point ça secoue*, mais *quelle vitesse a été perdue, et dans quelle direction*.

**En détail.** L'accéléromètre donne 800 mesures par seconde. En additionnant les accélérations **horizontales** pendant 150 ms, on obtient la vitesse perdue, ΔV.

| Événement | Pic horizontal | Vitesse perdue | Décision |
|---|---|---|---|
| Nid-de-poule | ≈ 2 g, très bref | ≈ 0,4 m/s | Ignoré |
| Freinage d'urgence | ≈ 1 g | ≈ 1,5 m/s | Ignoré |
| **Seuil** | **4 g** | **2,5 m/s** | |
| Choc à 30 km/h | 20 à 30 g | ≈ 8 m/s | **Accident** |

**Les deux conditions ensemble.** Un pneu ne peut pas freiner à plus de 1 g environ. Plus de 4 g à l'horizontale veut dire que l'on a **heurté** quelque chose.

**Où est l'horizontale ?** Garé à plat, le boîtier apprend la direction de la gravité (commande `z`). Il la corrige ensuite lentement, mais jamais au-delà de 15° : sinon un
véhicule couché finirait par lui sembler normal.

**Le retournement** est détecté à part : plus de 60° d'inclinaison pendant 3 secondes.

## 3. Le compte à rebours

```mermaid
stateDiagram-v2
  state "Surveillance" as S
  state "Analyse, 150 ms" as A
  state "Compte à rebours, 15 s" as C
  state "Alerte envoyée" as E
  state "Reçue : LED verte" as R
  [*] --> S
  S --> A : secousse forte
  A --> S : pas un accident
  A --> C : choc confirmé
  C --> S : bouton annuler, ou le véhicule roule encore
  C --> E : véhicule arrêté, retourné ou choc très fort
  E --> E : répète toutes les 60 s
  E --> R : accusé reçu
  E --> S : annulation, un message « annulé » part
```

Quinze secondes, c'est un compromis : assez pour annuler, assez court pour ne pas perdre de temps.

## 4. Transmettre sans téléphone

**Simplement.** LoRa parle lentement pour être entendue de loin, comme quelqu'un qui articule en criant d'une colline à l'autre.

**En détail.** Un message fait 32 octets et dure 0,45 seconde. Le récepteur l'entend jusqu'à −132 dBm, un signal bien plus faible que le bruit ambiant.

**Ce qui limite la portée, c'est la hauteur des antennes.** Près du sol, l'onde qui rebondit sur la route vient contrarier l'onde directe. D'où des mâts de 3 m. Le calcul donne
8 km ; on prévoit 5 km, par prudence.

**La règle du 1 %.** Sur ces fréquences libres, un appareil ne doit émettre que 1 % du temps, soit 36 secondes par heure. Le programme la respecte seul et garde la moitié
de ce temps pour les alertes. **À confirmer auprès du régulateur de Djibouti.**

## 5. Relayer sans se marcher dessus

| Problème | Solution |
|---|---|
| Le message tourne en rond | Chaque borne a un **rang**. Elle ne répète que ce qui vient de plus loin que la passerelle |
| Le même message passe deux fois | Elle garde la liste des derniers messages vus |
| Deux bornes parlent en même temps | Elle attend un petit délai au hasard |
| Un message se perd | Elle écoute si la suivante l'a répété. Sinon elle recommence, 3 fois au plus |
| Plusieurs SMS pour un accident | Un **numéro d'accident**, le même pour toutes les répétitions |

**La signature.** Quatre octets calculés avec une clé secrète. Changer un seul octet du message rend la signature fausse. Un ancien message renvoyé par un pirate est refusé, car
son numéro est déjà passé.

## 6. L'énergie

| Appareil | Source | Autonomie |
|---|---|---|
| Boîtier du véhicule | 12 ou 24 V du véhicule | Supercondensateur : ≈ 3,7 min si le câble est arraché |
| Borne | Panneau de 3 W, batterie LiFePO4 | ≈ 7,7 jours sans soleil, pour 2 Wh par jour |
| Passerelle | Secteur ou solaire | Voir [calculs](calculs.md) |

**Pourquoi un supercondensateur ?** Il ne craint ni la chaleur ni les chocs, et il ne prend pas feu dans un accident, contrairement à certaines batteries.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Alertes sur les pistes | Verticale mal apprise, boîtier mal fixé | Refaire `z` à plat, serrer la fixation |
| Aucun choc détecté | Mode observation, ou capteur monté dans le mauvais sens | Lire `i`, vérifier les deux capteurs |
| Portée ridicule | **Antenne absente**, mal vissée ou trop basse | Ne jamais émettre sans antenne : la radio peut être détruite |
| Messages refusés | Clé différente sur une carte | Remettre la même clé partout |
| Borne muette après quelques jours | Panneau sale, batterie trop chaude | Nettoyer, vérifier le pare-soleil |
| Pas de SMS | `SMS_REELS false`, crédit, réseau | Lire le Moniteur série de la passerelle |

## 8. Le programme, fichier par fichier

| Fichier (`firmware/sentinelle/`) | À lire pour comprendre… |
|---|---|
| `detection.h` | Reconnaître un choc. **Commencer par lui** |
| `protocole.h` | Le message et le relais |
| `signature.h` | La signature |
| `vehicule.h`, `borne.h`, `passerelle.h`, `ping.h` | Chaque rôle |
| `config.exemple.h` | Les réglages. `config.h`, avec la clé et les numéros, n'est **jamais** publié |

**Réglages prudents par défaut :** le véhicule observe sans jamais émettre, et la passerelle écrit les SMS sans les envoyer.

## 9. Limites connues, et suites possibles

- La portée réelle est inconnue avant l'essai T3. Une colline entre deux bornes coupe la liaison.
- « Zéro fausse alerte sur 300 km » prouve seulement qu'il y en a moins d'une tous les 100 km. Il faudra rouler davantage avant un vrai usage.
- Une clé commune à toutes les cartes convient à un prototype, pas à un vrai déploiement.
- **Ce prototype ne remplace pas les secours** et ne doit pas être présenté comme tel.
- **Suites :** véhicules qui relaient pour les autres ; carte des zones sans réseau ; accord avec les services de secours.
