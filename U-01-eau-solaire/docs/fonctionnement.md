# U-01 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart LR
  S["Soleil"] --> A["Volet A<br/>distillateur 4 étages"]
  M["Eau de mer"] --> A
  S --> B["Volet B<br/>caisson à dessiccant"]
  H["Air humide, la nuit"] --> B
  A --> BA["Bouteille A<br/>pesée en continu"]
  B --> BB["Bouteille B<br/>pesée en continu"]
  A --> R["Saumure"]
  BA --> T["Traitement<br/>filtres, calcite, UV-C"]
  BB --> T
  T --> L["Analyse en laboratoire<br/>avant toute consommation"]
  E["Station de mesure<br/>ESP32 + carte SD"] -.-> A
  E -.-> B
```

Trois ensembles séparés : le distillateur, le caisson et la station de mesure. Chacun peut avancer sans attendre les autres.

## 2. Volet A : le distillateur à quatre étages

**Simplement.** Un empilement de plaques séparées par 4 mm d'air. Chaque plaque reçoit la vapeur de celle du dessus et chauffe l'eau de mer de celle du dessous.

**Le chemin d'une goutte :**
1. L'eau de mer descend par gravité d'un réservoir à niveau constant. Des goutteurs mouillent les mèches (tissus) collées sous les plaques.
2. Le soleil traverse la vitre et chauffe la plaque noire du haut à environ 75 °C.
3. L'eau de la mèche s'évapore ; le sel reste dans la mèche.
4. La vapeur traverse les 4 mm d'air et se condense sur la plaque suivante, plus froide.
5. La goutte glisse jusqu'à la gouttière, puis dans la bouteille. La chaleur rendue recommence le cycle à l'étage du dessous.

**En détail.** Évaporer un litre demande 2,4 MJ, soit 0,67 kWh. Ce qui pousse la vapeur, c'est l'écart de **pression de vapeur** entre deux plaques. Cette
pression double tous les 12 à 16 °C environ. Deux conséquences :
- quelques degrés d'écart suffisent en haut, où il fait chaud ; il en faut davantage en bas ;
- plus la lame d'air est mince, plus la vapeur passe vite. Mais trop mince, l'eau salée touche la plaque du dessous et **gâche l'eau douce**.

**Pourquoi quatre étages, et pas dix ?** Le dernier condenseur ne descend pas sous 40 °C à midi, à Djibouti. L'écart total, 35 °C, se partage entre les étages :
au-delà de 4 ou 5, chacun n'a presque plus rien.

**Pourquoi alimenter deux fois trop d'eau ?** Si toute l'eau s'évaporait, le sel boucherait la mèche. La moitié qui ressort emporte le sel : c'est la saumure.

**Le rendement peut dépasser 100 %.** Ce n'est pas une erreur : on compte la chaleur du soleil une fois, et elle sert plusieurs fois.

## 3. Volet B : l'eau de l'air

**Simplement.** La nuit, on ouvre : le matériau boit l'humidité. Le jour, on ferme : le soleil le chauffe, il rend une vapeur concentrée, qui coule sur un
condenseur à l'ombre.

**En détail.** Un matériau absorbe d'autant plus que l'air est **relativement** humide. La nuit, à 25 °C, l'humidité relative est élevée. Le jour, dans un caisson à
80 °C, elle devient très faible : le matériau se vide.

| Matériau | Eau visée pour 2 kg | Avantage | Inconvénient |
|---|---|---|---|
| Gel de silice (essai en premier) | 0,15 à 0,20 L/jour | Sans danger, réutilisable longtemps | Capte peu en air sec |
| Chlorure de calcium dans de la vermiculite | 0,4 à 0,6 L/jour | Capte beaucoup, même en air sec | Corrosif, peut couler : bac de rétention et gants |

**Le point faible est le condenseur.** S'il chauffe, la vapeur ne se condense plus. Il doit rester à l'ombre, avec de l'air autour. Lit chaud, condenseur froid.

**Le ventilateur** fait passer plus d'air la nuit, mais il consomme. L'essai B3 l'allume **une nuit sur deux** pour savoir s'il rapporte plus qu'il ne coûte.

## 4. La station de mesure

**Simplement.** Deux balances sous les bouteilles, des thermomètres, un capteur de soleil. Une ligne par minute sur la carte mémoire, un bilan chaque matin à 6 h.

| Grandeur | Capteur | Pourquoi celui-là |
|---|---|---|
| Eau produite | Balance (cellule de charge + HX711) | Quelques gouttes par minute : trop peu pour un débitmètre |
| Soleil | Cellule solaire étalonnée + INA219 | Un pyranomètre coûte trop cher |
| Températures | 8 sondes DS18B20, un thermocouple sur la plaque noire | La plaque peut dépasser 100 °C |
| Humidité | SHT31 | Fiable en air humide et salin |
| Sel dans l'eau | Sonde TDS | Prévient d'une fuite d'eau de mer |

**Pourquoi une journée de 6 h à 6 h ?** Le distillateur goutte encore le soir. Couper à minuit partagerait la production d'un jour entre deux bilans.

**Vider une bouteille sans fausser le compte.** Un saut de plus de 30 g en une minute ne peut pas venir du distillateur : le programme comprend qu'une
personne a touché la bouteille, attend trois pesées calmes et repart.

## 5. Les chiffres à calculer chaque jour

```
litres par m²        = eau produite (kg) ÷ surface (m²)
rendement            = eau produite × 2,4 MJ ÷ (soleil reçu en MJ/m² × surface)
énergie par litre    = soleil reçu (kWh) ÷ litres
```

**Exemple :** 0,25 m², 6 kWh/m² de soleil, 2,2 litres produits.
Soleil reçu : 1,5 kWh, soit 5,4 MJ. Chaleur utile : 2,2 × 2,4 = 5,3 MJ. Rendement : 98 %. Énergie : 0,68 kWh de soleil par litre.

## 6. Rendre l'eau buvable

| Étape | Ce qu'elle fait | Ce qu'elle ne fait pas |
|---|---|---|
| Filtre 5 µm | Retient les grains et les fibres | Ne retient pas les microbes |
| Charbon actif | Enlève goûts et odeurs (silicone, plastique) | Ne désinfecte pas |
| Calcite | Remet du calcium, corrige l'acidité | |
| LED UV-C | Détruit les microbes, si l'eau est claire et le débit assez lent | N'agit plus une fois l'eau sortie : récipient propre obligatoire |

**Aucune de ces étapes n'autorise à boire.** Seule l'analyse du laboratoire (essai T2), avec l'accord des encadrants, le permet.

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Eau produite salée (TDS > 50 mg/L) | Mèche qui touche la plaque du dessous, joint qui fuit | Arrêter, jeter l'eau, contrôler la lame d'air à la cale de 4 mm |
| Production qui baisse de jour en jour | Sel dans les mèches, vitre sale | Rincer à l'eau douce, augmenter le débit |
| Plaque du haut très chaude (> 90 °C) et peu d'eau | Mèche sèche | Vérifier les goutteurs et le niveau du réservoir |
| Buée sous la vitre | Fuite de vapeur vers le haut | Refaire le joint |
| Volet B : rien dans la bouteille | Condenseur trop chaud ou caisson qui fuit | Plus d'ombre, contrôler le joint |
| La LED de la carte clignote | Capteur perdu, batterie basse, carte SD absente | Lire le message au Moniteur série |
| Coupure de courant | — | Rien : la journée en cours est gardée, à 10 minutes près |

## 8. Le programme, fichier par fichier

| Fichier (`firmware/station_eau/`) | À lire pour comprendre… |
|---|---|
| `physique.h` | Les formules de l'air humide et des capteurs. **Commencer par lui** |
| `bilan.h` | La pesée continue et le bilan du jour |
| `surveillance.h` | Le ventilateur et les alarmes |
| `simulation.h` | La journée inventée, pour essayer sans capteur |
| `materiel.h` | Les broches et la lecture des capteurs |
| `station_eau.ino` | L'ordre des tâches et les commandes au clavier |

On peut l'essayer avec un ESP32 seul : `MODE_SIMULATION true`, une journée passe en 24 minutes.

## 9. Limites connues, et suites possibles

- Le prototype est petit : les pertes par les bords y pèsent plus que dans un grand module.
- La sonde TDS voit le sel, **pas les microbes ni les métaux**.
- Rejeter la saumure demande un peu d'attention : toujours diluée, jamais au même endroit dans une mare fermée.
- **Suites :** module d'un mètre carré ; condenseur refroidi par le sol ; volets du caisson motorisés (une broche est déjà réservée) ; envoi des mesures par Wi-Fi.
