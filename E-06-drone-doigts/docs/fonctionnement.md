# E-06 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart TB
  W["Webcam"] --> M["MediaPipe<br/>21 points"] --> G["Geste"] --> S["Stabilisation"] --> C["Commande"]
  K["Clavier"] --> C
  C --> D3["Drone 3D<br/>à l'écran"]
  C -->|"20 fois par seconde"| P["Passerelle<br/>Python"] -->|"Wi-Fi"| T["Tello"]
  T -.->|"batterie, hauteur"| P -.-> C
```

Tout se passe sur un seul PC. Aucune image ne part sur internet.

## 2. Reconnaître le geste

**Simplement.** Pour savoir si un doigt est tendu, on compare deux distances : du poignet au bout du doigt, et du poignet à son milieu. Si le bout est nettement plus loin, il est tendu.

**En détail.** « Nettement » veut dire 15 % de plus. On compte les doigts tendus, sans le pouce, difficile à juger de face.

| Doigts tendus | Geste | Commande |
|---|---|---|
| 4 | Main ouverte | Décoller, rester |
| 0 | Poing | Atterrir |
| Index seul | Index | Monter |
| Index et majeur | Deux doigts | Descendre |
| Autre | Inconnu | Rester sur place |

**La direction.** L'angle entre le poignet et le majeur donne la vitesse de côté. Rien sous 12°, pour ne pas dériver ; vitesse maximale à 40°.

**L'effet miroir.** La caméra voit votre droite à gauche. Le programme inverse, sinon tout le monde se tromperait.

## 3. Éviter les faux gestes

| Problème | Solution |
|---|---|
| Une image mal comprise | Un geste compte après 0,2 s |
| Le poing doit être rapide, c'est la sécurité | Confirmé en 0,08 s |
| Main sortie de l'image | Atterrissage après 0,8 s |

## 4. Qui a la priorité ?

**Urgence > clavier > main perdue > main.** Le clavier passe avant la caméra : une personne peut toujours reprendre la main.

L'urgence dure tant que le **vrai** drone vole, même si celui de l'écran est déjà posé.

## 5. La passerelle : elle ne fait confiance à personne

```mermaid
stateDiagram-v2
  state "Posé" as P
  state "Décollage" as D
  state "En vol" as V
  state "Atterrissage" as A
  [*] --> P
  P --> D : touche A, puis main ouverte, batterie au-dessus de 30 %
  D --> V : hauteur mesurée
  D --> A : un problème
  V --> A : poing, main perdue, silence de 1 s, batterie sous 20 %
  A --> P : hauteur nulle
  V --> P : Échap deux fois, moteurs coupés
```

| Danger | Parade |
|---|---|
| Message abîmé, trop vieux, hors limites | Rejeté |
| Page fermée | Arrêt sur place à 0,3 s, atterrissage à 1 s |
| Trop vite | 30 % de la vitesse au plus, 60 % si on le demande |
| Trop haut ou trop bas | « Monter » ignoré au-dessus de 1,8 m, « descendre » sous 0,4 m |
| Ordre d'atterrir perdu sur le Wi-Fi | Répété chaque seconde, jusqu'à ce que la **hauteur** dise « posé » |
| Un autre site web ouvert dans le navigateur | Refusé : seule notre page est acceptée |

**Pourquoi se fier à la hauteur ?** Le drone répond « ok », mais ce message peut se perdre. La hauteur, elle, arrive dix fois par seconde.

## 6. Où passe le temps ?

| Étape | Durée estimée |
|---|---|
| Caméra et repérage de la main | 50 à 100 ms |
| Confirmation du geste | 80 à 200 ms |
| Page et passerelle | 50 à 100 ms |
| Wi-Fi et moteurs | 100 à 300 ms |
| **Total visé** | **moins de 800 ms** |

La passerelle écrit un journal de chaque vol : l'heure du geste, de l'envoi, la batterie, la hauteur. Avec une vidéo, on sait quelle étape est lente (essai D4).

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Main mal repérée | Contre-jour, main trop loin | Lumière devant soi, à 50 cm environ |
| Images lentes | PC faible | Fermer les autres programmes, réduire l'image |
| « Passerelle introuvable » | Elle n'est pas lancée | `python passerelle.py` |
| Refus de décoller | Autorisation, batterie, drone muet | Lire le message : il dit pourquoi |
| Le drone dérive | Sol uni, peu de lumière | Le Tello se repère au sol : poser un tapis à motifs |
| Il n'obéit plus | Wi-Fi perdu | Il doit se poser seul (à vérifier, essai D2). Ne pas l'attraper |

## 8. Le programme, fichier par fichier

| Fichier (`logiciel/`) | À lire pour comprendre… |
|---|---|
| `drone-gestes/src/gestes/reconnaitre.ts` | Les gestes. **Commencer par lui** |
| `drone-gestes/src/gestes/stabiliser.ts` | La confirmation |
| `drone-gestes/src/drone/simulateur.ts` | Le drone de l'écran |
| `drone-gestes/src/pilotage.ts` | Les priorités |
| `passerelle_tello/regles.py` | Toutes les sécurités du vrai drone |
| `passerelle_tello/faux_tello.py` | Le faux drone |

**Essayer sans drone :** `python passerelle.py` dans une fenêtre, `npm run dev` dans une autre, puis « Relier la passerelle ».

## 9. Limites connues, et suites possibles

- Aucune détection d'obstacle ni de personne.
- Pas de marche avant ni arrière : la main est vue de face, à plat.
- Le Tello supporte mal le vent, et la chaleur au-delà de 40 °C.
- **Suites :** un geste pour avancer ; un drone avec capteurs de distance ; reconnaître la personne autorisée.
