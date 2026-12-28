# Projet U-02 : Le réservoir intelligent

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie I.
Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur
(dépôt public : aucun nom). Langue de travail : **français**, explications simples, étape par étape.

## Ce qui a été promis (dossier de présentation)

Pompe solaire DC **sans onduleur** qui remplit un réservoir en hauteur aux heures de soleil ; eau
distribuée par gravité. Contrôle : suivi du niveau, coupure avant débordement et marche à vide, détection
de fuite par la baisse de niveau, affichage sur téléphone. Composants : pompe DC + panneaux, capteur de
niveau (ultrasons ou pression), ESP32 + relais, capteur de débit. Mesures : **litres pompés par kWh,
fuites détectées, heures de marche à vide évitées**. Faisabilité « élevée ». Vigilance : étanchéité des
capteurs, surtensions.

## Statut (relu et corrigé le 19/12/2026 ; voir journal du README)

Conception : dossier complet rédigé (README + docs). **Programme écrit le 25/12/2026.
Rien de commandé, rien de fabriqué, aucun essai sur carte.** Tous les chiffres sont des estimations.

## Décisions prises

- **Démonstrateur** : réservoir **200 L** sur support de 3 m, cuve basse 200 L, **boucle fermée** (pas
  d'eau gaspillée). Avant : banc de table avec 2 bidons de 30 L à 1,5 m. HMT retenue **5 m**.
- **Pompe** : DC **sans balais immergée**, 12-24 V, **tension max ≥ 30 V**, ≈ 50-80 W, ≥ 15 L/min à 5 m,
  hauteur max ≥ 10 m. Couplage direct sur un **panneau 100 W** (Voc ≈ 22 V), via un relais 30 A.
- **Électronique séparée** : panneau 20 W + régulateur PWM + **LiFePO4 12,8 V 6 Ah** (la batterie ne sert
  qu'à l'électronique ; nécessaire pour la détection de fuite la nuit). Masse commune en un point.
- **Capteurs** : JSN-SR04T (niveau) + DS18B20 (correction de la vitesse du son, +3,5 % entre 20 et 40 °C) ;
  2 × YF-S201 (pompé / distribué) ; **INA226 + shunt 10 A / 75 mV** (pas l'INA219 : 26 V et 3,2 A trop
  justes) ; DS3231 ; OLED.
- **Sécurité câblée** : 5 V → flotteur haut → flotteur bas → VCC du module relais. La pompe s'arrête même
  si l'ESP32 plante. Hystérésis logicielle 80 % / 90 % ; anti-cycle 10 min.
- **Surtensions** : sectionneur DC, fusible 15 A, TVS **5KP24A** (vérifier Voc < 24 V en E3).
- **Fuites** : bilan V_pompé − V_distribué − ΔV_réservoir (alerte si > 4 L perdus : 5 L/h en ≈ 48 min, 1 L/h sur la nuit, pompe
  arrêtée) + débit distribué jamais nul la nuit (≥ 1 L/min seulement).
- **Marche à vide évitée** : comparée à une minuterie 8 h-16 h.
- Réservoir fermé, moustiquaires (*Anopheles stephensi*), **PETG** pour toutes les pièces imprimées.
- Support du réservoir : **validé par un encadrant avant tout remplissage** ; jamais sur une dalle sans
  avis (≈ 7,8 kN/m²).

## Broches prévues (ESP32 DevKit V1)

TRIG 26, ECHO 27 (pont) ; débit n°1 34, n°2 35 (ponts) ; nœud A (flotteur haut) 18, nœud B (flotteur bas)
19 ; relais 23 (niveau haut, 10 kΩ vers GND) ; I²C 21/22 (INA226 0x40, DS3231 0x68, OLED 0x3C) ;
DS18B20 4 ; batterie 36 (pont 100 k / 22 k) ; buzzer 13 ; bouton 16.

## Programme (écrit le 25/12/2026, jamais essayé sur une carte)

`firmware/reservoir/` : logique pure dans `pompe.h`, `fuite.h`, `niveau.h`, `simulation.h` (fonctions `constexpr`) ;
matériel dans `materiel.h` ; détail et choix : README, rubrique 10. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : simulation 1 133 746 octets (86 %), vrai montage 1 187 618 octets (90 %) ; tests de la logique réussis.
Tests : `tests/test_reservoir.cpp`, exécutés par le compilateur (`static_assert`), donc sans g++ pour PC ; **les relancer après
toute modification** de la logique (commande dans l'en-tête, ≈ 45 s). `commanderRelais()` est la seule fonction qui touche au relais.
`config.h` n'est pas publié. `MODE_SIMULATION` ne commande jamais le relais.

## Budget

≈ 603 USD ≈ 107 200 FDJ (≈ 693 USD ≈ 123 200 FDJ avec 15 % d'imprévus), port non compris. Poste le plus
incertain : le support (≈ 100 USD, peut-être nul si emplacement existant).

## À demander à l'équipe

Budget réel, matériel du fablab (imprimante 3D, outils), emplacement du réservoir et du panneau, prix de
l'eau à Djibouti (avec source), fournisseurs locaux, dates de présentation et de soutenance.

## Prochaines étapes

1. Avis des encadrants sur le dossier et sur l'emplacement.
2. Simulation (E0 : ESP32 seul ou Wokwi, `MODE_SIMULATION true`) pendant la commande du matériel.
3. E1 (niveau), E2 (débitmètres), puis banc pompe + panneau (E3, E4).

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
