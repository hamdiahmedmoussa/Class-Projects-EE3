# Projets de classe · Electric Engineering 3

Université de Djibouti, promotion 2026-2027.

Ce dépôt rassemble la conception complète des projets de la promotion : cahier des charges, calculs,
schémas, matériel, fabrication, code et essais. Chaque projet a son dossier, nommé comme dans le
dossier de présentation (P-00, U-01 à U-10, E-01 à E-10).

## État des projets

| Code | Projet | Dossier | État |
|---|---|---|---|
| **P-00** | Robot autonome à hydrogène vert (projet principal, plan sur 3 ans) | — | À venir |
| **I. Projets utiles pour Djibouti** | | | |
| U-01 | Eau par le soleil, la mer et l'air (dessalement + eau atmosphérique) | — | Conception en cours |
| U-02 | Réservoir intelligent | — | À venir |
| U-03 | Ville qui se répare seule (sécurité réseau) | — | Conception en cours |
| U-04 | Climatiseur solaire / hybride | — | À venir |
| U-05 | Coupure de la clim quand la salle est vide | — | À venir |
| U-06 | Éolienne de toit | — | À venir |
| U-07 | Réfrigérateur à vaccins sans batterie | — | À venir |
| U-08 | Sentinelle des routes isolées | — | À venir |
| U-09 | Panneaux solaires sous le climat de Djibouti (banc PV) | — | À venir |
| U-10 | Compteur qui prédit la facture | — | À venir |
| **II. Exploration scientifique** | | | |
| E-01 | Hoverboard magnétique | — | À venir |
| **E-02** | **Bras et main robotiques** | [`E-02-bras-main/`](E-02-bras-main/) | **Phase 1 (main) : code testé sur Wokwi, matériel en commande ; gant conçu (code compilé, pas essayé)** |
| E-03 | Main bionique | — | À venir |
| E-04 | Bobine Tesla musicale | — | À venir |
| E-05 | Route qui recharge | — | À venir |
| E-06 | Drone piloté par les doigts | — | Conception en cours |
| E-07 | Volant d'inertie | — | À venir |
| E-08 | Moteur Stirling solaire | — | À venir |
| E-09 | Énergie des vagues | — | À venir |
| E-10 | Batterie de sable | — | À venir |

Objectif : au moins 11 projets réalisés d'ici la fin du cursus.

## Organisation d'un dossier de projet

```
X-00-nom-du-projet/
  README.md        rapport : objectif, cahier des charges, principe, matériel, câblage,
                   fabrication, programme, calculs, essais, sécurité, journal
  docs/            materiel.md, fabrication.md, calculs.md, essais.md, photos/
  firmware/        code des cartes (Arduino / ESP32)
```

Le modèle est [`E-02-bras-main/`](E-02-bras-main/).

## Règles

- Rédaction en français, explications simples.
- Les valeurs calculées sont marquées comme **estimations** tant qu'un essai ne les a pas confirmées.
- Chaque essai réalisé est noté dans `docs/essais.md`, avec photos quand c'est possible.
- Aucun mot de passe ni numéro d'étudiant dans le dépôt.
