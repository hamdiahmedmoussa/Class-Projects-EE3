# Matériel du robot autonome à hydrogène vert (P-00)

> **Tous les prix sont des estimations** (ordre de grandeur des prix en ligne, hors transport et
> douane), en dollars US et en francs de Djibouti (1 USD ≈ 177,7 FDJ). Aucun devis n'a été demandé et
> aucun fournisseur à Djibouti n'est encore identifié : colonnes « Fournisseur » et « Prix payé »
> **à compléter** à la commande. Statut de toutes les lignes : **À commander**, sauf si le fablab ou
> l'université possède déjà la pièce (à vérifier : colonne « Fablab ? »).
>
> Les pièces « hydrogène » (électrolyseur, pile, cartouches, raccords) font environ les deux tiers du
> budget et leurs prix varient beaucoup selon le fabricant : **demander au moins deux devis** et
> vérifier la fiche technique avant tout achat.

## 1. Station de production (année 1)

| # | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|---|---|
| S1 | Panneau solaire monocristallin 100 Wc, 12 V nominal | 2 | Voc ≈ 22 V, Isc ≈ 6 A chacun (fiche à vérifier) | Production solaire (200 Wc au total) | ≈ 160 | À commander |
| S2 | Régulateur de charge **MPPT** 12 V, ≥ 20 A, profil LiFePO₄ | 1 | Tension d'entrée max > 2 × Voc si panneaux en série ; sinon > Voc | Charge la batterie au meilleur point des panneaux | ≈ 120 | À commander |
| S3 | Petite éolienne de démonstration 12 V (« 300-400 W ») + régulateur **avec charge de délestage** | 1 | Régulateur qui freine / dérive l'énergie quand la batterie est pleine | Démonstration soleil + vent | ≈ 300 | À commander |
| S4 | Batterie **LiFePO₄ 12,8 V 100 Ah** avec BMS intégré | 1 | 1,28 kWh, BMS avec coupure en surchauffe | Stockage tampon de la station | ≈ 350 | À commander |
| S5 | **Électrolyseur PEM** (pédagogique de grande taille ou générateur d'hydrogène de laboratoire) | 1 | ≈ 100-150 W, débit ≈ 20 NL/h, **H₂ délivré sous pression** (≥ 5 à 10 bar souhaité, voir § 7), alimentation en eau déminéralisée, O₂ évacué à part | Produit l'hydrogène | ≈ 2 500 (fourchette 1 500-4 000) | À commander (devis) |
| S6 | Sécheur à dessiccant + filtre pour H₂ | 1 | Compatible avec la pression de l'électrolyseur | Enlève l'eau avant les hydrures (l'eau les abîme) | ≈ 80 | À commander |
| S7 | Cartouche de résine déminéralisante + conductimètre de poche | 1 + 1 | Conductivité de sortie conforme à la fiche de l'électrolyseur | Prépare l'eau de l'électrolyseur | ≈ 60 | À commander |
| S8 | Capteur de pression 0-30 bar, sortie 0,5-4,5 V, compatible H₂ (inox) | 3 | 2 à la station, 1 sur le robot | Mesure et sécurité | ≈ 75 | À commander |
| S9 | Électrovanne **normalement fermée** 12 V, compatible H₂ | 3 | Se ferme si le courant est coupé (sécurité positive) | Coupure automatique (station et robot) | ≈ 180 | À commander |
| S10 | Raccords à bague inox 316, tube inox 1/8" ou 6 mm, vannes manuelles | lot | Pression de service ≥ 2 × pression maximale du circuit | Circuit hydrogène | ≈ 250 | À commander |
| S11 | Soupape de sûreté tarée + détendeur | 1 + 1 | Tarage sous la pression max des cartouches | Protection contre la surpression | ≈ 150 | À commander |
| S12 | Bac de refroidissement + petite pompe 12 V | 1 | Bain d'eau autour des cartouches pendant le remplissage | Évacue la chaleur d'absorption | ≈ 40 | À commander |
| S13 | Coffret IP65, sectionneur DC, porte-fusibles, câbles, cosses | lot | Coffret ventilé, à l'ombre | Protection poussière et sel | ≈ 150 | À commander |
| S14 | ESP32 + module carte micro-SD + horloge RTC (DS3231) | 1 | | Mesures et sécurité de la station | ≈ 20 | À commander |

**Sous-total station ≈ 4 435 USD ≈ 788 000 FDJ (estimation).**

## 2. Mesure (années 1 à 3)

| # | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|---|---|
| M1 | Module **INA226** (I²C, bus jusqu'à 36 V, 16 bits) + shunts externes 75 mV (20 A et 50 A) | 10 + 6 | 16 adresses I²C possibles ; courant **bidirectionnel** | Puissance et énergie de chaque conversion | ≈ 90 | À commander |
| M2 | Balance de précision 0,01 g, portée ≥ 1 kg | 1 | | Pesée des cartouches (masse de H₂ stockée) | ≈ 50 | À commander |
| M3 | Charge électronique DC ≈ 150 W | 1 | Mode courant constant | Courbes de la pile sur banc | ≈ 80 | À commander (fablab ?) |
| M4 | Sondes de température DS18B20 étanches | 6 | | Cartouches, pile, batteries, coffret | ≈ 15 | À commander |
| M5 | Anémomètre à impulsions | 1 | | Vitesse du vent au niveau de l'éolienne | ≈ 30 | À commander |

**Sous-total mesure ≈ 265 USD ≈ 47 000 FDJ (estimation).** Multimètre, pince ampèremétrique et
oscilloscope : à emprunter au laboratoire (**à compléter** : ce qui est disponible).
L'ensoleillement peut être mesuré avec le matériel du projet U-09 (banc photovoltaïque) si les deux
projets se coordonnent.

## 3. Sécurité

| # | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|---|---|
| SEC1 | **Détecteur d'hydrogène portable certifié** avec alarme | 1 | Seuils d'alarme en % de la LII | Détection fiable, recherche de fuites | ≈ 300 | À commander |
| SEC2 | Modules MQ-8 (capteur H₂ bon marché) | 3 | Préchauffage, dérive : **indication seulement** | Alarme et coupure automatique (en plus du SEC1) | ≈ 15 | À commander |
| SEC3 | Extincteur adapté (CO₂ ou poudre) | 1 | | Feu électrique / batterie | ≈ 50 | À vérifier sur place |
| SEC4 | Lunettes de protection, gants | lot | | Essais | ≈ 30 | À commander |
| SEC5 | Boutons d'arrêt d'urgence « coup de poing » | 3 | Contact normalement fermé | Station, banc, robot | ≈ 30 | À commander |
| SEC6 | Produit de recherche de fuites (eau savonneuse spéciale) | 1 | | Contrôle des raccords | ≈ 10 | À commander |

**Sous-total sécurité ≈ 435 USD ≈ 77 000 FDJ (estimation).**

## 4. Robot (années 1 à 3)

### 4.1 Énergie à bord

| # | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|---|---|
| R1 | **Pile à combustible PEM refroidie par air ≈ 100 W** avec son contrôleur (vanne de purge, ventilateur) | 1 | Tension de sortie, débit, pression d'entrée et **température max** à vérifier sur la fiche | Produit l'électricité du robot | ≈ 2 000 (fourchette 1 500-2 500) | À commander (devis) |
| R2 | Kit pédagogique réversible (petit électrolyseur + petite pile) | 1 | Quelques watts | Apprendre et mesurer en année 1 sans risque | ≈ 250 | À commander |
| R3 | **Cartouches d'hydrures métalliques ≈ 20 NL** | 6 | Masse ≤ 0,5 kg souhaitée (à vérifier : les mains doivent les porter) ; pression et température max du fabricant | 4 à bord + 2 à la station | ≈ 1 500 (≈ 150-400 pièce) | À commander (devis) |
| R4 | Détendeur basse pression + manomètre | 1 | Pression de sortie = pression d'entrée exigée par la pile | Alimente la pile | ≈ 120 | À commander |
| R5 | **Raccords rapides auto-obturants** compatibles H₂ (côté cartouche et côté support) | 6 | Se ferment des deux côtés quand on les sépare | Échange de cartouche sans fuite | ≈ 360 | À commander |
| R6 | Diode idéale (ou Schottky 30 A) | 1 | | Empêche le courant de revenir dans la pile | ≈ 15 | À commander |
| R7 | Convertisseur DC-DC 300 W, **CC/CV** réglable (sortie 13,6 V, limitation de courant) | 1 | Entrée compatible avec la plage de tension de la pile | Pile → bus 12,8 V | ≈ 40 | À commander |
| R8 | Batterie **LiFePO₄ 12,8 V 10 Ah** avec BMS | 1 | Accepte la charge en freinage (dans les limites du BMS) | Batterie tampon | ≈ 90 | À commander |
| R9 | Supercondensateurs **2,7 V 350 F** (ESR ≈ 3 mΩ) + 2 cartes d'équilibrage 3S | 6 + 2 | 2 bancs de 3 cellules (117 F, 8,1 V max) | Pointes de courant des bras | ≈ 65 | À commander |
| R10 | Abaisseur 12 → 6 V réglable, **limitation de courant**, ≥ 10 A | 2 | Un par bras | Rail 6 V des servos | ≈ 50 | À commander |
| R11 | MOSFET de puissance + résistance 10 Ω 50 W sur radiateur | 1 | | Hacheur de freinage (si le bus dépasse 14,8 V) | ≈ 15 | À commander |

### 4.2 Base mobile

| # | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|---|---|
| R12 | Motoréducteur 12 V à codeur, ≈ 100 tr/min, couple **nominal** ≥ 1,8 N·m | 2 | Voir `calculs.md` § 6 | Traction | ≈ 100 | À commander |
| R13 | Variateur double demi-pont BTS7960 (43 A) | 2 | Freinage récupératif possible (commande synchrone) | Commande des moteurs | ≈ 20 | À commander |
| R14 | Roues 150 mm caoutchouc + moyeux, 2 roues folles | 2 + 2 | | Roulement | ≈ 50 | À commander |
| R15 | Profilés aluminium 2020 / 2040, équerres, plaque de fond | lot | Alu : ne rouille pas dans l'air salin | Châssis | ≈ 120 | À commander |

### 4.3 Calcul, capteurs et communication

| # | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|---|---|
| R16 | **Raspberry Pi 5** 8 Go + alimentation 5 V 5 A (abaisseur) + carte micro-SD + refroidisseur actif | 1 | | Ordinateur embarqué (navigation, vision) | ≈ 130 | À commander |
| R17 | Caméra Raspberry Pi Camera Module 3 | 1 | | Vision, marqueurs d'accostage | ≈ 30 | À commander |
| R18 | LiDAR 2D 360° (RPLIDAR C1 ou LDROBOT LD19) | 1 | Portée ≥ 8 m | Carte et obstacles | ≈ 80 | À commander |
| R19 | Centrale inertielle BNO085 (mode série « RVC » : broches P0 et P1 accessibles) | 1 | | Cap et inclinaison (alerte basculement) | ≈ 25 | À commander |
| R20 | Capteurs de distance laser VL53L1X | 4 | Portée ≈ 4 m, I²C (adresses à changer au démarrage) | Obstacles proches, accostage | ≈ 40 | À commander |
| R21 | Pare-chocs à microrupteurs | 4 | Contact NF, montés en série | Dernier filet de sécurité | ≈ 5 | À commander |
| R22 | ESP32 (même modèle que E-02) | 4 | | Traction, énergie, bras gauche, bras droit | ≈ 40 | À commander |

### 4.4 Bras, mains et accostage

| # | Pièce | Qté | Caractéristiques utiles | Rôle | Prix estimé (USD) | Statut |
|---|---|---|---|---|---|---|
| R23 | Bras + main (servos, PCA9685, visserie), conception du projet E-02 | 2 | Voir `E-02-bras-main/docs/materiel.md` | Saisir, porter, échanger les cartouches | ≈ 500 | À commander |
| R24 | Filament **PETG** | 3 kg | Le PLA ramollit vers 55-60 °C | Mains, bras, supports, cônes d'accostage | ≈ 75 | À commander |
| R25 | Fusibles, sectionneur, câble silicone, connecteurs XT60, arrêt d'urgence | lot | | Câblage du robot | ≈ 80 | À commander |
| R26 | Contacts d'accostage à ressort (laiton), cône de guidage, marqueurs ArUco imprimés | lot | | Raccordement à la station | ≈ 30 | À commander |

**Sous-total robot ≈ 5 830 USD ≈ 1 036 000 FDJ (estimation).**

### Option « viens » (le robot rejoint le gant)

| Pièce | Quantité | Remarque | Prix |
|---|---|---|---|
| Module UWB REYAX **RYUW122** (3,3 V, commandes par port série) | 3 | 2 sur le robot, 1 sur le gant ; en prévoir 1 de rechange | **À compléter** (devis) |
| ESP32 | 2 | Un sur le robot, un sur le gant | ≈ 20 |
| Gant à 5 capteurs de flexion | 1 | Celui de [E-02](../../E-02-bras-main/docs/gant.md) | Voir E-02 |

Cette option n'est **pas** comptée dans le budget ci-dessous.

## 5. Budget total estimé

| Partie | USD (estimation) | FDJ (estimation) |
|---|---|---|
| Station | ≈ 4 435 | ≈ 788 000 |
| Mesure | ≈ 265 | ≈ 47 000 |
| Sécurité | ≈ 435 | ≈ 77 000 |
| Robot | ≈ 5 830 | ≈ 1 036 000 |
| **Total matériel** | **≈ 10 965** | **≈ 1 948 000** |
| Transport, douane, imprévus (+25 %, hypothèse) | ≈ 2 740 | ≈ 487 000 |
| **Total avec imprévus** | **≈ 13 700** | **≈ 2 435 000** |

Répartition approximative dans le temps :
- **Année 1** (station, banc hydrogène, mesure, sécurité, pile, kit, 2 cartouches, 1 bras) : ≈ 8 400 USD
  ≈ 1,5 million FDJ (hors imprévus).
- **Années 2 et 3** (base, 4 cartouches de plus, 2ᵉ bras, ordinateur, capteurs, accostage) : ≈ 2 565 USD
  ≈ 0,45 million FDJ (hors imprévus).

**Budget réel : à compléter** (budget disponible, qui paie, prix payés, fournisseurs).

## 6. Outillage nécessaire

| Outil | Pour quoi | Disponible ? |
|---|---|---|
| Imprimante 3D acceptant le **PETG** (plateau ≈ 80 °C) | Mains, bras, supports | À compléter (fablab) |
| Scie à métaux / tronçonneuse à profilés, perceuse, taraud M5 | Châssis aluminium | À compléter |
| Fer à souder, gaine thermo, pince à sertir (cosses, XT60) | Câblage | À compléter |
| Multimètre, pince ampèremétrique DC | Mesures | À compléter |
| Oscilloscope | Signaux PWM, pointes de courant | À compléter |
| Clés plates pour raccords à bague, coupe-tube et ébavureur | Circuit hydrogène | À compléter |
| Bouteille d'azote + détendeur (essais d'étanchéité et purges) | Circuit hydrogène | À compléter (laboratoire de chimie ?) |

## 7. Critères de choix éliminatoires (à vérifier sur chaque fiche technique avant achat)

1. **Électrolyseur** : délivre le H₂ à une pression **supérieure à la pression de plateau des cartouches
   à 40 °C** (sinon il ne pourra pas les remplir à Djibouti, voir `calculs.md` § 3.2) ; O₂ évacué
   séparément ; arrêt automatique en cas de manque d'eau ou de surpression.
2. **Cartouches** : pression et température max indiquées, compatibles avec la pression de l'électrolyseur ;
   masse compatible avec la main du robot ; raccord standard.
3. **Pile** : température ambiante maximale de fonctionnement (≥ 40 °C idéalement), pression d'entrée,
   tension de sortie à vide et en charge (pour choisir le DC-DC).
4. **Raccords et tubes** : compatibles hydrogène, pression nominale ≥ 2 × la pression maximale.

## 8. Matériel à éviter et pourquoi

| Matériel | Pourquoi on le refuse |
|---|---|
| Électrolyseur « fait maison » ou générateur « HHO / gaz de Brown » (soude, électrodes en inox dans un bocal) | Produit un **mélange hydrogène + oxygène déjà explosif**, sans séparation : interdit |
| Bouteille de H₂ comprimé à 200 bar | Grande quantité, pression dangereuse, détendeur haute pression : contraire au principe « petites quantités, hydrures » du dossier |
| Électrolyseur à pression atmosphérique + compresseur | Compresser de l'hydrogène soi-même est complexe et dangereux |
| Batteries **LiPo** | Risque d'incendie, vieillissent très vite au-dessus de 40 °C ; LiFePO₄ retenue |
| Batterie plomb-acide | Lourde, sa durée de vie chute fortement avec la chaleur |
| Capteur **MQ-8 utilisé seul** pour la sécurité | Non certifié, dérive, sensible à l'humidité : seulement en complément d'un détecteur certifié |
| **INA219** sur la station | Limité à 26 V : la tension à vide d'une éolienne peut dépasser cette valeur ; INA226 (36 V) retenu |
| Tuyaux en silicone ou PVC pour le circuit sous pression | L'hydrogène traverse et fragilise ces matières ; tube inox (ou tube fourni par le fabricant de la pile pour la basse pression seulement) |
| Aciers à haute résistance pour les pièces sous pression H₂ | Fragilisation par l'hydrogène ; inox 316 retenu |
| Éolienne sans régulateur à délestage | Sans charge, elle s'emballe et peut se détruire |
| **PLA** pour les pièces imprimées | Ramollit vers 55-60 °C (soleil, coffre) ; PETG retenu |
| Pile de 30 W pour le robot | Fonctionnerait toujours à pleine puissance, sans marge dans la chaleur ; gardée seulement pour l'apprentissage (kit R2) |
| Supercondensateurs 100 F pour les bras | ESR trop élevée : la tension tomberait sous 5 V (voir `calculs.md` § 8) |
