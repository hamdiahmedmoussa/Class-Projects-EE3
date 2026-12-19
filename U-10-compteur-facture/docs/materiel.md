# Matériel du compteur qui prédit la facture (U-10)

Prix : **estimations** d'après les prix courants en ligne (fin 2026), pas des prix payés. Fournisseurs à
Djibouti et prix réels : **à compléter** à la commande et à la réception (colonne « Prix payé »).
Statut de toutes les pièces : **À commander**, sauf mention contraire.

## Électronique du boîtier

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Prix payé | Statut |
|---|---|---|---|---|---|---|
| ESP32 DevKit (ESP32-WROOM-32, 38 broches) | 1 | Wi-Fi, ADC1 sur GPIO32-39, 3,3 V, port USB | Mesure, calculs, mémoire, serveur web | ≈ 6 à 10 $ | à compléter | À commander |
| Pince **YHDC SCT-013-030** | 1 | 30 A → 1 V efficace, résistance intégrée, jack 3,5 mm, ouverture 13 mm | Essais sur un appareil (rallonge) | ≈ 5 à 8 $ | à compléter | À commander |
| Pince **YHDC SCT-013-000** | 1 | 100 A → 50 mA (rapport 2 000), **sans** résistance intégrée, jack 3,5 mm, ouverture 13 mm | Câble d'arrivée du logement | ≈ 6 à 10 $ | à compléter | À commander |
| Résistance 18 Ω, 1 %, 0,25 W | 2 | Résistance de charge (calcul : `docs/calculs.md` § 3) | Transforme le courant de la SCT-013-000 en tension | < 1 $ | à compléter | À commander |
| Prise jack femelle 3,5 mm stéréo pour circuit | 2 | Pointe + manchon utilisés | Brancher la pince | ≈ 1 $ | à compléter | À commander |
| Résistances 10 kΩ, 1 % | 4 | — | Ponts de décalage à 1,65 V (2 voies) | < 1 $ | à compléter | À commander |
| Condensateurs électrolytiques 10 µF / 16 V | 2 | 105 °C de préférence (chaleur) | Stabilisent le décalage | < 1 $ | à compléter | À commander |
| Adaptateur secteur **9 V AC** (sortie alternative) | 1 | Transformateur isolé, marquage de conformité, ≥ 300 mA ; **pas** un chargeur 9 V continu | Mesure de la tension (version 2) | ≈ 8 à 15 $ | à compléter | À commander |
| Résistances 220 kΩ et 10 kΩ, 1 % | 1 + 1 | Diviseur de rapport 23 | Voie tension (version 2) | < 1 $ | à compléter | À commander |
| Module horloge **DS3231** + pile CR2032 | 1 | I²C (0x68), ± 2 ppm, pile de sauvegarde | Date et heure sans internet | ≈ 2 à 4 $ | à compléter | À commander |
| Buzzer actif 3,3 V + transistor 2N2222 + résistance 1 kΩ *(option)* | 1 | — | Alerte sonore | ≈ 1 $ | à compléter | À commander |
| Chargeur USB 5 V / 1 A de bonne qualité + câble (micro-USB ou USB-C selon la carte) | 1 | — | Alimentation | ≈ 3 à 5 $ | à compléter | À commander |
| Plaque à pastilles, borniers à vis, fils | 1 lot | — | Version soudée | ≈ 3 $ | à compléter | À commander |
| Plaque d'essai (breadboard) + fils Dupont | 1 | — | Prototype | ≈ 3 $ | à compléter | Fablab ? (à confirmer) |
| Filament **PETG** | ≈ 80 g | Tient ≈ 75-80 °C | Boîtier | ≈ 2 $ | à compléter | Fablab ? (à confirmer) |
| Passe-fil, vis, chevilles | 1 lot | — | Fixation et sortie du câble | ≈ 1 $ | à compléter | À commander |
| Vernis de tropicalisation | 1 petit flacon | Acrylique | Protection contre l'air salin | ≈ 5 $ | à compléter | À commander |

## Instruments et pièces d'essai

| Pièce | Qté | Rôle | Prix estimé | Statut |
|---|---|---|---|---|
| Prise wattmètre (affiche V, A, W, FP, kWh) | 1 | Référence pour les essais T4 à T7 | ≈ 10 à 15 $ | À commander |
| Pince multimètre | 1 | Référence de courant (T4, T5, T8) | — | À emprunter (université ou électricien) |
| Multimètre | 1 | Tension de la prise, contrôles | — | Fablab (à confirmer) |
| Rallonge 16 A « dédoublée » | 1 | Poser la SCT-013-030 sur un seul conducteur | ≈ 3 $ | À préparer **par un électricien** |
| Charges d'essai : lampe, ventilateur, bouilloire, fer à repasser, clim mobile | — | Essais de linéarité (T5) | — | Matériel existant |

## Budget

| Poste | Estimation |
|---|---|
| Boîtier complet (électronique, alimentation, PETG, vernis) | ≈ 30 à 45 $ (≈ 5 300 à 8 000 FDJ) |
| Pince d'essai, instruments et pièces d'essai | ≈ 20 à 30 $ |
| Marge (casse, port) | ≈ 10 $ |
| **Total** | **≈ 60 à 80 $ (≈ 10 700 à 14 200 FDJ)** |
| **Budget réel** | **À compléter** (qui paie, prix payés) |

## Outillage

Fer à souder et étain, pince coupante, multimètre, imprimante 3D (présence au fablab **à confirmer**),
ordinateur avec Arduino IDE ou `arduino-cli`. Pour la pose au tableau : outillage de l'électricien
(vérificateur d'absence de tension, tournevis isolés).

## Matériel à éviter et pourquoi

| Pièce | Pourquoi on l'évite |
|---|---|
| **ACS712** et autres capteurs à effet Hall « en ligne » | Le courant doit traverser le module : il faut couper le câble (intrusif, 220 V sur la plaque) |
| **PZEM-004T** posé par les étudiants | Se raccorde directement au 220 V ; envisageable seulement en montage préparé par l'électricien, avec l'encadrant |
| **SCT-013-000 sans résistance de charge** | Sortie en courant : ouverte, elle peut produire une tension dangereuse et donner des mesures fausses |
| SCT-013-030 pour la maison entière | Précise jusqu'à ≈ 17 A seulement avec l'ADC de l'ESP32 (`calculs.md` § 3) |
| Pince fermée (tore non ouvrant) | Il faudrait débrancher le conducteur pour l'enfiler |
| **ADS1115** | 860 échantillons/s au maximum : trop lent pour suivre une sinusoïde à 50 Hz correctement |
| Chargeur 9 V **continu** à la place de l'adaptateur 9 V AC | Ne donne pas la forme de la tension : inutilisable pour mesurer P et FP |
| Transformateur ou diviseur fait maison relié au 220 V | Pas d'isolation garantie : danger |
| Entrées ADC2 de l'ESP32 (GPIO 0, 2, 4, 12-15, 25-27) pour mesurer | Ne fonctionnent pas quand le Wi-Fi est actif |
| **PLA** pour le boîtier | Ramollit vers 55-60 °C, température atteinte dans un local technique l'été |
| Condensateurs 85 °C bas de gamme | Durée de vie réduite à la chaleur ; préférer 105 °C |
