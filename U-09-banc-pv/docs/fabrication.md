# Fabrication et montage du banc d'essai photovoltaïque (U-09)

Ordre conseillé : d'abord tout à l'intérieur, sur table (étapes 1 à 4), puis le châssis et la brosse
(étapes 5 à 7), et seulement à la fin l'installation sur le toit (étape 8). Chaque étape se termine par
un essai (voir `essais.md`). Ajouter des photos de chaque étape dans `docs/photos/`.

Aucun plan n'est encore dessiné : les cotes ci-dessous sont des **estimations** à adapter aux panneaux
réellement achetés. Les fichiers de plans (schéma électrique, STL des pièces PETG) iront dans `plans/`
(**À compléter**).

## Étape 1 : le boîtier de mesure sur table (un panneau)

But : refaire le montage du programme d'origine (`suivi-solaire`) avec un seul panneau.

1. Souder les broches des modules (INA219, DS3231, BME280, lecteur microSD) si elles sont livrées à part.
2. Sur plaque d'essai (prototype intérieur seulement) :
   - INA219 : VCC → 3,3 V, GND → GND, SDA → GPIO21, SCL → GPIO22 ;
   - DS18B20 : rouge → 3,3 V, noir → GND, jaune → GPIO4, résistance 4,7 kΩ entre jaune et 3,3 V.
3. Circuit de puissance, **panneau face contre le sol ou couvert d'un carton** :
   panneau + → VIN+ de l'INA219 ; VIN− → résistance de charge 15 Ω 50 W (vissée sur le dissipateur,
   pâte thermique) → panneau − ; panneau − relié aussi au GND de l'ESP32 (**masse commune obligatoire**).
4. Coller la sonde DS18B20 **au centre du dos du panneau** : un point de pâte thermique, puis du ruban
   aluminium par-dessus, puis un petit carré de mousse isolante pour que la sonde mesure le panneau et
   pas l'air.
5. Essais E3 (étalonnage INA219), E4 (sonde) et E5 (une journée au soleil).

## Étape 2 : les quatre voies de mesure

1. Régler les adresses des INA219 avec les cavaliers A0/A1 : **0x40 (P1), 0x41 (P2), 0x44 (P3), 0x45 (P4)**.
   Écrire l'adresse au feutre sur chaque module.
2. Sur le second bus I2C (GPIO32 = SDA, GPIO33 = SCL) : INA219 0x40 pour la cellule de référence,
   INA219 0x41 pour la batterie.
3. Les 4 sondes DS18B20 sur le même fil (bus 1-Wire, GPIO4). Relever l'adresse unique de chaque sonde
   (programme d'exemple « DallasTemperature → Tester ») et l'étiqueter : T1 à T4. Avec plus de 5 m de
   câble au total, remplacer la résistance de rappel par 2,2 kΩ.
4. Les 4 résistances de charge sur le **même** dissipateur à ailettes, sous la grille de protection.
5. Passer de la plaque d'essai à une **plaque à souder** avec borniers à vis : plus de fils Dupont dehors.
6. Essais E6 (intercalibration) et E9 (enregistrement sur carte SD).

## Étape 3 : cellule de référence et mesure de Isc

1. Cellule de référence : + → VIN+, VIN− → − directement (court-circuit permanent à travers le shunt
   de 0,1 Ω de l'INA219). Elle est montée **dans le même plan** que les panneaux (même inclinaison).
2. Pour chaque panneau P1 à P4 : un MOSFET IRLZ44N, **drain sur VIN−** (côté charge), **source sur la masse**,
   grille reliée au GPIO par 100 Ω, et 100 kΩ entre grille et source (le MOSFET reste ouvert si l'ESP32
   redémarre). GPIO : 13 (P1), 14 (P2), 16 (P3), 17 (P4).
3. Essais E7 (Isc) et E8 (cellule de référence).

## Étape 4 : alimentation autonome et boîtier étanche

1. Monter dans le boîtier IP65 : batterie LiFePO4, régulateur de charge, fusibles, interrupteur général,
   convertisseur 12 → 5 V (régler **5,0 V** au multimètre **avant** de brancher l'ESP32).
2. **Masse** : relier la masse de l'électronique au **− de la batterie**. Beaucoup de régulateurs PWM coupent
   le côté − de la sortie « charge » : ne pas y prendre la masse.
3. Fusibles au plus près de la batterie : 5 A (général), 2 A (moteur), 1 A (électronique).
4. Percer le boîtier par le **dessous** uniquement pour les presse-étoupes (la pluie et la poussière
   tombent d'en haut). Poser la membrane respirante.
5. Fixer l'ESP32 et les modules sur des entretoises, la batterie maintenue par une sangle.
6. Essai E10 (bilan énergétique sur 7 jours).

## Étape 5 : le châssis

1. Cadre en cornières : une rangée de 3 panneaux côte à côte (P1, P3, P4) sous la brosse, et à côté,
   hors du trajet de la brosse : P2, la cellule de référence et le panneau d'alimentation.
2. Inclinaison **15° plein sud**, identique pour tous les panneaux. Vérifier avec un inclinomètre (ou
   une application de téléphone) et une boussole.
3. Hauteur sous les panneaux ≥ 30 cm pour que l'air circule (sinon P1 et P2 chauffent davantage que
   dans une vraie installation) et pour loger le boîtier à l'ombre.
4. **Visserie inox A4** partout (air salin). Laisser ≈ 1 cm entre les panneaux de la rangée.
5. Le dissipateur à ailettes des résistances est fixé à l'ombre, ailettes verticales, sous la grille.

## Étape 6 : le refroidissement de P3

1. **Seulement après l'intercalibration** (essai E6), pour connaître l'écart d'origine entre P3 et P1.
2. Nettoyer le dos de P3 à l'alcool. Coller la plaque ou les profilés aluminium avec la colle silicone
   thermoconductrice, ailettes **verticales** (l'air chaud monte). Ne pas couvrir la boîte de jonction.
3. Repositionner la sonde T3 au centre, entre deux ailettes, sous le même type d'isolant que T1.
4. Essai E14.

## Étape 7 : la brosse motorisée

1. Fixer les deux rails V-slot 2040 de 1,8 m le long des bords haut et bas de la rangée, **parallèles**
   (mesurer l'écart aux deux bouts : moins de 1 mm de différence).
2. Chariot : deux plaques d'extrémité imprimées en **PETG** (remplissage ≥ 40 %, 4 périmètres, buse
   240 °C, plateau 80 °C, valeurs à ajuster à l'imprimante), 4 roues en V par plaque, une barre aluminium
   entre les deux qui porte la brosse.
3. Régler la hauteur de la brosse : les poils doivent **effleurer** le verre (≈ 2 mm d'écrasement), pas
   appuyer fort.
4. Motoréducteur et poulie motrice à un bout du rail du haut, poulie de renvoi et tendeur à l'autre bout ;
   courroie GT2 attachée au chariot. Capot PETG au-dessus du moteur (soleil et poussière).
5. Fins de course IP67 aux deux extrémités de la zone de parking (le chariot se range **hors des
   panneaux** pour ne pas leur faire d'ombre). Rappel 10 kΩ vers 3,3 V sur GPIO34 et GPIO35.
6. DRV8871 : IN1 → GPIO25, IN2 → GPIO26, alimentation moteur par le fusible 2 A **et l'interrupteur
   d'arrêt d'urgence**.
7. Essais E11 (mécanisme à vide) puis E12 (efficacité d'un passage).

## Étape 8 : installation sur le toit

1. **Autorisation de l'université** pour le toit et une année complète (question n° 4 posée aux
   enseignants dans le dossier de présentation) : **À compléter**.
2. Monter à au moins deux, jamais seul, avec l'accord des encadrants ; pas près du bord sans garde-corps.
3. Lester le châssis (≈ 100 kg au minimum, réparti, estimation : calculs § 11) ou le fixer selon les consignes des services techniques.
4. Câbles attachés au châssis avec des colliers résistants aux UV ; aucun câble qui traîne sur le toit.
5. Abri du BME280 : pile d'assiettes imprimées en PETG **blanc**, à l'ombre, à ≈ 1 m du toit, loin des
   résistances chaudes.
6. Contrôle final : toutes les mesures arrivent sur la page web, la carte SD écrit, la brosse fait un
   aller-retour complet. Début de la campagne (E15, E16).

## Réglages à noter

| Réglage | Valeur de départ | Valeur retenue après essai |
|---|---|---|
| Inclinaison des panneaux | 15° plein sud | À compléter |
| Tension de sortie du convertisseur | 5,0 V | À compléter |
| Écrasement de la brosse | ≈ 2 mm | À compléter |
| Vitesse du chariot (PWM du DRV8871) | ≈ 0,1 m/s | À compléter |
| Durée maximale d'un trajet avant alarme | 25 s | À compléter |
| Seuil de nettoyage `SEUIL_NETTOYAGE_PCT` | 3 % | À compléter |
| Durée du court-circuit pour Isc | 200 ms | À compléter |
