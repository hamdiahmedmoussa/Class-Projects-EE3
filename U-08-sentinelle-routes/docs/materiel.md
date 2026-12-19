# Matériel (nomenclature détaillée)

Tous les prix sont des **estimations** (boutiques en ligne, fin 2026), **hors port et douane** ; 1 USD ≈
177,7 FDJ. **Aucun achat n'a été fait**, aucun fournisseur à Djibouti n'a été contacté : « À compléter ».
Statut de toutes les lignes : **à commander** (sauf mention « fablab » à confirmer).

## 1. Boîtier véhicule (1 exemplaire) : ≈ 95 $

| Pièce | Référence / caractéristiques utiles | Qté | Rôle | Prix estimé |
|---|---|---|---|---|
| Carte ESP32 | ESP32 DevKit (30 broches), 3,3 V | 1 | Calcul, SPI, UART | 8 $ |
| Module LoRa | HopeRF **RFM95W 868 MHz** (SX1276) sur platine | 1 | Radio | 10 $ |
| Antenne 868 MHz | Fouet ou ressort 868 MHz, connecteur SMA | 1 | Radio | 4 $ |
| Accéléromètre de choc | **ADXL375** (± 200 g, SPI, FIFO 32) sur platine | 1 | Mesure du choc | 25 $ |
| Accéléromètre / gyroscope | MPU-6050 (GY-521) | 1 | Orientation, retournement | 3 $ |
| GPS | NEO-6M avec antenne et pile de sauvegarde | 1 | Position, vitesse, heure | 8 $ |
| Convertisseur d'entrée | **LM2596HV** (entrée jusqu'à 60 V), réglé à 5,3 V | 1 | 12/24 V → 5,3 V | 6 $ |
| Supercondensateur | 5,5 V, ≈ 10 F | 1 | Secours quelques minutes | 6 $ |
| Convertisseur 3,3 V | Abaisseur-élévateur 3,3 V, ≥ 1 A (entrée 2 à 5,5 V) | 1 | Alimentation des modules | 8 $ |
| Protections et petites pièces | Fusible temporisé 1 A + porte-fusible, TVS SMBJ36A, diode Schottky SS34, 2 diodes, résistance 4,7 Ω 2 W, résistances et Zener de mesure, connecteurs | 1 lot | Protection, mesures | 6 $ |
| Interface | Bouton annuler, bouton SOS, buzzer + transistor 2N2222, 2 LED + 330 Ω | 1 lot | Annulation, alarme | 4 $ |
| Boîtier et visserie | Impression 3D PETG (≈ 100 g), vis M3 inox, entretoises | 1 | Boîtier rigide | 5 $ |
| Platine | Plaque à souder 7 × 9 cm, barrettes femelles | 1 | Montage démontable | 2 $ |
| **Total** | | | | **≈ 95 $ (≈ 16 900 FDJ)** |

## 2. Borne relais solaire (2 exemplaires) : ≈ 115 $ chacune

| Pièce | Référence / caractéristiques utiles | Qté | Rôle | Prix estimé |
|---|---|---|---|---|
| Carte ESP32 | De préférence carte « basse consommation » (sans LED d'alimentation gourmande) | 1 | Calcul | 8 $ |
| Module LoRa | RFM95W 868 MHz | 1 | Radio | 10 $ |
| Antenne | Fibre de verre 868 MHz, ≈ 5 dBi **avec fiche technique**, câble coaxial ≤ 1 m, connecteurs | 1 | Radio | 25 $ |
| Panneau solaire | 6 V, 3 W (**tension à vide à vérifier**, voir ci-dessous) | 1 | Énergie | 10 $ |
| Batterie | **LiFePO4** 3,2 V, 6 Ah (cellule format 32700) + support | 1 | Stockage | 8 $ |
| Chargeur solaire LiFePO4 | Charge à 3,6 V, **entrée compatible avec le panneau**, entrée thermistance | 1 | Charge | 6 $ |
| Convertisseur 3,3 V | Abaisseur-élévateur 3,3 V, faible courant de repos | 1 | Alimentation | 6 $ |
| Boîtier | ABS/ASA **IP65 blanc**, ≈ 200 × 120 × 75 mm | 1 | Protection | 12 $ |
| Étanchéité | Presse-étoupes, aérateur à membrane, sachet déshydratant | 1 lot | Poussière, condensation | 5 $ |
| Mât et pare-soleil | Tube acier galvanisé ≈ 3 m, colliers inox, tôle ou PETG blanc | 1 | Hauteur d'antenne, ombre | 20 $ |
| Divers | DS18B20 + 4,7 kΩ, fusible 2 A, diode Schottky, visserie inox A4 | 1 lot | Température, protection | 5 $ |
| **Total par borne** | | | | **≈ 115 $ (≈ 20 400 FDJ)** |

**Contrôle à l'achat :** certains modules chargeurs LiFePO4 (de type CN3058) acceptent au plus ≈ 6 V à l'entrée,
alors qu'un panneau « 6 V » donne ≈ 7 à 8 V à vide : choisir un chargeur dont la tension d'entrée maximale
est **supérieure** à la tension à vide du panneau (fiches techniques) ou un panneau 5 V.

## 3. Passerelle (1 exemplaire) : ≈ 110 $

| Pièce | Référence / caractéristiques utiles | Qté | Rôle | Prix estimé |
|---|---|---|---|---|
| Carte ESP32 | ESP32 DevKit | 1 | Calcul | 8 $ |
| Module LoRa | RFM95W 868 MHz | 1 | Radio | 10 $ |
| Antenne LoRa | ≈ 5 dBi 868 MHz + câble | 1 | Radio | 15 $ |
| Module 4G | **SIM7600 ou A7670** (version adaptée à la région, à vérifier) sur platine | 1 | SMS | 40 $ |
| Antenne 4G | Bande large | 1 | Réseau mobile | 6 $ |
| Alimentation | 5 V 3 A (pointes du module 4G ≈ 2 A) | 1 | Énergie | 8 $ |
| Condensateur et petites pièces | 1 000 µF, fusible, connecteurs, câbles | 1 lot | Pointes de courant | 5 $ |
| Boîtier | Boîtier plastique IP54 ou mieux | 1 | Protection | 10 $ |
| Divers | Parafoudre ou mise à la terre, visserie, câbles | 1 lot | — | 8 $ |
| **Total** | | | | **≈ 110 $ (≈ 19 500 FDJ)** |
| Carte SIM et crédit SMS | Opérateur, forfait | 1 | Réseau | **À compléter** |

## 4. Mise au point : ≈ 20 $

| Pièce | Caractéristiques | Qté | Rôle | Prix estimé |
|---|---|---|---|---|
| Module INA219 | Mesure courant / tension (I²C) | 2 | Consommation des bornes (T12) | 6 $ |
| Chariot d'essai | Planche à roulettes ou chariot, rampe, butée en mousse ferme (**fablab ?**) | 1 | Chocs contrôlés (T7) | 8 $ |
| Câbles, fils, mousse | — | 1 lot | — | 6 $ |
| **Total** | | | | **≈ 20 $** |

## 5. Budget

| Ensemble | Quantité | Prix unitaire | Sous-total |
|---|---|---|---|
| Boîtier véhicule | 1 | 95 $ | 95 $ |
| Borne relais | 2 | 115 $ | 230 $ |
| Passerelle | 1 | 110 $ | 110 $ |
| Mise au point | 1 | 20 $ | 20 $ |
| **Total** | | | **455 $ ≈ 80 900 FDJ** |
| Avec 10 % de pièces de rechange | | | ≈ 500 $ ≈ 88 900 FDJ |

Fourchette annoncée dans le rapport : **≈ 450 à 520 $ (≈ 80 000 à 92 000 FDJ)** (le haut couvre les écarts de
prix). Port, douane, SIM et crédit SMS **non inclus**. **Budget réel : à compléter** (factures).

## 6. Outillage nécessaire

Fer à souder, multimètre (calibre mA), imprimante 3D (PETG), perceuse et forets, pince à sertir SMA/N si
possible, ordinateur portable, téléphone avec application de relevé de signal, mètre ruban, GPS de référence
(téléphone), échelle stable. Disponibilité au fablab : **à compléter**.

## 7. Matériel refusé

| Matériel | Raison |
|---|---|
| Batterie LiPo / Li-ion dans les boîtiers exposés à la chaleur | Risque d'emballement thermique à > 60 °C |
| MPU-6050 seul pour la détection de choc | Sature à ± 16 g : ΔV faussé |
| PLA | Ramollit vers 55-60 °C |
| SIM800L (2G) | La 2G risque d'être arrêtée ; disponibilité à Djibouti à vérifier |
| Modules LoRa 433 MHz mélangés avec des 868 MHz | Les deux ne se parlent pas |
| Antennes « 10 dBi » sans fiche technique | Gain non garanti, souvent très inférieur |
| LoRaWAN / passerelles du commerce | Pas de relais multi-sauts, coût |

## 8. À compléter

Fournisseurs à Djibouti (aucun contacté), prix réels payés, matériel déjà disponible au fablab, version exacte
du module 4G compatible avec les opérateurs de Djibouti, carte SIM.
