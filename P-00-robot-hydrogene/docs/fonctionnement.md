# P-00 : comment ça marche, en détail

**Pour qui ?** Une équipe **encadrée** qui reprend une partie du projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md) · [sécurité](../README.md#13-sécurité).

> **Aucune manipulation d'hydrogène sans encadrant ni procédure écrite signée (essai S0).** Dans les programmes, `HYDROGENE_AUTORISE` vaut `false` et le reste dans le dépôt.

## 1. Vue d'ensemble : du soleil aux roues

```mermaid
flowchart TB
  subgraph ST["Station"]
    PV["Panneaux 200 Wc<br/>et petite éolienne"] --> BA["Batterie<br/>100 Ah"] --> EL["Électrolyseur PEM"] --> SE["Sécheur"] --> CS["Cartouches"]
  end
  subgraph RO["Robot"]
    CR["4 cartouches<br/>de 20 NL"] --> PI["Pile 100 W"] --> BU(["Bus 12,8 V"])
    BT["Batterie 10 Ah"] <--> BU
    BU <--> MO["Roues"]
    BU --> SC["Supercondensateurs"] --> BR["Bras et mains"]
    BU --> CA["Ordinateur, capteurs"]
  end
  CS ==>|"échange de cartouche<br/>par les mains"| CR
```

## 2. Fabriquer l'hydrogène

**Simplement.** Un courant électrique casse l'eau en hydrogène et oxygène. Plus il y a de courant, plus il y a de gaz.

**En détail.** Un litre normal coûte environ 5,5 Wh avec tous les accessoires. Remplir les 4 cartouches (80 NL) demande 440 Wh : **une demi-journée de bon soleil**. L'eau doit être déminéralisée, sinon la
membrane s'abîme.

| Grandeur | Valeur estimée |
|---|---|
| Énergie solaire par jour | 825 Wh |
| Débit d'hydrogène | ≥ 20 NL par heure |
| Quantité maximale sur le site | 120 NL |

**L'électrolyseur doit fournir l'hydrogène sous pression** : c'est un critère d'achat éliminatoire, car les cartouches ne l'absorbent pas à la pression de l'air.

## 3. Le ranger dans du métal

**Simplement.** Certains alliages boivent l'hydrogène. En buvant, ils chauffent ; en le rendant, ils refroidissent.

**Conséquences pratiques :**
- on refroidit une cartouche pendant le remplissage ;
- **jamais une cartouche au soleil** : à 70 °C, la pression passerait d'environ 2 à 9 bar ;
- la pression ne dit pas ce qui reste. On **compte** l'hydrogène consommé, d'après le courant de la pile, et on pèse la cartouche.

## 4. La pile, la batterie et les supercondensateurs

**Simplement.** Trois coureurs, chacun sa distance.

| Source | Rôle | Durée |
|---|---|---|
| Pile à combustible | L'effort moyen : 25 W | Des heures |
| Batterie | Démarrages, pentes, freinage | Des minutes |
| Supercondensateurs | Coups de force des bras : 150 W | Moins d'une seconde |

**Au freinage**, les moteurs renvoient de l'énergie. Si la batterie est pleine, un **hacheur** la brûle dans une résistance, au-dessus de 14,8 V.

**Le rendement de toute la chaîne** est de 22 % environ :

```
électrolyse 55 % × pile, purges et convertisseur ≈ 41 %  ≈ 22 %
```

## 5. Quand rentrer ?

```
énergie du retour = distance × énergie par mètre × 1,5 + puissance fixe × temps + réserve de 20 Wh
rentrer dès que : énergie restante ≤ énergie du retour
```

**Exemple :** à 200 m, il faut 25 Wh, dont 20 de réserve. **Énergie inconnue ? Le robot rentre.**

## 6. Le cerveau et ses gardiens

```mermaid
flowchart TB
  P(("Raspberry Pi 5<br/>carte, mission, vision"))
  P <-->|USB| T["ESP32 roues"] --> M["Moteurs"]
  P <-->|USB| E["ESP32 énergie"] --> V["Vanne, pile, hacheur"]
  P <-->|USB| B["2 ESP32 bras"] --> S["Servos"]
  K["ESP32 balises<br/>option « viens »"] -->|USB| P
  L["LiDAR, caméra"] --> P
  AU{{"Arrêt d'urgence câblé"}} --> M
  AU --> V
```

**Le Raspberry Pi demande, les ESP32 décident si c'est permis.** S'il se bloque : les roues s'arrêtent en 0,2 s, la pile en 10 s, la main garde ce qu'elle tient.

**L'arrêt d'urgence coupe par les fils**, sans passer par aucun programme.

## 7. Une mission complète

```mermaid
stateDiagram-v2
  state "Attente" as A
  state "Mission" as M
  state "Viens" as W
  state "Retour" as R
  state "Accostage" as C
  state "Plein" as P
  state "Urgence" as U
  [*] --> A
  A --> M : ordre d'une personne
  M --> W : geste du gant
  W --> A : arrivé, ou arrêt
  M --> R : énergie juste suffisante
  R --> C : à 1,5 m de la station
  C --> P : aligné à 2 cm
  P --> A : cartouche changée, vérifiée
  M --> U : fuite, choc, liaison perdue
  P --> U : échange raté
  U --> A : une personne relance
```

**L'accostage** suit un marqueur carré noir et blanc, à 5 cm/s ; trois essais au plus.

**L'échange** a 11 étapes, et chacune est vérifiée avant la suivante. Les raccords se ferment seuls quand on les sépare. L'hydrogène est coupé avant de toucher à la cartouche.

**« Viens »** : le gant et le robot mesurent leur distance par radio UWB. Le robot fait d'abord un tour sur place pour trouver la direction. Vitesse limitée à 0,3 m/s, arrêt à un mètre environ. Un geste ne lève
jamais une urgence.

## 8. Ne pas basculer, ne pas heurter

- Les masses lourdes sont en bas : il faudrait 33° de côté pour le renverser.
- Vitesse de 0,5 m/s au plus : arrêt en 8 cm.
- LiDAR pour contourner, lasers à 30 cm pour s'arrêter, pare-chocs en dernier recours.

## 9. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Alarme hydrogène | Fuite, ou capteur débranché | **S'éloigner, ventiler, prévenir l'encadrant.** Refaire H0 avant tout redémarrage |
| La station ne produit pas | Batterie sous 60 %, eau, pression | Lire l'état : la raison est affichée |
| La pile faiblit | Cartouche froide ou presque vide | Laisser reposer, peser |
| Une roue « bloquée » | Codeur débranché, obstacle | Supprimer la cause, puis réarmer |
| L'accostage échoue trois fois | Lumière, marqueur sale, étalonnage de la caméra | Nettoyer, refaire l'étalonnage |
| Échange refusé | Positions du bras non enregistrées | Essai R7 avec des cartouches factices |

## 10. Les programmes

| Dossier | Rôle | Pour commencer |
|---|---|---|
| `firmware/station_energie/` | Station | `hydrogene.h` |
| `firmware/robot_traction/` | Roues | `traction.h` |
| `firmware/robot_energie/` | Pile, vanne, hacheur | `bord.h` |
| `firmware/robot_bras/` | Bras, repris du [projet E-02](../../E-02-bras-main/README.md) | `mouvement.h` |
| `firmware/gant_robot/`, `firmware/robot_balises/` | Option « viens » | `balises.h` |
| `logiciel/robot_ros2/` | Mission, retour, accostage, échange | `robot_p00/mission.py` |

Chaque programme d'ESP32 s'essaie **sans matériel**, avec `MODE_SIMULATION true`. Tous les tests sont relancés par GitHub à chaque envoi. **Aucun n'a encore tourné sur le vrai robot.**

## 11. Limites connues, et suites possibles

- Les seuils de pression et de température sont provisoires : prendre ceux des fabricants.
- L'éolienne est une démonstration : elle n'entre pas dans le calcul.
- La navigation dépend du LiDAR choisi ; ses réglages restent à faire.
- **Suites :** l'eau du [projet U-01](../../U-01-eau-solaire/README.md) pour l'électrolyseur ; plusieurs robots pour une station ; une station plus grande qui alimente aussi une salle.
