# Projet U-03 : la ville qui se répare seule (et la sécurité de son réseau)

Projet de catégorie I du dossier de classe (Electric Engineering 3, Université de Djibouti, 2026-2027).
Encadrants : Dr Fathi Farah Fadoul et **Mme** Hamda Abdi Atteyeh. Équipe : liste chez le coordinateur
(pas de noms dans ce dépôt public). Langue de travail : **français**, étape par étape, explications simples.

## Objectif (promis dans le dossier de présentation)
Maquette de ville en basse tension, réseau en boucle : des automates détectent un défaut, localisent le
tronçon, l'isolent et réalimentent les quartiers par un autre chemin ; réseau protégé par un pare-feu
industriel et une supervision, testé face à une attaque simulée **uniquement sur la maquette**.
Mesures promises : temps de rétablissement, quartiers réalimentés, commandes malveillantes bloquées.

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Laboratoire Modbus `labo-ot` sur PC (repris) | Fait : 13/13 tests (revérifié le 19/12/2026 ; 2 erreurs si sortie cp1252) |
| 1 | Automate ESP32 du labo (3 LED) | Compilé le 26/12/2026 (esp32 4.0.0), pas essayé sur carte |
| 2 | Simulateur de la boucle + `flisr.py` (PC) | Fait le 28/12/2026 : `logiciel/ville/`, 20/20 en simulation |
| 3-4 | Tronçon réel, puis maquette complète sur 1 ESP32 | À faire |
| 5-6 | 3 automates Modbus TCP + pare-feu adapté + attaques | À faire |

## Décisions prises
- **12 V continu** (très basse tension), **une seule** alimentation 12 V / 5 A pour les 2 postes, fusibles 1,25 A T par départ, arrêt d'urgence sur le + 12 V.
- **Boucle ouverte** : P-A –K1– Q1 –K2– Q2 –K3(ouvert)– Q3 –K4– Q4 –K5– P-B. Quartiers : Q1 Hôpital, Q2 Quartier résidentiel, Q3 Zone portuaire, Q4 Centre-ville.
- K1 et K5 = disjoncteurs (protection locale : 3 mesures > seuil → ouverture, 1 réenclenchement après 0,5 s, puis verrouillage). K2 et K4 = interrupteurs-sectionneurs (ne s'ouvrent que hors tension, servent d'indicateurs de passage de défaut). K3 = point d'ouverture.
- Organes = **relais 5 V 10 A avec optocoupleur** + **INA219 (shunt 0,1 Ω)** (6 modules : K3 mesuré des deux côtés) ; bobines alimentées par un convertisseur 12 → 5 V, jamais par l'ESP32.
- Défaut = résistance **4,7 Ω 25 W** par **interrupteur physique** seulement (pas de commande réseau pour créer un défaut).
- Estimations (calculs.md) : quartier ≈ 0,2 A ; courant max normal 0,8 A ; défaut ≈ 2,2-2,6 A (≈ 23-26 W dans la résistance, 50 W recommandée) ; **seuil 1,2 A** ; coupure ≈ 10 ms ; rétablissement ≈ 1,1-3 s (exigence ≤ 5 s).
- Protection **locale** dans chaque ESP32 (marche sans réseau) ; logique de rétablissement **centrale en Python** (`flisr.py`, `controleur.py`) passant par le pare-feu.
- Réseau du labo **isolé** (point d'accès sans internet). Mesure indépendante des temps par **analyseur logique** (ponts 10 k / 3,3 k sur Q1-Q4).
- Pièces imprimées en **PETG**.

## Code
- `logiciel/labo-ot/` : repris de `hamdiahmedmoussa/Engineering-Project`, branche `claude/projets-ingenierie`, dossier `labo-ot/` (11/12/2026). Python pur, aucune dépendance. Lancer `automate.py`, `pare_feu.py`, `supervision.py`, puis `demonstration_attaque.py --labo [--port 5020] [--usurper]`.
- `firmware/automate-esp32/` : automate Modbus TCP (port 502), Wi-Fi « Labo-OT » en 192.168.4.1, LED GPIO25/26/27. `config.h` à créer depuis `config.exemple.h` (non publié, refuse de compiler avec le mot de passe d'exemple). `firmware/tests/test_poste.cpp` : vérifié le 19/12/2026 (g++ 13.3.0, « Tous les tests passent. »). Compilation ESP32 refaite le 26/12/2026 : 973 556 octets (74 %).
- Tests : `cd logiciel/labo-ot && PYTHONIOENCODING=utf-8 python -P -m unittest discover -s tests -t .`

- `logiciel/ville/` (écrit le 28/12/2026) : `python ville.py` (page 8081), `python ville.py --essais`. Contrôleur 127.0.0.3, supervision 127.0.0.2.
- `firmware/automate-poste/` : un programme, trois rôles ; logique dans `poste_ville.h`, **mêmes règles que `reseau.py` : modifier les deux**. Compilation ESP32 (carte 4.0.0) réussie sur les serveurs de GitHub : vrai montage 997 121 octets (76 %), simulation 996 653 octets (76 %).
  Tests : `firmware/tests/test_poste_ville.cpp` (par le compilateur) et `logiciel/ville/tests` ; les relancer après toute modification.
- Un interrupteur (K2, K3, K4) peut couper un courant normal, jamais plus de 1 A (courant de défaut).

## Points ouverts
- Bug d'affichage Windows : « → » dans `pare_feu.journaliser()` → `UnicodeEncodeError` si sortie en cp1252 (2 tests échouent). Contournement `PYTHONIOENCODING=utf-8` ; correction à décider (code non modifié pour l'instant).
- Règle « 6 écritures/minute » incompatible avec le rétablissement : réglé, chaque source a ses droits (`regles_ville.py`).
- Le labo travaille en « vrais » ampères (dixièmes d'A, 120-350 A) ; la maquette en mA : nouvelle carte mémoire Modbus (voir README §10).
- À compléter par l'équipe : budget, matériel du fablab (imprimante 3D, outillage), fournisseurs et prix réels, dates, durée réelle des coupures à Djibouti (source), licence du code repris.

## Prochaines étapes
1. Essai T1 (ESP32 + 3 LED) dès réception d'un ESP32.
2. Essayer `firmware/automate-poste/` en simulation sur trois ESP32, avec `ville.py --automates`.
3. Commander le matériel (docs/materiel.md), puis tronçon unique (T3, T4).

## Documents pour les lecteurs
`docs/presentation.md` (grand public), `docs/fonctionnement.md` (détail), `docs/planning.md` (temps). Les garder d'accord avec le README et le programme.
