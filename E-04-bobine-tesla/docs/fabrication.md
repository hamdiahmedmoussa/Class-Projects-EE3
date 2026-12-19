# Fabrication (E-04)

Étapes dans l'ordre de réalisation. Rien n'a encore été fabriqué (décembre 2026). Chaque étape se
termine par un essai (fiches dans `essais.md`). Photos à ranger dans `docs/photos/` avec le nom
`E04_<etape>_<date>.jpg`.

> **Règle absolue :** aucune mise sous tension secteur (étape F7) sans la présence d'un encadrant
> (Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh ou personne désignée par eux) et sans la liste de
> contrôle de la rubrique 13 du README.

---

## F1. Bobine secondaire

**Matériel :** tube PVC Ø 75 mm coupé à 380 mm, fil émaillé 0,25 mm, vernis, alcool isopropylique,
ruban adhésif, bobineuse simple.

1. **Préparer le tube.** Le couper à 380 mm (300 mm bobinés + 40 mm de marge en bas et en haut). Poncer
   légèrement (grain 400), nettoyer à l'alcool, laisser sécher. Sécher le tube **24 h à l'intérieur**
   (le PVC stocké dehors à Djibouti prend l'humidité saline).
2. **Fabriquer la bobineuse.** Tige filetée passant dans deux bouchons imprimés en PETG (remplissage
   100 %), entraînée lentement (perceuse à vitesse minimale ou moteur à réducteur 30-60 tr/min). Ajouter
   un compte-tours (un aimant sur le tube et un capteur, ou un compte-tours mécanique). Bobiner à la main
   est possible mais prend ≈ 2-3 h : prévoir deux personnes, une qui tourne, une qui guide.
3. **Point de départ.** Percer un petit trou à 40 mm du bas, passer 30 cm de fil à l'intérieur (ce sera
   la liaison à la terre), bloquer avec une goutte de colle chaude.
4. **Bobiner 300 mm, spires jointives** (≈ 1 070 spires), avec une tension constante et légère sur le
   fil. **Aucun chevauchement** : un chevauchement crée un point chaud et un arc interne. Si le fil
   casse, refaire une épissure soudée, isolée par le vernis, et le noter.
5. **Arrivée.** Percer un trou à 40 mm du haut, passer le fil à l'intérieur, bloquer.
6. **Compter et noter** le nombre exact de spires (compte-tours) dans la fiche E1.
7. **Vernir** : 2 à 4 couches fines de polyuréthane ou d'époxy, tube en rotation lente pour éviter les
   coulures. Attendre le séchage complet entre deux couches (voir la notice).
8. **Bouchons** en PETG en haut et en bas. Le bouchon du haut porte une tige filetée **en nylon** (ou
   une vis laiton courte seulement en haut) pour fixer le topload ; le fil du haut y est soudé.

**Réglages d'impression PETG (indicatifs, à adapter à l'imprimante du fablab) :** buse 230-245 °C,
plateau 70-80 °C, ventilation 30-50 %, 3 périmètres, remplissage 40 % (100 % pour les bouchons de la
bobineuse).

**Fin d'étape :** essai **E1** (résistance, inductance, contrôle visuel).

## F2. Topload (chapeau)

1. Former la gaine d'aluminium Ø 50 mm en anneau de **150 mm de diamètre extérieur** ; joindre les
   deux bouts avec du ruban aluminium.
2. Recouvrir tout l'anneau de ruban aluminium bien lisse : **toute pointe ou bavure fait partir un arc
   au mauvais endroit**.
3. Fermer le centre par un disque d'aluminium (ou de carton recouvert de ruban alu) relié à l'anneau.
4. Fixer sur le bouchon du haut. Prévoir un **point de sortie d'arc** : une courte pointe (vis ou fil
   rigide de 2-3 cm) sur le bord du tore, pour que l'arc parte toujours du même côté (mesure plus facile
   en E8).

**Fin d'étape :** essai **E2** (f₀ et Q à basse puissance, avec et sans topload).

## F3. Slayer exciter (étape 1)

1. Bobiner la mini bobine (tube Ø 32 mm, 150 mm, fil 0,2 mm, ≈ 680 spires), vernir.
2. Primaire : 2-3 spires de fil 1 mm² autour du bas.
3. Câbler sur plaque à pastilles : BD139 sur un petit radiateur, base reliée au bas du secondaire et à
   la résistance de base (4,7 kΩ + potentiomètre 47 kΩ vers le +), LED en inverse entre base et émetteur,
   primaire entre le + et le collecteur. Haut du secondaire libre.
4. Alimenter en 9 V par la pile, puis 12 V par l'alimentation limitée à 0,5 A.

**Fin d'étape :** essai **E3**.

## F4. Interrupteur musical (côté opérateur)

1. Monter l'ESP32-S3 sur plaque d'essai avec : 2 potentiomètres (T_on, volume), entrée audio (jack →
   condensateur 1 µF → LM393 avec seuil réglable → GPIO), interrupteur à clé d'armement, bouton d'arrêt
   (contact normalement fermé), LED « armé », émetteur TOSLINK.
2. Câblage : voir le tableau des broches du README (rubrique 8).
3. Écrire et simuler le programme (Wokwi) avant de le téléverser (README, rubrique 10).
4. Mettre dans un boîtier PETG alimenté **uniquement par la batterie USB**.

**Fin d'étape :** essais **S0** (simulation) puis **E4** (impulsions mesurées à l'oscilloscope, sur une
LED et le récepteur seulement).

## F5. Carte de commande côté bobine

1. Câbler sur plaque à pastilles (ou circuit imprimé si le fablab le permet) : récepteur TOSLINK →
   74HC123 (limiteur 200 µs : R et C choisis pour T = 200 µs, à vérifier à l'oscilloscope) →
   74HC08 ← 74HC14 ← transformateur de courant → UCC27425 (12 V, découplé par 10 µF + 100 nF au plus
   près des broches).
2. **TCG** : 10 spires trifilaires (3 fils torsadés pris dans un câble réseau) sur le tore TX25 ;
   repérer les débuts d'enroulement au feutre. Primaire entre les deux sorties du UCC27425, en série avec
   1 µF film. Les deux secondaires sont branchés **en opposition** (un transistor conduit pendant que
   l'autre est bloqué).
3. Côté grilles : 5,6 Ω série, 10 kΩ grille-source, 2 zeners 16 V tête-bêche, fils **courts et
   torsadés** jusqu'aux transistors.
4. Transformateur de courant : 50 spires de fil émaillé sur un tore ; le fil de terre du secondaire passe
   une fois au centre. Résistance de charge 100 Ω, 2 × 1N5819 vers 0 V et 5 V.

**Fin d'étape :** essai **E5** (signaux de grille corrects, sans bus de puissance, attaqués par le GBF).

## F6. Étage de puissance et assemblage

1. Monter les deux IRFP460 sur le radiateur avec isolants silicone et rondelles isolantes ; **vérifier
   au multimètre l'isolement entre chaque languette et le radiateur** (> 10 MΩ).
2. Câbler le demi-pont avec des liaisons courtes et larges : condensateur de découplage MKP 0,47 µF
   directement entre les drains et sources extrêmes ; point milieu par 2 × 1 µF MKP.
3. Primaire : 8 spires de câble silicone 2,5 mm² sur le tube Ø 110 mm, au pas de 6 mm, avec des prises
   accessibles à 5, 6 et 7 spires (cosses).
4. Bus basse tension d'abord : borniers prévus pour l'alimentation de laboratoire 24-48 V.
5. **Disposition sur le socle** : secondaire au centre, carte de commande à au moins 30 cm, dans une
   boîte métallique reliée à la terre si possible (écran contre la HF) ; fibre optique arrivant dans
   cette boîte.
6. Relier le bas du secondaire à la **terre HF** (tresse courte vers le piquet ou la terre validée par
   les encadrants), en passant par le transformateur de courant.

**Fin d'étape :** essai **E6** (fonctionnement 24 puis 48 V, verrouillage sur f₀), **en présence d'un encadrant**, zone balisée de 3 m : même en 48 V, le sommet produit plusieurs kV.

## F7. Passage au secteur (avec encadrant)

1. Ajouter le pont redresseur, la CTN, le condensateur 470 µF / 450 V, la résistance de décharge
   47 kΩ / 5 W **soudée directement sur les bornes du condensateur**, le porte-fusible T4A, l'interrupteur
   bipolaire et le **bouton coup-de-poing**.
2. Alimentation par : prise murale → (wattmètre de prise) → transformateur d'isolement → variac →
   bouton d'arrêt d'urgence → fusible → montage.
3. Capot isolant (plexiglas ou PETG) sur toute la partie bus / transistors : aucune pièce à 311 V
   accessible au doigt.
4. Montée par paliers au variac : 30, 60, 100, 150, 220 V, avec mesure à chaque palier (fiche E7).

**Fin d'étape :** essais **E7**, **E8**, **E9**.

## F8. Mise au point musicale et démonstration

1. Régler T_on max et le seuil audio pour un son propre (sans « grésillement » continu).
2. Préparer 2 ou 3 morceaux MIDI simples (une ou deux voix) et une source audio (téléphone).
3. Préparer la zone de démonstration (balisage 3 m, panneaux, extincteur, personne responsable de l'arrêt
   d'urgence).

**Fin d'étape :** essais **E10** et **E11**.

---

## Réglages à noter au fil de la mise au point

| Réglage | Valeur de départ | Valeur retenue | Essai |
|---|---|---|---|
| Nombre de spires du primaire | 8 | À compléter | E6-E8 |
| Résistance de charge du TC | 100 Ω | À compléter | E6 |
| Avance de phase (condensateur sur la charge du TC) | aucune | À compléter | E6 |
| Durée max du limiteur 74HC123 | 200 µs | À compléter | E5 |
| T_on max logiciel | 150 µs | À compléter | E8 |
| Seuil du comparateur audio | milieu | À compléter | E10 |
| Position de la pointe de sortie d'arc | bord du tore | À compléter | E8 |
