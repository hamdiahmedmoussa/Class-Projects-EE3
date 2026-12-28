# Projets de classe · Electric Engineering 3

Université de Djibouti, promotion 2026-2027.

Ce dépôt rassemble la conception complète des projets de la promotion : cahier des charges, calculs,
schémas, matériel, fabrication, code et essais. Chaque projet a son dossier, nommé comme dans le
dossier de présentation (P-00, U-01 à U-10, E-01 à E-10).

## État des projets

**Par quel projet commencer ?** [Le parcours](PARCOURS.md) donne l'ordre des 21 projets sur 3 ans, les pièces réutilisées et les achats restants.

Chaque dossier contient, dans `docs/`, trois documents pour commencer : `presentation.md` (le projet en 5 minutes), `fonctionnement.md` (en détail, avec schémas) et `planning.md` (temps, rôles, dates à remplir). Le matériel et la fabrication sont dans `materiel.md` et `fabrication.md`.

| Code | Projet | Dossier | État |
|---|---|---|---|
| **P-00** | Robot autonome à hydrogène vert (projet principal, plan sur 3 ans) | [`P-00-robot-hydrogene/`](P-00-robot-hydrogene/) | dossier rédigé, tous les programmes écrits (logique testée, hydrogène interdit par défaut), rien d'acheté ni d'essayé sur carte |
| **I. Projets utiles pour Djibouti** | | | |
| U-01 | Eau par le soleil, la mer et l'air (dessalement + eau atmosphérique) | [`U-01-eau-solaire/`](U-01-eau-solaire/) | dossier rédigé, programme écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| U-02 | Réservoir intelligent | [`U-02-reservoir-intelligent/`](U-02-reservoir-intelligent/) | dossier rédigé, programme écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| U-03 | Ville qui se répare seule (sécurité réseau) | [`U-03-ville-autoreparatrice/`](U-03-ville-autoreparatrice/) | dossier rédigé, programmes écrits (logique testée), rien d'acheté ni d'essayé sur carte |
| U-04 | Climatiseur solaire / hybride | [`U-04-clim-solaire-hybride/`](U-04-clim-solaire-hybride/) | dossier rédigé, programme de la maquette écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| U-05 | Coupure de la clim quand la salle est vide | [`U-05-coupure-clim/`](U-05-coupure-clim/) | dossier rédigé, programmes écrits (logique testée), rien d'acheté ni d'essayé sur carte |
| U-06 | Éolienne de toit | [`U-06-eolienne-toit/`](U-06-eolienne-toit/) | dossier rédigé, programme écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| U-07 | Réfrigérateur à vaccins sans batterie | [`U-07-frigo-vaccins/`](U-07-frigo-vaccins/) | dossier rédigé, programme écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| U-08 | Sentinelle des routes isolées | [`U-08-sentinelle-routes/`](U-08-sentinelle-routes/) | dossier rédigé, programme écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| U-09 | Panneaux solaires sous le climat de Djibouti (banc PV) | [`U-09-banc-pv/`](U-09-banc-pv/) | dossier rédigé, programmes écrits (logique testée), rien d'acheté ni d'essayé sur carte |
| U-10 | Compteur qui prédit la facture | [`U-10-compteur-facture/`](U-10-compteur-facture/) | dossier rédigé, programme écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| **II. Exploration scientifique** | | | |
| E-01 | Hoverboard magnétique | [`E-01-hoverboard-magnetique/`](E-01-hoverboard-magnetique/) | dossier rédigé, programmes écrits (logique testée), rien d'acheté ni d'essayé sur carte |
| **E-02** | **Bras et main robotiques** | [`E-02-bras-main/`](E-02-bras-main/) | **Phase 1 (main) : code testé sur Wokwi, matériel en commande ; gant conçu (code compilé, pas essayé)** |
| E-03 | Main bionique | [`E-03-main-bionique/`](E-03-main-bionique/) | dossier rédigé, programmes écrits (logique testée), rien d'acheté ni d'essayé sur carte |
| E-04 | Bobine Tesla musicale | [`E-04-bobine-tesla/`](E-04-bobine-tesla/) | dossier rédigé, programme de l'interrupteur écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| E-05 | Route qui recharge | [`E-05-route-recharge/`](E-05-route-recharge/) | dossier rédigé, programmes écrits (logique testée), rien d'acheté ni d'essayé sur carte |
| E-06 | Drone piloté par les doigts | [`E-06-drone-doigts/`](E-06-drone-doigts/) | dossier rédigé, programmes écrits (essayés avec un faux drone), rien d'acheté |
| E-07 | Volant d'inertie | [`E-07-volant-inertie/`](E-07-volant-inertie/) | dossier rédigé, programme écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| E-08 | Moteur Stirling solaire | [`E-08-stirling-solaire/`](E-08-stirling-solaire/) | dossier rédigé, enregistreur de mesures écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| E-09 | Énergie des vagues | [`E-09-energie-vagues/`](E-09-energie-vagues/) | dossier rédigé, programme de mesure écrit (logique testée), rien d'acheté ni d'essayé sur carte |
| E-10 | Batterie de sable | [`E-10-batterie-sable/`](E-10-batterie-sable/) | dossier rédigé, programme écrit (logique testée), rien d'acheté ni d'essayé sur carte |

Objectif : au moins 11 projets réalisés d'ici la fin du cursus.

**Planches pour le jury :** une image par projet, dans `docs/images/planche-simulation.png` de chaque dossier (3840 × 2160). Elles montrent des
**simulations**, pas des mesures. Pour les refaire : [`outils/planches/`](outils/planches/).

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

## Licence

Le code et les documents de ce dépôt sont sous licence **MIT** : voir [`LICENSE`](LICENSE). Elle couvre aussi le code repris du dépôt `hamdiahmedmoussa/Engineering-Project` (même auteur).
