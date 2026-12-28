# E-02 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [gant](gant.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart LR
  P["Potentiomètres"] --> E(("ESP32"))
  G["Gant<br/>5 capteurs"] -.->|"radio"| E
  C["Webcam + page web"] -->|"USB"| E
  E -->|"I²C"| D["PCA9685<br/>16 sorties"] --> S["5 servos<br/>dans l'avant-bras"] ==>|"fils"| M["5 doigts"]
  A["Alimentation 6 V"] --> U{{"Arrêt d'urgence"}} --> D
```

**Deux alimentations séparées :** l'USB pour l'ESP32, un bloc de 6 V pour les servos, avec les masses reliées. Un servo qui démarre fait chuter la tension ; l'ESP32 redémarrerait.

## 2. Le doigt : un fil, trois articulations

**Simplement.** Le fil passe dans un canal et s'accroche au bout du doigt. On tire : tout se plie. On relâche : un élastique, ou un second fil, le redresse.

**En détail.** Comme un seul fil commande trois articulations, c'est l'objet qui décide de l'angle de chacune. La première phalange touche et s'arrête, les deux autres continuent. On parle de main
**sous-actionnée** : moins de moteurs que d'articulations, et une prise qui s'adapte.

**Où part la force ?**

| Étape | Force |
|---|---|
| Servo en usage continu, 6 kg·cm sur une poulie de 1,5 cm | ≈ 40 N dans le fil |
| Après les frottements et le bras de levier des articulations | ≈ 2 à 3 N au bout du doigt |

D'où l'importance des canaux lisses, du fil tressé et des axes bien droits.

**Élastique ou second fil ?** L'élastique est simple, mais le servo le tire en permanence, chauffe, et perd de la force. Avec deux fils enroulés en sens inverse, il est au repos quand la main est
ouverte. C'est la solution conseillée.

## 3. Commander un servo

**Simplement.** On envoie 50 fois par seconde une impulsion. Sa durée dit l'angle : 0,5 ms pour 0°, 2,5 ms pour 180°.

**En détail.** La carte PCA9685 fabrique ces impulsions pour 16 servos à la fois. L'ESP32 lui donne seulement les valeurs.

| Sortie | 0 à 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|
| Moteur | Pouce à auriculaire | Poignet | Coude | Épaule | Base |

Cette table est **la même dans tous les programmes**. La changer dans un seul ferait bouger le mauvais doigt.

**La calibration.** Le programme parle en pourcentage : 0 % ouvert, 100 % fermé. Pour chaque doigt, on règle les deux angles au clavier, et la carte s'en souvient.

**Sans à-coups.** Chaque doigt avance d'un petit pas toutes les 20 ms. Rien ne saute d'une position à l'autre.

## 4. Commander par la caméra

```mermaid
flowchart TD
  A["Image de la webcam"] --> B["MediaPipe : 21 points de la main"] --> C["9 angles"] --> D["Filtre : tremblements<br/>et erreurs d'une image"] --> E["Vitesse limitée<br/>à 300° par seconde"] --> F["Ligne envoyée par USB"]
  F --> G{"L'ESP32 vérifie :<br/>9 nombres, tous dans<br/>les limites ?"}
  G -- oui --> H["Les moteurs bougent"]
  G -- non --> I["Toute la ligne est refusée"]
```

**Plier un doigt, vu par la caméra :** on additionne les angles entre ses phalanges. Environ 25° quand il est tendu, 190° dans un poing.

**Le filtre intelligent.** Un filtre ordinaire oblige à choisir entre trembler et être en retard. Le nôtre (« One Euro ») lisse beaucoup quand la main est immobile, et presque pas quand elle va vite.

**Les limites sont écrites deux fois**, dans la page et dans l'ESP32. Un test vérifie qu'elles sont identiques.

## 5. Le gant

Une bande souple sur chaque doigt change de résistance quand on la plie. Un second ESP32 la mesure et envoie 50 messages par seconde, sans fil et sans box. Détail : [gant.md](gant.md).

**Si le message se perd plus de 0,3 seconde, la main garde sa position.** Elle ne lâche pas ce qu'elle tient.

## 6. Ce qui se passe en cas de problème

| Situation | Réaction |
|---|---|
| Bouton rouge | Coupe l'alimentation des servos, par le câblage |
| Touche `x` | Les servos se relâchent |
| Gant perdu | La main garde sa position |
| Main sortie de l'image, page fermée | Le bras se fige |
| Angle hors limites | Ordre refusé, rien ne bouge |

## 7. Pannes fréquentes

| Signe | Cause probable | Que faire |
|---|---|---|
| L'ESP32 redémarre quand un doigt bouge | Servos alimentés par l'USB | Bloc 6 V séparé, masses reliées |
| Un servo ronfle ou chauffe | Il force en butée | `x`, puis refaire la calibration |
| Le mauvais doigt bouge | Servo branché sur la mauvaise sortie | Suivre la table du § 3 |
| Le doigt se plie mais ne revient pas | Fil qui frotte, élastique fatigué | Poncer le canal, changer l'élastique |
| Le fil casse | Limite trop grande, bord coupant | Limer, réduire l'angle « fermé » |
| La page ne trouve pas le robot | Moniteur série resté ouvert | Le fermer : un seul programme par port USB |

**À l'arrivée du matériel :** toujours essayer les servos **sans rien d'attaché** d'abord (essais E1, E2, C2).

## 8. Les programmes

| Dossier | Rôle |
|---|---|
| `firmware/main_robotique_wokwi/` | La main, à essayer dans un navigateur. **Commencer par lui** |
| `firmware/main_robotique_pca9685/` | La vraie main : boutons, gestes, gant, calibration |
| `firmware/gant_esp_now/` | Le gant |
| `firmware/bras_gestes/` | Les 9 moteurs commandés par la caméra |
| `logiciel/bras-gestes/` | La page web, avec un robot en 3D : elle marche **sans aucun matériel** |

## 9. Limites connues, et suites possibles

- Les doigts ne s'écartent pas, et le pouce ne tourne pas autour de la paume.
- La main ne sent rien : elle ne sait pas si elle serre trop fort. Le projet E-03 ajoute des capteurs de force.
- Pour porter la main, le coude demande ≈ 16 kg·cm et l'épaule ≈ 44 : bien plus que les servos actuels.
- **Suites :** poignet, coude, épaule ; un seul programme à trois modes ; des capteurs au bout des doigts.
