# Fabrication du projet U-02

Ordre de montage : du banc de table au démonstrateur. Chaque étape se termine par un contrôle (et, quand
il est indiqué, par l'essai correspondant de `essais.md`). Prendre une photo à chaque étape et la ranger
dans `docs/photos/` (nom : `etapeN-description.jpg`).

> **Statut :** rien n'est fabriqué. Règles de sécurité : README, rubrique 13.

## Étape 1 : boîtier électronique (sur table)

1. Souder l'ESP32 sur une plaque à souder avec des **barrettes femelles** (pour pouvoir le remplacer).
2. Souder les ponts diviseurs (10 kΩ / 20 kΩ) pour ECHO, les 2 débitmètres et les nœuds A et B des
   flotteurs ; le pont 100 kΩ / 22 kΩ pour la batterie ; la 4,7 kΩ du DS18B20 ; la 10 kΩ de rappel à la
   masse sur GPIO 23 (relais).
3. Borniers à vis pour **tous** les câbles qui sortent du boîtier (capteurs, flotteurs, pompe, panneaux).
   Étiqueter chaque bornier.
4. Monter dans le boîtier IP65 : plaque ESP32, convertisseur 5 V, INA226 + shunt, module relais,
   porte-fusibles, TVS sur le bornier d'entrée du panneau, sectionneur DC (sur la face ou à côté).
5. Presse-étoupes **sur la face du bas** uniquement ; membrane respirante en bas aussi.
6. Avant de mettre sous tension : continuité et absence de court-circuit au multimètre ; régler le
   convertisseur à **5,0 V** à vide **avant** d'y brancher l'ESP32.
7. Après les essais de fonctionnement : **vernis de protection** sur les cartes (pas sur les connecteurs
   ni sur les capteurs).

Câblage de puissance (≥ 2,5 mm² dans le boîtier, 4 mm² dehors) : panneau + → sectionneur → fusible 15 A
→ IN+ du shunt → IN− → contact NO du relais → borne + de la pompe. Le − du panneau et le − de la pompe
vont sur la barre de **masse commune**, reliée au GND de l'ESP32 par un seul fil.

**Contrôle :** l'ESP32 démarre sur la batterie ; le relais reste **ouvert** au démarrage.

## Étape 2 : pièces imprimées en PETG

| Pièce | Rôle | Remarques |
|---|---|---|
| Bride du capteur ultrasons | Tient la sonde JSN-SR04T verticale, au centre du couvercle | Sonde ≥ 25 cm au-dessus du niveau maximal ; loin des parois et de l'arrivée d'eau (remous) |
| Supports des flotteurs | Fixent les flotteurs à la bonne hauteur | Flotteur haut : ≈ 95 % ; flotteur bas de la cuve : au-dessus de l'aspiration de la pompe |
| Support des débitmètres | Tient les débitmètres à l'horizontale, flèche dans le sens de l'eau | Garder ≈ 10 cm de tuyau droit avant chaque débitmètre |
| Pare-soleil du boîtier | Ombre sur le boîtier, l'air circule entre les deux | Couleur claire |
| Couvercle de la sonde DS18B20 | Place la sonde dans l'air sous le couvercle, près de la sonde ultrasons | Ne touche pas l'eau |

**Réglages d'impression PETG (de départ, à ajuster sur l'imprimante du fablab) :**

| Réglage | Valeur |
|---|---|
| Buse | 230-245 °C |
| Plateau | 70-85 °C (colle ou PEI) |
| Ventilation | 30-50 % |
| Hauteur de couche | 0,2 mm |
| Périmètres | 3-4 |
| Remplissage | 30-40 % (gyroïde) |
| Vitesse | 40-50 mm/s |
| Rétraction | Plus faible que pour le PLA (le PETG file) |

Les fichiers 3D iront dans `plans/` (STL + fichier source). **À compléter** : modèles à dessiner après
réception du capteur et des flotteurs (mesurer les vraies dimensions).

## Étape 3 : banc de table (2 bidons de 30 L)

1. Bidon bas au sol, bidon haut sur une table solide à ≈ 1,5 m.
2. Pompe immergée dans le bidon bas, posée sur une cale (5-10 cm du fond), crépine montée.
3. Tuyau PE vers le haut du bidon haut ; clapet anti-retour juste après la pompe ; débitmètre n°1 sur
   le tuyau.
4. Sonde ultrasons dans la bride sur le bidon haut ; flotteur haut dans le bidon haut ; flotteur bas dans
   le bidon bas.
5. Sortie en bas du bidon haut → vanne → débitmètre n°2 → retour dans le bidon bas (boucle fermée).
6. Trop-plein : un tuyau en haut du bidon haut qui retourne au bidon bas (**toujours présent**, même au
   banc).

**Contrôle :** remplissage à la main, aucune fuite aux raccords après 1 h.

## Étape 4 : démonstrateur (200 L en hauteur)

1. **Emplacement** choisi avec les encadrants (**À compléter**) : sol plat et dur, à l'abri des passages,
   proche d'un endroit ensoleillé pour le panneau, boîtier à l'ombre.
2. **Support** : monté et serré, d'aplomb (niveau à bulle), ancré au sol si possible. **Validation par un
   encadrant** (photo + date dans le journal).
3. Préparer le réservoir **au sol** avant de le monter : percer les passe-parois (entrée en haut,
   trop-plein en haut, sortie à 5 cm du fond), monter la bride du capteur et le support du flotteur sur
   le couvercle, poser la moustiquaire sur l'évent et sur la sortie du trop-plein.
4. Monter le réservoir **vide** sur le support (à deux, échelle tenue).
5. Raccorder : refoulement de la pompe → arrivée ; trop-plein → cuve basse (diamètre ≥ celui de
   l'arrivée, pente continue) ; sortie → vanne → débitmètre n°2 → robinet → cuve basse.
6. **Premier remplissage par étapes** : 25 %, 50 %, 100 %, en surveillant le support et les raccords
   (personne sous le réservoir).
7. Étalonnage du volume (essai E10).

## Étape 5 : panneau solaire

1. Orientation **plein sud**, inclinaison **10-15°** (Djibouti ≈ 11,6° N ; l'inclinaison aide à évacuer la
   poussière).
2. Fixation boulonnée sur un cadre lesté ou ancré (vent ≈ 300 N à 25 m/s, voir `calculs.md`).
3. Aucune ombre entre 8 h et 16 h (une petite ombre fait chuter fortement la production).
4. Câble solaire 4 mm² attaché le long du support (colliers résistants aux UV), boucle d'égouttement avant
   le presse-étoupe.
5. **Couvrir le panneau** pendant le câblage. Vérifier la polarité au multimètre **avant** de brancher la
   pompe.

## Étape 6 : mise en service

1. Sectionneur ouvert. Mesurer Voc du panneau (noter dans E3).
2. Électronique sous tension : vérifier les lectures (niveau, flotteurs, tension du panneau, batterie).
3. Lever le flotteur haut à la main : le module relais doit s'éteindre. Abaisser le flotteur bas : idem.
4. Fermer le sectionneur ; commande manuelle de la pompe depuis la page (mode essai) ; vérifier le sens de
   l'eau, l'absence de fuite et la valeur de la puissance.
5. Passer en mode automatique et surveiller un cycle complet de remplissage (essai E5).

## Points de vigilance (du dossier de présentation)

- **Étanchéité des capteurs** : sonde ultrasons au-dessus de l'eau, câbles qui entrent par le bas des
  boîtiers, boucles d'égouttement, débitmètres montés avec du ruban PTFE et contrôlés après 24 h.
- **Surtensions** : TVS à l'entrée, cadre du panneau relié à la terre si possible, débrancher en cas
  d'orage.
