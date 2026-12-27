# Fabrication du compteur (U-10)

Ordre : plaque d'essai → version soudée → boîtier PETG → pose par l'électricien. Prendre une photo à
chaque étape (`docs/photos/`, nommer `AAAA-MM-JJ-etape-N.jpg`).

## Étape 1 : prototype sur plaque d'essai (voie courant)

1. **USB débranché.** Placer l'ESP32 à cheval sur la plaque d'essai.
2. Pont de décalage : 10 kΩ entre **3V3** et un point « milieu », 10 kΩ entre ce point et **GND**.
3. Condensateur 10 µF entre le point milieu (+) et GND (−). **Respecter le sens.**
4. Jack femelle : **manchon** → point milieu ; **pointe** → **GPIO34**.
5. Vérifier au multimètre, USB branché, pince débranchée : point milieu ≈ **1,65 V** (entre 1,60 et 1,70 V).
6. Brancher la **SCT-013-030**. Sans câble dans la pince, GPIO34 doit rester ≈ 1,65 V.
7. Copier `config.exemple.h` en `config.h`, changer les mots de passe, `MODE_SIMULATION false`,
   `AMPERE_PAR_VOLT 30`, téléverser. → essai **T3**.

## Étape 2 : premier appareil (rallonge dédoublée)

1. Rallonge **débranchée**. Refermer la pince sur **un seul** conducteur (de préférence la phase,
   couleur selon le câble ; sinon le neutre : le courant est le même).
2. Vérifier que la pince est bien fermée (clic) : un entrefer fausse la mesure.
3. Brancher la rallonge, puis un appareil résistif (bouilloire). Comparer avec la pince multimètre.
4. Calculer `CALIBRATION = courant de référence ÷ courant affiché`, l'écrire dans `config.h`,
   téléverser. → essais **T4**, **T5**.

**Réglage :** si le courant affiché reste **nul ou presque nul** avec un appareil branché, la pince entoure les deux
conducteurs ; si la valeur est très faible, vérifier le jack (pointe / manchon).

## Étape 3 : voie tension (version 2)

1. Deuxième pont de décalage (ou le même point milieu) avec son condensateur.
2. Sortie de l'adaptateur 9 V AC : un fil → 220 kΩ → **GPIO35** ; 10 kΩ entre GPIO35 et le point
   1,65 V ; l'autre fil de l'adaptateur → point 1,65 V.
3. **Avant de brancher sur l'ESP32**, adaptateur branché : mesurer au multimètre (calibre AC) la tension
   alternative entre GPIO35 et le point milieu : elle doit être ≈ 0,4 à 0,55 V efficace. Si elle dépasse
   0,6 V, augmenter 220 kΩ (ex. 270 kΩ).
4. `AVEC_TENSION true` dans `config.h` (README, rubrique 10), puis essais **T6**, **T7**.

## Étape 4 : version soudée

1. Plaque à pastilles ≈ 70 × 50 mm. Disposer : ESP32 sur barrettes femelles (remplaçable), jacks au
   bord, ponts de décalage près des jacks, DS3231 en I²C (SDA GPIO21, SCL GPIO22, VCC 3V3).
2. **Souder la résistance de charge de 18 Ω directement entre les deux pattes du jack de la
   SCT-013-000** : elle doit être présente dès que la pince est branchée.
3. Repérer clairement les jacks : « 30 A / 1 V » et « 100 A + 18 Ω » (ne pas les inverser : la
   SCT-013-030 branchée sur le jack à 18 Ω donnerait une mesure fausse ; le réglage `AMPERE_PAR_VOLT`
   doit correspondre au jack utilisé).
4. Contrôler chaque soudure à la loupe ; continuité au multimètre ; aucun court-circuit 3V3-GND.
5. Refaire l'essai **T3**, puis passer une fine couche de **vernis de tropicalisation** (pas sur les
   jacks ni les barrettes).

## Étape 5 : boîtier en PETG

- Dimensions intérieures proposées : ≈ 100 × 70 × 35 mm (à ajuster à la plaque réelle).
- Fond avec 4 plots pour la plaque (vis M3), 2 trous de fixation murale.
- Côté : passe-fil pour le câble de la pince ; découpe pour le câble USB ; trou de 5 mm pour la LED.
- Aérations : fentes en **chicane** sur deux côtés opposés (l'air passe, la poussière moins).
- **Réglages d'impression PETG (point de départ)** : buse 230-245 °C, plateau 70-80 °C, couche 0,2 mm,
  3 périmètres, remplissage 20-25 %, ventilateur 30-50 %, vitesse ≈ 40-50 mm/s. Ajuster selon
  l'imprimante du fablab (présence à confirmer).
- Couvercle à clipser ou vissé ; étiquette « Ne pas ouvrir le tableau – pince posée par un électricien ».

## Étape 6 : pose au tableau (électricien uniquement)

Préalables : accord écrit de l'occupant, électricien qualifié présent, encadrant présent.

1. L'électricien **coupe le disjoncteur général** et **vérifie l'absence de tension**.
2. Il referme la SCT-013-000 (déjà branchée au boîtier, donc avec sa résistance) autour de la **phase**
   de l'arrivée, après le disjoncteur général, sans déplacer les conducteurs.
3. Le câble de la pince sort par un passage existant, sans être écrasé par la porte du tableau.
4. Le boîtier est fixé à l'extérieur du tableau ; le chargeur USB sur une prise voisine.
5. L'électricien referme le tableau et rétablit le courant. Contrôle : affichage cohérent avec la pince
   multimètre de l'électricien. → essai **T8**.

Arrivée **triphasée** : une pince par phase (3 pinces, 3 entrées ADC1 : GPIO34, 36, 39) : à prévoir
seulement si le logement pilote est en triphasé (à compléter).
