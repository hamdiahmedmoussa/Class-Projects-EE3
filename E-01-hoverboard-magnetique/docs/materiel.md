# Matériel (E-01)

**Tous les prix sont des estimations** de vente en ligne (ordre de grandeur constaté sur les grands sites
de vente de composants), en dollars US, **hors frais de port et de douane**. 1 USD ≈ 177,7 FDJ (franc
arrimé au dollar). Aucun fournisseur à Djibouti n'a été vérifié : colonne « Où » = **à compléter**
quand l'équipe aura trouvé. Aucun achat n'a été fait (11/12/2026) : tout est **« À commander »**, sauf ce
que le fablab ou l'université peut prêter (à compléter).

Statuts possibles : À commander / Commandé / Reçu / Fablab (prêté).

## 1. Électronique et mesure embarquée

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Carte ESP32 | ESP32-DevKitC (ESP32-WROOM-32) | 2 | 3,3 V, PWM LEDC, I²C, ESP-NOW | Planche / banc + télécommande | ≈ 16 USD | À compléter | À commander |
| Mesure tension / courant | Module **INA226** | 1 | I²C, bus jusqu'à 36 V, shunt ± 81,92 mV | Puissance consommée | ≈ 5 USD | À compléter | À commander |
| Shunt externe | Shunt **50 A / 75 mV** (1,5 mΩ) | 1 | À remplacer sur le module (le shunt d'origine de 0,1 Ω ne passe que 0,8 A) | Mesure du courant fort | ≈ 8 USD | À compléter | À commander |
| Capteur de distance | Module **VL6180X** | 1 | Temps de vol, 0-100 mm, pas 1 mm, I²C | Hauteur de lévitation de la planche | ≈ 6 USD | À compléter | À commander |
| Centrale inertielle | Module **MPU-6050** (ou équivalent ICM-42688 / BMI160) | 1 | Gyroscope 3 axes, I²C | Rotation (lacet) de la planche | ≈ 3 USD | À compléter | À commander |
| Capteur infrarouge réflectif | Module **TCRT5000** (sortie numérique) | 2 (+1) | Détecte un repère blanc sur fond noir | Vitesse de chaque rotor | ≈ 2 USD | À compléter | À commander |
| Sonde de température | **DS18B20** étanche (inox) | 3 | −55 à +125 °C, ± 0,5 °C, bus 1-Wire | Plaque, moteur 1, moteur 2 | ≈ 6 USD | À compléter | À commander |
| Capteur de force + amplificateur | Cellule 5 kg (barre) + **HX711** | 1 | 24 bits | Enregistrement automatique de la portance (banc) | ≈ 6 USD | À compléter | À commander |
| Régulateur 5 V | Module abaisseur **MP1584** (ou Mini-360) | 2 | Entrée jusqu'à ≈ 24 V, 5 V / ≈ 2 A | ESP32 et servos depuis la LiPo | ≈ 4 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 56 USD** | | |

Petit matériel supposé disponible au fablab (à confirmer) : fils Dupont, résistances (4,7 kΩ), bouton
poussoir NF, LED, buzzer, plaque d'essai.

## 2. Propulsion

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Moteur brushless | Type **2814** ou **3508**, **600 à 800 KV** | 3 (2 + 1 de rechange) | Couple ≥ 0,25 N·m en pointe, ≈ 25-30 A, arbre ou embase de fixation à vis, 3-4S | Fait tourner les rotors | ≈ 75 USD | À compléter | À commander |
| Contrôleur (ESC) | **40 A**, firmware **BLHeli_32 ou AM32** de préférence (BLHeli_S accepté) | 3 (2 + 1) | 2-4S, entrée PWM 1 000-2 000 µs, frein désactivable, sens de rotation réglable | Pilote les moteurs | ≈ 60 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 135 USD** | | |

## 3. Aimants

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Aimant néodyme | Bloc **N42, 20 × 10 × 5 mm**, aimanté dans l'épaisseur (5 mm), revêtement **NiCuNi** | 24 (2 × 8 + 8 de rechange ou rotor 3) | Br ≈ 1,3 T, ≈ 7,5 g, T max ≈ 80 °C | Rotors | ≈ 30 USD | À compléter | À commander |
| Option Halbach | Mêmes blocs | + 32 | | Rotor Halbach (amélioration) | ≈ 35 USD (non compté) | | Plus tard |

Vérifier à réception : masse de chaque aimant (± 0,1 g), sens d'aimantation (dans l'épaisseur), pas
d'éclat dans le revêtement.

## 4. Plaques conductrices

| Pièce | Référence | Qté | Caractéristiques utiles | Rôle | Prix estimé | Où | Statut |
|---|---|---|---|---|---|---|---|
| Tôle d'aluminium | **1050 ou 1060** (aluminium pur ≥ 99,5 %), 3 mm, 1 000 × 500 mm | 1 | σ ≈ 3,5 × 10⁷ S/m, ≈ 4 kg | Arène 500 × 500 + plaque de banc 250 × 250 + chutes pour E0 | ≈ 40 USD | À compléter (atelier de chaudronnerie ?) | À commander |
| Tôle de cuivre | **Cu-ETP (C11000)** ou Cu-DHP, 3 mm, 250 × 250 mm | 1 | σ ≈ 5,8 × 10⁷ S/m, ≈ 1,7 kg | Plaque de banc (comparaison E5) | ≈ 50 USD | À compléter | À commander |
| Option : arène en cuivre | Cu-ETP 3 mm, 500 × 400 mm | 1 | ≈ 5,4 kg | Arène si E5 montre un vrai gain | ≈ 150 USD (non compté) | | Plus tard |
| Tube de cuivre et tube d'aluminium | Ø intérieur ≥ 22 mm, ≈ 30 cm | 1 + 1 | | Essai E0 (chute freinée) | ≈ 10 USD (compté en mécanique) | Quincaillerie / plombier | À commander |
| **Sous-total** | | | | | **≈ 90 USD** | | |

## 5. Énergie

| Pièce | Référence courante | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Batterie LiPo | **3S 2 200 mAh, ≥ 30C**, prise XT60 + prise d'équilibrage | 2 | 11,1 V, ≈ 185 g, ≈ 24 Wh | Planche | ≈ 50 USD | À compléter | À commander |
| Chargeur équilibreur | Type **B6** / ISDT / SkyRC, avec son alimentation | 1 | Charge équilibrée 1-6S, mode stockage | Charge sûre des LiPo | ≈ 40 USD | À compléter | À commander |
| Sac ignifugé LiPo | « LiPo safe bag » | 1 | | Charge et rangement | ≈ 10 USD | À compléter | À commander |
| Alimentation du banc | Alimentation à découpage **12 V / 30 A (360 W)**, type S-360-12 | 1 | Réglage fin de la tension, protection court-circuit | Banc (phases 1-2) | ≈ 30 USD | À compléter | À commander |
| Coupe-batterie | Interrupteur à manette **100 A DC** (type marine) | 1 | | Arrêt d'urgence du banc | ≈ 12 USD | À compléter | À commander |
| Connectique | XT60 (10 paires), porte-fusible + fusibles **40 A** (lame ATC ou MIDI), câble silicone 12 AWG (2 m) et 14 AWG (2 m), gaine thermo, condensateurs 1 000 µF / 25 V low ESR | lot | | Câblage de puissance | ≈ 25 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 167 USD** | | |

## 6. Mécanique

| Pièce | Référence | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Où | Statut |
|---|---|---|---|---|---|---|---|
| Filament **PETG** | 1,75 mm, 1 kg | 1 | Tient ≈ 80 °C (le PLA ramollit vers 55-60 °C) | Disques des rotors, châssis, supports | ≈ 25 USD | À compléter | À commander |
| Tube aluminium | 6061 (ou 6063), Ø ext. ≈ 106 mm, paroi 3 mm, 10 cm | 1 | | Frettes des rotors (tranches de 8 mm) | ≈ 20 USD | À compléter | À commander |
| Disques de couvercle | Tôle aluminium 1,5 mm (+ tôle acier 1,5 mm pour l'essai du fer arrière) | 1 + 1 | | Couvercle des rotors | compté dans les chutes | | À commander |
| Polycarbonate | Plaque **4 mm**, ≈ 0,5 m² | 1 | Résiste aux chocs (pas de plexiglas, qui éclate) | Carter du banc, parois de l'arène | ≈ 40 USD | À compléter | À commander |
| Cadre du banc | Profilés aluminium 20 × 20 (ou bois dur), équerres | lot | Rigide, non magnétique de préférence | Banc de mesure | ≈ 30 USD | À compléter | À commander |
| Élévateur de laboratoire | Plateau ≈ 200 × 200 mm, course ≥ 50 mm | 1 | Réglage fin de la hauteur | Monte la plaque sous le rotor (démarrage loin de la plaque) | ≈ 35 USD | À compléter (labo de physique ?) | À commander |
| Visserie | **Inox A2/A4 ou laiton** M3/M4, frein filet moyen | lot | Peu ou pas magnétique, ne rouille pas | Assemblage | ≈ 15 USD | À compléter | À commander |
| Colle époxy | Bi-composant prise lente (24 h), tenue ≥ 80 °C | 1 | | Aimants et frettes | ≈ 10 USD | À compléter | À commander |
| **Sous-total** | | | | | **≈ 175 USD** (tubes de l'essai E0 inclus dans la marge) | | |

## 7. Mesure et sécurité

| Pièce | Référence | Qté | Rôle | Prix estimé | Où | Statut |
|---|---|---|---|---|---|---|
| Balance | Balance de cuisine **5 kg / 1 g**, plateau plastique de préférence | 1 | Portance (demandée par le dossier) | ≈ 10 USD | À compléter | À commander |
| Tachymètre laser | Type **DT-2234C** (sans contact, avec pastilles réfléchissantes) | 1 | Vérifie la vitesse lue par l'ESP32 | ≈ 15 USD | À compléter | À commander |
| Wattmètre | Wattmètre RC 150 A à afficheur | 1 | Vérifie l'INA226 | ≈ 12 USD | À compléter | À commander |
| Thermomètre infrarouge | −50 à +380 °C | 1 | Plaque, moteurs, aimants (attention : le métal brillant fausse la lecture, viser un ruban adhésif noir) | ≈ 15 USD | À compléter | À commander |
| Lunettes de protection | EN 166, polycarbonate | 4 | Tous les présents pendant les essais | ≈ 20 USD | À compléter | À commander |
| Seau de sable | | 1 | Feu de LiPo | ≈ 5 USD | | À commander |
| **Sous-total** | | | | **≈ 77 USD** | | |

À emprunter si possible (à compléter) : multimètre, pied à coulisse, jeu de cales d'épaisseur,
dynamomètre 5 N, oscilloscope (signaux PWM), extincteur adapté (CO2 ou poudre) dans la salle d'essai.

## 8. Phase 5 (déplacement)

| Pièce | Référence | Qté | Rôle | Prix estimé | Statut |
|---|---|---|---|---|---|
| Servo | **MG90S** (engrenages métal) | 2 | Inclinaison des supports moteur | ≈ 8 USD | À commander (plus tard) |

## 9. Budget

| Poste | Estimation |
|---|---|
| Électronique | ≈ 56 USD |
| Propulsion | ≈ 135 USD |
| Aimants | ≈ 30 USD |
| Plaques | ≈ 90 USD |
| Énergie | ≈ 167 USD |
| Mécanique | ≈ 175 USD |
| Mesure et sécurité | ≈ 77 USD |
| Phase 5 | ≈ 8 USD |
| **Total** | **≈ 738 USD ≈ 131 100 FDJ** |
| **Total + 15 % d'imprévus** | **≈ 850 USD ≈ 151 000 FDJ** |
| Options (arène en cuivre ≈ 150 USD, rotor Halbach ≈ 35 USD) | non comptées |
| Frais de port et de douane | **À compléter** |
| Budget disponible et qui paie | **À compléter** |
| **Budget réel** (factures) | **À compléter** |

## 10. Outillage nécessaire

| Outil | Usage | Disponible ? |
|---|---|---|
| Imprimante 3D réglée pour le PETG (plateau ≥ 120 × 120 mm) | Disques des rotors, châssis | À compléter (fablab) |
| Fer à souder ≥ 60 W, étain, flux | Câbles 12 AWG, XT60, shunt | À compléter |
| Multimètre | Tensions, continuité | À compléter |
| Scie à métaux ou tronçonneuse, lime, perceuse à colonne | Frettes, couvercles, plaques | À compléter |
| Tour (si disponible) | Frettes et couvercles plus précis, ou rotor tout aluminium | À compléter |
| Pied à coulisse, cales d'épaisseur, réglet | Contrôle des pièces, hauteurs | À compléter |
| Balance de précision 0,1 g | Tri des aimants (équilibrage) | À compléter (labo de chimie ?) |

## 11. Matériel à éviter, et pourquoi

| À éviter | Pourquoi |
|---|---|
| **Plaque en acier, tôle galvanisée, inox magnétique** | Ferromagnétique : les aimants s'y collent au lieu d'être repoussés |
| **Alliages d'aluminium 5083 / 5754 (marine) ou 6061** pour la plaque | Conduisent 1,5 à 2 fois moins bien que l'aluminium pur : plus de puissance pour la même portance (bons pour la structure, pas pour la plaque) |
| **PLA** | Ramollit vers 55-60 °C : un rotor ou un châssis laissé au soleil à Djibouti se déforme |
| **PETG pour la frette** | Marge trop faible face à la force centrifuge à la vitesse maximale (voir `calculs.md`) |
| **Aimants seulement collés** | Jusqu'à ≈ 255 N par aimant à la vitesse maximale : la colle seule ne suffit pas |
| **Aimants en ferrite** | ≈ 3 fois moins de champ : portance insuffisante |
| **Aimants sans revêtement** ou revêtement abîmé | Le néodyme rouille vite dans l'air salin et s'effrite |
| **Moteurs de plus de ≈ 1 000 KV** (moteurs de petits drones de course) | Vitesse à vide trop élevée pour le rotor (> 12 000 tr/min en 3S) |
| **Moteur 2212 ≈ 920 KV** | À la limite du courant demandé (≈ 16-25 A sur aluminium) ; acceptable seulement pour les premiers essais à vide |
| **Moteurs à balais** | Balais qui s'usent, étincelles, vitesse moins bien maîtrisée |
| **Batteries 4S ou plus** | Vitesse maximale à vide trop élevée (≈ 11 800 tr/min avec 700 KV) |
| **Module INA219** tel quel | Shunt de 0,1 Ω : ≈ 3,2 A au maximum, il grillerait |
| **Capteurs à effet Hall linéaires (SS49E) pour mesurer le champ des aimants au contact** | Saturent vers quelques dizaines de mT ; il faut un teslamètre |
| **Plexiglas (PMMA) pour le carter** | Éclate en morceaux coupants sous un choc ; le polycarbonate se déforme sans casser |
| **Batterie LiPo bas de gamme sans prise d'équilibrage** | Impossible de charger chaque élément correctement : risque de feu |
| **Balance à plateau en acier** près du rotor | Attirée par les aimants : mesure faussée (mettre une entretoise non magnétique d'au moins 10 cm) |
| **Vis en acier ordinaire près des aimants** | Attirées, rouillent ; utiliser inox A2/A4 ou laiton |
