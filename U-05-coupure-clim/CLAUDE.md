# Projet U-05 : la climatisation qui s'éteint quand la salle se vide

Projet de la promotion Electric Engineering 3 (Université de Djibouti, 2026-2027), catégorie I.
Langue de travail : **français**. Avancer **étape par étape**, avec des explications simples.
Dépôt **public** : aucun nom d'étudiant, aucun mot de passe. Encadrants : Dr Fathi Farah Fadoul,
**Mme** Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur.

## Ce qui a été promis (dossier de présentation)
Radar de présence (type LD2410) + émetteur infrarouge + ESP32 + tableau de bord web. Éteindre après
une absence définie ; arrêt à heure fixe **avec préavis et possibilité de prolonger** ; centraliser
l'état des salles et l'énergie économisée ; mesurer heures évitées, kWh et **francs** par mois.
**Sans intervention sur le 220 V.** Point de vigilance : autorisation de l'administration.

## Décisions prises
- **Infrarouge** (bibliothèque IRremoteESP8266, `IRac`) : jamais de relais sur le secteur.
- **Radar LD2410C** sur sa sortie OUT (GPIO27) : voit les personnes immobiles. PIR refusé.
- **DHT22** (GPIO26) pour la température ; récepteur IR VS1838B (GPIO15) pour suivre la vraie
  télécommande ; LED IR via 2N2222 (GPIO4, 1 kΩ base, 100 Ω LED ≈ 35 mA ; 47 Ω si portée insuffisante).
- Alimentation : **chargeur USB 5 V certifié** ; boîtier en **PETG** ; DHT22 hors du boîtier.
- Délai sans présence 15 min (jamais < 5 min) ; mode éco 24 °C ; alerte si 32 °C après 45 min.
- Broches réservées : GPIO32 bouton « prolonger », GPIO25 buzzer, GPIO16/17 UART radar.
- Économie : le compteur du tableau de bord est une **borne haute** ; l'économie réelle se mesure par
  **semaine de référence (observation) puis mois actif**, au compteur d'énergie.

## Code
- Repris de `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`, dossier
  `coupure-clim/` (+ `commun/securite.h`, `SECURITE.md`). Seules modifications : identifiant
  d'exemple `"responsable"` dans `config.exemple.h`, `tests/test_securite.cpp` avec chemin adapté.
- `config.h` (Wi-Fi, mots de passe) **jamais publié** ; le programme refuse de compiler avec les
  mots de passe de l'exemple.
- Vérifié le 11/12/2026 : compilation ESP32 (carte 4.0.0, IRremoteESP8266 2.9.0, DHT 1.4.7) → voir
  `docs/essais.md` T1. Tests : syntaxe vérifiée avec le compilateur xtensa ; `test_regles` **pas encore
  exécuté** (pas de g++ pour ordinateur sur le poste).
- **Piège :** `estLaNuit()` rend « nuit » toute la journée si début = fin → la clim ne s'éteint jamais.
  En salle : plage courte (3 h – 4 h) en attendant une option propre.

## À faire ensuite (ordre du plan, README rubrique 11)
1. Lancer `test_regles` avec g++ ; simulation sur l'ESP32 (T2).
2. Commander le matériel (`docs/materiel.md`), puis T3 à T9.
3. Écrire les fonctions « salle de classe » (README rubrique 10) : arrêt programmé + préavis +
   prolonger, mode observation, cumul mensuel en FDJ (Preferences), correction début = fin, envoi au
   tableau central (`logiciel/`). Chaque règle d'abord dans `regles.h` avec ses tests.
4. Demander l'autorisation écrite de l'administration ; salle pilote (T10 à T12).

## Informations manquantes
Budget réel, fournisseurs et prix payés, matériel du fablab (imprimante 3D ?), dates, marque des clims
de l'université, tarif électrique de l'université, accès Wi-Fi/internet pour les boîtiers, salle(s)
d'essai autorisée(s), essais déjà faits par l'équipe.
