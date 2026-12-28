# U-07 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

> **Jamais de vrais vaccins dans ce prototype.** Essais avec des flacons d'eau seulement.

## 1. Vue d'ensemble

```mermaid
flowchart LR
  S["Panneau<br/>≈ 430 W"] --> U["Unité électronique<br/>du compresseur"] --> C["Compresseur"] --> SE["Serpentin<br/>−10 °C"] --> G["Glace<br/>≈ 14 kg"]
  G --> B["Bain d'eau<br/>4 °C au fond"] --> V["Compartiment<br/>2 à 8 °C"]
  TM["Thermostat<br/>mécanique"] -->|"peut interdire"| U
  E(("ESP32")) -->|"peut interdire"| U
  V -.->|"températures"| E
  B -.-> E
  E --> A["Alarme, page web,<br/>enregistrement"]
```

**Trois couches de sécurité, de la plus sûre à la moins sûre :** la physique de l'eau, le thermostat mécanique, le programme.

## 2. Le froid stocké dans la glace

**Simplement.** Tant qu'il reste de la glace, la température ne monte pas : toute la chaleur sert à la faire fondre.

**En détail.** Fondre 1 kg absorbe 334 kJ, soit 93 Wh. L'anneau de 14,5 kg stocke 1 345 Wh, et l'eau 300 Wh de plus : **1 640 Wh**. La chaleur qui entre à travers
l'isolant est de 22,5 W quand il fait 35 °C dehors. Autonomie : 1 640 ÷ 22,5 ≈ 70 heures.

**Tout se joue donc sur l'isolant.** Avec 15 cm de mousse, il n'y a que 0,49 W perdu par degré à travers les parois. Les fuites aux coins, au couvercle et aux tuyaux en ajoutent environ
40 % : c'est là qu'il faut être soigneux.

## 3. L'eau à 4 °C, le thermostat naturel

**Simplement.** L'eau à 4 °C coule. L'eau à 0 °C et la glace flottent. Le fond est donc toujours vers 4 °C.

**En détail.** L'eau douce atteint sa densité maximale à 4 °C. Si une paroi réchauffe un peu d'eau, celle-ci monte, touche la glace, refroidit et redescend à 4 °C. Ce courant
lent fait tout le travail.

**Deux conditions :**
1. **La glace ne doit jamais descendre jusqu'au compartiment.** Une sonde « limite » la surveille.
2. **L'eau doit être peu salée.** Chaque gramme de sel par litre abaisse de 0,2 °C la température où l'eau est la plus lourde. L'eau du robinet peut être salée : utiliser de l'eau
   dessalée ou en bouteille.

## 4. Autoriser le compresseur

**Simplement.** Le programme ne *commande* pas le compresseur : il peut seulement **l'interdire**. S'il tombe en panne, le thermostat mécanique garde la main.

```mermaid
flowchart TD
  A["Assez de soleil"] --> S{"Toutes les sondes<br/>répondent ?"}
  S -- non --> X["INTERDIT + alarme"]
  S -- oui --> G{"Glace loin de la limite ?<br/>plus de −0,5 °C"}
  G -- non --> Y["INTERDIT<br/>jusqu'à +1 °C à la limite"]
  G -- oui --> F{"Fond du bain<br/>au-dessus de 2,5 °C ?"}
  F -- non --> X
  F -- oui --> P{"Produits<br/>au-dessus de 3 °C ?"}
  P -- non --> Y2["INTERDIT<br/>assez de froid"]
  P -- oui --> T{"Arrêté depuis<br/>5 minutes ?"}
  T -- non --> W["Attendre"]
  T -- oui --> O["AUTORISÉ"]
```

**Pourquoi interdire en cas de doute ?** Trop chaud, on a des heures pour réagir. Gelé, c'est perdu tout de suite.

## 5. Les alarmes

| Alarme | Condition | Délai |
|---|---|---|
| **GEL** | Produits sous 2 °C, ou air du compartiment sous 1 °C | 5 minutes au plus |
| **CHAUD** | Produits au-dessus de 8 °C | 30 minutes |
| Sonde absente, fond trop froid | Capteur muet, ou fond à 2,5 °C et moins | Immédiat |
| Couvercle ouvert | Plus de 2 minutes | Bip |

Le bouton coupe **le son**, jamais l'alarme. Tout est noté dans un fichier, avec la durée passée hors de la plage.

**La sonde est plongée dans un flacon d'eau.** Elle mesure ainsi ce que ressent un vaccin, pas l'air qui se réchauffe dès qu'on ouvre.

## 6. Jour et nuit : économiser la petite pile

| | Jour | Nuit |
|---|---|---|
| ESP32 | Éveillé | Dort, se réveille toutes les 5 minutes |
| Wi-Fi et page | Oui | Non |
| Mesures | Toutes les 10 s | Toutes les 5 min |
| Alarme sonore | Oui | Oui |

## 7. Ce qui peut mal se passer

| Signe | Cause probable | Que faire |
|---|---|---|
| Alarme GEL | Glace trop basse, eau salée, sonde limite déplacée | Compresseur arrêté ; vérifier la jauge et la salinité |
| Alarme CHAUD après quelques jours gris | Réserve épuisée | Normal si l'autonomie est dépassée ; noter la durée |
| Glace qui diminue chaque jour | Panneau sale, condenseur bouché par la poussière, joint du couvercle | Nettoyer, refaire le joint |
| Le compresseur ne part jamais | Relais mal réglé, thermostat mécanique ouvert | Vérifier `RELAIS_ACTIF_HAUT` au multimètre |
| Compartiment qui flotte | La poussée de l'eau, 135 N (≈ 14 kg) | **Le bloquer** avant de remplir |
| Sifflement, trace d'huile | Fuite de fluide | Arrêter, aérer, appeler le frigoriste |

## 8. Le programme, fichier par fichier

| Fichier (`firmware/frigo_vaccins/`) | À lire pour comprendre… |
|---|---|
| `froid.h` | L'autorisation du compresseur et les alarmes. **Commencer par lui** |
| `bilan.h` | La glace restante et le bilan du jour |
| `simulation.h` | Le réfrigérateur imaginaire |
| `frigo_vaccins.ino` | Le jour, la nuit, le sommeil |
| `materiel.h`, `journal.h`, `page.h` | Capteurs, fichiers, page web |

Avec un ESP32 seul : `MODE_SIMULATION true`, une journée passe en 24 minutes. `s` retire le soleil, `g` simule un produit à 1,5 °C, `o` ouvre le couvercle.

**Utile tout de suite :** la partie surveillance fonctionne sur **n'importe quel réfrigérateur existant**, sans rien construire d'autre.

## 9. Limites connues, et suites possibles

- 10 litres utiles, pour un caisson de près d'un mètre : l'isolant prend la place.
- La nuit, l'alarme s'entend seulement sur place. L'envoi d'un SMS n'est pas écrit.
- La réserve de glace affichée est une estimation, corrigée par la jauge.
- **Suites :** alerte par SMS ; caisson plus compact avec des panneaux isolants sous vide ; comparaison avec un appareil homologué.
