# Mise en œuvre (« fabrication ») · E-06 Le drone piloté par les doigts

Ce projet ne demande presque pas de fabrication mécanique : le drone s'achète tout fait. Le travail
consiste à **installer le logiciel**, **préparer la zone de vol** et, en phase 2, **préparer la passerelle**
vers le drone. Les étapes ci-dessous sont dans l'ordre, chacune se termine par un essai (`docs/essais.md`).

## Étape 1 · Installer et lancer le simulateur (essai S0)

Sur le PC (Windows, Linux ou macOS), avec Node.js 20.19 ou plus récent (ou 22.12+) installé (exigence de Vite ; à vérifier au `npm install`) :

```bash
cd E-06-drone-doigts/logiciel/drone-gestes
npm install          # installe les bibliothèques et copie le moteur MediaPipe dans public/mediapipe
curl -L -o public/modeles/hand_landmarker.task \
  https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/latest/hand_landmarker.task
npm test             # 19 tests automatiques : gestes, stabilisation, simulation
npm run dev          # ouvre http://localhost:5173
```

Puis cliquer sur **« Activer la caméra »** et autoriser la caméra dans le navigateur.

Points à connaître :
- La caméra ne fonctionne que sur `localhost` ou une adresse `https://` (règle des navigateurs).
- Le modèle `hand_landmarker.task` (≈ 7,8 Mo) n'est pas dans le dépôt : il faut le télécharger (commande ci-dessus).
  Sous Windows, `curl` est disponible dans PowerShell (`curl.exe`) ; sinon, ouvrir l'adresse dans le navigateur et
  enregistrer le fichier dans `public/modeles/`.
- Sans connexion internet après l'installation, tout fonctionne : rien n'est chargé depuis un site extérieur.
- Pour une démonstration sans serveur de développement : `npm run build`, puis `npm run preview`.

## Étape 2 · Régler le poste de pilotage

| Réglage | Valeur conseillée | Pourquoi |
|---|---|---|
| Distance main → webcam | 0,5 à 1 m | La main doit occuper au moins 1/6 de l'image (`docs/calculs.md` § 6) |
| Éclairage | Lumière devant l'opérateur, pas de fenêtre derrière lui | Le contre-jour assombrit la main et augmente les erreurs |
| Fond | Uni, sans autre main visible | Le programme ne suit qu'**une** main (`numHands: 1`) |
| Position de la main | Paume face à la caméra, doigts vers le haut | Le pouce n'est pas utilisé ; les 4 autres doigts doivent être bien visibles |

Les réglages du programme (angles, délais, vitesses) sont des constantes en haut de chaque fichier :
`ZONE_MORTE` et `ANGLE_MAX` (`reconnaitre.ts`), `DUREE_CONFIRMATION`, `DUREE_CONFIRMATION_POING`,
`DELAI_MAIN_PERDUE` (`stabiliser.ts`), `PIECE` et `VITESSE` (`simulateur.ts`). Noter toute modification
dans le journal (README, rubrique 17) avec la raison et l'essai qui la justifie.

## Étape 3 · Démarches avant l'achat du drone (jalon administratif)

1. Se renseigner auprès de l'autorité de l'aviation civile de Djibouti sur les règles applicables à un
   mini-drone de moins de 250 g **volant uniquement en intérieur** (enregistrement, importation, autorisation).
   Résultat : **à compléter** (date, réponse écrite si possible).
2. Obtenir l'accord de l'université pour la salle d'essais (salle fermée, climatisée, au moins 4 m × 4 m,
   2,5 m sous plafond, sans ventilateur au plafond).
3. Faire valider les règles de sécurité (`README`, rubrique 13) par un encadrant.

## Étape 4 · Préparer la zone de vol (avant l'essai D1)

1. Dégager la salle : rien de fragile ni de suspendu, ventilateurs de plafond **arrêtés**, fenêtres fermées
   (courants d'air), climatiseur réglé sur une ventilation faible et non dirigé vers la zone.
2. Marquer au sol (ruban de couleur) : la zone de vol (4 m × 4 m), le point de décollage au centre,
   la **ligne de sécurité à 2 m** derrière laquelle restent l'opérateur, la webcam et le public.
3. Tendre le filet de protection entre la zone de vol et l'opérateur (si disponible).
4. Le sol doit être mat et texturé (le capteur de flux optique du Tello a besoin de motifs pour tenir sa
   position) : poser un tapis ou des bandes de ruban si le sol est brillant et uni.
5. Préparer le seau de sable et le sac ignifugé à côté du poste de charge.

## Étape 5 · Préparer le drone (essai D0)

1. Inspecter le drone à la réception : hélices, protège-hélices, batterie (ni gonflée, ni abîmée).
2. Mettre à jour le micrologiciel du Tello avec l'application officielle, si demandé (une seule fois).
3. Charger les 3 batteries dans le sac ignifugé, en salle climatisée, sous surveillance.
4. Connecter le PC au réseau Wi-Fi du Tello (`TELLO-XXXXXX`). Le PC perd alors l'accès à internet :
   faire `npm install` et télécharger le modèle **avant**.

## Étape 6 · Préparer la passerelle Python

Rien à installer à part Python 3.10 ou plus. S'entraîner d'abord avec le faux drone :

```bash
cd logiciel/passerelle_tello
python passerelle.py             # faux drone, aucun danger
python passerelle.py --voler     # vrai Tello, encadrant présent
```

Mode d'emploi et règles de sécurité : README, rubrique 10.

Ordre de mise au point : (a) passerelle au clavier seule, drone posé, hélices **démontées** pour vérifier
les commandes et la batterie ; (b) décollage/atterrissage avec protections ; (c) branchement du simulateur.

## Réglages à reporter ici après les essais

| Réglage | Valeur d'origine | Valeur retenue | Essai qui le justifie |
|---|---|---|---|
| `DUREE_CONFIRMATION` | 0,20 s | À compléter | S1, S3 |
| Facteur « doigt tendu » | 1,15 | À compléter | S1 |
| `ZONE_MORTE` / `ANGLE_MAX` | 12° / 40° | À compléter | S1 |
| Vitesse maximale `rc` du Tello | 30 % (prévu) | À compléter | D3, D5 |
