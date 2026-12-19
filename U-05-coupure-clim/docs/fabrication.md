# Fabrication et montage

Le boîtier ne contient que du **5 V et du 3,3 V**. Le seul lien avec le secteur est le **chargeur
USB certifié** branché dans une prise existante. On n'ouvre **jamais** le climatiseur ni sa prise.

## 1. Prototype sur plaque d'essai (étapes 1 à 5 du plan)

Toujours **débrancher l'USB** avant de modifier un fil.

1. Poser l'ESP32 à cheval sur la rainure centrale de la plaque d'essai. Relier le **GND** de l'ESP32
   à la ligne bleue (−), le **VIN/5V** à une ligne rouge (5 V) et le **3V3** à l'autre ligne rouge (3,3 V).
   Bien séparer les deux lignes rouges : 5 V sur une broche de données de l'ESP32 la détruit.
2. **Récepteur IR (VS1838B)**, face bombée vers soi : OUT → GPIO15, GND → GND, VCC → **3,3 V**.
   (Vérifier l'ordre des pattes sur la fiche du modèle acheté : il change d'un fabricant à l'autre.)
3. **Émetteur IR** :
   - GPIO4 → résistance 1 kΩ → **base** du 2N2222 (patte du milieu) ;
   - 5 V → résistance 100 Ω → **anode** de la LED IR (patte longue) ; **cathode** (patte courte,
     côté plat) → **collecteur** du 2N2222 ;
   - **émetteur** du 2N2222 → GND.
   - Contrôle : la lumière IR est invisible à l'œil, mais visible sur l'écran d'un **appareil photo de
     téléphone** (souvent la caméra avant) : la LED clignote en violet quand on envoie un ordre.
4. **Radar LD2410C** : VCC → **5 V**, GND → GND, OUT → GPIO27. La sortie OUT est en 3,3 V : aucun
   pont diviseur n'est nécessaire. Le module a des broches au pas de **1,27 mm** sur certaines
   versions (LD2410 sans « C ») : prendre de préférence la version **C** (pas de 2,54 mm), sinon
   souder des fils fins.
5. **DHT22** : VCC → 3,3 V, DATA → GPIO26, GND → GND ; résistance 10 kΩ entre DATA et 3,3 V (souvent
   déjà présente sur les modules à 3 broches).

## 2. Tableau des broches

| Élément | Broche du module | Broche ESP32 | Alimentation |
|---|---|---|---|
| LED IR (via 2N2222) | base via 1 kΩ | **GPIO4** | LED sur 5 V via 100 Ω |
| Récepteur IR VS1838B | OUT | **GPIO15** | 3,3 V |
| Radar LD2410C | OUT | **GPIO27** | 5 V |
| DHT22 | DATA | **GPIO26** (+ 10 kΩ vers 3,3 V) | 3,3 V |
| *(prévu, étape 8)* Bouton « prolonger » | — | GPIO32 vers GND (pull-up interne) | — |
| *(prévu, étape 8)* Buzzer actif 5 V | via un 2e transistor | GPIO25 | 5 V |
| *(prévu)* UART du radar (réglages) | TX / RX | GPIO16 / GPIO17 | — |

Les broches « prévues » ne sont pas encore dans le programme : elles sont réservées pour éviter un
conflit plus tard. GPIO15 est une broche lue au démarrage (« strapping ») de l'ESP32 : tenue à l'état
bas au démarrage, elle coupe seulement les messages de démarrage sur le port série. Le récepteur IR
tient la ligne à l'état haut au repos, donc pas de gêne attendue ; en cas de comportement bizarre au
démarrage, déplacer le récepteur sur GPIO35 (entrée seule) et changer `BROCHE_IR_RECEPTEUR`.

## 3. Montage définitif (après l'essai T8)

1. Souder des **barrettes femelles** sur la plaque à souder pour enficher l'ESP32 (il reste
   remplaçable et reprogrammable).
2. Souder le transistor, les résistances et des connecteurs 3 broches pour le radar, le DHT22 et le
   récepteur. Gaine thermorétractable sur toute soudure exposée.
3. Placer le **DHT22 à l'extérieur** du boîtier ou dans un compartiment séparé ventilé : à
   l'intérieur, la chaleur de l'ESP32 et du radar (≈ 1 W) fausserait la mesure de 1 à 3 °C.
4. La **LED IR** et le **récepteur IR** doivent être derrière une **fenêtre** (trou, ou plastique
   transparent à l'infrarouge) orientée vers le climatiseur.
5. Le **radar** traverse le plastique fin (PETG ≤ 2 mm) : il peut rester à l'intérieur, face avant
   tournée vers les tables, **sans pièce métallique devant** (vis, plaque) qui bloquerait les ondes.

## 4. Boîtier imprimé en 3D

| Réglage | Valeur conseillée | Pourquoi |
|---|---|---|
| Matière | **PETG** | Tient ≈ 75–80 °C (le PLA ramollit vers 55–60 °C) |
| Buse / plateau | ≈ 235 °C / 80 °C (suivre la bobine) | Réglages courants du PETG |
| Épaisseur des parois | 2 mm (3 périmètres de 0,4 mm + marge) | Solide ; fine devant le radar |
| Remplissage | 20 % | Suffisant pour un boîtier |
| Aérations | Fentes **sur les côtés et en bas**, pas sur le dessus | Laisser sortir la chaleur sans faire entrer la poussière qui tombe |
| Fermeture | 4 vis M3 (inserts ou trous de 2,8 mm) | Les étudiants ne doivent pas pouvoir ouvrir ni débrancher l'USB facilement |
| Couleur | Claire | Chauffe moins au soleil |

Dimensions intérieures indicatives : ≈ 95 × 65 × 40 mm (à ajuster aux modules réellement reçus).
Fichiers 3D : **à compléter** (`plans/`, à créer quand le modèle existe, Tinkercad ou Onshape).
Disponibilité d'une imprimante 3D au fablab : **à compléter** ; sinon boîtier électrique du commerce
percé.

## 5. Installation dans la salle (après autorisation de l'administration)

1. Obtenir l'**autorisation écrite** de l'administration et prévenir le service technique.
2. Repérer : la position de l'unité intérieure de la clim, une **prise** libre à moins de 1,5 m, le
   meilleur point de vue du radar sur les tables.
3. Fixer le boîtier **hors de portée** (≈ 2 m de haut), avec **adhésif double face fort ou vis dans
   une cheville**, sans percer près de câbles encastrés. Le câble USB est attaché le long du mur
   (attaches adhésives) : personne ne doit pouvoir s'y prendre les pieds.
4. Vérifier que la **LED voit la clim** (pas de poteau ni de rideau entre les deux) : essai T4 sur place.
5. Laisser une **étiquette** sur le boîtier : « Coupure automatique de la climatisation — projet
   EE3. La clim s'éteint après 15 min sans personne. Pour la rallumer : télécommande. »
   (Pas de nom ni de numéro personnel ; contact = secrétariat du département.)
6. Faire une **semaine d'observation** (le boîtier note mais n'éteint rien) avant le mode actif
   (essai T11). Le mode observation est une fonction à ajouter (voir README, rubrique 10).

## 6. Photos

Chaque étape : photo du montage dans `docs/photos/` (nom : `AAAA-MM-JJ_etape.jpg`). Ne
photographier **aucun étudiant** dans les salles (dépôt public).
