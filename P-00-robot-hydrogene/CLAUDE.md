# Projet P-00 : le robot autonome à hydrogène vert

Projet principal de la promotion Electric Engineering 3 (Université de Djibouti), sur 3 ans
(2026-2027 à 2028-2029). Encadrants : Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh (« Mme », pas « Dr »).
Équipe : toute la promotion, répartition chez le coordinateur (**aucun nom dans ce dépôt public**).
Langue : **français**, explications simples, étape par étape.

## Ce qui a été promis (dossier de présentation)
Station soleil + vent → batterie → électrolyseur → hydrogène stocké en **hydrures métalliques** ;
robot à roues, **deux bras et deux mains** imprimés en 3D, **pile à combustible PEM**, supercondensateurs
+ batterie tampon ; il évite les obstacles, calcule son énergie, **revient avant la panne** et **fait son
plein avec ses mains** ; freinage récupératif. Mesures : rendement de chaque conversion, autonomie,
énergie de freinage, précision du retour et du raccordement. Faisabilité : ambitieuse.
Année 1 : station + chaîne H₂ sur banc + 1er bras/main. Année 2 : base, 2 bras, pile à bord, 1er plein.
Année 3 : navigation, gestion d'énergie, retour et raccordement automatiques.

## État (11/12/2026)
Dossier de conception écrit (README 18 rubriques + docs/). **Rien de commandé, aucun essai.**
Programmes écrits : station (25/12/2026), roues (27/12/2026), énergie à bord, bras et Raspberry Pi (28/12/2026).
Tous les chiffres sont des estimations.
Relecture du 19/12/2026 : calculs refaits et justes ; précisions sur l'électrolyseur (100 W dans la pile
≈ 120 W système), la traction moyenne et l'énergie par mètre (≈ 28 Wh/km en mission) ; câble batterie du
robot 6 mm².

## Décisions prises (ne pas reposer la question sans raison nouvelle)
- **Plein = échange de cartouches d'hydrures (~20 NL)** par les mains, raccords **auto-obturants**.
  Transfert de gaz station → hydrures du robot écarté (refroidissement long).
- Électrolyseur **PEM** qui délivre le H₂ **sous pression** (critère éliminatoire : plateau LaNi₅ ≈ 2,6 bar
  à 35 °C). Sécheur avant les hydrures. Eau déminéralisée (lien U-01).
- Pile PEM **≈ 100 W** (charge moyenne ≈ 25 W) ; hybride : pile → diode idéale → DC-DC CC/CV 13,6 V →
  bus 12,8 V **LiFePO₄ 10 Ah** ; hacheur de freinage au-dessus de 14,8 V.
- Bras : rail 6 V par bras, abaisseur limité à 10 A + **3 × 350 F** en série (100 F rejetés : ESR).
- Station 12 V : **2 × 100 Wc**, MPPT, éolienne de démo (non comptée dans le bilan), **LiFePO₄ 100 Ah**.
- Base différentielle (2 motoréducteurs 12 V à codeur ≥ 1,8 N·m, roues 150 mm + 2 folles), châssis
  profilés alu, masses lourdes en bas, 0,5 m/s max, masse ≈ 20 kg.
- Calcul : Raspberry Pi 5 (ROS 2, Nav2, slam_toolbox, ArUco) + 4 ESP32 (traction, énergie, bras ×2,
  le code des bras vient d'E-02) + ESP32 station. Mesure : **INA226** (pas INA219).
- Niveau H₂ = comptage Faraday sur le courant de la pile + pesée au plein (la pression d'un hydrure ne
  donne pas le niveau).
- Interdits : LiPo, PLA, bouteille 200 bar, électrolyseur maison/HHO, compresseur, MQ-8 seul comme sécurité.

## Chiffres clés (estimations, `docs/calculs.md`)
≈ 20 NL/h de H₂ pour 25 W ; 20 NL ≈ 1,8 g ≈ 25 Wh utiles ; 4 cartouches ≈ 4 h (exigence ≥ 2 h) ;
électrolyse ≈ 5,5 Wh/NL ; rendement électricité → électricité ≈ 22 % ; max 120 NL sur le site
(salle ≥ 30 m³) ; budget ≈ 10 965 USD (≈ 1,95 M FDJ), ≈ 13 700 USD avec imprévus. 1 USD ≈ 177,7 FDJ ;
kWh ≈ 0,28 $ ≈ 50 FDJ (Africa Energy Portal, 2022).

## Programme de la station (écrit le 25/12/2026, jamais essayé sur une carte)
`firmware/station_energie/` : logique pure dans `hydrogene.h` (sécurité, seuils) et `energie.h` ; détail : README, rubrique 10.0. Compilation ESP32 (carte 4.0.0) réussie le 25/12/2026 : vrai montage 439 686 octets (33 %), simulation 386 110 octets (29 %) ; tests de la logique réussis.
Tests : `tests/test_station.cpp`, exécutés par le compilateur ; **les relancer après toute modification**. `HYDROGENE_AUTORISE` reste à `false`
tant que S0 n'est pas réussi : ne jamais le changer dans le dépôt. Pas de Wi-Fi, `config.h` publié.

## Programme des roues (écrit le 27/12/2026, jamais essayé)
`firmware/robot_traction/` : logique pure dans `traction.h` ; détail : README, rubrique 10.0 bis. Compilation ESP32 (carte 4.0.0) réussie : vrai robot 364 143 octets (27 %), simulation 354 567 octets (27 %) ; tests de la logique réussis.
`appliquerMoteurs()` est la seule fonction qui commande les moteurs. Valeurs publiées à garder : `MODE_SIMULATION true`, `ETALONNAGE_FAIT false`,
`VITESSE_MAX 0.2f`. Tests : `tests/test_traction.cpp`, exécutés par le compilateur ; **les relancer après toute modification**.
Câblage : 10 kΩ vers la masse sur GPIO 32 et 33, pare-chocs NF en série, BNO085 en mode RVC sur GPIO 13 (pas sur l'I²C).

## Énergie à bord, bras, Raspberry Pi (écrits le 28/12/2026, jamais essayés)
- `firmware/robot_energie/` : logique pure dans `bord.h`. Vrai robot 360 029 octets (27 %), simulation 339 301 octets (25 %).
  Garder `MODE_SIMULATION true` et `HYDROGENE_AUTORISE false`. Une personne arme (bouton 3 s) ; le Pi ne peut que suspendre et relancer.
- `firmware/robot_bras/` : repris de E-02 + `mouvement.h`. Vrai bras 319 993 octets (24 %), simulation 318 137 octets (24 %).
- `logiciel/robot_ros2/` : paquet ROS 2 Jazzy `robot_p00`. Décisions **sans ROS** (`mission.py`, `retour.py`, `accostage.py`, `echange.py`) ; nœuds `pont`, `chef`, `camera`.
  Ubuntu 24.04 fournit OpenCV 4.6 : garder les deux façons d'appeler ArUco. `positions.json` est vide exprès : échange refusé jusqu'à l'essai R7.
- Tests lancés par GitHub à chaque envoi : `tests/test_bord.cpp`, `tests/test_bras.cpp`, `tests/test_balises.cpp`, `logiciel/robot_ros2/tests/` (dont `essai_ros.py`, vrais nœuds).

## Option « viens » (écrite le 28/12/2026, idée de Hamdi, jamais essayée)
- `firmware/gant_robot/` (copie de E-02 + UWB), `firmware/robot_balises/` (`balises.h` pur), `robot_p00/gant.py` (filtre à particules), `robot_p00/venir.py`.
- UWB **RYUW122** (guide des commandes REYAX) et pas GPS. `config.h` avec `CLE_UWB` : **jamais publié** (seuls dossiers de P-00 dans ce cas).
- Garder : 0,3 m/s vers une personne, arrêt à 0,8 m, un geste ne lève jamais une urgence, tour complet avant de partir, demi-tour si la distance augmente.
- `PaquetGant` est commun à E-02 et P-00 : changer les trois copies ensemble. Le drone Tello (E-06) ne peut pas porter cette option.

## Sécurité
Aucun hydrogène sans encadrant ni procédure écrite signée (essai S0). Lieu des essais H₂ : réponse de
l'université attendue (question 2 du dossier). Électrovannes NF, arrêt d'urgence matériel, détecteur
certifié, essais en extérieur / abri ouvert.

## À compléter (demander au coordinateur / à l'équipe)
Budget réel et payeur ; matériel du fablab et des labos ; fournisseurs et prix à Djibouti ; lieu de la
station et des essais H₂ ; dates des présentations ; choix des modèles exacts (électrolyseur, pile,
cartouches : demander des devis et vérifier les fiches).

## Prochaines étapes
1. Faire valider le dossier et la procédure de sécurité par les encadrants (S0).
2. Demander des devis électrolyseur / pile / cartouches en vérifiant les critères de `docs/materiel.md` § 7.
3. Commencer sans hydrogène : carte de mesure INA226 (M1), station solaire (ST1), kit pédagogique (H1).
4. Essayer `firmware/station_energie/` en simulation sur un ESP32 seul, puis M1, ST1 et ST2 (sans hydrogène).

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
