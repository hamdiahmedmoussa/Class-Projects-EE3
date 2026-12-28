# Projet U-10 : le compteur qui prédit la facture

Projet de la catégorie I du dossier de classe (Electric Engineering 3, Université de Djibouti, 2026-2027).
Langue de travail : **français**. Avancer **étape par étape**, avec des explications simples.
Encadrants : Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur
(dépôt public : aucun nom, aucun mot de passe).

## Ce qui a été promis (dossier de présentation)
Pince non intrusive sur le câble d'arrivée + ESP32 : puissance et énergie en temps réel, reconnaissance
des principaux appareils par leur signature, facture du mois prévue en FDJ au tarif EdD, alerte de
consommation anormale, page web. Mesures promises : écart facture prévue / réelle, taux de
reconnaissance. Vigilance : sécurité de l'installation au tableau.

## Décisions prises
- **Pince** : SCT-013-030 (30 A / 1 V) pour les essais sur un appareil (rallonge dédoublée) ;
  **SCT-013-000 + résistance de charge 18 Ω** pour l'arrivée (60 A max, crête 0,76 V, zone précise de
  l'ADC) → `AMPERE_PAR_VOLT = 111,1`. La résistance est soudée au jack (jamais de pince à sortie
  courant ouverte).
- **Tension** : 220 V supposés (v1), puis **adaptateur 9 V AC** + diviseur 220 k / 10 k sur GPIO35 (v2)
  pour P, FP, Q. Pas de PZEM-004T câblé par les étudiants.
- **Entrées** : ADC1 uniquement (GPIO34 courant, GPIO35 tension) ; DS3231 en I²C (21/22).
- **Reconnaissance** : détection des sauts de palier (seuil 60 W, palier stable 3 s) + plus proche
  voisin en (ΔP, ΔQ), tolérance ± 15 %, apprentissage appareil par appareil. Pas de réseau de neurones.
- **Facture** : `E_prévue = E_cycle + P_moy7j × h_restantes` ; prix par défaut ≈ 50 FDJ/kWh
  (0,28 $ × 177,7, Africa Energy Portal 2022) ; **grille EdD réelle à compléter** avec une facture.
- **Interface** : page web servie par l'ESP32, sans internet, mot de passe Digest obligatoire.
- **Boîtier** : PETG, à l'extérieur du tableau, vernis de tropicalisation.
- **Sécurité** : la pince est posée **par un électricien**, tableau coupé, encadrant présent, accord de
  l'occupant. Les étudiants n'ouvrent jamais un tableau.

## Code
- Repris de `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`, dossier
  `compteur-energie/` (+ `commun/securite.h`). Seule modification : identifiant d'exemple remplacé par
  `"utilisateur"` dans `config.exemple.h` ; tests dans `tests/`.
- Fait : mesure d'**un** appareil (courant, S = 220 × I, kWh, coût), tableau de bord, mode simulation.
- Vérifié le 19/12/2026 : tests g++ 13.3.0 réussis (`test_mesure`, `test_securite` : « Tous les tests passent. »,
  T0). **Compilation ESP32 réussie le 26/12/2026** (T1) : vraie mesure 1 060 793 octets (80 %), simulation 1 051 568 octets (80 %) ; rien essayé sur le matériel.
- **Complété le 27/12/2026** (jamais essayé sur une carte) : `signatures.h` (sauts, appareils), `facture.h` (dates, tarif, prévision, alertes), `horloge.h`
  (DS3231 sans bibliothèque), page web refaite. Compilation ESP32 (carte 4.0.0) réussie : vraie mesure 1 181 415 octets (90 %), simulation 1 119 793 octets (85 %) ; tests des calculs réussis.
  Détail : README rubrique 10. Tests : `tests/test_facture.cpp`, exécuté par le compilateur ; **le relancer après toute modification**.
  Changer `VERSION` dans le `.ino` si la structure `Memoire` change. Valeurs publiées : `MODE_SIMULATION true`, `AVEC_TENSION false`.

- **Sécurité 230 V** : détail en README rubrique 13 (consignation, VAT, EPI, rallonge, pince à résistance de charge, conduite en cas d'accident). Tension réelle du réseau (220 ou 230 V) à mesurer.

## Informations manquantes
Budget réel, matériel du fablab (imprimante 3D ?), grille tarifaire EdD, logement pilote (monophasé ou
triphasé, calibre du disjoncteur, type de clim), électricien disponible, dates de soutenance.

## Prochaines étapes
1. Commander le matériel (`docs/materiel.md`).
2. T2 (simulation) ; T3-T5 avec la SCT-013-030 sur rallonge dédoublée.
3. T10 (mémoire, horloge), puis T6 et T7 (tension) ; recopier la grille EdD d'une vraie facture.

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
