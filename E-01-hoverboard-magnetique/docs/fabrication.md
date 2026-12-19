# Fabrication (E-01)

**Statut (11/12/2026) : rien n'est fabriqué.** Les cotes ci-dessous sont des valeurs de départ, à
ajuster aux pièces réellement reçues (mesurer chaque aimant, le tube, le moteur avant de dessiner).
Les fichiers 3D (STL, STEP) iront dans `plans/` ; les photos de chaque étape dans `docs/photos/`
(nommées `AAAA-MM-JJ_etape_description.jpg`).

Règles générales :

- Toutes les pièces imprimées en **PETG** (le PLA ramollit à la chaleur de Djibouti).
- Visserie **inox ou laiton** près des aimants.
- Ranger les aimants **loin** des outils en acier, des téléphones et des cartes bancaires.
- Aucun rotor aimanté ne tourne **hors du carter** (README, rubrique 13).

---

## 1. Rotor (×2, + 1 de rechange)

### 1.1 Plan du rotor (vue en coupe)

```
          vis M3 inox vers l'embase du moteur
                 │       │
   ┌─────────────┴───────┴─────────────┐  couvercle alu 1,5 mm (Ø 100)
   │┌───┐                         ┌───┐│
 ██││ N │   disque PETG 100 %     │ S ││██  frette alu 3 × 8 mm (Ø ext ≈ 106)
 ██│└───┘                         └───┘│██
   └───────────────────────────────────┘  fond 0,8 mm (seul matériau entre aimants et plaque)
        r = 30 ─ 50 mm (aimants 20 × 10 × 5)
```

### 1.2 Disque PETG

| Cote | Valeur de départ |
|---|---|
| Diamètre | 100,0 mm (ajusté pour entrer **serré** dans la frette, voir 1.3) |
| Épaisseur | 7,0 mm |
| Logements d'aimants | 8, à 45° les uns des autres, 20,3 × 10,3 mm, profondeur 5,2 mm, ouverts vers le **haut**, de r = 30 à 50 mm |
| Fond sous les aimants | 0,8 mm (4 couches de 0,2 mm) |
| Paroi entre logement et bord extérieur | 0 mm : le logement débouche sur la frette, l'aimant s'appuie directement contre elle |
| Centrage | Alésage central au diamètre du centreur du moteur (à mesurer) + 4 trous M3 au perçage de l'embase (souvent 16 × 19 mm ou 25 mm sur les 2814/3508 : à mesurer) |
| Repère de vitesse | Une zone plate de 8 × 8 mm sur le dessus du couvercle pour la pastille blanche (le reste peint en noir mat) |
| Détrompeur | Petit chiffre en relief à côté de chaque logement (1 à 8) pour noter N ou S |

Réglages d'impression proposés (à ajuster selon l'imprimante du fablab) :

| Réglage | Valeur |
|---|---|
| Matière | PETG |
| Buse / plateau | 235-245 °C / 75-85 °C |
| Hauteur de couche | 0,2 mm |
| Remplissage | **100 %** (pièce tournante) |
| Périmètres | 4 |
| Ventilation | 30-50 % |
| Orientation | Fond (côté plaque) sur le plateau, logements vers le haut |
| Supports | Aucun |
| Vitesse | ≤ 50 mm/s |

Contrôles après impression : planéité du fond (pas de gauchissement > 0,2 mm), aimant qui entre sans
forcer dans chaque logement, masse du disque notée.

### 1.3 Frette

1. Couper dans le tube aluminium des tranches de **8 mm** (scie à métaux guidée ou tour si disponible).
2. Ébavurer, dresser les faces à la lime sur une surface plane.
3. Mesurer le diamètre intérieur réel ; ajuster le diamètre du disque PETG pour un montage **légèrement
   serré** (0,1 à 0,2 mm de serrage) et réimprimer si besoin.
4. Poncer l'intérieur (grain 120) et dégraisser à l'alcool pour que l'époxy accroche.

### 1.4 Collage des aimants (étape délicate)

1. **Peser chaque aimant** au 0,1 g ; former deux jeux de 8 aimants de masses aussi proches que possible.
2. Marquer la face **Nord** de chaque aimant au feutre (avec une boussole ou un aimant repère).
3. Préparer l'époxy (prise lente). Mettre le disque dans un gabarit en bois, loin de toute pièce en acier.
4. Placer **un seul aimant à la fois**, en alternant N vers le bas / S vers le bas. Les aimants voisins
   s'attirent (pôles opposés) : les tenir avec une cale en bois tant que la colle n'a pas pris.
5. Contrôler avec la boussole : l'aiguille doit s'inverser d'un aimant à l'autre tout autour.
6. Emmancher la frette à l'époxy, les aimants appuyés contre elle. Essuyer l'excédent.
7. Laisser **24 h** à température ambiante (pas au soleil).
8. Poser le couvercle aluminium 1,5 mm avec 4 à 8 vis M3 inox + frein filet ; il ferme les logements par
   le haut (la portance pousse les aimants vers lui).

### 1.5 Équilibrage

1. Équilibrage statique : rotor monté sur un axe horizontal posé sur deux lames (ou deux roulements). Le
   côté lourd descend.
2. Corriger en perçant un petit trou dans le couvercle côté lourd, ou en collant une petite masse
   (vis M3 inox + écrou) côté léger.
3. Le rotor doit rester dans n'importe quelle position.
4. Noter la masse finale du rotor. Photo.

### 1.6 Option fer arrière et option Halbach (E5)

- Fer arrière : remplacer le couvercle aluminium par un couvercle **acier 1,5 mm** (peint ou zingué
  contre la rouille). Ajoute ≈ 100 g ; vérifier que le moteur ne s'aimante pas (distance ≥ 15 mm entre le
  couvercle et le stator, sinon interposer une entretoise).
- Halbach : 16 aimants dont l'aimantation tourne de 90° d'un aimant au suivant. Demande, en plus des aimants
  aimantés dans l'épaisseur, des aimants aimantés dans la **largeur** (10 mm, sens de la rotation), et un gabarit solide : les aimants se repoussent
  violemment pendant le montage. À ne tenter qu'avec un encadrant.

## 2. Banc de mesure (un rotor)

```
   ┌──────────── traverse rigide ────────────┐
   │              moteur (tête en bas)        │
   │                 rotor                    │     carter polycarbonate 4 mm
   │    ─ ─ ─ ─ ─ entrefer h ─ ─ ─ ─ ─ ─      │     sur les 4 côtés + dessus
   │    ═══ plaque 250 × 250 (alu ou Cu) ═══  │──── fil horizontal vers un point fixe
   │        entretoise bois ≥ 100 mm          │     (ou un dynamomètre : traînée)
   │           balance 5 kg / 1 g             │
   │     élévateur de laboratoire             │
   └──────────────── socle ───────────────────┘
```

Étapes :

1. **Cadre** : 2 montants + 1 traverse en profilé aluminium 20 × 20 (ou bois dur), vissés sur un socle
   lourd (contreplaqué 18 mm). La traverse ne doit pas fléchir : la portance (jusqu'à ≈ 30 N) la tire vers
   le haut. Vérifier au comparateur ou à la règle : flèche < 0,2 mm sous 30 N.
2. **Support moteur** : pièce PETG ou plaque aluminium vissée sous la traverse, moteur tête en bas,
   rotor dessous.
3. **Pile de mesure**, de bas en haut : élévateur de laboratoire → balance → entretoise en bois de
   ≥ 100 mm (éloigne la balance des aimants) → plaque.
4. **Fil horizontal** : relier un coin de la plaque à un point fixe (ou à un dynamomètre) par un fil
   **horizontal** à hauteur de la plaque. Il empêche la plaque de tourner sans fausser la pesée.
5. **Réglage de la hauteur h** : rotor à l'arrêt, monter l'élévateur jusqu'à ce que des cales de 3, 5 ou
   8 mm passent juste entre le rotor et la plaque. Marquer la position de l'élévateur pour chaque hauteur.
   **Attention :** la balance s'écrase un peu sous la charge (quelques dixièmes de mm) ; vérifier h
   aussi en charge si possible.
6. **Capteurs** : TCRT5000 à ≈ 5 mm au-dessus du couvercle, face à la pastille ; DS18B20 collée (ruban
   alu) sous un coin de la plaque, une autre sur le moteur.
7. **Carter** : boîte en polycarbonate 4 mm autour du rotor, dessus compris, avec une trappe pour les
   cales. Fixée au cadre, pas à la plaque.
8. **Électricité** : alimentation 12 V / 30 A → coupe-batterie → fusible 40 A → shunt (INA226) → ESC.
   Régler le frein de l'ESC sur « désactivé » **avant** de monter le rotor.

## 3. Planche

### 3.1 Dimensions de départ

| Élément | Valeur |
|---|---|
| Châssis | 300 × 140 mm, contreplaqué 5 mm ou PETG nervuré |
| Entraxe des rotors | 150 mm (rotors Ø 106 : 44 mm d'écart entre eux) |
| Anneaux de protection | Anneau PETG Ø int. 115 mm autour de chaque rotor ; son bord bas s'arrête **1 mm au-dessus** du fond du rotor : il protège sur les côtés sans jamais toucher la plaque |
| Batterie | Sous le châssis, entre les deux moteurs, le plus bas possible (centre de gravité bas, voir `calculs.md` §9) |
| ESP32, INA226, régulateur | Dans un boîtier PETG sur le châssis |
| VL6180X | Au centre, regardant vers le bas une zone de plaque couverte de ruban adhésif mat |
| MPU-6050 | Au centre du châssis, fixé rigidement (mousse fine contre les vibrations) |
| Prise d'armement | XT60 amovible accessible sur le dessus |

### 3.2 Sens de rotation

- Rotor 1 : horaire vu de dessus ; rotor 2 : anti-horaire. Inverser deux des trois fils d'un moteur, ou
  régler le sens dans l'ESC (BLHeli / AM32).
- Marquer le sens par une flèche sur chaque couvercle.

### 3.3 Guides de l'essai E6

4 tiges verticales lisses (tube PVC ou tige laiton Ø 6 mm) fixées autour de la plaque, passant dans des
œillets PETG aux 4 coins du châssis, avec ≈ 2 mm de jeu. La planche peut monter et descendre mais pas
tourner ni glisser. Une butée haute empêche la planche de monter de plus de 30 mm.

## 4. Arène (essais E7 et E8)

1. Plaque aluminium 500 × 500 × 3 mm posée bien à plat sur l'élévateur ou sur un plateau réglable.
2. Butées en bois tout autour, à 50 mm à l'intérieur du bord de la plaque (la portance chute près du bord).
3. Parois en polycarbonate 4 mm, hauteur ≥ 15 cm, sur les 4 côtés.
4. Zone d'opérateurs à ≥ 1,5 m, hors du plan des rotors.

## 5. Contrôles avant le premier essai en rotation

| Contrôle | Méthode | OK ? |
|---|---|---|
| Aimants alternés | Boussole tout autour du rotor | |
| Aimants bien collés, frette en place | Inspection visuelle, pousser chaque aimant au doigt | |
| Rotor équilibré | Reste dans toute position sur l'axe | |
| Vis serrées + frein filet | Clé | |
| Frein de l'ESC désactivé, sens de rotation correct | Rotor **non monté** | |
| ESC calibrés (plage 1 000-2 000 µs) | Rotor **non monté** | |
| Carter fermé, lunettes, encadrant présent | | |
