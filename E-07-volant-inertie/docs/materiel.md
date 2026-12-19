# Matériel (E-07)

**Tous les prix sont des estimations** de vente en ligne (ordre de grandeur constaté sur les grands sites
de vente de composants), en dollars US, **hors frais de port et de douane**. 1 USD ≈ 177,7 FDJ (franc
arrimé au dollar). Aucun fournisseur à Djibouti n'a été vérifié : colonne « Où » = **à compléter**
quand l'équipe aura trouvé. Aucun achat n'a été fait (19/12/2026) : tout est **« À commander »**, sauf ce
que le fablab ou l'université peut prêter (à compléter).

Statuts possibles : À commander / Commandé / Reçu / Fablab (prêté).

## 1. Commande, mesure et capteurs

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Carte ESP32 | ESP32-DevKitC (ESP32-WROOM-32) | 1 (+1 de secours) | 3,3 V, PWM LEDC, ADC1, I²C | Commande du banc, sécurités, journal | ≈ 8 USD (≈ 16 avec la secours) | À compléter | À commander |
| Mesure du bus | Module **INA226** + shunt **10 mΩ** (2 W) | 1 | I²C, bus jusqu'à 36 V ; avec 10 mΩ : jusqu'à ≈ 8 A | Énergie prise au « réseau » (V, I, Wh) | ≈ 7 USD | À compléter | À commander |
| Mesure de la sortie 12 V | Module **INA219** (shunt 0,1 Ω d'origine) | 1 | I²C, ≤ 26 V, ≤ 3,2 A | Énergie rendue à la charge | ≈ 3 USD | À compléter | À commander |
| Capteur de vitesse | Module **TCRT5000** (sortie numérique) | 2 (1 + 1 de secours) | Infrarouge réflectif, détecte une marque blanche sur fond noir | 1 impulsion par tour | ≈ 2 USD | À compléter | À commander |
| Accéléromètre | Module **MPU-6050** (ou ADXL345) | 1 | I²C, ± 2 à 16 g | Vibrations, arrêt automatique sur balourd | ≈ 3 USD | À compléter | À commander |
| Sondes de température | **DS18B20** (boîtier inox) | 3 | −55 à +125 °C, ± 0,5 °C, 1-Wire | Roulement bas, roulement haut, moteur | ≈ 6 USD | À compléter | À commander |
| Adaptateur de niveau | Module **74AHCT125** (ou 2 transistors) | 1 | 3,3 V → 5 V | Signaux PWM et EN vers le ZS-X11H | ≈ 2 USD | À compléter | À commander |
| Petits composants | Résistances 100 kΩ, 12 kΩ, 4,7 kΩ, 10 kΩ ; MOSFET logique **IRLZ44N** ; diode **1N4007** ; DEL ; avertisseur 5 V | lot | — | Ponts diviseurs, commande de la bobine de K1, état | ≈ 3 USD | À compléter | À commander |
| Régulateur 5 V | Module **LM2596** (ou MP1584) | 1 | 12 V → 5 V, 2 A | Alimente l'ESP32 en démonstration autonome (sans USB) | ≈ 2 USD | À compléter | À commander |

## 2. Puissance

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Moteur brushless | **Flipsky 6354 190 KV à capteurs Hall** (ou 5065/6354, 150-200 KV, à capteurs Hall, axe 8 mm) | 1 | ≈ 15,8 V à 3 000 tr/min ; puissance nominale très supérieure au besoin (≈ 50-100 W) | Moteur pendant la charge, générateur pendant la coupure | ≈ 60 USD | À compléter | À commander |
| Contrôleur BLDC | Module **ZS-X11H** | 1 (+1 de secours conseillé) | 6-60 V, ≈ 400 W, entrées Hall, consigne PWM / analogique, autorisation, sortie impulsions | Commande du moteur | ≈ 12 USD (≈ 24) | À compléter | À commander |
| Alimentation 24 V | **Mean Well LRS-150-24** | 1 | 24 V, 6,5 A, 150 W, protections courts-circuits et surcharge | Le « réseau » | ≈ 25 USD | À compléter | À commander |
| Convertisseur 12 V | Module **LTC3780** abaisseur-élévateur | 1 | Entrée ≈ 5-32 V, sortie réglable 1-30 V, ≈ 80 W | Sortie 12 V stable quelle que soit la tension du bus | ≈ 12 USD | À compléter | À commander |
| Pont redresseur triphasé | Module **SQL50A** (ou MDS) | 1 | 50 A, ≥ 400 V, boîtier à visser | Mode générateur : phases → nœud G | ≈ 5 USD | À compléter | À commander |
| Diodes Schottky | **MBR3045** (30 A, 45 V) + dissipateurs | 3 | Chute ≈ 0,4-0,5 V | D1 (alimentation → bus), D2 (nœud G → bus), D3 (batterie → bus) | ≈ 8 USD | À compléter | À commander |
| Condensateurs du bus | Électrolytiques **2 200 µF 35 V** (105 °C) | 2 | Tenue 105 °C pour la chaleur | Réserve du bus | ≈ 3 USD | À compléter | À commander |
| Relais de frein K1 | Relais automobile **12 V 40 A inverseur** (5 broches, contact 87a fermé au repos) + support | 2 (1 + 1 de secours) | Bobine ≈ 1,8 W | Branche la résistance de freinage au repos | ≈ 8 USD | À compléter | À commander |
| Résistance de freinage | **2,2 Ω 100 W** à boîtier aluminium (type RX24) | 1 | À visser sur une plaque d'aluminium | Frein électrique | ≈ 5 USD | À compléter | À commander |
| Bouton d'arrêt d'urgence | Coup de poing Ø 22 mm à accrochage, **2 contacts NF**, dans un boîtier | 1 | Déverrouillage par rotation | Arrêt d'urgence (EN + bobine de K1) | ≈ 10 USD | À compléter | À commander |
| Interrupteurs DC | Interrupteurs à bascule ≥ 10 A DC | 3 | S1 « réseau », S2 « bus moteur », S3 « batterie » | Coupure simulée, isolement | ≈ 12 USD | À compléter | À commander |
| Fusibles | Porte-fusibles lame + fusibles 10 A, 3 A, 5 A | 3 + rechanges | — | F1, F2, F3 | ≈ 6 USD | À compléter | À commander |
| Charges d'essai | Lampe **LED 12 V 5 W** ; résistance **15 Ω 25 W** à boîtier aluminium | 1 + 1 | 5 W et ≈ 9,6 W sous 12 V | Charge « critique » à maintenir pendant la coupure | ≈ 6 USD | À compléter | À commander |
| Câblage | Fil 1,5 et 2,5 mm² souple, cosses, borniers à vis, connecteurs **MT30**/XT60, gaine thermo | lot | — | Bus, phases, frein | ≈ 20 USD | À compléter | À commander |
| Boîtier électrique | Boîtier plastique **IP54** ≈ 300 × 200 × 120 mm | 1 | — | Protège l'électronique de la poussière | ≈ 12 USD | À compléter | À commander |

**Sous-total électronique et puissance : ≈ 240 USD.**

## 3. Batterie de comparaison (essai E8)

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Cellules Li-ion | **18650 de marque** (Samsung 25R, LG HG2, Sony VTC5 ou équivalent), achetées chez un vendeur sérieux | 4 | 3,6 V, ≈ 2,5 Ah, ≈ 47 g | Batterie 4S ≈ 37 Wh | ≈ 20 USD | À compléter | À commander |
| BMS | **BMS 4S** 10-20 A avec équilibrage | 1 | Coupures surcharge, décharge profonde, court-circuit | Sécurité de la batterie | ≈ 6 USD | À compléter | À commander |
| Chargeur | Chargeur CC/CV **16,8 V 2 A** | 1 | — | Charge hors du banc | ≈ 8 USD | À compléter | À commander |
| Support | Support 4 × 18650 à souder (courant ≤ 2 A ici) | 1 | — | Tient les cellules | ≈ 4 USD | À compléter | À commander |
| Sac ignifugé | Sac de charge pour batteries | 1 | — | Charge et stockage | ≈ 10 USD | À compléter | À commander |

**Sous-total batterie : ≈ 50 USD.**

## 4. Mécanique

| Pièce | Référence / matière | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Disque d'inertie | Acier **S235 ou S275**, brut Ø 210 × 22 mm, fini Ø 200 × 20 mm, alésage Ø 20 H7, rainure 6 mm | 1 | ≈ 4,9 kg fini | Stocke l'énergie | ≈ 50 USD (matière ≈ 10 + usinage) | Atelier d'usinage : à compléter | À commander |
| Arbre | Acier **C45** rectifié Ø 20 h6 × 250 mm, rainure de clavette | 1 | — | Porte le disque | ≈ 15 USD | Atelier : à compléter | À commander |
| Clavette et bagues | Clavette 6 × 6 × 28 mm ; 3 **bagues d'arrêt** Ø 20 à vis (2 de part et d'autre du disque, 1 sur le palier haut) | 1 + 3 | — | Fixation du disque | ≈ 5 USD | À compléter | À commander |
| Paliers | **UCF204** (palier à bride carrée, 4 trous, insert Ø 20 mm à vis de blocage) | 2 | Roulement étanche graissé, rotule d'alignement | Guidage de l'arbre | ≈ 14 USD | À compléter | À commander |
| Accouplement | **Accouplement à mâchoires** (araignée élastomère) D30-D40, alésages 8 × 20 mm | 1 (+1 araignée de rechange) | Tolère un petit désalignement | Moteur → arbre | ≈ 8 USD | À compléter | À commander |
| Plaque de base | Acier 350 × 350 × 10 mm | 1 | ≈ 9,6 kg | Fond du carter, support du palier bas | ≈ 25 USD | À compléter | À commander |
| Plaque haute | Acier 350 × 350 × 8 mm | 1 | ≈ 7,7 kg | Couvercle du carter, support du palier haut et du moteur | ≈ 20 USD | À compléter | À commander |
| Anneau de carter | Tube acier **Ø 273 × 6,3 mm** (DN 250), tronçon de 80 mm | 1 | ≈ 3,4 kg | Paroi du carter | ≈ 15 USD (chute) | À compléter | À commander |
| Tiges de serrage | Tiges filetées **M12 classe 8.8** × 200 mm + écrous + rondelles | 4 | — | Serrent les plaques sur l'anneau | ≈ 8 USD | À compléter | À commander |
| Support moteur | Plaque d'aluminium 6 mm + 3 entretoises M5 × 50 | 1 | — | Tient le moteur au-dessus du palier haut | ≈ 10 USD | À compléter | À commander |
| Capot d'accouplement | Tôle perforée ou tube polycarbonate | 1 | — | Protège l'accouplement tournant | inclus | Fablab | À commander |
| Pieds | Pieds antivibratoires M10 Ø 40-50 mm + entretoises (hauteur totale ≥ 60 mm) | 4 | — | Isolent le banc, laissent la place au palier bas | ≈ 8 USD | À compléter | À commander |
| Hublot | Polycarbonate 8 mm, 60 × 60 mm + joint | 1 | — | Visée au tachymètre laser à travers la plaque haute | ≈ 5 USD | À compléter | À commander |
| Marquage | Peinture noire mate (résistante à la chaleur) + ruban aluminium | 1 | — | Marque du TCRT5000 et du tachymètre | ≈ 4 USD | À compléter | À commander |
| Visserie | Vis M10 (paliers), M5, frein filet moyen, rondelles | lot | Zinguée ou inox (air salin) | — | ≈ 10 USD | À compléter | À commander |
| Pièces imprimées | Filament **PETG** (support du TCRT5000, passe-câbles) | ≈ 100 g | — | — | Fablab | Fablab | À compléter |
| Protection individuelle | Lunettes de protection (4), gants de manutention | — | — | Sécurité | ≈ 16 USD | À compléter | À commander |

**Sous-total mécanique : ≈ 210 USD.**

## 5. Budget

| Groupe | Estimation |
|---|---|
| Électronique et puissance | ≈ 240 USD |
| Batterie de comparaison | ≈ 50 USD |
| Mécanique | ≈ 210 USD |
| **Total** | **≈ 500 USD ≈ 88 900 FDJ** |
| Pièces de secours (2ᵉ ESP32, 2ᵉ ZS-X11H, relais, araignée : non comptées ci-dessus) | ≈ + 20 USD |
| Avec 15 % d'imprévus | ≈ 575 USD ≈ 102 200 FDJ |
| Port et douane | À compléter |
| **Budget réel** | **À compléter (factures)** |

## 6. Outillage

| Outil | Usage | Disponible ? | Prix si achat |
|---|---|---|---|
| Tour et fraiseuse (atelier d'usinage) | Disque, arbre, rainures | À compléter (atelier à trouver) | Prestation incluse ci-dessus |
| Perceuse à colonne | Plaques, perçage d'équilibrage | À compléter (fablab ?) | — |
| Tachymètre laser (type DT-2234C) | Vitesse de référence | À compléter | ≈ 15 USD |
| Oscilloscope | Creux de tension à la coupure (E7), K_e (E1) | À compléter (université) | — |
| Multimètre | Tous les essais | À compléter | — |
| Pince ampèremétrique DC | Vérification des courants | À compléter | ≈ 30 USD |
| Comparateur à cadran + base magnétique | Faux-rond du disque, alignement de l'accouplement | À compléter | ≈ 20 USD |
| Deux règles d'acier rectifiées ou cornières dressées | Équilibrage statique (couteaux) | À compléter | — |
| Balance (± 1 g jusqu'à 10 kg) et pied à coulisse | Pesée et cotes du disque | À compléter | — |
| Fer à souder, pince à dénuder, sertisseuse de cosses | Câblage | À compléter | — |
| Imprimante 3D (PETG) | Petits supports | À compléter (fablab) | — |
| Clé dynamométrique | Serrage des paliers et des tiges M12 | À compléter | — |

## Matériel à éviter et pourquoi

| Matériel | Pourquoi on le refuse |
|---|---|
| **Disque de musculation en fonte**, **disque de frein de voiture** | Fonte fragile (rupture sans prévenir), défauts internes invisibles, équilibrage inconnu ; un éclat à 30 m/s est très dangereux |
| Disque imprimé en **PLA** (ou PETG lesté) | Trop léger, peu résistant, fluage à la chaleur de Djibouti (PLA mou dès ≈ 55-60 °C) |
| Disque découpé au chalumeau **sans tournage** | Bord brûlé et irrégulier : balourd et amorces de fissures |
| Moteur à balais type **MY1016** | ≈ 30 W de pertes à vide (estimation) qui videraient le volant en ≈ 40 s ; balais qui s'usent |
| Contrôleur de drone (**ESC sans capteur**) | Décroche au démarrage avec une forte inertie ; frein actif dangereux pour la clavette |
| Alimentation de plus de **24 V** | Augmenterait la vitesse maximale physique au-delà de ≈ 4 560 tr/min, pour laquelle le carter est vérifié |
| **Court-circuit des phases** pour freiner (fonction « brake » du contrôleur) | Courant très fort dans le moteur, échauffement, à-coup sur la clavette |
| Roulements de récupération ou paliers en plastique | Jeu, échauffement, vitesse limite inconnue |
| Cellules 18650 de **récupération** ou sans marque, batterie **sans BMS** | Capacité fausse, risque d'incendie |
| Carter en **plexiglas (PMMA)** seul | Se brise en éclats ; le polycarbonate est réservé au petit hublot, derrière la plaque d'acier |
| Module d'alimentation pour breadboard ou pile 9 V pour la puissance | Ne fournissent pas le courant nécessaire |
