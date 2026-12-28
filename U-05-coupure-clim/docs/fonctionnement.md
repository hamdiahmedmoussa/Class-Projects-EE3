# U-05 : comment ça marche, en détail

**Pour qui ?** Une équipe qui reprend le projet, un enseignant, un technicien. Chaque partie commence simplement, puis entre dans le détail.
Voir aussi : [présentation simple](presentation.md) · [matériel](materiel.md) · [calculs](calculs.md) · [fabrication](fabrication.md) · [essais](essais.md).

## 1. Vue d'ensemble

```mermaid
flowchart LR
  R[Radar LD2410C<br/>quelqu'un ?] --> E
  T[Récepteur infrarouge<br/>que fait la télécommande ?] --> E
  D[DHT22<br/>température] --> E
  H[Heure<br/>par internet] --> E
  B[Bouton prolonger] --> E
  E((ESP32<br/>les règles)) --> L[LED infrarouge<br/>vers la clim]
  E --> Z[Buzzer]
  E --> W[Page web<br/>sur téléphone]
  W -.-> C[PC central<br/>toutes les salles]
```

Une fois par seconde, l'ESP32 répond à trois questions : *la clim est-elle allumée ? y a-t-il quelqu'un ? quelle heure est-il ?* Puis il applique les règles.

## 2. Savoir s'il y a quelqu'un : le radar

**Simplement.** Un détecteur de mouvement ordinaire (PIR) oublie une personne immobile. Le radar, lui, voit la poitrine bouger quand on respire.

**En détail.** Le LD2410C émet à 24 GHz, soit une longueur d'onde de 12,5 mm. L'écho revient avec un décalage (phase) qui dépend de la distance. Une poitrine
qui avance de 3 mm allonge et raccourcit l'aller-retour de 6 mm : près d'une demi-longueur d'onde, donc un décalage facile à voir. Le module découpe la
salle en tranches de 0,75 m et a deux réglages de sensibilité par tranche : personne en mouvement, personne immobile.

**Dans le montage.** Sa sortie OUT passe à 3,3 V quand il voit quelqu'un (GPIO27). Le programme n'a que cette information : ni distance, ni nombre de personnes.

| Ce qui peut tromper le radar | Effet | Parade |
|---|---|---|
| Rideau ou feuille agités par la clim | Croit voir quelqu'un : clim allumée pour rien | Baisser la sensibilité « mouvement » des tranches concernées (T6) |
| Personne derrière un poteau ou un meuble en métal | Non vue | Changer l'emplacement (T5) |
| Passage dans le couloir, derrière une cloison légère | Croit voir quelqu'un | Limiter la portée à la salle |
| Vis ou plaque métallique devant le module | Ne voit plus rien | Seulement du plastique fin devant lui |

## 3. Parler à la clim : l'infrarouge

**Simplement.** Le boîtier imite la télécommande, et il l'écoute aussi pour savoir ce que les gens ont demandé.

**En détail.** Une télécommande de clim n'envoie pas « plus » ou « moins ». À chaque appui, elle envoie **tout l'état voulu** : marche, mode, température,
ventilation. Le message est fait d'éclairs de lumière à 940 nm, hachés 38 000 fois par seconde pour ne pas être confondus avec le soleil. Chaque marque a
son code ; la bibliothèque IRremoteESP8266 en connaît des dizaines.

Conséquences pratiques :
- il faut trouver **une fois** le protocole de la clim (essai T3) et l'écrire dans `config.h` (`PROTOCOLE_CLIM`) ;
- la clim ne répond pas. Le boîtier ne sait donc pas si son ordre a été reçu : d'où l'essai T4, 10 réussites sur 10 ;
- s'il manque un appui sur la vraie télécommande, il peut se tromper sur l'état de la clim jusqu'à l'appui suivant.

**Le transistor.** Une broche de l'ESP32 ne doit pas fournir les 35 mA de la LED. Elle commande un transistor 2N2222 avec 2,6 mA, et c'est lui qui laisse
passer le courant du 5 V.

## 4. Décider : les règles

```mermaid
flowchart TD
  A[Chaque seconde] --> B{Clim allumée ?}
  B -- non --> Z[Ne rien faire]
  B -- oui --> C{Vide depuis 15 min<br/>et hors plage protégée ?}
  C -- oui --> D[Éteindre<br/>compter le temps évité]
  C -- non --> F{Arrêt programmé<br/>dans 10 min ?}
  F -- oui --> G[Préavis : buzzer et message<br/>puis éteindre, sauf prolonger]
  F -- non --> H{Consigne sous 24 °C,<br/>pas encore corrigée ?}
  H -- oui --> I[Remonter à 24 °C, une fois]
  H -- non --> J{Encore 32 °C<br/>après 45 min ?}
  J -- oui --> K[Alerte : filtre, fenêtre, gaz ?]
  J -- non --> Z
```

| Règle | Réglage dans `config.h` | Pourquoi cette valeur |
|---|---|---|
| Éteindre une salle vide | `DELAI_SANS_PRESENCE_MIN 15` | Plus long qu'une petite pause ; assez long pour ne pas user le compresseur. Jamais moins de 5 |
| Arrêt programmé | `ARRET_H 18`, `PREAVIS_MIN 10`, `PROLONGER_MIN 30` | Fin des cours. `-1` : pas d'arrêt programmé |
| Consigne minimale | `CONSIGNE_MIN 24` | Confort correct, moins de consommation |
| Alerte « ne refroidit plus » | `SEUIL_SURCHAUFFE_C 32`, `DELAI_SURCHAUFFE_MIN 45` | Souvent un filtre bouché par la poussière |
| Plage protégée | `PLAGE_PROTEGEE_ACTIVE false` | À mettre sur `true` dans une **chambre** seulement : on n'éteint pas chez quelqu'un qui dort |

**Quelques cas particuliers, déjà prévus :**
- **Heure inconnue** (pas d'internet) : pas d'arrêt programmé, mais l'extinction d'une salle vide marche toujours.
- **Clim rallumée après l'arrêt programmé :** elle n'est plus coupée à heure fixe ce jour-là. Quelqu'un en a besoin.
- **Boîtier démarré après l'heure d'arrêt :** le préavis dure quand même 10 minutes entières.
- **Prolonger** ne dépasse jamais minuit.

## 5. Compter l'économie, sans exagérer

```
énergie évitée (kWh) = temps évité (h) × puissance de la clim (kW) × part de marche du compresseur (0,8)
francs évités        = énergie évitée × prix du kWh
```

**Exemple :** clim de 1 200 W, 3 h évitées : 3 × 1,2 × 0,8 = 2,9 kWh, soit environ 144 FDJ à 50 FDJ le kWh.

**Le piège :** personne ne sait quand la clim *aurait* été éteinte sans le boîtier. Si on comptait toute la nuit, le chiffre serait énorme et faux. Le
programme compte donc **3 heures au plus par extinction**. De plus, au retour des étudiants, la clim travaille davantage pour refroidir la salle : le
compteur ne le voit pas.

**La vraie preuve** vient donc d'ailleurs : une semaine en **mode observation** (`MODE_OBSERVATION true` : tout est noté, rien n'est éteint), puis un mois actif,
dans la même salle, avec un compteur d'énergie. C'est le cœur du projet.

## 6. Montrer : la page web et le PC central

- **La page du boîtier** s'ouvre avec un téléphone, sur le même Wi-Fi : état de la clim, présence, température, compte à rebours, cumul du mois, réglages.
- **Sans le Wi-Fi de la salle,** le boîtier crée son propre réseau, `Coupure-Clim`.
- **Le PC central** (`logiciel/central/central.py`) interroge chaque boîtier et montre toutes les salles sur une seule page.
- **Protection :** mot de passe obligatoire, jamais transmis en clair. Le programme **refuse de compiler** avec les mots de passe d'exemple, qui sont publics.

## 7. Ce qui se passe quand quelque chose ne va pas

| Panne | Ce que fait le boîtier | Ce qu'il faut faire |
|---|---|---|
| Coupure de courant | Redémarre seul ; perd 10 min de cumul au plus. **Il suppose la clim éteinte** | Si la clim se rallume seule après une coupure : un appui sur la télécommande, ou sur la page |
| Internet absent | Tout marche, sauf l'arrêt programmé et le cumul par mois | Vérifier le Wi-Fi |
| Capteur de température débranché | Les autres règles continuent, pas d'alerte de chaleur | Vérifier GPIO26 et la résistance de 10 kΩ |
| Fil du radar débranché | Lu comme « quelqu'un » : la clim n'est plus éteinte, sauf à l'arrêt programmé | Si une salle vide reste « occupée », vérifier GPIO27 et le 5 V |
| La clim ne réagit pas | Il croit l'avoir éteinte | Refaire T3 et T4 : protocole, orientation, portée |
| Télécommande utilisée hors de vue du récepteur | État affiché faux jusqu'au prochain appui | Déplacer le boîtier |

## 8. Le programme, fichier par fichier

| Fichier | À lire pour comprendre… |
|---|---|
| `regles.h` | Les décisions de base. **Commencer par lui**, il est court |
| `salle.h` | L'arrêt programmé, « prolonger », le temps évité, les mois |
| `coupure-clim.ino` | Comment les capteurs, l'infrarouge et la page sont reliés |
| `page.h` | La page web |
| `securite.h` | Les mots de passe |
| `config.exemple.h` | Tous les réglages, expliqués |

`regles.h` et `salle.h` ne dépendent pas de l'ESP32 : on les teste sans matériel. Toute modification doit être suivie des tests (`tests/`), lancés aussi par
GitHub pour le programme et la page centrale.

## 9. Limites connues, et suites possibles

- Un boîtier commande **une** clim. Deux clims dans une salle : deux boîtiers, ou une seconde LED orientée vers l'autre appareil si elle a le même protocole.
- Une clim commandée par un thermostat mural à fil ne peut pas être pilotée.
- **Suites :** lire la distance donnée par le radar (UART) pour ignorer le couloir ; faire relire l'état réel de la clim par une mesure de courant, posée par un
  électricien ; relier le boîtier à l'emploi du temps des salles.
