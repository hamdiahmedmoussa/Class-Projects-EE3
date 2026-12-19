# Matériel de la batterie de sable (E-10)

**Tous les prix sont des estimations** (prix en ligne courants en 2026, en dollars US, convertis à
1 USD ≈ 177,7 FDJ), **hors frais de port et de douane**. Aucun article n'est commandé : le statut de chaque
ligne est **« À commander »**. Les fournisseurs à Djibouti et les prix réellement payés sont **à compléter**
à la réception (colonne « Prix payé »), pour le budget réel du rapport.

Avant de commander : demander au fablab et aux laboratoires de l'université ce qui existe déjà
(alimentation de laboratoire, panneau solaire, extincteur, balance, multimètre, thermomètre infrarouge,
outillage). Chaque article prêté est retiré du budget. **À compléter.**

## 1. Électronique et mesure

| N° | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| 1 | ESP32 DevKitC (ESP32-WROOM-32) | 1 | 3,3 V, Wi-Fi, 2 bus SPI, UART2 libre | Lit les capteurs, régule, enregistre, gère les sécurités logicielles | ≈ 8 USD | À commander | à compléter |
| 2 | Module MAX31855 (thermocouple K) | 7 (6 + 1 de rechange) | Lecture SPI, résolution 0,25 °C, plage −200 à +1 350 °C, compensation de soudure froide intégrée, détecte thermocouple ouvert ou en court-circuit | Convertit chaque thermocouple T1 à T6 en température | ≈ 35 USD | À commander | à compléter |
| 3 | Thermocouple K gainé inox, **jonction isolée** (« ungrounded ») | 7 (6 + 1) | Gaine inox Ø 3 mm, longueur 300 mm (T1 à T4) et 150 mm (T5, T6), tenue ≥ 800 °C, câble fibre de verre | Mesure de la température dans le sable, sur le fil et dans l'air de sortie | ≈ 35 USD | À commander | à compléter |
| 4 | Sonde DS18B20 étanche (gaine inox) | 4 (3 + 1) | −55 à +125 °C, ± 0,5 °C, bus 1-Wire | Air ambiant, air d'entrée, paroi extérieure | ≈ 8 USD | À commander | à compléter |
| 5 | Wattmètre Peacefair **PZEM-017** + **shunt 50 A / 75 mV** | 1 | Courant continu 0,05-300 V, RS485 Modbus RTU, mesure U, I, P et énergie (Wh). Alimentation du module : vérifier sur la fiche du modèle reçu | Mesure l'énergie électrique fournie au sable | ≈ 25 USD | À commander | à compléter |
| 6 | Module MAX485 (TTL ↔ RS485) | 2 (1 + 1) | 5 V ; si alimenté en 5 V, mettre un pont diviseur sur RO vers l'ESP32 (ou prendre un module 3,3 V type MAX3485) | Relie l'ESP32 au PZEM-017 | ≈ 2 USD | À commander | à compléter |
| 7 | Module microSD (SPI) + carte 16 Go | 1 | Vérifier que le module **libère MISO** quand il n'est pas sélectionné (sinon il bloque les MAX31855) | Journal CSV des mesures | ≈ 8 USD | À commander | à compléter |
| 8 | Convertisseur abaisseur 12 V → 5 V | 1 | ≥ 1 A | Alimente l'ESP32 et les modules depuis le 12 V | ≈ 3 USD | À commander | à compléter |
| 9 | Petits composants | 1 lot | Transistors NPN (BC337 ou 2N2222), résistances 1 kΩ, 4,7 kΩ, 10 kΩ, LED, bouton poussoir, borniers à vis, plaque à souder | Commande des relais statiques, tirages, bouton d'arrêt logiciel | ≈ 8 USD | À commander | à compléter |
| 10 | Boîtier électrique IP54 (ou boîtier imprimé en PETG) + presse-étoupes | 1 | ≈ 20 × 15 × 8 cm | Protège l'électronique de la poussière et du sel ; placé **à plus de 1 m** du réservoir | ≈ 10 USD | À commander | à compléter |
| | **Sous-total** | | | | **≈ 142 USD** | | |

## 2. Puissance et sécurité électrique

| N° | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| 11 | Relais statique **DC-DC** 40 A (type « SSR-40DD ») | 2 | Commande 3-32 V continu, charge 5-60 V continu. Un 40 A pour 10 A : marge contre l'échauffement (beaucoup de copies vendues en ligne sont surévaluées) | Coupe ou laisse passer le courant de chauffe (circuit A, circuit B), piloté par l'ESP32 | ≈ 16 USD | À commander | à compléter |
| 12 | Dissipateur pour relais statique | 2 | Aluminium, ≈ 80 × 50 mm, pâte thermique | Évacue la chaleur du relais statique | ≈ 10 USD | À commander | à compléter |
| 13 | **Contacteur pour courant continu**, bobine 12 V | 1 | Contacts ≥ 30 A sous ≥ 60 V continu (vérifier le pouvoir de coupure **en continu** sur la fiche). À défaut : contacteur alternatif 3 pôles avec les 3 pôles câblés **en série** pour couper le continu | Coupure matérielle commandée par le thermostat indépendant | ≈ 20 USD | À commander | à compléter |
| 14 | Thermostat **REX-C100** version **entrée K, 0-1 300 °C, sortie relais** (pas la version 0-400 °C ni la sortie « SSR ») + thermocouple K gainé (T7) | 1 | Alimentation 230 V alternatif, relais de sortie 3 A | Coupure de sécurité indépendante de l'ESP32 | ≈ 20 USD | À commander | à compléter |
| 15 | Interrupteur-sectionneur pour **courant continu** (type sectionneur photovoltaïque) | 1 | 2 pôles, ≥ 32 A, tension continue ≥ 60 V (souvent 1 000 V DC) | Arrêt d'urgence manuel, coupe le + et le − de la source | ≈ 15 USD | À commander | à compléter |
| 16 | Porte-fusibles 10 × 38 + fusibles **gPV 15 A** | 2 porte-fusibles + 6 fusibles | Fusibles prévus pour le courant continu photovoltaïque | Protège les câbles de chaque circuit | ≈ 15 USD | À commander | à compléter |
| 17 | Câble solaire 4 mm² (rouge + noir) | 2 × 5 m | Isolation double, tenue UV, 90-120 °C | Liaison source → coffret de puissance | ≈ 15 USD | À commander | à compléter |
| 18 | Câble silicone 2,5 mm² (tenue ≈ 200 °C) ou câble à gaine fibre de verre | 4 m | Pour les 30 derniers cm avant les bornes céramique | Liaison coffret → bornes du fil chauffant | ≈ 6 USD | À commander | à compléter |
| 19 | Cosses à sertir (non isolées près du chaud), gaine thermorétractable, colliers | 1 lot | Cosses en cuivre étamé, M5 / M6 | Connexions sûres et serrées | ≈ 6 USD | À commander | à compléter |
| 20 | Bouton « marche » (contact NO) + bouton « arrêt » coup-de-poing (contact NF) | 1 + 1 | 12 V, 1 A | **Auto-maintien du contacteur** : après une coupure, le courant ne revient pas tout seul | ≈ 6 USD | À commander | à compléter |
| | **Sous-total** | | | | **≈ 129 USD** | | |

## 3. Chauffage

| N° | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| 21 | Fil **Kanthal A1** Ø 1,2 mm | 10 m | 1,28 Ω/m (résistivité 1,45 µΩ·m), tenue jusqu'à 1 400 °C ; 2 × 2,3 m chauffants + queues froides + rechange | Résistance chauffante, 2 circuits de ≈ 2,95 Ω | ≈ 15 USD | À commander | à compléter |
| 22 | Perles isolantes en céramique (stéatite ou alumine) | ≈ 500 | Trou ≥ 1,5 mm, longueur ≈ 8-10 mm, tenue ≥ 1 000 °C | Isolent électriquement le fil du sable et de la cage, gardent le fil souple | ≈ 20 USD | À commander | à compléter |
| 23 | Bornier en céramique (stéatite) 2 voies | 2 (+1) | Tenue ≥ 450 °C, vis laiton ou inox | Raccord fil Kanthal ↔ câble silicone, hors du sable | ≈ 6 USD | À commander | à compléter |
| | **Sous-total** | | | | **≈ 41 USD** | | |

## 4. Restitution de la chaleur

| N° | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| 24 | Tube de **cuivre recuit** Ø 12 × 1 mm (couronne) | 5 m | Se cintre à la main avec un ressort ; 3,6 m dans le sable | Échangeur : l'air se réchauffe en traversant la spirale | ≈ 30 USD | À commander | à compléter |
| 25 | Soufflante brushless 12 V à haute pression, type **Wonsmart WS7040** | 1 | Pression maximale de l'ordre de 4 kPa, entrée PWM et sortie tachymètre (à vérifier sur la fiche du modèle exact) | Pousse l'air ambiant dans le tube malgré les pertes de charge (≈ 1 kPa) | ≈ 25 USD | À commander | à compléter |
| 26 | Alimentation 12 V / 3 A | 1 | Bloc fermé, sortie régulée | Soufflante, bobine du contacteur, convertisseur 5 V | ≈ 10 USD | À commander | à compléter |
| 27 | Module MOSFET à commande logique (ou IRLZ44N + résistances) | 1 | Seulement si la soufflante reçue n'a pas d'entrée PWM | Variation de vitesse de la soufflante | ≈ 3 USD | À commander | à compléter |
| 28 | Raccords : tuyau silicone haute température Ø int. 12 mm (1 m), colliers inox, tube acier de sortie (≈ 50 cm) | 1 lot | Le silicone **seulement côté froid** (entrée) ; sortie chaude en métal | Relie la soufflante au tube ; dirige l'air chaud | ≈ 8 USD | À commander | à compléter |
| 29 | Filtre d'entrée (grille + mousse) | 1 | Démontable, lavable | Arrête la poussière avant la soufflante | ≈ 2 USD | À commander | à compléter |
| | **Sous-total** | | | | **≈ 78 USD** | | |
| option | Anémomètre à hélice | 1 | Pour une gaine ≥ Ø 50 mm | Contrôle du débit (la **méthode du sac**, gratuite, suffit : voir `essais.md`, E9) | ≈ 20 USD | Optionnel | à compléter |

## 5. Réservoir et isolation

| N° | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| 30 | Marmite en **inox** ≈ 20 L | 1 | Ø intérieur ≈ 28 cm, hauteur ≈ 30 cm, sans poignées en plastique ; ≈ 3 kg | Récipient du sable | ≈ 30 USD | À commander | à compléter |
| 31 | Enveloppe : tôle d'acier roulée ou fût de récupération **non galvanisé**, Ø ≈ 50-57 cm | 1 | Propre (aucun reste d'huile ou de produit chimique) | Enferme l'isolant, protège du soleil, de la poussière et des chocs | ≈ 15 USD | À commander | à compléter |
| 32 | Couverture en fibres **bio-solubles (AES)**, 128 kg/m³, 25 mm | ≈ 2,2 m² (1 rouleau) | Tenue ≈ 1 100 °C, `k` ≈ 0,06-0,10 W/(m·K) vers 300 °C | Isolant côté chaud (5 cm = 2 épaisseurs) | ≈ 45 USD | À commander | à compléter |
| 33 | **Laine de roche** haute densité (≥ 100 kg/m³), panneaux de 50 mm | ≈ 2 m² | Tenue ≥ 600-750 °C selon le produit, `k` ≈ 0,04-0,05 W/(m·K) à température modérée | Isolant côté froid (5 cm) | ≈ 20 USD | À commander | à compléter |
| 34 | Tiges filetées inox M6 (2 × 1 m), écrous et rondelles inox, fil inox Ø 1 mm (10 m) | 1 lot | Inox A2 | Cage qui tient les couches chauffantes, les thermocouples et la spirale | ≈ 15 USD | À commander | à compléter |
| 35 | Peinture haute température (blanche ou aluminium) | 2 bombes | Tenue ≥ 300 °C | Protège l'enveloppe de la rouille et du soleil | ≈ 12 USD | À commander | à compléter |
| 36 | Cornières acier, poignées, visserie | 1 lot | | Pieds (pas de bois) et poignées de transport | ≈ 10 USD | À commander | à compléter |
| 37 | Manchons de passage (tube acier Ø 15-20 mm), mastic réfractaire | 1 lot | | Passages des fils, sondes et tubes à travers l'isolant et le couvercle | ≈ 5 USD | À commander | à compléter |
| 38 | Sable local (≈ 30 kg avant tri), sacs, tamis 1 mm et 0,2 mm | 1 lot | Origine du sable à noter (plage, oued) | Matériau de stockage | ≈ 10 USD | À commander | à compléter |
| | **Sous-total** | | | | **≈ 162 USD** | | |

## 6. Sécurité et instruments de mesure

| N° | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (total) | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| 39 | Gants contre la chaleur **EN 407** (chaleur de contact niveau ≥ 2) | 2 paires | Manchettes longues | Manipulation près des parties chaudes | ≈ 20 USD | À commander | à compléter |
| 40 | Lunettes de protection | 3 | | Tamisage, découpe de l'isolant, essais | ≈ 6 USD | À commander | à compléter |
| 41 | Masques FFP2 | 20 | | Poussière de silice, fibres isolantes | ≈ 10 USD | À commander | à compléter |
| 42 | Extincteur **CO₂ 2 kg** | 1 | Adapté aux feux d'origine électrique | Sécurité incendie (peut-être déjà disponible : à vérifier) | ≈ 40 USD | À commander | à compléter |
| 43 | Couverture anti-feu | 1 | | Étouffer un début de feu, protéger une personne | ≈ 10 USD | À commander | à compléter |
| 44 | Thermomètre infrarouge | 1 | Plage jusqu'à ≥ 550 °C, émissivité réglable | Température de la paroi extérieure et des sorties | ≈ 20 USD | À commander | à compléter |
| 45 | Peson électronique 40 kg | 1 | ± 10 g | Masse du sable (≈ 20 kg) et des pièces ; le réservoir rempli (≈ 45-50 kg) dépasse sa portée | ≈ 8 USD | À commander | à compléter |
| 46 | Balance de cuisine 5 kg | 1 | ± 1 g | Masse volumique, humidité, capacité thermique du sable | ≈ 8 USD | À commander | à compléter |
| 47 | Bouteille isotherme inox (thermos) 1 L | 1 | Large goulot | Calorimètre pour l'essai E2 | ≈ 8 USD | À commander | à compléter |
| 48 | Ruban de balisage, panneaux « CHAUD - NE PAS TOUCHER » | 1 lot | | Interdire l'approche pendant et après les essais | ≈ 5 USD | À commander | à compléter |
| | **Sous-total** | | | | **≈ 135 USD** | | |

## 7. Sources d'énergie (si l'université ne les prête pas)

| N° | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé | Statut | Prix payé |
|---|---|---|---|---|---|---|---|
| 49 | Alimentation de laboratoire 0-30 V / 0-10 A | 1 | Limitation de courant réglable, affichage U et I | Essais contrôlés E3 à E9 | ≈ 70 USD | À demander (prêt) ou à commander | à compléter |
| 50 | Panneau solaire ≈ 330 Wc (60 cellules, U_mp ≈ 32 V, I_mp ≈ 10 A, U_co ≈ 38-40 V) + câbles MC4 | 1 | Relever l'étiquette du panneau reçu : la longueur du fil Kanthal en dépend (`calculs.md`, §3.4) | Charge solaire directe, essai E10 | ≈ 110 USD | À demander (prêt) ou à commander | à compléter |

## Budget récapitulatif (estimation)

| Poste | Prix estimé |
|---|---|
| 1. Électronique et mesure | ≈ 142 USD |
| 2. Puissance et sécurité électrique | ≈ 129 USD |
| 3. Chauffage | ≈ 41 USD |
| 4. Restitution | ≈ 78 USD |
| 5. Réservoir et isolation | ≈ 162 USD |
| 6. Sécurité et instruments | ≈ 135 USD |
| **Total, alimentation et panneau prêtés** | **≈ 687 USD ≈ 122 000 FDJ** |
| 7. Alimentation de laboratoire + panneau, si achetés | ≈ 180 USD |
| **Total, tout acheté** | **≈ 867 USD ≈ 154 000 FDJ** |
| Imprévus conseillés (+ 15 %) | ≈ 100 à 130 USD |
| Frais de port et de douane | À compléter |
| **Budget réel (factures)** | **À compléter** |

Le budget baisse d'environ 80 à 100 USD si l'extincteur, la balance, le thermomètre infrarouge et les gants
existent déjà à l'université (à vérifier).

## Outillage nécessaire (à emprunter au fablab si possible : disponibilité à compléter)

| Outil | Usage |
|---|---|
| Multimètre avec mesure de faible résistance (et, si possible, mégohmmètre 500 V) | Résistance des circuits (≈ 2,95 Ω), isolement fil / marmite (> 1 MΩ) |
| Fer à souder, étain | Cartes électroniques |
| Pince à sertir pour cosses non isolées | Connexions de puissance |
| Cintreuse à ressort pour tube Ø 12 mm, coupe-tube | Spirale de cuivre |
| Perceuse, forets métal, scie cloche (Ø 20 et 40 mm) | Passages dans la marmite, le couvercle et l'enveloppe |
| Cisaille à tôle, lime, gants de manutention | Enveloppe |
| Tournevis, clés plates M6 / M8 | Montage |
| Cutter à lame longue, règle métallique | Découpe de l'isolant (dehors, masque FFP2) |
| Seaux, bassine, tamis | Préparation du sable |
| Four ou étuve à 120 °C (ou petit four de cuisine réservé au projet) | Séchage du sable, essai E2 |
| Imprimante 3D (PETG) | Boîtier électronique, supports de carte (jamais près du réservoir) |
| Chronomètre (téléphone), sacs poubelle 50 L | Méthode du sac pour le débit d'air |

## Matériel à éviter, et pourquoi

| Matériel | Pourquoi on le refuse |
|---|---|
| Seau, fût ou tôle **galvanisés** | Le zinc fond à 419 °C et dégage des fumées toxiques (fièvre des fondeurs) dès qu'il est chauffé fort |
| Fibre céramique **réfractaire** (RCF, « laine céramique » classique) | Classée cancérogène catégorie 1B (règlement européen CLP). On prend des fibres **AES bio-solubles** |
| Polystyrène, mousse polyuréthane | Fondent ou brûlent bien en dessous de 300 °C, fumées toxiques |
| Laine de verre côté chaud | Son liant et la fibre ne tiennent qu'autour de 250 °C : seulement acceptable du côté froid |
| Câble isolé PVC (ou PTFE) dans les zones chaudes | Le PVC ramollit vers 70-105 °C et dégage du chlore en brûlant ; le PTFE dégage des fumées toxiques au-dessus de ≈ 260 °C |
| Domino ou bornier en plastique près du réservoir | Fond, puis court-circuit ou arc |
| Thermistances CTN, DS18B20 ou thermocouples sans gaine dans le sable | Limités à ≈ 125-150 °C, ou fragiles |
| Thermocouple à **jonction reliée à la gaine** (« grounded ») | La gaine touche la marmite reliée à la terre : le MAX31855 signale un défaut « court-circuit à la masse » et les mesures deviennent fausses |
| Module MAX6675 | Limité à 1 024 °C (acceptable) mais moins précis, et ne détecte pas les courts-circuits : on garde le MAX31855 |
| INA219 (26 V max) / INA226 (36 V max) sur le panneau | La tension à vide d'un panneau (≈ 38-45 V) les détruit |
| Relais automobile, interrupteur pour courant alternatif | Ne coupent pas sûrement un courant continu de 10 A sous 30-40 V : l'arc ne s'éteint pas |
| Fusibles de voiture (lame) | Limités à 32 V continu |
| Régulateur de charge / batterie entre le panneau et le fil | Inutile : le fil est branché directement sur le panneau (`calculs.md`, §3.4) |
| Ventilateur de PC | Ne fournit que quelques dizaines de pascals : aucun débit à travers 4 m de tube de 10 mm |
| Eau ou huile comme fluide de restitution | L'eau se transforme en vapeur sous pression dans un tube à 300 °C ; l'huile chaude est inflammable |
| **PLA** pour toute pièce imprimée | Ramollit vers 55-60 °C : il se déforme déjà au soleil de Djibouti. PETG au minimum, et jamais sur le réservoir |
| Bois au contact des parties chaudes (pieds, plateau) | Se carbonise lentement vers 150-200 °C, risque de feu couvant |
| Sable de plage **non lavé** | Le sel attaque l'inox, le cuivre et le fil ; l'argile et les débris organiques fument et sentent |
| Couvercle étanche, récipient fermé | L'humidité résiduelle devient de la vapeur sous pression : le couvercle a **toujours** un évent |
