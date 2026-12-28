# U-03 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart LR
  A(["Poste A<br/>12 V"]) ---|"K1"| Q1["Q1<br/>hôpital"] ---|"K2"| Q2["Q2<br/>résidentiel"] -.-|"K3 ouvert"| Q3["Q3<br/>port"] ---|"K4"| Q4["Q4<br/>centre-ville"] ---|"K5"| B(["Poste B<br/>12 V"])
```

La boucle est **ouverte** au milieu, en K3 : le poste A alimente Q1 et Q2, le poste B alimente Q3 et Q4. Fermer K3 permet de secourir un côté par l'autre.

| Organe | Rôle | Ce qu'il n'a pas le droit de faire |
|---|---|---|
| K1, K5 : disjoncteurs | S'ouvrent seuls sur un courant trop fort | Se refermer sur un défaut non isolé |
| K2, K4 : interrupteurs | Isolent un tronçon | S'ouvrir sous un courant de défaut |
| K3 : point d'ouverture | Relie les deux côtés | Se fermer si les deux côtés sont sous tension |

## 2. Protéger : la partie qui ne dépend de rien

**Simplement.** Chaque automate surveille son courant tout seul. Même sans réseau, sans PC, sans Wi-Fi, il coupe.

**En détail.** La protection tourne 1 000 fois par seconde. Trois mesures de suite au-dessus de **1,2 A** ouvrent le relais, en 10 ms environ. Pourquoi 1,2 A ?
- le plus grand courant normal est de 0,8 A : il faut rester nettement au-dessus ;
- le plus petit courant de défaut est de 2,2 A : il faut rester nettement au-dessous.

**Le réenclenchement.** Une demi-seconde plus tard, le disjoncteur se referme **une** fois. Si le défaut a disparu, tout est réglé. Sinon il s'ouvre et se verrouille.

## 3. Localiser : qui a vu passer le courant ?

**Simplement.** Imaginez des témoins le long d'une rue. Le voleur a été vu par le premier, pas par le second : il s'est arrêté entre les deux.

**La règle :** *le défaut est entre le dernier organe qui a vu le courant de défaut et le premier qui ne l'a pas vu.*

| K1 a vu | K2 a vu | K4 a vu | K5 a vu | Défaut | Manœuvres |
|---|---|---|---|---|---|
| oui | non | | | Q1 | Ouvrir K2, fermer K3 |
| oui | oui | | | Q2 | Ouvrir K2, refermer K1 |
| | | oui | oui | Q3 | Ouvrir K4, refermer K5 |
| | | non | oui | Q4 | Ouvrir K4, fermer K3 |

Toute autre combinaison est contradictoire. Dans ce cas, le contrôleur **ne devine pas** : il s'arrête et prévient.

## 4. Rétablir : une manœuvre à la fois

```mermaid
sequenceDiagram
  participant K as Automates
  participant G as Pare-feu
  participant C as Contrôleur (PC)
  Note over K: défaut en Q1 : K1 s'ouvre, réessaie, se verrouille
  C->>G: lire l'état (5 fois par seconde)
  G->>K: autorisé
  K-->>C: K1 verrouillé, K2 n'a rien vu
  C->>G: ouvrir K2
  G->>K: autorisé
  K-->>C: K2 ouvert, vérifié
  C->>G: fermer K3
  G->>K: autorisé
  K-->>C: Q2 alimenté, aucun déclenchement
```

Chaque manœuvre est **vérifiée** avant la suivante. Si l'une échoue, tout s'arrête et une personne est prévenue. Le retour à la situation normale, après
réparation du câble, est toujours demandé par une personne.

**Où passe le temps ?** Environ 1,1 s : 0,5 s d'attente avant le réenclenchement, puis les échanges. En simulation : 0,8 à 1,0 s en moyenne, 1,4 s au plus.

## 5. Se défendre : un gardien qui comprend les ordres

**Simplement.** Un pare-feu ordinaire regarde *qui* parle. Le nôtre regarde aussi *ce qui est dit*.

**En détail.** Un message Modbus dit : quel automate, quelle action, quelle adresse, quelle valeur. Le pare-feu applique des droits différents :

| Source | Lire | Manœuvrer | Changer un réglage |
|---|---|---|---|
| Supervision | oui | un organe à la fois, une ouverture par minute au plus dans toute la ville | oui, dans des limites sûres (1,0 à 1,5 A) |
| Contrôleur de rétablissement | oui | les manœuvres de réparation | non |
| Tout le reste | oui | **non** | **non** |

**Une seconde barrière dans l'automate.** Même si un ordre passe, l'automate refuse de fermer K3 entre deux postes sous tension, ou de refermer sur un défaut. Et
**aucune commande informatique ne peut créer un défaut** : seul un interrupteur physique le fait.

| Attaque essayée | Pourquoi elle échoue |
|---|---|
| Ouvrir tous les disjoncteurs d'un coup | Écriture multiple interdite |
| Régler la protection à 100 A | Valeur hors limites |
| Envoyer un ordre depuis un autre PC | Source sans droit d'écriture |
| Se faire passer pour la supervision | Un seul organe peut être ouvert par minute : dégât limité, et noté |

## 6. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| K1 s'ouvre sans défaut | Seuil trop bas, bandes LED trop puissantes | Mesurer les courants (T3), refaire le calcul du seuil |
| Le contrôleur dit « indicateurs contradictoires » | Un capteur débranché, ou deux défauts à la fois | Vérifier les INA219, réarmer, recommencer |
| Un quartier sain reste éteint | Deux défauts, ou un organe qui n'obéit pas | Lire le message de la page : il le dit |
| Un automate ne répond pas | Wi-Fi, mot de passe, alimentation | La protection locale marche toujours ; vérifier le point d'accès |
| Ordre normal bloqué | Règle trop stricte | Lire le journal du pare-feu : il donne la raison |
| Résistance qui fume | Défaut laissé plus de 10 s | Arrêt d'urgence, laisser refroidir 5 minutes |

## 7. Le programme, fichier par fichier

| Fichier | À lire pour comprendre… |
|---|---|
| `logiciel/ville/flisr.py` | Localiser et réparer. **Commencer par lui** : aucune ligne de réseau, seulement la logique |
| `logiciel/ville/reseau.py` | La ville simulée |
| `logiciel/ville/controleur.py` | L'exécution pas à pas |
| `logiciel/ville/regles_ville.py` | Les droits de chacun |
| `logiciel/ville/ville.py` | Le lancement et les essais automatiques |
| `firmware/automate-poste/` | Le programme des trois automates |
| `logiciel/labo-ot/` | Le laboratoire Modbus de base, pour apprendre |

**Essayer tout de suite, avec un simple PC :**

```bash
cd logiciel/ville
python ville.py          # page http://127.0.0.1:8081 ; touches 1 à 4 : défaut dans un quartier, r : réparé, n : réseau normal
```

## 8. Limites connues, et suites possibles

- Deux défauts en même temps peuvent laisser un quartier sain sans courant. Le programme le dit, mais ne fait pas mieux.
- Le contrôleur est un point unique : s'il s'arrête, la protection reste, mais plus la réparation automatique.
- Modbus n'a pas de mot de passe. Le pare-feu limite les dégâts, il ne remplace pas un réseau isolé.
- Une maquette en courant continu ne montre ni le triphasé ni les transformateurs.
- **Suites :** pare-feu sur un Raspberry Pi à deux interfaces ; second point d'ouverture ; logique répartie dans les automates, sans PC.
