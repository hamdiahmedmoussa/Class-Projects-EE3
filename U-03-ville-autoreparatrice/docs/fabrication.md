# Fabrication de la maquette (U-03)

> **Statut :** rien n'est encore fabriqué. L'accès à l'imprimante 3D, à la découpe et à l'outillage du
> fablab est **à confirmer**. Prendre une photo à la fin de chaque étape et la ranger dans `photos/`
> (nom : `etape-03-relais-k1.jpg`, par exemple). Les plans (schéma électrique, fichiers STL) vont dans `../plans/`.

Règle d'or : **on ajoute un organe à la fois et on l'essaie avant de passer au suivant.**

## 0. Avant de commencer

1. Relire la rubrique sécurité du rapport (§13). Arrêt d'urgence et fusibles sont montés **en premier**.
2. Dessiner le plan de la ville à l'échelle (papier ou logiciel) : 2 postes aux extrémités, 4 quartiers,
   5 organes, coffret électrique à part. Le scanner dans `../plans/`.
3. Dessiner le schéma électrique complet (KiCad, ou à la main proprement) et le faire relire par un
   encadrant avant de câbler.

## 1. Le plateau

1. Découper la planche (contreplaqué ou MDF) à 60 × 40 cm ; poncer les bords.
2. Coller le plan imprimé (ou peindre les rues). Repérer au crayon : P-A, Q1, Q2, Q3, Q4, P-B et K1 à K5.
3. Percer des trous de 6 mm aux points où les fils passent sous le plateau (câblage caché, plus propre et
   à l'abri de la poussière), et poser 4 pieds de 2 cm sous la planche.

## 2. Pièces imprimées en PETG

Pièces : maisons et immeubles (creux, sans fond, pour laisser passer la lumière des LED), hôpital, port
(grue, conteneurs), centre-ville, 5 petits « postes » (boîtiers qui contiennent un relais et un INA219),
2 postes sources, supports de fils.

| Réglage | Valeur conseillée (PETG) |
|---|---|
| Température de buse | 230-245 °C |
| Plateau | 70-85 °C, sur verre ou PEI (colle en bâton si ça décolle) |
| Ventilateur | 30-50 % (trop de ventilation = couches qui se séparent) |
| Hauteur de couche | 0,2 mm |
| Parois | 3 (boîtiers) ; 2 (maisons) |
| Remplissage | 15-20 % |
| Vitesse | 40-60 mm/s |
| Rétraction | Plus courte qu'avec le PLA (PETG qui file) ; sécher le filament s'il crépite |

Pourquoi le PETG : il supporte ≈ 70-80 °C au lieu de 55-60 °C pour le PLA (salle chaude à Djibouti,
proximité de la résistance de défaut). Les maisons peuvent être imprimées en blanc ou en translucide
pour mieux diffuser la lumière.

Les boîtiers des postes doivent avoir des fentes d'aération et un couvercle vissé (accès au câblage) ; prévoir
la place d'un module relais (≈ 50 × 26 mm) et d'un INA219 (≈ 25 × 22 mm). Mesurer les modules reçus avant
de dessiner.

## 3. Le coffret électrique

Ordre de montage :

1. Entrée de l'alimentation 12 V (bloc fermé, jamais ouvert) → **bouton d'arrêt d'urgence** → bornier « + 12 V ».
2. Depuis ce bornier : porte-fusible **F1 (1,25 A T)** → départ poste A ; **F2 (1,25 A T)** → départ poste B ;
   **F3 (2 A T)** → convertisseur 12 V → 5 V.
3. **Régler le convertisseur à 5,0 V au multimètre AVANT d'y brancher quoi que ce soit** (il sort souvent
   plus de 12 V à la livraison).
4. Bornier « 5 V » et bornier « masse commune » (le − 12 V, le − 5 V et tous les GND).
5. ESP32 sur plaque à trous ou sur barrettes, alimentés par leur broche 5 V à travers une diode 1N5819.
6. Vérifier au multimètre, coffret seul, sans aucune carte branchée : 12 V, 5 V, pas de court-circuit entre + et −.

**Essai de fin d'étape :** appui sur l'arrêt d'urgence → plus de 12 V ni de 5 V.

## 4. Câblage des lignes et des quartiers

1. Poser les borniers de chaque nœud (Q1 à Q4) et de chaque poste.
2. Relier les nœuds par du fil 0,75 mm² **rouge** (+) ; la masse (**noir**) court en parallèle sous le plateau.
3. Coller ≈ 20-30 cm de bande LED sous les bâtiments de chaque quartier ; souder les fils (respecter + et −).
4. Mesurer le courant de chaque quartier au multimètre sous 12 V et le noter dans l'essai T3 (≈ 0,2 A attendu).

## 5. Un organe de coupure (à répéter pour K1 à K5)

```
 nœud amont ──► VIN+ [INA219] VIN− ──► COM [relais] NO ──► nœud aval
```

1. Souder les barrettes de l'INA219. Régler son adresse (pont A0 / A1) **avant** de le monter :
   K1 = 0x40, K2 = 0x41, K3 côté Q2 = 0x40 et côté Q3 = 0x41 (sur l'automate C), K4 = 0x41, K5 = 0x40.
   Pour la version « un seul ESP32 » (étape 4 du plan) : 0x40, 0x41, 0x44, 0x45, 0x42.
2. Relier VCC = 3,3 V, GND, SDA = GPIO21, SCL = GPIO22 de l'ESP32 concerné (fils courts, torsadés si > 20 cm).
3. Module relais : DC+ = 5 V, DC− = masse, IN = GPIO25 ou 26 (voir le tableau des broches du rapport, §8).
   Vérifier si le module est actif à l'état bas ou haut (cavalier « H/L » sur certains modules).
4. Utiliser le contact **NO** (normalement ouvert) : sans alimentation ou si l'ESP32 redémarre, l'organe
   s'ouvre. Exception à discuter : un disjoncteur qui s'ouvre au redémarrage coupe le quartier ; c'est le
   choix le plus sûr pour une maquette.
5. Étiqueter l'organe (K1…K5) et ses fils.

**Essai de fin d'organe :** commander le relais depuis le moniteur série ou Modbus, vérifier que le quartier
s'allume et s'éteint, lire le courant de l'INA219 et le comparer au multimètre.

## 6. Le défaut simulé

1. Visser la résistance 4,7 Ω en boîtier alu sur une **plaque métallique** (radiateur), loin du PETG et du bois.
2. Un fil part de chaque nœud Q1 à Q4 vers un **interrupteur à levier** ; les 4 interrupteurs rejoignent la
   résistance, dont l'autre borne va à la masse. Un seul interrupteur à la fois.
3. Aucun fil ne relie ces interrupteurs à un ESP32 : le défaut ne peut **pas** être créé par le réseau.
4. Marquer « DÉFAUT – 10 s maximum » à côté des interrupteurs.

## 7. Mesure indépendante (analyseur logique)

1. Pour chaque nœud Q1 à Q4 : pont diviseur 10 kΩ (côté nœud) / 3,3 kΩ (côté masse) ; le point milieu
   (≈ 3,0 V sous 12 V) va à une voie de l'analyseur logique.
2. 5ᵉ voie : le point commun des interrupteurs de défaut, à travers le même pont diviseur (passe à 0 V au
   moment du défaut… ou mieux : un contact auxiliaire de l'interrupteur si disponible).
3. Masse de l'analyseur = masse commune.
4. Logiciel : PulseView (sigrok), fréquence d'échantillonnage 100 kHz suffisante (résolution 10 µs).

## 8. Réseau informatique

1. Configurer le point d'accès : nom de réseau et mot de passe propres au laboratoire (notés dans un
   carnet, **jamais** dans le dépôt), **sans câble vers internet ni vers le réseau de l'université**,
   adresses fixes pour les automates (ex. 192.168.50.11, .12, .13) et pour le PC de supervision.
2. Copier `firmware/automate-esp32/config.exemple.h` en `config.h` pour chaque programme et y mettre les
   réglages ; vérifier que `config.h` n'apparaît pas dans `git status`.
3. Option Raspberry Pi : Wi-Fi côté supervision, Ethernet côté automates ; le PC ne doit pas pouvoir joindre
   un automate sans passer par le Pi (essai T8).

## 9. Finitions

- Gaine thermorétractable sur chaque soudure ; colliers ; aucun fil qui pend.
- Vernis de tropicalisation sur les plaques à trous soudées (air salin), en évitant les connecteurs.
- Housse ou boîte de rangement contre la poussière.
- Photo de l'ensemble et du coffret ouvert dans `photos/`.
