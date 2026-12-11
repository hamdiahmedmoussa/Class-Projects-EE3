# Fiches d'essais

Remplir une fiche par essai : date, montage, mesures, ce qui a marché, ce qui n'a pas marché.
Ajouter une photo ou une vidéo dans `docs/photos/` quand c'est possible.

## E0 : simulation Wokwi

- **Statut :** fait.
- **Résultat :** les gestes (ouverte, poing, pointer, paix, rock), le mode manuel par potentiomètres et le
  réglage de la vitesse fonctionnent avec la version `main_robotique_wokwi`.

## E1 : un servo seul, sans fil

- **But :** vérifier la course réelle (500-2500 µs ↔ 0-180°) et l'arrêt `x`.
- **Montage :** 1 servo sur le canal 0 du PCA9685, alimentation 6 V, rien d'attaché au servo.
- **Méthode :** `c`, `0`, puis `a`/`r` jusqu'aux extrémités ; noter les angles où le servo arrête de tourner ; tester `x`.
- **Mesures :** angle min réel : ___ ; angle max réel : ___ ; arrêt `x` immédiat : oui / non
- **Conclusion :**

## E2 : 5 servos sans fil, courant

- **But :** vérifier que l'alimentation tient et que l'ESP32 ne redémarre pas.
- **Méthode :** multimètre en série sur le + ; gestes `f` / `o` en boucle, vitesse maximale (`+`).
- **Mesures :** courant au repos : ___ A ; courant en mouvement : ___ A ; tension mini aux bornes : ___ V
- **Conclusion :**

## E3 : fluidité

- **Méthode :** gestes à plusieurs vitesses ; mode manuel, potentiomètres immobiles pendant 30 s.
- **Observations :** saccades : oui / non ; tremblement au repos : oui / non
- **Réglages retenus :** `LISSAGE` = ___ ; `ZONE_MORTE` = ___
- **Conclusion :**

## E4 : calibration, fil attaché

| Doigt | Angle ouvert | Angle fermé | Servo silencieux aux deux positions |
|---|---|---|---|
| Pouce | | | |
| Index | | | |
| Majeur | | | |
| Annulaire | | | |
| Auriculaire | | | |

## E5 : charge

- **Méthode :** bouteille remplie d'eau petit à petit (peser avec une balance) jusqu'à ce que la main lâche.

| Prise | Charge maximale mesurée | Estimation (calculs.md) |
|---|---|---|
| Enveloppante | | 300 à 500 g |
| Pince pouce-index | | 100 à 200 g |
| Suspendue | | ~1 kg |

## E6 : endurance

- **Méthode :** 100 cycles ouvert / fermé ; toucher les servos à la fin ; vérifier les nœuds des fils.
- **Observations :**
- **Conclusion :**

---

# Essais du gant (G1 à G6)

But et résultats attendus : [`gant.md`](gant.md), section 8.

## G1 : capteurs à l'ohmmètre

| Doigt | Capteur | R tendu (kΩ) | R plié à 90° (kΩ) | Estimation |
|---|---|---|---|---|
| Pouce | 2,2" | | | ≈ 25 → 70 |
| Index | 4,5" | | | ≈ 10 → 20 |
| Majeur | 4,5" | | | ≈ 10 → 20 |
| Annulaire | 4,5" | | | ≈ 10 → 20 |
| Auriculaire | 4,5" | | | ≈ 10 → 20 |

## G2 : gant seul après calibration

- **Méthode :** calibrer (BOOT), puis `s` ; main ouverte, poing, chaque doigt seul.
- **Valeurs `i` (ouvert / fermé) :** ___
- **Observations :** 0 % main ouverte : oui / non ; ≈ 100 % au poing : oui / non ; un doigt fait bouger les autres : oui / non
- **Conclusion :**

## G3 : liaison ESP-NOW

| Distance | Durée | Paquets reçus | Paquets perdus | % perdus |
|---|---|---|---|---|
| 1 m | 5 min | | | |
| 5 m | 5 min | | | |
| 10 m | 5 min | | | |

## G4 : gant + main, servos sans fil

- **Observations :** chaque servo suit le bon doigt : oui / non ; bon sens : oui / non
- **Conclusion :**

## G5 : gant + main complète

- **Réglages retenus :** vitesse de la main = ___ ; `LISSAGE` du gant = ___
- **Observations :** délai ressenti ; tremblements ; prise d'un objet
- **Conclusion :**

## G6 : perte du gant

- **Méthode :** débrancher la batterie du gant pendant que la main est à moitié fermée.
- **Observations :** la main garde sa position : oui / non ; message « Gant perdu » : oui / non ; reprise au rebranchement : oui / non
