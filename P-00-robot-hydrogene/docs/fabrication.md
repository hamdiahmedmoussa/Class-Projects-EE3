# Fabrication du robot autonome à hydrogène vert (P-00)

> **Statut :** procédure prévue, rien n'est encore fabriqué. À compléter au fur et à mesure avec ce qui a
> vraiment été fait, les problèmes rencontrés et des photos (dossier `docs/photos/`, un sous-dossier par
> étape : `station/`, `banc-h2/`, `base/`, `bras/`, `accostage/`).
>
> **Toute étape qui touche au circuit d'hydrogène se fait en présence d'un encadrant**, en suivant la
> procédure écrite validée par Dr Fathi Farah Fadoul et Mme Hamda Abdi Atteyeh (README, rubrique 13).

L'ordre suit le plan de réalisation (README, rubrique 11) : station, banc hydrogène, base, bras,
intégration, accostage.

## 1. Station de production

### 1.1 Emplacement

- **Extérieur ou abri ouvert** (toit, terrasse) : soleil sans ombre de 8 h à 16 h, vent, et surtout
  ventilation naturelle pour l'hydrogène. **À compléter** : emplacement accordé par l'université.
- Coffret électrique et électrolyseur **à l'ombre** (auvent), coffret IP65 surélevé (eau, poussière).
- Rien au-dessus de l'électrolyseur qui puisse piéger l'hydrogène (pas de faux plafond, pas de bâche fermée).

### 1.2 Panneaux solaires

1. Support en cornière d'aluminium ou acier galvanisé (pas d'acier nu : air salin), visserie inox.
2. Inclinaison **≈ 12 à 15° vers le sud** (latitude ≈ 11,6° N), fixation contre le vent (le vent de
   Djibouti peut être fort : vérifier le serrage, lester ou cheviller le support).
3. Câbles solaires 4 mm² vers le régulateur, connecteurs MC4 sertis (pas de domino à l'extérieur).
4. Couvrir les panneaux (carton) pendant le câblage : un panneau au soleil produit sa tension tout de suite.

### 1.3 Éolienne de démonstration

1. Mât haubané (3 haubans), hauteur selon le lieu ; pales **hors de portée des mains** (≥ 2,5 m du sol).
2. Régulateur **avec charge de délestage** branché **avant** de lever l'éolienne. Ne jamais laisser
   l'éolienne débranchée et libre de tourner.
3. Anémomètre à la même hauteur que le rotor.
4. Prévoir un moyen de l'arrêter (frein du régulateur ou court-circuit des phases selon la notice).

### 1.4 Coffret électrique

Ordre de câblage : batterie **en dernier**.

1. Fixer régulateur MPPT, régulateur éolien, répartiteur, porte-fusibles, ESP32 de mesure.
2. Câbler les INA226 (shunts sur le **−** ou le **+** selon le schéma, toujours le même côté), en I²C sur l'ESP32.
3. Sectionneur DC + fusible 40 A au plus près du + batterie.
4. Brancher la batterie (régulateur MPPT d'abord sur la batterie, panneaux ensuite : ordre habituel des notices, **à vérifier sur celle du régulateur choisi**).
5. Ventilation du coffret : grilles avec filtre anti-poussière, entrée basse, sortie haute.

## 2. Banc hydrogène (année 1)

### 2.1 Disposition

```
 [Eau déminéralisée] → [Électrolyseur PEM] → O₂ vers l'extérieur (tube, sortie haute)
                              │ H₂ sous pression
                              ▼
                       [Sécheur] → [Électrovanne NF] → [Capteur P] → [Soupape] → [Raccord rapide]
                                                                                       │
                                                                        [Cartouche d'hydrure dans le bain d'eau]
 Pile (sur banc) ← [Détendeur basse pression] ← [Raccord rapide] ← [Cartouche]
```

- Le banc est sur une table **en extérieur ou sous abri ouvert**, loin de toute flamme, prise et appareil
  non nécessaire. Détecteur H₂ certifié posé **au-dessus** du banc (l'hydrogène monte).
- Tubes inox courts, fixés (pas de tube qui pend), chaque raccord accessible pour le contrôle.

### 2.2 Montage des raccords à bague

1. Couper le tube au coupe-tube, **ébavurer** dedans et dehors.
2. Enfoncer le tube jusqu'en butée dans le raccord, serrer à la main, puis le nombre de tours indiqué par
   le fabricant (souvent 1 tour ¼ pour un raccord neuf : **vérifier la notice**).
3. Marquer chaque raccord au feutre après serrage (on voit s'il a bougé).
4. Ne jamais resserrer un raccord **sous pression**.

### 2.3 Essai d'étanchéité (avant le premier hydrogène, puis après chaque modification)

1. Mettre le circuit sous **azote** (ou à défaut gaz inerte disponible au laboratoire) à la pression de
   service. **Pas d'air comprimé** si le circuit a déjà contenu de l'hydrogène.
2. Fermer l'arrivée, noter la pression et la température, attendre **1 h** (puis 24 h pour la fiche H0).
3. Passer le produit de recherche de fuites sur chaque raccord : aucune bulle.
4. Critère : chute de pression corrigée de la température < 1 % en 1 h (valeur proposée, à valider par
   les encadrants).
5. Purger l'azote, puis rincer le circuit à l'hydrogène à faible débit (vers l'extérieur) avant de remplir.

### 2.4 Remplissage d'une cartouche

1. Peser la cartouche vide (balance 0,01 g), noter la masse et la température.
2. La placer dans le bain d'eau (l'absorption chauffe), la raccorder.
3. Démarrer l'électrolyseur ; surveiller pression, température de la cartouche (≤ valeur du fabricant),
   détecteur H₂.
4. Arrêter quand le débit tombe (pression qui remonte jusqu'à la pression de sortie de l'électrolyseur).
5. Fermer, débrancher (raccord auto-obturant), sécher, **peser** : la différence de masse = H₂ stocké.

### 2.5 Pile sur banc

1. Pile fixée verticalement selon la notice, entrée d'air dégagée, sortie d'air chaud **pas** vers les cartouches
   pendant les essais de banc (on veut mesurer séparément).
2. Détendeur réglé à la pression d'entrée de la notice **avant** de brancher la pile.
3. Sortie de purge dirigée vers le haut, loin de l'électronique.
4. Sortie électrique → diode idéale → INA226 → charge électronique.

## 3. Base mobile (année 2)

### 3.1 Châssis

1. Cadre en profilés 2020/2040 (environ 0,55 × 0,45 m, à ajuster), équerres et écrous en T.
2. Plaque de fond (aluminium ou contreplaqué verni) le plus bas possible.
3. Disposition en couches, du bas vers le haut :
   - **couche 1 (la plus basse)** : batterie LiFePO₄, cartouches d'hydrures dans leur support, moteurs ;
   - **couche 2** : pile à combustible (sortie d'air chaud orientée vers les cartouches), DC-DC, fusibles ;
   - **couche 3** : électronique (ESP32, Raspberry Pi), à l'abri de la purge de la pile ;
   - **haut** : LiDAR (vue dégagée à 360°), épaules des deux bras, caméra.
4. Séparer physiquement la partie hydrogène (couches 1-2, côté arrière) et l'électronique (avant),
   avec une **ouverture vers le haut** au-dessus de la partie hydrogène : pas de poche où le H₂ s'accumule.
5. Peser chaque sous-ensemble et recalculer le centre de gravité (`calculs.md` § 7).

### 3.2 Pièces imprimées en PETG

| Réglage | Valeur | Pourquoi |
|---|---|---|
| Matière | **PETG** | Le PLA ramollit vers 55-60 °C |
| Séchage du filament | ≈ 65 °C pendant 4 h avant impression | Le PETG absorbe l'humidité de l'air marin (bulles, fils) |
| Buse / plateau | ≈ 235-245 °C / 75-85 °C (selon le fabricant du filament) | |
| Ventilateur de pièce | 30-50 % | Trop de ventilation = mauvaise adhérence entre couches |
| Parois / remplissage | 4 parois, 35-40 % (gyroïde) | Supports de cartouches, cônes d'accostage, épaules |
| Hauteur de couche | 0,2 mm | |

Commencer par une petite pièce de test (support de cartouche) pour régler l'imprimante.

### 3.3 Câblage du robot

1. Batterie → fusible 30 A → sectionneur → **contacteur d'arrêt d'urgence** → bus 12,8 V (barrette).
2. Pile → diode idéale → INA226 → DC-DC CC/CV (13,6 V) → bus.
3. Bus → fusibles → variateurs BTS7960 (INA226 bidirectionnel en amont) ; hacheur de freinage sur le bus.
4. Bus → fusibles → abaisseurs 6 V (un par bras) → banc de supercondensateurs → servos.
5. Bus → abaisseur 5 V 5 A → Raspberry Pi ; ESP32 par l'USB du Pi ou par un abaisseur 5 V séparé.
6. **Masse commune** en étoile depuis le − de la batterie (pas de boucle de masse par le châssis).
7. Câble silicone, cosses serties, gaine thermo, serre-câbles ; connecteurs XT60 détrompés.

## 4. Bras et mains (années 1 et 2)

- Le premier bras et la première main reprennent la conception du projet **E-02** (main à tendons
  InMoov en PETG, servos, PCA9685) : suivre `E-02-bras-main/docs/fabrication.md`.
- Les mains doivent saisir une **cartouche** : ajouter sur chaque cartouche une **poignée imprimée** en
  PETG (prise en crochet, la plus solide pour la main à tendons d'E-02) et vérifier la masse (≤ 0,5 kg
  visé).
- Le banc de supercondensateurs de chaque bras se monte **près des servos** (fils courts), dans un
  boîtier imprimé ventilé.

## 5. Station d'accostage et plein (années 2 et 3)

1. **Cône de guidage** (PETG ou bois) : le robot entre dans un « V » qui le recentre mécaniquement ;
   tolérance d'entrée visée ± 5 cm, précision finale ± 2 cm.
2. **Contacts de charge à ressort** (laiton) côté station, plaques côté robot ; tension présente
   **seulement quand le robot est détecté** (contact de présence + ESP32 de la station).
3. **Marqueur ArUco** au fond du cône, à hauteur de la caméra : guidage visuel des derniers mètres.
4. **Râtelier de cartouches** à hauteur des mains : emplacements « pleines » et « vides » repérés
   (couleur + marqueur), raccords auto-obturants sur chaque emplacement.
5. Côté robot : support de 4 cartouches accessible aux mains (ouverture vers le haut).

## 6. Liste des photos à prendre

| Étape | Photo |
|---|---|
| 1.2 | Panneaux posés, inclinaison mesurée |
| 1.4 | Coffret câblé, avant fermeture |
| 2.2 | Chaque raccord marqué au feutre |
| 2.3 | Manomètre au début et à la fin de l'essai d'étanchéité |
| 2.4 | Cartouche sur la balance, avant et après remplissage |
| 3.1 | Châssis nu, puis avec chaque couche |
| 3.3 | Bus et protections, étiquetés |
| 5 | Robot accosté, contacts alignés |
