# Matériel de l'éolienne de toit (U-06)

Prix : **estimations** d'après des prix en ligne courants, convertis à 1 USD ≈ 177,7 FDJ, **port et
douane non compris**. Fournisseurs à Djibouti et prix payés : **À compléter** à l'achat (colonne
« Prix payé »). Statut de toutes les lignes : **À commander**, sauf indication contraire. Le matériel déjà
disponible (FabLab, université : panneau, batterie, outillage, imprimante 3D, poste à souder) est
**À compléter** : il fera baisser le budget.

Les références citées (« ex. : ») sont des exemples de pièces courantes ; un équivalent aux mêmes
caractéristiques convient.

## 1. Station de mesure du vent (étape 1)

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| ESP32 DevKit V1 (ESP32-WROOM-32) | 2 | 3,3 V, Wi-Fi, ADC1, 2 cœurs | 1 pour la station, 1 pour l'éolienne (ou rechange) | ≈ 2 × 8 = 16 USD | À commander | À compléter |
| Kit SparkFun Weather Meter (SEN-15901) | 1 | Anémomètre à coupelles (contact sec, 2,4 km/h par Hz), girouette à résistances (16 positions), pluviomètre (non utilisé), bras de fixation | Vitesse et direction du vent | ≈ 80 USD | À commander | À compléter |
| Anémomètre portatif à hélice (ex. : type GM816 ou équivalent) | 1 | 0,3-30 m/s, ± 5 % | Référence pour l'étalonnage (E1) | ≈ 25 USD | À commander | À compléter |
| Module horloge DS3231 | 1 | ± 2 ppm, pile CR2032 | Horodatage du journal | ≈ 4 USD | À commander | À compléter |
| Module microSD (SPI) + carte 16 Go | 1 + 1 | Carte de bonne qualité, classe 10 | Journal CSV | ≈ 10 USD | À commander | À compléter |
| Écran OLED 0,96" SSD1306 I²C | 1 | 128 × 64 | Affichage local | ≈ 5 USD | À commander | À compléter |
| Boîtier IP65 ≈ 150 × 110 × 70 mm + presse-étoupes | 1 | Polycarbonate, gris clair ou blanc | Protège la station | ≈ 15 USD | À commander | À compléter |
| Convertisseur 12 V → 5 V (ex. : module à MP1584) | 1 | Entrée ≤ 24 V, faible courant à vide | Alimentation de la station (sur la batterie du projet, ou petite batterie + panneau) | ≈ 3 USD | À commander | À compléter |
| Petit mât (tube galvanisé Ø 33 mm, 2,5 m) + colliers | 1 | — | Porte l'anémomètre à la hauteur du futur rotor | ≈ 25 USD | À commander | À compléter |
| (Option) 2ᵉ anémomètre à impulsions | 1 | Contact sec | Mesure à 2 hauteurs (effet du toit) | ≈ 30 USD | Option | À compléter |
| **Sous-total** | | | | **≈ 183 USD ≈ 32 500 FDJ** (sans l'option) | | |

## 2. Maquette à l'échelle 1/5 (étape 3)

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Filament PETG 1,75 mm | 1 kg | Tient ≈ 70-80 °C | Godets et flasques de la maquette, supports, capots | ≈ 25 USD | À commander (FabLab ?) | À compléter |
| Petit moteur à courant continu à aimants (6-12 V) | 1 | Utilisé en générateur | Charge électrique de la maquette | ≈ 8 USD | À commander | À compléter |
| Ventilateur sur pied ou de sol, Ø 45-50 cm | 1 | 3 vitesses | « Soufflerie » de fortune | ≈ 45 USD | À commander (ou disponible ?) | À compléter |
| Tachymètre optique (photo-tachymètre) + ruban réfléchissant | 1 | 2,5-99 999 tr/min | Vitesse de la maquette et du rotor réel | ≈ 18 USD | À commander | À compléter |
| Roulements 608-2RS + tige filetée / axe Ø 8 mm | 4 + 1 | — | Axe de la maquette | ≈ 8 USD | À commander | À compléter |
| Dynamomètres à ressort (0-5 N) ×2, ficelle | — | — | Frein de Prony (mesure du couple) | Inclus / FabLab | À vérifier | — |
| **Sous-total** | | | | **≈ 104 USD ≈ 18 500 FDJ** | | |

## 3. Mécanique (rotor, transmission, mât)

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Générateur triphasé à aimants permanents « basse vitesse » pour petite éolienne | 1 | 12 V (ou 24 V), 200 W, **charge dès ≈ 300 tr/min**, faible couple de crantage (de préférence « coreless »), roulements étanches, fiche avec courbe tension / vitesse | Transforme la rotation en électricité | ≈ 90 USD (40 à 150 selon la qualité) | À commander après avoir lu la fiche | À compléter |
| Poulie HTD 5M 90 dents, largeur 15 mm, alésage 40 mm (ou à moyeu amovible) | 1 | Aluminium | Multiplicateur, côté rotor | ≈ 28 USD | À commander | À compléter |
| Poulie HTD 5M 15 (ou 18) dents, alésage = arbre du générateur | 1 | Acier ou aluminium | Multiplicateur, côté générateur | ≈ 12 USD | À commander | À compléter |
| Courroie HTD 680-5M-15 (136 dents) + 1 de rechange | 2 | Néoprène ou polyuréthane armé | Multiplicateur | ≈ 12 USD | À commander | À compléter |
| Système de tension de la courroie (tige filetée inox M8 + butée sur la platine) | 1 | Réglage de l'entraxe ± 10 mm | Tension de la courroie | ≈ 10 USD | À commander | À compléter |
| Arbre plein Ø 40 mm, longueur 1,6 m | 1 | Acier C45 galvanisé (ou inox 304 Ø 45 mm, calculs.md section 6) | Arbre du rotor | ≈ 40 USD | À commander (atelier local : À compléter) | À compléter |
| Paliers à bride carrée UCF208 (roulement UC208, Ø 40 mm), étanches | 2 | Version à joints renforcés ; inox si disponible | Tiennent l'arbre en porte-à-faux | ≈ 35 USD | À commander | À compléter |
| Tôle d'aluminium 5754 (ou 5052), 1 mm, ≈ 1 × 2 m | 2 | Alliage « marine » | 4 godets | ≈ 60 USD | À commander (fournisseur local : À compléter) | À compléter |
| Tôle d'aluminium 5754, 1,5 mm, ≈ 1,25 × 2,5 m (ou panneau composite alu 3 mm) | 1 à 2 | — | 3 flasques Ø 1,1 m + raidisseurs + équerres | ≈ 60 USD | À commander | À compléter |
| Rivets aveugles alu Ø 4,8 mm (≈ 200), vis et écrous **inox A4** M6/M8/M10, rondelles, écrous freinés | 1 lot | Pas d'acier zingué | Assemblage | ≈ 45 USD | À commander | À compléter |
| Moyeux à serrage pour arbre Ø 40 mm (ou brides soudées) | 3 | — | Fixent les flasques sur l'arbre | ≈ 20 USD | À commander | À compléter |
| Frein à disque mécanique de vélo (disque 160 mm + étrier à câble + levier) | 1 | — | Frein d'entretien / de parking | ≈ 30 USD | À commander | À compléter |
| Tube acier 88,9 × 4 galvanisé (≈ 2 m) + platines 8 mm + charnière de pied + soudure | 1 lot | S235 | Mât basculant | ≈ 110 USD | À commander (soudeur qualifié : À compléter) | À compléter |
| Câble inox A4 7 × 19 Ø 5 mm (≈ 10 m), 3 tendeurs, 6 manilles, serre-câbles, cosses-cœurs | 1 lot | Rupture ≈ 13 kN ; accessoires ≥ 5 kN | Haubans | ≈ 45 USD | À commander | À compléter |
| Ancrages chimiques M12 (tiges inox + résine) | 6 à 9 | Selon validation (E9) | Pied du mât et haubans | ≈ 35 USD | À commander **après** validation | À compléter |
| Peinture riche en zinc + peinture de finition | 1 lot | — | Protection des soudures et retouches | ≈ 25 USD | À commander | À compléter |
| Plots antivibratoires (silentblocs) caoutchouc | 4 à 8 | — | Limitent les vibrations transmises au toit | ≈ 15 USD | À commander | À compléter |
| Goupille de blocage du rotor (acier inox Ø 10 mm + chaînette) | 1 | — | Immobilise le rotor pendant l'entretien | Atelier | À fabriquer | — |
| **Sous-total** | | | | **≈ 672 USD ≈ 119 400 FDJ** | | |

## 4. Électrique et électronique

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|
| Régulateur hybride éolien / solaire 12 V | 1 | Entrée éolienne ≥ 300 W (**tension maximale d'entrée et acceptation du continu à vérifier**), entrée PV ≥ 150 W, **résistance de délestage et frein intégrés**, profil LiFePO4 ou tensions réglables | Charge la batterie, délestage | ≈ 60 USD | À commander après lecture de la notice | À compléter |
| Batterie LiFePO4 12,8 V 50 Ah avec BMS | 1 | 640 Wh, BMS ≥ 50 A, plage de charge 0-45 °C (fiche à vérifier) | Stockage | ≈ 230 USD | À commander (ou existante ?) | À compléter |
| Panneau solaire 100 W « 12 V » | 1 | Vmp ≈ 18 V, Voc ≈ 22 V, Isc ≈ 6 A | « Installation solaire existante » du démonstrateur | ≈ 80 USD | À commander (ou existant ?) | À compléter |
| Pont redresseur triphasé 35 A 1 600 V (ex. : SQL35A / MDS35-16) + radiateur alu | 1 | Isolé, fixation par vis | Redresse la sortie du générateur | ≈ 12 USD | À commander | À compléter |
| MOSFET IRFB4110 (100 V, R_DS(on) ≈ 4 mΩ) + radiateur | 2 (1 de rechange) | Boîtier TO-220 | Frein électrique | ≈ 6 USD | À commander | À compléter |
| Optocoupleur PC817, Zener 15 V, diodes 1N4007, résistances 330 Ω / 10 kΩ, condensateurs | 1 lot | — | Commande du frein | ≈ 4 USD | À commander | À compléter |
| Diode Schottky 100 V 20 A (ex. : MBR20100CT) + radiateur | 1 | V_F ≈ 0,6-0,8 V | Anti-retour | ≈ 6 USD | À commander | À compléter |
| Diode d'écrêtage TVS 5KP48A | 2 | Tension de service 48 V, écrêtage ≈ 77 V | Surtensions brèves | ≈ 3 USD | À commander | À compléter |
| Carte INA228 (ex. : Adafruit 5832) | 1 | 85 V max, shunt 15 mΩ (≈ 10 A) | Puissance et énergie éoliennes | ≈ 12 USD | À commander | À compléter |
| Carte INA226 + shunt 20 A / 75 mV | 2 + 2 | 36 V max, 16 bits ; retirer le shunt R100 de la carte | Puissance solaire, courant batterie | ≈ 20 USD | À commander | À compléter |
| Capteur à effet Hall A3144 (ou équivalent) + aimants néodyme Ø 6 mm | 2 + 4 | 4,5-24 V, sortie collecteur ouvert | Vitesse du rotor | ≈ 4 USD | À commander | À compléter |
| Sondes DS18B20 étanches | 2 | ± 0,5 °C | Températures batterie et boîtier | ≈ 5 USD | À commander | À compléter |
| Modules MOSFET de puissance commandés en 3,3 V (ex. : modules « D4184 ») | 2 | ≥ 10 A | Charges prioritaire et secondaire | ≈ 5 USD | À commander | À compléter |
| Bouton d'arrêt d'urgence (coup de poing, contact NF) | 1 | IP65 | Serre le frein par le matériel | ≈ 8 USD | À commander | À compléter |
| Fusibles et porte-fusibles (40 A batterie, 10 A, 5 A, 2 A), coupe-batterie | 1 lot | Fusibles pour courant continu | Protections | ≈ 30 USD | À commander | À compléter |
| Câbles 4 mm² et 6 mm² souples (H07RN-F ou câble solaire), cosses, gaine thermo | 1 lot | Résistant aux UV pour l'extérieur | Câblage de puissance | ≈ 40 USD | À commander | À compléter |
| Câble blindé 4 conducteurs, 10 m | 1 | Extérieur | Capteurs du mât | ≈ 12 USD | À commander | À compléter |
| Boîtier principal IP65 ≈ 300 × 250 × 150 mm + presse-étoupes + sachets dessiccants | 1 | Clair, posé à l'ombre | Électronique, régulateur | ≈ 35 USD | À commander | À compléter |
| Vernis de tropicalisation pour cartes | 1 | Acrylique ou silicone | Protection contre le sel et l'humidité | ≈ 12 USD | À commander | À compléter |
| Charges de démonstration : 2 lampes LED 12 V 5 W, 1 ventilateur 12 V 10 W | 1 lot | — | Usages prioritaire et secondaire | ≈ 20 USD | À commander | À compléter |
| Résistances de puissance (ex. : 4 × 1 Ω 100 W en boîtier alu) | 1 lot | — | Charge de test (banc E4, variante de mesure) | ≈ 20 USD | À commander | À compléter |
| Capteur de force 5 kg + module HX711 | 1 | — | Couple du générateur au banc (bras de réaction, E4) | ≈ 6 USD | À commander | À compléter |
| **Sous-total** | | | | **≈ 630 USD ≈ 112 000 FDJ** | | |

## 5. Récapitulatif

| Groupe | Prix estimé |
|---|---|
| Station de mesure du vent | ≈ 183 USD |
| Maquette | ≈ 104 USD |
| Mécanique | ≈ 672 USD |
| Électrique et électronique | ≈ 630 USD |
| **Total** | **≈ 1 590 USD ≈ 282 400 FDJ** |
| **Avec 15 % d'imprévus** | **≈ 1 830 USD ≈ 324 700 FDJ** |
| Si batterie et panneau existent déjà | ≈ 310 USD de moins |
| Budget réel | **À compléter** |

## 6. Outillage nécessaire

| Outil | Usage | Disponible ? |
|---|---|---|
| Multimètre (10 A DC), pince ampèremétrique DC | Mesures, étalonnage des INA | À compléter |
| Tachymètre optique | Vitesses | À acheter (section 2) |
| Perceuse à colonne à vitesse variable (ou tour) | Banc du générateur, perçages | À compléter |
| Cisaille à tôle, plieuse, rouleuse (ou gabarit de cintrage en contreplaqué) | Godets, flasques | À compléter |
| Riveteuse manuelle, perceuse, forets HSS | Assemblage | À compléter |
| Poste à souder + soudeur qualifié | Mât, platines | À compléter |
| Clé dynamométrique | Serrages contrôlés (E9) | À compléter |
| Imprimante 3D (PETG / ASA) | Maquette, capots, supports | À compléter |
| Fer à souder, pince à sertir | Électronique, cosses | À compléter |
| Palan ou treuil + perche de levage | Basculement du mât | À compléter |
| Harnais et longe (si le toit n'a pas de garde-corps) | Sécurité | À compléter |

## 7. Matériel refusé et pourquoi

| Matériel | Pourquoi il est refusé |
|---|---|
| Petite éolienne « 400 W » à axe horizontal du commerce | Ce n'est pas le projet promis (axe vertical, fabrication FabLab) ; puissance annoncée rarement atteinte sur un toit |
| Alternateur de voiture | Excitation de 30-50 W à fournir en permanence (plus que la production moyenne), vitesse utile > 1 500 tr/min |
| Moteur à courant continu à balais en générateur (taille réelle) | Balais usés par la poussière, rendement faible à basse vitesse (gardé seulement pour la maquette) |
| Moteur brushless de modélisme | Vitesse utile trop élevée (kV élevé), roulements et bobinage non prévus pour l'extérieur ni pour des mois de rotation |
| Régulateur solaire PWM ou MPPT seul pour l'éolienne | Coupe l'entrée batterie pleine : l'éolienne s'emballe |
| INA219 / INA226 sur le bus éolien | 26 V / 36 V maximum : détruits par la tension à vide du générateur |
| Engrenages imprimés en 3D | Usure et fluage à la chaleur |
| PLA | Ramollit vers 55-60 °C |
| Visserie et rivets en acier zingué, rivets acier sur de l'aluminium | Rouille à l'air salin ; corrosion galvanique de l'aluminium |
| Batterie plomb | Vieillit vite à la chaleur |
| Batterie Li-ion « 18650 » assemblée ou LiPo | Risque d'incendie, mal supportée à la chaleur sur un toit |
| Fusible ou interrupteur entre le générateur et le régulateur | Une ouverture laisserait l'éolienne sans charge (emballement) |
| Lest seul pour tenir le mât | ≈ 500 kg nécessaires : trop lourd pour une dalle de toit |
| Contreplaqué pour les flasques | Gonfle à l'humidité, se dégrade au soleil |
