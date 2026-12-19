# Modèle d'un projet complet (de A à Z)

Chaque dossier de projet (`P-00`, `U-01` à `U-10`, `E-01` à `E-10`) doit contenir **toutes** les
rubriques ci-dessous. Une rubrique encore vide reste dans le rapport avec la mention **« À compléter »**
et ce qui manque : on voit ainsi d'un coup d'œil ce qui reste à faire.

Règles communes : français, explications simples ; les valeurs calculées sont des **estimations** tant
qu'un essai ne les a pas confirmées ; aucune donnée personnelle (dépôt public).

## Fichiers du dossier

```
X-00-nom-du-projet/
  README.md          le rapport complet (rubriques 1 à 18 ci-dessous)
  CLAUDE.md          résumé court des décisions, pour reprendre le travail rapidement
  docs/
    materiel.md      nomenclature détaillée, prix, fournisseurs, matériel refusé
    calculs.md       dimensionnement complet, hypothèses, formules
    fabrication.md   étapes de fabrication, plans, réglages
    essais.md        une fiche par essai (méthode, mesures, conclusion)
    photos/          photos et vidéos de chaque étape
  firmware/          code des cartes (un dossier par programme, + diagram.json Wokwi si possible)
  logiciel/          code PC / web / Python, si le projet en a
  plans/             schémas électriques, fichiers 3D (STL, STEP), plans de découpe
```

## Rubriques du rapport (README.md)

### 1. Fiche d'identité
- Code et titre exacts (comme dans le dossier de présentation), catégorie (P, U ou E).
- Encadrants : Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh.
- Équipe : **pas de noms dans ce dépôt public** (liste chez le coordinateur).
- Statut (tableau des phases), date de début, date visée de fin, budget estimé.

### 2. Problème et contexte
- Quel problème on résout, pour qui, et pourquoi à Djibouti (chiffres avec leur source :
  climat, prix de l'électricité, de l'eau, etc.).
- Ce qui existe déjà (solutions du commerce, projets open source) et ce que le projet apporte.

### 3. Objectif et cahier des charges
- L'objectif en une phrase.
- Tableau des exigences **mesurables** : exigence, valeur visée, comment on la vérifie (essai n°).
- Contraintes : budget, taille, masse, climat (chaleur, poussière, sel), sécurité, délai.

### 4. Principe de fonctionnement
- La physique ou la théorie en termes simples (avec les formules utiles).
- Schéma bloc : entrées → traitement → sorties.

### 5. Choix de conception
- Tableau des options étudiées, critères, option retenue et **pourquoi**.
- Ce qui a été écarté et pourquoi (pour ne pas reposer la question).

### 6. Dimensionnement et calculs
- Hypothèses, formules, résultats chiffrés, marges de sécurité.
- Bilan de puissance et d'énergie (consommation, autonomie, rendement).
- Détail dans `docs/calculs.md`.

### 7. Matériel (nomenclature)
- Tableau : pièce, référence, quantité, caractéristiques utiles, rôle, **prix estimé**, où l'acheter
  (Djibouti ou en ligne), statut (à commander / commandé / reçu / fablab).
- Outillage nécessaire (fer à souder, multimètre, imprimante 3D…).
- **Budget total** estimé, puis réel.
- Matériel refusé et pourquoi.

### 8. Alimentation et câblage
- Source d'énergie, tensions, courants, protections (fusible, interrupteur d'arrêt d'urgence,
  diode, masse commune).
- Schéma électrique et tableau des broches.

### 9. Fabrication et mécanique
- Pièces à fabriquer (impression 3D en PETG, découpe, soudure, assemblage), plans, réglages.
- Étapes de montage dans l'ordre, avec photos.

### 10. Programme
- Architecture (qui fait quoi), fichiers, bibliothèques à installer et leurs versions.
- Commandes / interface, configuration (mots de passe dans un `config.h` **non publié**).
- Comment compiler, téléverser et simuler (Wokwi).

### 11. Plan de réalisation
- Les étapes dans l'ordre, du plus simple au plus complet, chacune avec ce qui prouve qu'elle est
  finie (un essai qui passe).
- Durée estimée de chaque étape, jalons, ce qui dépend de quoi.

### 12. Essais
- Tableau : n°, essai, méthode, résultat attendu, statut.
- Fiches détaillées dans `docs/essais.md` (date, montage, mesures, photos, conclusion).

### 13. Sécurité
- Risques (électrique, haute tension, chaleur, pièces en mouvement, produits, eau, batteries) et
  protections prévues. Règles à respecter pendant les essais.

### 14. Coût, énergie et impact
- Coût de fabrication, coût d'utilisation (énergie en kWh et en FDJ), économies ou service rendu.
- Ce que ça changerait à grande échelle à Djibouti.

### 15. Entretien et durabilité
- Résistance à la chaleur, à la poussière, à l'air salin ; pièces d'usure, entretien à prévoir.

### 16. Résultats et conclusion
- Ce qui marche, ce qui ne marche pas, écart entre estimations et mesures.
- Améliorations possibles, suite du projet.

### 17. Journal d'avancement
- Tableau daté de chaque avancée (et entrée dans `HISTORIQUE.md` à la racine pour les séances importantes).

### 18. Références et licences
- Fiches techniques, articles, projets open source utilisés (avec leur licence), sites consultés.

## Informations à demander à l'équipe ou au coordinateur

Ces informations ne se devinent pas ; tant qu'elles manquent, elles sont notées **« À compléter »** :

- Le texte du projet dans le **dossier de présentation** (ce qui a été promis aux enseignants).
- Le **budget** disponible et qui paie.
- Le **matériel déjà disponible** (fablab, université, matériel personnel) et l'accès aux outils
  (imprimante 3D, découpe laser, poste à souder, oscilloscope).
- Les **prix réels** payés et les fournisseurs utilisés à Djibouti.
- Les **délais** (dates de présentation, de soutenance).
- Les choix déjà faits par l'équipe et les essais déjà réalisés (avec mesures et photos).
