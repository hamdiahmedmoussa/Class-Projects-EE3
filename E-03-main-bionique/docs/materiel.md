# Matériel (E-03)

**Tous les prix sont des estimations** de vente en ligne (ordre de grandeur constaté sur les grands sites
de vente de composants), en dollars US, **hors frais de port et de douane**. 1 USD ≈ 177,7 FDJ (franc
arrimé au dollar). Aucun fournisseur à Djibouti n'a été vérifié : colonne « Où » = **à compléter** quand
l'équipe aura trouvé. Aucun achat n'a été fait (19/12/2026) : tout est **« À commander »**, sauf ce que le
fablab, l'université ou le projet E-02 pourra prêter (à compléter).

Statuts possibles : À commander / Commandé / Reçu / Fablab (prêté) / Emprunté à E-02.

Le système a **deux parties séparées, reliées seulement par radio** (règle de sécurité, README rubrique 13) :
le **brassard** (sur l'utilisateur, sur batterie) et la **main** (sur un support de table, alimentée en 6 V).

## 1. Brassard d'acquisition (porté par l'utilisateur, sur batterie)

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Carte ESP32 | ESP32-DevKitC (ESP32-WROOM-32) | 1 | 240 MHz, ADC1 12 bits, ESP-NOW | Échantillonne, calcule les caractéristiques, reconnaît le geste, envoie à la main | ≈ 8 USD | À compléter | À commander |
| Capteur EMG du commerce | **MyoWare 2.0 Muscle Sensor** (ou DFRobot Gravity « Analog EMG Sensor » d'OYMotion) | 2 | Alimentation 3,3-5 V, électrodes à pression directement sur la carte, sorties signal brut / redressé / enveloppe (à vérifier sur la fiche du modèle acheté) | Canaux 1 (fléchisseurs) et 2 (extenseurs) | ≈ 80 USD (≈ 40 pièce) | À compléter | À commander |
| Électrodes de surface | Électrodes **Ag/AgCl à gel, à pression** (type ECG), Ø ≈ 24 à 50 mm | 3 sachets de 50 | Usage unique, hypoallergéniques | Contact avec la peau (3 par canal) | ≈ 20 USD | À compléter (pharmacie ?) | À commander |
| Câbles d'électrodes | Câble 3 brins blindé, pressions + jack 3,5 mm | 3 | Blindé (moins de 50 Hz capté) | Canal fait maison et électrode de référence | ≈ 10 USD | À compléter | À commander |
| Amplificateur d'instrumentation | **AD623AN** (DIP-8) | 2 (1 de rechange) | Alimentation unique 3-12 V, G = 1 + 100 kΩ/R_G | 1ᵉʳ étage du canal fait maison (canal 3) | ≈ 14 USD | À compléter | À commander |
| Amplificateurs opérationnels | **MCP6004** (DIP-14, 4 amplis rail à rail) | 2 | 1,8-6 V, 1 MHz | V_ref, filtres, gain | ≈ 2 USD | À compléter | À commander |
| Régulateur 3,3 V faible bruit | **MCP1700-3302** (TO-92) | 2 | 250 mA, faible courant de repos | 3,3 V propre pour l'analogique (séparé de celui de l'ESP32) | ≈ 1 USD | À compléter | À commander |
| Composants passifs | Résistances 1 % (220 kΩ, 110 kΩ, 56 kΩ, 24,9 kΩ, 24 kΩ, 15 kΩ, 10 kΩ, 1 kΩ), condensateurs film (100 nF, 22 nF, 10 nF), électrolytiques 10 µF, céramiques 100 nF et 1 µF, ajustable 200 kΩ multitour | lot | Valeurs : `calculs.md` §2.7 | Filtres et gain | ≈ 12 USD | À compléter / fablab | À commander |
| Plaque à pastilles + supports de CI | 7 × 9 cm, supports DIP-8 et DIP-14 | 2 | | Montage du canal fait maison | ≈ 4 USD | Fablab ? | À commander |
| Batterie externe USB | 10 000 mAh, sortie 5 V | 1 | ≈ 37 Wh ; **ne pas utiliser pendant qu'elle charge** | Seule source d'énergie du brassard | ≈ 15 USD | À compléter | À commander |
| Bandes élastiques à scratch | Largeur 40-50 mm | 2 | Lavables | Tenir le brassard et les câbles sur l'avant-bras | ≈ 6 USD | À compléter | À commander |
| LED, bouton, buzzer | 5 mm ; poussoir | 2 + 1 + 1 | | LED « contact douteux », bouton de calibration | — | Fablab (supposé) | À confirmer |
| **Sous-total brassard** | | | | | **≈ 172 USD** | | |

## 2. Main bionique (sur support de table, alimentation 6 V isolée)

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Carte ESP32 | ESP32-DevKitC | 1 | ESP-NOW, I²C | Reçoit les gestes, commande les servos, relaie les données vers le PC | ≈ 8 USD | À compléter | À commander |
| Pilote de servos | **PCA9685** (16 canaux, I²C) | 1 | PWM 50 Hz, 12 bits | Signaux des 5 servos | ≈ 3 USD | À compléter | À commander (ou carte en surplus du pack E-02, à demander) |
| Servos | Servo numérique « 15 kg·cm », engrenages métal, 180°, impulsions 500-2 500 µs (**même modèle que E-02**) | 6 (5 + 1 de rechange) | ≈ 15 kg·cm à 6 V (annoncé), ≈ 55-60 g | Un servo par doigt | ≈ 60 USD (≈ 10 pièce) | À compléter | À commander |
| Alimentation | Bloc secteur **6 V / 6 A**, fiche 5,5 × 2,5 mm | 1 | 36 W, sortie TBTS isolée (marquage CE à vérifier) | Servos | ≈ 15 USD | À compléter | À commander |
| Protection | Porte-fusible + fusibles **5 A temporisés** ; adaptateur jack 5,5 × 2,5 mm vers bornier | 1 + 5 ; 1 | | Coupe en cas de court-circuit ou de blocage prolongé | ≈ 5 USD | À compléter | À commander |
| Arrêt d'urgence | Bouton « coup de poing » Ø 22 mm, contact NF, ≥ 10 A | 1 | Coupe le + des servos | Arrêt immédiat de la main | ≈ 5 USD | À compléter / fablab | À commander |
| Condensateur | 1 000 µF / 16 V | 1 | | Absorbe les pointes de courant des servos | ≈ 1 USD | Fablab ? | À commander |
| Mesure du courant | Module **INA219** + shunt **0,01 Ω 1 W** (remplace le 0,1 Ω d'origine) | 1 | I²C, pas de 1 mA, jusqu'à ± 32 A avec ce shunt | Sécurité (limite), estimation de la force, énergie | ≈ 4 USD | À compléter | À commander |
| Capteurs de force | **FSR 402** (Interlink, Ø 12,7 mm) | 2 | Résistance qui baisse quand on appuie ; ± 10 à 25 % après étalonnage | Bout du pouce et de l'index : régulation de la force | ≈ 14 USD | À compléter | À commander |
| Résistances de mesure FSR | 10 kΩ | 2 | Pont diviseur vers l'ADC1 | Lecture des FSR | — | Fablab | À confirmer |
| Tendons | Fil de pêche **tressé** 30 kg (≈ 0,4 mm) | 1 bobine | Ne s'allonge presque pas | Tendons des doigts | ≈ 8 USD | À compléter | À commander |
| Retour des doigts | Élastique rond Ø 1-2 mm (ou 2ᵉ fil, méthode InMoov) | 1 | | Rouvrir les doigts | ≈ 2 USD | Fablab ? | À commander |
| Visserie et axes | Vis et écrous M3, axes Ø 3 mm (tige acier ou filament 3 mm) | lot | | Articulations, fixation des servos | ≈ 10 USD | À compléter | À commander |
| Filament **PETG** | 1,75 mm | 1 kg | Tient ≈ 75-80 °C (le PLA ramollit vers 55-60 °C) | Main, avant-bras, boîtier du brassard, support | ≈ 25 USD | À compléter | À commander |
| Filament **TPU 95A** | 1,75 mm | 0,5 kg | Souple, adhérent | Embouts des doigts et paume (frottement, `calculs.md` §6.5) | ≈ 20 USD | À compléter | À commander |
| Support de table | Planche ou profilé + pince de table | 1 | | Tenir la main pendant les essais | — | Fablab (supposé) | À confirmer |
| **Sous-total main** | | | | | **≈ 180 USD** | | |

## 3. Instruments de mesure

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Cellule de charge + amplificateur | Cellule en barre **5 kg** + **HX711** | 1 | 24 bits | Cylindre dynamométrique (force de serrage, E5 et E7) | ≈ 6 USD | À compléter | À commander |
| Masses d'étalonnage | 100 g, 500 g, 1 kg, 2 kg (ou bouteilles d'eau pesées) | 1 jeu | | Étalonnage de la cellule et des FSR | — | Fablab / laboratoire | À confirmer |
| Isolateur USB (optionnel) | Module à puce **ADuM4160** (ou équivalent) | 1 | Isole le PC du montage | Seulement si l'on doit un jour relier le brassard au PC par câble | ≈ 20 USD | À compléter | Optionnel |
| Téléphone filmant au ralenti | 240 images/s | 1 | Une image toutes les 4,2 ms | Mesure du délai de réaction (E11) | — | Matériel de l'équipe | — |
| Thermomètre infrarouge ou sonde | | 1 | | Température des servos (E12) | — | Fablab ? | À confirmer |
| **Sous-total mesure** | | | | | **≈ 26 USD** (dont 20 optionnels) | | |

## 4. Outillage nécessaire (à confirmer au fablab)

Imprimante 3D acceptant le PETG (plateau chauffant ≥ 80 °C) et le TPU (extrudeur direct de préférence),
fer à souder, multimètre, pince à dénuder, tournevis, colle cyanoacrylate, pied à coulisse.
**Oscilloscope** : utile pour E0 (sur fantôme, sans personne) ; ne **jamais** le brancher sur le brassard
porté par quelqu'un, sauf oscilloscope portable sur batterie (README rubrique 13). Générateur de fonctions
(E0). Disponibilité : **à compléter**.

## 5. Budget

| Partie | Estimation |
|---|---|
| Brassard | ≈ 172 USD |
| Main | ≈ 180 USD |
| Mesure | ≈ 26 USD |
| **Total** | **≈ 378 USD ≈ 67 200 FDJ** |
| Avec 15 % d'imprévus | **≈ 435 USD ≈ 77 300 FDJ** |

Frais de port et de douane **non compris**. Économies possibles : emprunter la carte PCA9685 en surplus et
les servos de rechange du projet E-02 (à demander), se passer de l'isolateur USB (− 20 USD), ou remplacer un
MyoWare par un 2ᵉ canal fait maison (− ≈ 30 USD, mais plus de travail et de risque).

Budget réel : **à compléter** (factures). Budget disponible et qui paie : **à compléter**.

## 6. Matériel à éviter et pourquoi

| Matériel | Pourquoi on l'évite |
|---|---|
| **Toute alimentation du brassard par le secteur** (chargeur branché, bloc secteur, alimentation de labo, PC sur secteur relié par USB) | La personne porte des électrodes : on ne veut **aucun chemin électrique** entre elle et le réseau 220 V. Brassard sur batterie, liaison radio seulement (rubrique 13). |
| Batterie LiPo nue (sans protection) portée sur le bras | Risque d'incendie en cas de choc ou de court-circuit, et la chaleur de Djibouti aggrave le risque. Une batterie externe USB du commerce a ses protections. |
| Module **AD8232** (moniteur cardiaque) tel quel | Ses filtres sont réglés pour l'ECG (≈ 0,5-40 Hz) : il coupe la plus grande partie de l'EMG. Il faudrait changer des composants CMS. |
| Clones « Muscle Sensor V3 » très bon marché | Qualité variable, demandent une alimentation symétrique (± 9 V avec deux piles 9 V) et ne donnent souvent que l'enveloppe : moins bien pour reconnaître plusieurs gestes. Acceptables seulement en dépannage pour l'ouverture / fermeture. |
| Convertisseur **ADS1115** | 860 échantillons/s au maximum au total : trop lent pour l'EMG brut (il faut 2 000/s par canal). |
| Électrodes sèches ou réutilisables « maison » (pièces de monnaie, papier aluminium) | Contact instable, beaucoup de 50 Hz, et hygiène douteuse. Gel Ag/AgCl à usage unique. |
| Filament **PLA** | Ramollit vers 55-60 °C : une pièce laissée dans une voiture ou au soleil à Djibouti se déforme. |
| Servos SG90 / MG90S (9 g) pour les doigts | Trop faibles (≈ 1,8-2,2 kg·cm) pour serrer un objet : force au bout du doigt ≈ 7 fois plus faible. |
| Alimenter les servos par l'ESP32, la broche 5 V de l'USB ou une pile 9 V | Courants de plusieurs ampères : l'ESP32 redémarre ou grille, la pile 9 V s'effondre. |
| Bloc secteur 12 V | Grillerait les servos (6 V au maximum). |
