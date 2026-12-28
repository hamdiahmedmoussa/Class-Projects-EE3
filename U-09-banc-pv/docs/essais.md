# Fiches d'essais du banc photovoltaïque (U-09)

Remplir une fiche par essai : date, montage, mesures, ce qui a marché, ce qui n'a pas marché.
Ajouter une photo ou une vidéo dans `docs/photos/` quand c'est possible.
**Aucun résultat n'est inventé** : tout ce qui n'a pas été mesuré reste vide ou « À compléter ».

Le **protocole de mesure** des essais sur panneaux (E6 à E16) doit être relu et validé par les encadrants
**avant** le début des essais, comme promis dans le dossier de présentation.

## Tableau récapitulatif

| N° | Essai | Critère de réussite | Statut |
|---|---|---|---|
| E0 | Compilation du programme d'origine (ESP32) | Compile sans erreur avec un `config.h` valide | **Réussi** le 19/12/2026 |
| E1 | Tests des calculs sur ordinateur | « Tous les tests passent. » | Partiel : `test_securite` réussi à la compilation ; `test_solaire` compile mais exécution non vérifiée (pas de g++) |
| E2 | Mode simulation sur une vraie carte ESP32 | Page web accessible, courbe de la journée simulée | À faire |
| E3 | Étalonnage des INA219 | Écart ≤ 1 % avec le multimètre | À faire |
| E4 | Sondes DS18B20 et collage | Écart ≤ 1 °C avec le thermomètre de référence | À faire |
| E5 | Un panneau au soleil, une journée | Courbe en cloche complète, énergie du jour cohérente | À faire |
| E6 | Intercalibration des 4 panneaux propres | Facteurs ki stables à ± 0,5 % d'un jour à l'autre | À faire |
| E7 | Mesure de Isc par MOSFET | Isc mesuré à ± 2 % de Isc × G/1000 attendu ; aucun échauffement | À faire |
| E8 | Cellule de référence | Écart ≤ 5 % avec un pyranomètre (si disponible) | À faire |
| E9 | Enregistrement sur carte SD et coupure de courant | 72 h sans ligne manquante ; reprise seule après coupure | À faire |
| E10 | Bilan énergétique de l'alimentation autonome | Batterie jamais sous 20 % sur 7 jours | À faire |
| E11 | Mécanisme de nettoyage à vide | 20 allers-retours sans blocage ; arrêt sur blocage en ≤ 25 s | À faire |
| E12 | Efficacité d'un passage de brosse | Gain mesuré ≥ 80 % du gain d'un nettoyage manuel | À faire |
| E13 | Déclenchement automatique | Nettoyage déclenché au seuil, jamais plus d'une fois par jour | À faire |
| E14 | Refroidissement passif de P3 | ΔT et gain mesurés et comparés à l'estimation (1 à 3 %) | À faire |
| E15 | Comparaison des technologies (P4 / P1) | Rendement spécifique (Wh/Wc) mesuré sur 30 jours | À faire |
| E16 | Campagne d'une année | 12 mois de données, ≥ 95 % de jours complets | À faire |
| E17 | Tenue mécanique et sécurité sur le toit | Inspection mensuelle sans défaut | À faire |

---

## E0 : compilation du programme d'origine

- **Date :** 19/12/2026.
- **Montage :** aucun (ordinateur seul).
- **Méthode :** copie de `firmware/suivi-solaire/` dans un dossier temporaire, création d'un `config.h`
  à partir de `config.exemple.h` avec des mots de passe d'essai (non publiés), puis
  `arduino-cli compile --fqbn esp32:esp32:esp32 suivi-solaire` (carte esp32:esp32 4.0.0 ;
  bibliothèques Adafruit INA219 1.2.3, Adafruit BusIO 1.17.4, OneWire 2.3.8, DallasTemperature 4.0.6).
- **Résultat :** **réussi** (code de sortie 0). Le croquis utilise 1 069 554 octets (81 %) de la mémoire programme sur 1 310 720, et 63 920 octets (19 %) de mémoire dynamique. Programme non encore téléversé sur une carte (voir E2).
- **Contrôle lors de la 2e relecture (19/12/2026) :** les fichiers du projet ont été comparés de nouveau
  à ceux du dépôt d'origine (téléchargés avec `gh api`) : seules différences, l'identifiant d'exemple
  `banc-pv` et le chemin d'inclusion de `tests/test_securite.cpp`. Une nouvelle compilation a été lancée
  (même commande, mots de passe d'essai non publiés) mais **n'était pas terminée après ≈ 30 min** (poste
  très chargé par d'autres compilations) : son résultat n'est **pas** noté ici. Le résultat de E0
  ci-dessus reste celui de la première compilation.
- **Remarque :** avec le `config.h` d'exemple non modifié, la compilation **doit** échouer (mots de passe
  publics refusés par `securite.h`) : c'est voulu.

## E1 : tests des calculs sur ordinateur

- **Commande :** depuis le dossier du projet,
  `g++ -std=c++17 -o test tests/test_solaire.cpp && ./test` puis
  `g++ -std=c++17 -o test tests/test_securite.cpp && ./test`.
- **Résultat le 19/12/2026 :** **exécution non vérifiée** : aucun compilateur g++ pour ordinateur (ni clang)
  n'est installé sur le poste utilisé. Vérification partielle faite avec le compilateur croisé de l'ESP32
  (`xtensa-esp32-elf-g++` 15.2.0, `-std=c++17 -fsyntax-only`) : les deux fichiers **compilent sans erreur**.
  Pour `test_securite.cpp`, cela suffit : ses vérifications sont des `static_assert`, contrôlées par le
  compilateur, donc **réussies**. Pour `test_solaire.cpp`, les `assert` ne s'exécutent qu'au lancement :
  **non vérifiés**. À relancer sur un poste avec g++ (MSYS2, Linux) et noter le résultat ici.
- **Vérification complémentaire le 19/12/2026 (relecture du dossier) :** toujours aucun g++ ni clang sur le
  poste. Les 9 `assert` de `test_solaire.cpp` ont été **recopiés en Python** avec les 4 formules de
  `solaire.h` (script jetable, non versionné, lancé avec `python -I`, Python 3.14) : sortie
  « toutes les vérifications passent ». Cela confirme les **formules et les valeurs attendues**, mais ce
  n'est **pas** l'exécution du test C++ lui-même : E1 reste **partiel**.
- **2e relecture (19/12/2026) :** toujours ni g++ ni clang sur le poste. Les 9 vérifications refaites en
  Python (`python -I`, script jetable) : réussies ; les calculs du dossier (températures NOCT, autonomie de
  la batterie, vent, intervalle de nettoyage, budget, volume de données) recalculés au passage.
- **Résultat le 28/12/2026 : réussi.** `test_solaire`, `test_securite` et `test_banc` (banc complet, 65 vérifications) compilés et
  **exécutés** en C++ sur les serveurs de GitHub, qui les relancent à chaque envoi.
- **Résultat attendu :** « Tous les tests passent. » pour les deux fichiers.

## E2 : mode simulation sur une vraie carte

- **But :** vérifier le programme et la page web sans panneau.
- **Méthode :** `MODE_SIMULATION true`, Wi-Fi rempli, mots de passe changés ; téléverser ; ouvrir
  l'adresse affichée dans le moniteur série (115200 bauds) sur un téléphone ; se connecter.
- **Mesures :** page affichée : oui / non ; demande de mot de passe : oui / non ; courbe qui avance :
  oui / non ; heure exacte récupérée : oui / non
- **Critère de réussite :** les quatre réponses « oui ».
- **Conclusion :**

## E3 : étalonnage des INA219

- **Montage :** alimentation de laboratoire ou panneau, multimètre en série (courant) et en parallèle
  (tension) avec chaque INA219.
- **Méthode :** 3 points : ≈ 0,2 A, ≈ 0,6 A, ≈ 1,1 A ; tension ≈ 12 V et ≈ 18 V.

| INA219 (adresse) | U multimètre | U INA219 | Écart % | I multimètre | I INA219 | Écart % |
|---|---|---|---|---|---|---|
| 0x40 bus 0 (P1) | | | | | | |
| 0x41 bus 0 (P2) | | | | | | |
| 0x44 bus 0 (P3) | | | | | | |
| 0x45 bus 0 (P4) | | | | | | |
| 0x40 bus 1 (référence) | | | | | | |
| 0x41 bus 1 (batterie) | | | | | | |

- **Critère de réussite :** écart ≤ 1 % sur chaque point ; sinon noter un facteur de correction.
- **Conclusion :**

## E4 : sondes DS18B20 et collage

- **Méthode :** 1) les 5 sondes ensemble dans un verre d'eau avec un thermomètre de référence, à
  ≈ 25 °C puis ≈ 60 °C (eau chaude) ; 2) une sonde collée au dos d'un panneau au soleil, comparée à un
  thermomètre infrarouge visé sur le dos du panneau.

| Sonde (adresse) | Référence 25 °C | Mesure | Référence 60 °C | Mesure |
|---|---|---|---|---|
| T1 | | | | |
| T2 | | | | |
| T3 | | | | |
| T4 | | | | |
| Rechange | | | | |

- **Critère de réussite :** écart ≤ 1 °C.
- **Conclusion :**

## E5 : un panneau au soleil, une journée

- **Montage :** étape 1 de `fabrication.md`, `MODE_SIMULATION false`, puissance et coefficient du panneau
  dans `config.h`.
- **Mesures :** puissance maximale du jour : ___ W à ___ h ; température maximale : ___ °C ; énergie du jour :
  ___ Wh ; perte due à la chaleur affichée à 13 h : ___ % ; température du dissipateur à 13 h : ___ °C
- **Critère de réussite :** courbe en cloche de ≈ 6 h à 18 h ; énergie cohérente avec l'estimation
  (≈ 60 à 90 Wh par beau temps pour 20 W, **estimation**).
- **Conclusion :**

## E6 : intercalibration des 4 panneaux propres

- **Méthode :** les 4 panneaux propres, côte à côte, même inclinaison, **7 jours** ; P3 encore sans
  dissipateur. Nettoyage manuel des 4 chaque matin. Calculer chaque jour ki = Isc,i ÷ Isc,1 et
  kPi = Pi ÷ P1 (médiane de 10 h à 14 h, ciel clair).

| Jour | k2 | k3 | k4 | kP2 | kP3 | kP4 | Ciel |
|---|---|---|---|---|---|---|---|
| 1 | | | | | | | |
| 2 | | | | | | | |
| 3 | | | | | | | |
| 4 | | | | | | | |
| 5 | | | | | | | |
| 6 | | | | | | | |
| 7 | | | | | | | |

- **Critère de réussite :** chaque facteur varie de moins de ± 0,5 % d'un jour à l'autre.
- **Conclusion (facteurs retenus) :**

## E7 : mesure de Isc par MOSFET

- **Méthode :** court-circuit de 200 ms commandé par le programme ; comparer à un court-circuit franc
  mesuré au multimètre (calibre 10 A) juste après. Mesurer la tension VIN− pendant le court-circuit.
- **Mesures :** Isc programme : ___ A ; Isc multimètre : ___ A ; tension résiduelle : ___ V ;
  MOSFET tiède : oui / non
- **Critère de réussite :** écart ≤ 2 % ; tension résiduelle ≤ 0,3 V ; aucun échauffement.
- **Conclusion (le MOSFET conduit-il assez à 3,3 V ?) :**

## E8 : cellule de référence

- **Méthode :** si un pyranomètre est disponible (**À compléter**), les placer côte à côte, même
  inclinaison, une journée claire. Sinon, utiliser la valeur Isc STC de l'étiquette.
- **Mesures :** facteur G ÷ Isc,ref retenu : ___ W/m² par A ; écart maximal entre 10 h et 14 h : ___ %
- **Critère de réussite :** écart ≤ 5 %.
- **Conclusion :**

## E9 : enregistrement sur carte SD et coupure de courant

- **Méthode :** 72 h d'enregistrement ; pendant ce temps, couper l'alimentation 3 fois (≈ 1 min).
- **Mesures :** lignes attendues : ___ ; lignes présentes : ___ ; reprise automatique après chaque coupure :
  oui / non ; heure juste après coupure (DS3231) : oui / non ; fichier lisible dans un tableur : oui / non
- **Critère de réussite :** aucune ligne manquante en dehors des coupures ; reprise seule.
- **Conclusion :**

## E10 : bilan énergétique de l'alimentation autonome

- **Méthode :** 7 jours sur batterie et panneau d'alimentation ; l'INA219 batterie enregistre tension et
  courant.
- **Mesures :** consommation moyenne : ___ Wh/jour (estimation : ≈ 17 à 24 Wh/jour) ; tension minimale
  de la batterie : ___ V ; température maximale dans le boîtier : ___ °C
- **Critère de réussite :** batterie jamais sous ≈ 20 % ; boîtier sous 50 °C.
- **Conclusion :**

## E11 : mécanisme de nettoyage à vide

- **Méthode :** 20 allers-retours commandés ; puis bloquer le chariot à la main (gant) au milieu du trajet ;
  puis débrancher un fin de course.
- **Mesures :** durée d'un aller : ___ s ; courant moteur : ___ A ; arrêt sur blocage après ___ s ;
  arrêt d'urgence coupe le moteur immédiatement : oui / non
- **Critère de réussite :** aucun blocage en fonctionnement normal ; arrêt en ≤ 25 s sur blocage ;
  arrêt d'urgence immédiat.
- **Conclusion :**

## E12 : efficacité d'un passage de brosse

- **Méthode :** après ≥ 7 jours sans nettoyage, à ≈ 11 h par ciel clair : gain de la brosse mesuré par le
  rapport r = Isc,1 ÷ Isc,2 (calculs § 5) ; puis nettoyage manuel complet de P1 (chiffon microfibre sec)
  et nouveau gain.
- **Mesures :** gain brosse : ___ % ; gain supplémentaire du nettoyage manuel : ___ % ; traces visibles
  après brosse : oui / non
- **Critère de réussite :** gain brosse ≥ 80 % du gain total.
- **Conclusion :**

## E13 : déclenchement automatique

- **Méthode :** seuil abaissé temporairement à 1 % pour provoquer un déclenchement ; vérifier les
  conditions (heure, éclairement, une fois par jour au plus) dans le journal.
- **Mesures :** date et heure du déclenchement : ___ ; perte estimée au déclenchement : ___ % ; gain
  mesuré : ___ %
- **Critère de réussite :** déclenchement conforme aux règles ; aucun double nettoyage dans la journée.
- **Conclusion :**

## E14 : refroidissement passif de P3

- **Méthode :** 30 jours après pose du dissipateur ; comparer T3 et T1, P3 ÷ (kP3 × P1).
- **Mesures :** écart moyen de température à midi : ___ °C ; gain de puissance moyen à midi : ___ % ;
  gain d'énergie sur la journée : ___ %
- **Critère de réussite :** mesures obtenues et comparées à l'estimation (≈ 1 à 3 %).
- **Conclusion :**

## E15 : comparaison des technologies

- **Méthode :** 30 jours ; rendement spécifique = énergie du jour ÷ puissance nominale (Wh/Wc), pour P1
  (mono) et P4 (poly), nettoyés ensemble par la brosse.
- **Mesures :** Wh/Wc P1 : ___ ; Wh/Wc P4 : ___ ; écart : ___ %
- **Critère de réussite :** mesures obtenues sur 30 jours complets.
- **Conclusion :**

## E16 : campagne d'une année

Une ligne par mois. Pertes en % ; « gain nettoyages » = moyenne des gains mesurés à chaque passage.

| Mois | Jours complets | Perte poussière P2 (fin de mois) | Vitesse d'encrassement (%/jour) | Nb de nettoyages | Gain moyen par nettoyage | Perte chaleur moyenne à midi | Énergie P1 (kWh) |
|---|---|---|---|---|---|---|---|
| 1 | | | | | | | |
| 2 | | | | | | | |
| 3 | | | | | | | |
| 4 | | | | | | | |
| 5 | | | | | | | |
| 6 | | | | | | | |
| 7 | | | | | | | |
| 8 | | | | | | | |
| 9 | | | | | | | |
| 10 | | | | | | | |
| 11 | | | | | | | |
| 12 | | | | | | | |

- **Critère de réussite :** ≥ 95 % de jours complets ; données publiées (base de données ouverte).
- **Conclusion :**

## E17 : tenue mécanique et sécurité sur le toit

- **Méthode :** inspection chaque mois et après chaque tempête de sable : lest en place, visserie, câbles,
  presse-étoupes, corrosion, état de la brosse, propreté de la cellule de référence.

| Date | Défaut constaté | Action |
|---|---|---|
| | | |

- **Critère de réussite :** aucun défaut mettant en danger les personnes ou le matériel.
