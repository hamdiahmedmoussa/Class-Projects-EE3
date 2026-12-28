# U-03 · La ville qui se répare seule

![Planche de simulation](docs/images/planche-simulation.png)

*Simulation : résultats de calcul, pas des mesures. Image refaite par `python outils/planches/planche.py u03`.*

Rapport de projet. Promotion Electric Engineering 3, Université de Djibouti (2026-2027).
Catégorie I (projets utiles pour Djibouti), fiche U-03 du dossier de présentation.

> **La question posée :** un réseau électrique peut-il rétablir le courant avant même l'arrivée d'un technicien ?

Une maquette de ville alimentée en **très basse tension (12 V)** par un réseau **en boucle**. Des automates
(ESP32) détectent un défaut, trouvent le tronçon touché, l'isolent et réalimentent les autres quartiers par
un autre chemin, en quelques secondes. Le réseau est surveillé par une supervision et protégé par un
**pare-feu Modbus** testé face à une attaque simulée (uniquement sur la maquette).

La partie cybersécurité existe déjà : le **laboratoire Modbus** (`labo-ot`) a été repris du dépôt
`Engineering-Project` (voir [§10](#10-programme) et [§18](#18-références-et-licences)). La partie
« réseau qui se répare » (maquette, protection, logique de rétablissement) reste à construire.

## Par où commencer ?

| Vous êtes… | Lisez |
|---|---|
| Nouveau dans le projet, ou membre du jury | [Présentation en clair](docs/presentation.md) (5 minutes) |
| Curieux de savoir comment ça marche | [Fonctionnement détaillé](docs/fonctionnement.md) |
| Prêt à construire | [Matériel](docs/materiel.md), [fabrication](docs/fabrication.md), [planning et temps](docs/planning.md) |
| Chargé des mesures | [Essais](docs/essais.md) et [calculs](docs/calculs.md) |

Le rapport complet suit.

## Sommaire

1. [Fiche d'identité](#1-fiche-didentité)
2. [Problème et contexte](#2-problème-et-contexte)
3. [Objectif et cahier des charges](#3-objectif-et-cahier-des-charges)
4. [Principe de fonctionnement](#4-principe-de-fonctionnement) (détail : [`docs/fonctionnement.md`](docs/fonctionnement.md))
5. [Choix de conception](#5-choix-de-conception)
6. [Dimensionnement et calculs](#6-dimensionnement-et-calculs) (détail : [`docs/calculs.md`](docs/calculs.md))
7. [Matériel (nomenclature)](#7-matériel-nomenclature) (détail : [`docs/materiel.md`](docs/materiel.md))
8. [Alimentation et câblage](#8-alimentation-et-câblage)
9. [Fabrication et mécanique](#9-fabrication-et-mécanique) (détail : [`docs/fabrication.md`](docs/fabrication.md))
10. [Programme](#10-programme)
11. [Plan de réalisation](#11-plan-de-réalisation) (temps détaillés : [`docs/planning.md`](docs/planning.md))
12. [Essais](#12-essais) (fiches : [`docs/essais.md`](docs/essais.md))
13. [Sécurité](#13-sécurité)
14. [Coût, énergie et impact](#14-coût-énergie-et-impact)
15. [Entretien et durabilité](#15-entretien-et-durabilité)
16. [Résultats et conclusion](#16-résultats-et-conclusion)
17. [Journal d'avancement](#17-journal-davancement)
18. [Références et licences](#18-références-et-licences)

---

## 1. Fiche d'identité

| | |
|---|---|
| Code et titre | **U-03 · La ville qui se répare seule** (et la sécurité de son réseau) |
| Catégorie | I : projets utiles pour Djibouti |
| Encadrants | Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh |
| Équipe | Liste chez le coordinateur (pas de noms dans ce dépôt public) |
| Faisabilité annoncée | Bonne : basse tension, sans danger ; base logicielle Modbus déjà existante |
| Date de début | À compléter (le dossier de présentation indique « conception en cours ») |
| Date visée de fin | À compléter (dates de présentation et de soutenance) |
| Budget estimé | ≈ 150 à 225 USD pour la version de base (≈ 26 700 à 40 000 FDJ), jusqu'à ≈ 350 USD avec toutes les options, **estimation** : voir [§7](#7-matériel-nomenclature) |

| Phase | Contenu | Statut |
|---|---|---|
| 0 | Laboratoire Modbus sur PC (automate simulé, pare-feu, supervision, attaque) | **Fait** (repris) : 13 tests passent (revérifié le 19/12/2026) |
| 1 | Automate ESP32 du laboratoire (3 LED = 3 disjoncteurs) | Compilation réussie le 26/12/2026 ; logique `poste.h` testée sur PC le 19/12/2026 ; pas encore essayé sur carte |
| 2 | Simulateur du réseau en boucle + logique de rétablissement (PC) | **Fait** le 28/12/2026 : 20 auto-réparations sur 20 en simulation, 1,4 s au plus |
| 3 | Un tronçon réel : relais, capteur de courant, défaut simulé, protection locale | À faire |
| 4 | Maquette complète (4 quartiers, 5 organes de coupure), rétablissement automatique | À faire |
| 5 | Automates répartis en Modbus TCP + pare-feu adapté + supervision de la maquette | À faire |
| 6 | Essais d'attaque sur la maquette, démonstration et rapport chiffré | À faire |

## 2. Problème et contexte

### Le problème

Quand un câble est endommagé dans un quartier, la protection du poste coupe **tout le départ** : tous
les quartiers alimentés par ce départ sont privés d'électricité, pas seulement le tronçon abîmé. Sans
automatisation, il faut qu'une équipe se déplace, cherche le défaut, ouvre à la main les interrupteurs
autour, puis referme le reste : cela prend **plusieurs heures** (ordre de grandeur cité dans le dossier
de présentation ; la durée moyenne réelle des coupures à Djibouti est **à compléter** avec une source,
par exemple Électricité de Djibouti ou les enquêtes de la Banque mondiale).

Deuxième problème : les réseaux électriques sont devenus des **cibles d'attaques informatiques**. En
décembre 2015 en Ukraine, des attaquants ont pris le contrôle de la supervision de trois distributeurs
et ouvert des disjoncteurs à distance : environ 225 000 clients ont été privés de courant pendant
plusieurs heures (rapport SANS ICS / E-ISAC, 2016). Les automates industriels parlent souvent
**Modbus**, un protocole de 1979 **sans aucun mot de passe** : qui peut lui parler peut lui donner des ordres.

### Pourquoi à Djibouti

- L'électricité est **chère** : environ **28 cents de dollar le kWh** en 2022, contre 5 cents en Éthiopie
  voisine (Africa Energy Portal). Chaque heure de coupure coûte aux entreprises, aux hôpitaux et aux
  ménages (aliments perdus, climatisation arrêtée par 40 °C).
- Le pays **dépend fortement de l'électricité importée** d'Éthiopie (Trésor français, fiche Djibouti) :
  une perturbation de la ligne d'interconnexion ou d'un poste touche beaucoup de monde d'un coup.
- Le réseau grandit (parc éolien du Ghoubet, 60 MW, inauguré en septembre 2023) et se numérise : c'est
  le bon moment pour former des ingénieurs à l'automatisation **et** à la sécurité des réseaux.
- Le **port** et les zones industrielles sont des sites sensibles où la continuité d'alimentation compte.

### Ce qui existe déjà

| Solution | Ce qu'elle fait | Limite pour nous |
|---|---|---|
| Systèmes « FLISR » des grands constructeurs (ABB, Schneider Electric, Siemens…) | Localisation du défaut, isolement et réalimentation automatiques sur les vrais réseaux de distribution | Très chers, fermés, impossibles à étudier de l'intérieur |
| Réseaux « auto-cicatrisants » des distributeurs (ex. en France : organes de manœuvre télécommandés et détecteurs de passage de défaut) | Le même principe, à grande échelle | Pas accessible à des étudiants |
| Bancs pédagogiques de protection (Lucas-Nülle, Leybold…) | Montrent la protection d'une ligne | Coûteux, ne montrent pas la cybersécurité |
| OpenPLC, pymodbus (open source) | Automate logiciel, bibliothèque Modbus | Ne contiennent ni réseau, ni logique de rétablissement |

**Ce que le projet apporte :** une maquette peu chère, ouverte et entièrement documentée, qui montre
**chiffres à l'appui** les deux faces d'un réseau moderne : se réparer seul, et résister à une commande
malveillante. Le code est écrit à la main et commenté en français, pour être compris octet par octet.

## 3. Objectif et cahier des charges

**Objectif en une phrase :** construire une maquette de ville en 12 V dont le réseau en boucle rétablit
le courant dans les quartiers sains **en moins de 5 secondes** après un défaut, et dont le pare-feu bloque
**toutes** les commandes malveillantes de nos scénarios d'attaque sans gêner l'exploitation normale.

| N° | Exigence | Valeur visée | Vérification |
|---|---|---|---|
| X1 | Détection et coupure d'un défaut par le disjoncteur de tête | En moins de **20 ms** | Essai T4 |
| X2 | Pas de déclenchement intempestif en fonctionnement normal | 0 déclenchement en **30 min** à pleine charge | Essai T4 |
| X3 | Localisation du tronçon en défaut | Bon tronçon dans **100 %** des cas (4 positions × 5 essais) | Essai T5 |
| X4 | Temps de rétablissement des quartiers sains (défaut → dernier quartier sain réalimenté) | **≤ 5 s** (estimation du calcul : ≈ 1,5 à 3 s) | Essai T5 |
| X5 | Quartiers réalimentés | Tous les quartiers sauf celui du tronçon en défaut (3 sur 4) | Essai T5 |
| X6 | Défaut fugitif (qui disparaît seul) | Tout le réseau réalimenté par réenclenchement, sans isolement | Essai T6 |
| X7 | Commandes malveillantes bloquées par le pare-feu | **100 %** des scénarios de la liste (T7) | Essai T7 |
| X8 | Commandes légitimes bloquées par erreur (faux positifs) | **0** sur 50 commandes d'exploitation | Essai T7 |
| X9 | Retard ajouté par le pare-feu | **< 20 ms** par requête (estimation à mesurer) | Essai T7 |
| X10 | Le défaut ne peut **pas** être créé par le réseau informatique | Interrupteur physique uniquement | Revue du câblage |
| X11 | Tests automatiques du logiciel | Tous les tests passent | Essai T0 |

**Contraintes :**

- **Sécurité électrique** : très basse tension (12 V continu) uniquement, aucun 230 V sur la maquette.
- **Sécurité informatique** : réseau du laboratoire **isolé** (aucun lien avec internet ni avec le réseau
  de l'université) ; les attaques ne visent que la maquette.
- **Budget** : à compléter (le dossier indique que le financement de la promotion est suffisant).
- **Taille** : maquette transportable pour la démonstration, ≈ 60 × 40 cm (estimation).
- **Climat de Djibouti** : pièces imprimées en **PETG** (le PLA ramollit vers 55-60 °C), électronique en
  boîtier ventilé et protégé de la poussière, bornes et connexions protégées de l'air salin.
- **Délai** : à compléter.

## 4. Principe de fonctionnement

### Un réseau en boucle exploité ouvert

Les réseaux de distribution en ville sont souvent construits **en boucle** entre deux postes sources, mais
exploités **ouverts** : un interrupteur au milieu de la boucle (le **point d'ouverture**) reste ouvert.
Chaque quartier est donc alimenté par un seul côté à la fois, ce qui garde la protection simple. En cas
de problème, on peut déplacer le point d'ouverture pour alimenter un quartier par l'autre côté.

La maquette reprend exactement ce schéma, avec 4 quartiers et 5 organes de coupure :

```
 Poste A                                                                      Poste B
 12 V ──F1──[K1]──── Q1 ────[K2]──── Q2 ────[K3]──── Q3 ────[K4]──── Q4 ────[K5]──F2── 12 V
        disjoncteur  Hôpital  interr.  Quartier  point     Zone      interr.  Centre-   disjoncteur
        de tête A             sect.    résident. d'ouvert. portuaire sect.    ville     de tête B
                                                 (OUVERT)
 Chaque Kn = un relais + un capteur de courant INA219.      Fn = fusible de secours.
 Le défaut est créé par un interrupteur PHYSIQUE qui relie un nœud à la masse par une résistance de puissance.
```

- **K1 et K5** sont des **disjoncteurs** : ils ont une protection (ils s'ouvrent seuls si le courant
  dépasse un seuil).
- **K2 et K4** sont des **interrupteurs-sectionneurs** : comme dans la réalité, ils ne coupent pas un
  courant de défaut ; ils ne s'ouvrent que quand le tronçon est hors tension. Ils servent d'**indicateurs
  de passage de défaut** : leur capteur dit si le courant de défaut est passé par eux.
- **K3** est le **point d'ouverture**, normalement ouvert.

### Les 4 temps de l'auto-réparation (exemple : défaut au quartier Q1)

1. **Détection et coupure** : le courant dépasse le seuil dans K1 → K1 s'ouvre en quelques millisecondes.
   Q1 et Q2 sont sans courant.
2. **Réenclenchement** : 0,5 s plus tard, K1 se referme une fois. Beaucoup de défauts réels sont fugitifs
   (branche qui touche une ligne, oiseau) : si le défaut a disparu, tout est réglé. Sinon K1 se rouvre
   et se **verrouille** : le défaut est permanent.
3. **Localisation** : on interroge les indicateurs. K1 a vu le courant de défaut, K2 ne l'a pas vu → le
   défaut est **entre K1 et K2**, donc au quartier Q1.
4. **Isolement et réalimentation** : on ouvre K2 (hors tension, donc sans danger), puis on ferme le point
   d'ouverture K3 : Q2 est réalimenté **par le poste B**. Seul Q1 reste sans courant, en attendant le
   technicien. Si le défaut était en Q2, on ouvrirait K2 et on referait K1 (Q1 revient par le poste A).

La règle générale : *le défaut est entre le dernier organe qui a vu le courant de défaut et le premier qui
ne l'a pas vu*. On ouvre les deux organes qui l'encadrent, puis on referme tout ce qui permet de
réalimenter le reste, **sans jamais refermer sur le défaut**.

### Les formules utiles

- Loi d'Ohm : courant de défaut `I_déf = U / (R_déf + R_chemin)` ; puissance `P = U·I = R·I²`.
- Le seuil de protection doit être **au-dessus** du plus grand courant normal et **en dessous** du plus
  petit courant de défaut, avec des marges : `1,3 × I_normal,max ≤ I_seuil ≤ I_déf,min / 1,5`.
- Chute de tension dans une ligne : `ΔU = R_ligne · I` avec `R_ligne = ρ · L / S`
  (ρ du cuivre ≈ 0,0175 Ω·mm²/m).
- Énergie non distribuée pendant une coupure : `END = P_coupée × durée` (en kWh).
- Temps de rétablissement : somme des temps de détection, d'attente, de communication et de manœuvre
  (budget détaillé au [§6](#6-dimensionnement-et-calculs)).

### Schéma bloc

```
  ENTRÉES                            TRAITEMENT                                  SORTIES
  Courants et tensions (INA219) ──► Automate A (ESP32) : protection de K1,  ──► Relais K1, K2
  Courants et tensions (INA219) ──► Automate B (ESP32) : protection de K5,  ──► Relais K4, K5
  Tension des 2 côtés de K3     ──► Automate C (ESP32) : point d'ouverture  ──► Relais K3
                                          │  Modbus TCP (réseau isolé)
                                          ▼
                                    PARE-FEU MODBUS (lit chaque message, bloque l'anormal, journalise)
                                          │
                                          ▼
                        Contrôleur de rétablissement (PC) + SUPERVISION (page web) ──► écran, journal, mesures
```

## 5. Choix de conception

| Question | Options étudiées | Retenu | Pourquoi |
|---|---|---|---|
| Tension de la maquette | 230 V alternatif ; 24 V ; **12 V continu** | **12 V continu** | Très basse tension de sécurité, sans danger au toucher ; composants courants (bandes LED, relais, INA219 jusqu'à 26 V). Le dossier promet « basse tension, sans danger ». |
| Forme du réseau | Radial simple ; **boucle ouverte à 2 postes** ; maillé complet | **Boucle ouverte** (4 quartiers, 5 organes) | C'est la forme réelle des réseaux urbains ; elle permet de réalimenter par un autre chemin tout en gardant une protection simple. Un maillage complet viendra en option (2ᵉ point d'ouverture). |
| Organes de coupure | **Relais électromécaniques** ; MOSFET ; mini-disjoncteurs motorisés | **Relais 5 V (10 A)** | Montrent une vraie coupure de contact (comme le promet le dossier : « relais, disjoncteurs »), ≈ 5-10 ms, peu chers. Les MOSFET coupent plus vite mais cachent le principe. Les disjoncteurs motorisés sont chers et prévus pour le 230 V. |
| Capteurs de courant | ACS712 ; **INA219** ; shunt + ampli maison | **INA219 (shunt 0,1 Ω)** | Mesure le courant **dans les deux sens** (utile en boucle) et la tension du nœud, en numérique I²C, 0,1 mA de résolution. L'ACS712 (effet Hall) est trop imprécis à 0,2 A et sort une tension analogique à 5 V. |
| Cerveaux | Automates industriels (Siemens, Schneider) ; **ESP32** ; Arduino Uno | **ESP32** (option : carte WT32-ETH01 pour l'Ethernet) | Wi-Fi intégré, Modbus TCP déjà écrit et testé (`poste.h`), peu cher. Les vrais automates coûtent des centaines de dollars. |
| Protocole | **Modbus TCP** ; Modbus RTU (RS-485) ; MQTT ; IEC 61850 | **Modbus TCP** | Le protocole le plus répandu dans l'industrie, et le sujet du laboratoire de cybersécurité déjà écrit. IEC 61850 est la norme des postes modernes mais bien trop lourde pour ce projet. |
| Où vit la logique de rétablissement | Dans chaque automate (décentralisée) ; **dans un contrôleur central (PC)** | **Centrale (Python)**, protection **locale** dans chaque ESP32 | La protection doit marcher même sans réseau (sécurité) : elle reste locale. La logique de rétablissement est plus facile à écrire, tester et montrer en Python. Une version décentralisée pourra être comparée plus tard. |
| Création du défaut | Court-circuit franc ; **résistance de puissance via un interrupteur physique** ; défaut commandé par Wi-Fi | **Résistance 4,7 Ω via un interrupteur à clé ou à levier** | Un court-circuit franc ferait des dizaines d'ampères. Un défaut commandé par le réseau serait une porte ouverte pour un attaquant (exigence X10). |
| Réseau informatique | Wi-Fi de l'université ; **réseau isolé dédié** | **Point d'accès dédié, sans internet** | Un automate volontairement vulnérable ne doit jamais être joignable depuis un autre réseau. |
| Pare-feu | Pare-feu classique (adresses et ports) ; **pare-feu Modbus qui lit chaque message** | **Pare-feu Modbus `labo-ot`** (puis Raspberry Pi à 2 interfaces en option) | Un pare-feu classique laisse passer « ouvrir tous les disjoncteurs » s'il vient d'une adresse autorisée. Le nôtre vérifie que la commande a du sens physiquement. |

**Écarté (pour ne pas reposer la question) :**

- **Travailler en 230 V** : dangereux, interdit sans habilitation, et inutile pour démontrer le principe.
- **Laisser le réseau en boucle fermée** : deux sources en parallèle et une protection bien plus complexe
  (protection directionnelle). La boucle reste ouverte ; fermer K3 n'est permis que si un côté est hors tension.
- **Commander le défaut par le réseau** : voir ci-dessus.
- **Faire ouvrir K2/K4 sous courant de défaut** : ce n'est pas leur rôle dans la réalité ; la logique doit
  respecter cette règle, sinon la démonstration perd son sens.

**Point de conception réglé le 28/12/2026 :** le pare-feu d'origine limitait tout le monde à 6 écritures par minute ; il aurait bloqué… l'auto-réparation.
Chaque source a maintenant ses propres droits (`logiciel/ville/regles_ville.py`, rubrique 10).

## 6. Dimensionnement et calculs

Toutes les valeurs ci-dessous sont des **estimations** tant que les essais T3 à T5 ne les ont pas confirmées.
Détail des hypothèses et des formules : [`docs/calculs.md`](docs/calculs.md).

| Grandeur | Valeur estimée |
|---|---|
| Tension du réseau | 12 V continu |
| Courant d'un quartier (bande LED ≈ 2,4 W) | ≈ 0,2 A |
| Courant maximal normal dans un disjoncteur de tête (4 quartiers par un seul poste, après reconfiguration) | ≈ 0,8 A |
| Courant de défaut (résistance 4,7 Ω) | ≈ 2,2 à 2,6 A |
| Seuil de protection de K1 et K5 | **1,2 A** (entre 1,3 × 0,8 = 1,04 A et 2,2 / 1,5 = 1,47 A) |
| Calibre d'un INA219 (shunt 0,1 Ω, gain /8) | ± 3,2 A, résolution 0,1 mA |
| Temps de coupure du défaut (3 mesures au-dessus du seuil + relais) | ≈ 8 à 10 ms |
| Puissance dans la résistance de défaut (4,7 Ω) | ≈ 23 à 26 W tant que le défaut est alimenté (30 W = maximum théorique) |
| Énergie dissipée dans la résistance de défaut par coupure | ≈ 0,3 J (≈ 26 W pendant 10 ms) |
| Chute de tension jusqu'au quartier le plus loin | ≈ 0,3 à 0,6 V (< 5 %) |
| Fusibles de secours F1, F2 | 1,25 A temporisés (5 × 20 mm) ; 2 A temporisé pour le 5 V |
| Alimentation 5 V (relais + 3 ESP32) | ≈ 1,2 A → convertisseur 12 V → 5 V de 3 A |
| Alimentation 12 V | ≈ 1,4 A en continu, ≈ 4,0 A en pointe pendant un défaut → bloc **12 V / 5 A** |
| **Temps de rétablissement** | **≈ 1,5 à 3 s** (budget ci-dessous) |
| Consommation de la maquette | ≈ 22 W, soit ≈ 0,09 kWh pour une séance de 4 h |

**Budget du temps de rétablissement (défaut permanent en Q1) :**

| Étape | Durée estimée |
|---|---|
| Détection + ouverture de K1 | ≈ 10 ms |
| Attente avant réenclenchement | 500 ms (réglable) |
| Réenclenchement sur le défaut, nouvelle ouverture, verrouillage | ≈ 20 ms |
| Le contrôleur voit le verrouillage (interrogation toutes les 200 ms) | ≤ 200 ms |
| Lecture des indicateurs des 3 automates (Wi-Fi local + pare-feu) | ≈ 60 ms |
| Ouverture de K2 + confirmation | ≈ 50 ms |
| Fermeture de K3 + vérification qu'aucune protection ne redéclenche | ≈ 230 ms |
| Lecture finale de l'état | ≈ 60 ms |
| **Total** | **≈ 1,1 s** (≈ 1,4 s pour un défaut en Q2), ≈ 1,5 à 3 s avec les aléas du Wi-Fi |

## 7. Matériel (nomenclature)

Résumé (tableau complet, caractéristiques, prix estimés et matériel refusé : [`docs/materiel.md`](docs/materiel.md)).
**Tous les prix sont des estimations** (prix courants en ligne, 1 USD ≈ 177,7 FDJ) ; prix réels et
fournisseurs à Djibouti : **à compléter**. Statut de tout le matériel : **À commander** (sauf indication).

| Pièce | Qté | Rôle | Prix estimé (USD) |
|---|---|---|---|
| ESP32 DevKit (ESP32-WROOM-32) | 3 (+1 de rechange) | Automates A, B, C | ≈ 24-32 |
| Module INA219 (shunt 0,1 Ω) | 6 (+1) | Courant et tension à chaque organe (K3 : un par côté) | ≈ 14-21 |
| Module relais 1 canal 5 V, 10 A, avec optocoupleur | 6 (+1) | K1 à K5 + relais de défaut éventuel | ≈ 9-14 |
| Alimentation 12 V / 5 A | 1 | Postes sources A et B | ≈ 10-15 |
| Convertisseur 12 V → 5 V, 3 A (LM2596 ou MP1584) | 1 | Relais et ESP32 | ≈ 2-4 |
| Porte-fusibles + fusibles 1,25 A T (et 2 A T pour le 5 V) | 3 + 10 | Protection de secours | ≈ 4-6 |
| Résistance de puissance 4,7 Ω, 25 W ou 50 W, boîtier alu | 2 | Défaut simulé | ≈ 3-6 |
| Interrupteurs à levier (ou à clé) + bouton d'arrêt d'urgence | 4 + 1 | Création du défaut, arrêt général | ≈ 6-10 |
| Bande LED 12 V (blanc chaud) | 1-2 m | Éclairage des 4 quartiers | ≈ 4-8 |
| Point d'accès / routeur Wi-Fi dédié (sans internet) | 1 | Réseau isolé du laboratoire | ≈ 20-30 |
| Analyseur logique USB 8 voies 24 MHz | 1 | Mesure indépendante des temps | ≈ 8-12 |
| Planche contreplaqué ou MDF 60 × 40 cm, borniers, fil 0,75 mm², boîtier du coffret, gaine | — | Maquette | ≈ 25-40 |
| Filament PETG | ≈ 0,5 kg | Maisons, postes, supports | ≈ 10-15 |
| Divers (diodes, résistances, connecteurs Dupont, plaque à trous, colliers) | — | — | ≈ 10 |
| **Sous-total (version de base)** | | | **≈ 150-225** |
| Option : Raspberry Pi 4 (2 Go) + adaptateur USB-Ethernet | 1 | Pare-feu à deux interfaces | ≈ 50-70 |
| Option : 3 cartes WT32-ETH01 + commutateur Ethernet | 3 + 1 | Automates en Ethernet (plus réaliste) | ≈ 40-55 |

**Budget total estimé : ≈ 150 à 225 USD** pour la version de base (≈ 26 700 à 40 000 FDJ), jusqu'à ≈ 350 USD (≈ 62 200 FDJ) avec les deux options (1 USD ≈ 177,7 FDJ). Budget réel : **à compléter**.

**Outillage :** fer à souder, multimètre, pince à dénuder, tournevis, imprimante 3D (présence au fablab
**à confirmer**), ordinateur avec Python 3.10 ou plus et l'IDE Arduino. Oscilloscope : utile mais pas
indispensable (l'analyseur logique suffit), disponibilité **à compléter**.

**Matériel refusé (résumé) :** capteurs ACS712 (imprécis à faible courant), relais sans optocoupleur
commandés directement par l'ESP32, bloc 230 V ouvert sur la maquette, court-circuit franc pour simuler le
défaut, batterie LiPo comme source (courant de court-circuit énorme). Détail dans `docs/materiel.md`.

## 8. Alimentation et câblage

### Règles

- **Une seule alimentation 12 V / 5 A**, du commerce, fermée et certifiée, branchée sur une prise
  protégée par un différentiel. Elle alimente deux **départs** (postes A et B), chacun avec son fusible.
  Utiliser une seule alimentation évite tout conflit entre deux sources si la boucle est fermée par erreur.
- **Bouton d'arrêt d'urgence** (coup de poing) sur le + 12 V, avant les fusibles : il coupe tout le réseau.
- **Masse commune** : le − 12 V, le − 5 V et les GND des ESP32 et des INA219 sont reliés.
- Les **relais** sont alimentés en 5 V par le convertisseur, **jamais** par la broche 5 V d'un ESP32 (trop
  de courant). Les modules à optocoupleur s'activent avec la sortie 3,3 V de l'ESP32 (à vérifier à
  l'essai T3 ; sinon ajouter un transistor).
- Les **INA219** sont placés **côté +** (en série avec le contact du relais) et alimentés en **3,3 V**.
- Le **défaut** est créé uniquement par un interrupteur physique : il n'existe **aucune** commande
  informatique capable de le créer (exigence X10).

### Câblage d'un organe de coupure (exemple K1)

```
 + 12 V (après F1) ──► VIN+ [INA219 n°1] VIN− ──► COM [relais K1] NO ──► nœud Q1
 Relais K1 : DC+ = 5 V, DC− = GND, IN = GPIO de l'ESP32 (niveau actif à vérifier selon le module)
 INA219 : VCC = 3V3, GND = GND, SDA = GPIO21, SCL = GPIO22, adresse réglée par A0/A1
```

### Tableau des broches proposé (à confirmer au câblage)

| Automate | Organe | Relais (GPIO) | INA219 (adresse I²C) | Autre |
|---|---|---|---|---|
| A (ESP32 n°1) | K1 disjoncteur de tête A | GPIO25 | 0x40 (A0 = A1 = GND) | I²C : SDA GPIO21, SCL GPIO22 |
| A | K2 interrupteur-sectionneur | GPIO26 | 0x41 (A0 = VS) | LED d'état : GPIO2 |
| C (ESP32 n°3) | K3 point d'ouverture | GPIO25 | 0x40 (côté Q2) et 0x41 (côté Q3) pour savoir si chaque côté est sous tension | — |
| B (ESP32 n°2) | K4 interrupteur-sectionneur | GPIO26 | 0x41 | — |
| B | K5 disjoncteur de tête B | GPIO25 | 0x40 | — |

Les broches 25, 26 et 27 sont celles déjà utilisées pour les LED de l'automate du laboratoire
(`config.exemple.h`) : on garde les mêmes. Sur une version « un seul ESP32 » (étape 4 du plan), les
5 INA219 partagent le même bus I²C avec 5 adresses différentes (0x40, 0x41, 0x44, 0x45, 0x42).

### Mesure indépendante des temps

Pour ne pas croire le programme sur parole, chaque nœud Q1 à Q4 est relié à une voie de l'**analyseur
logique** par un **pont diviseur 10 kΩ / 3,3 kΩ** (12 V → ≈ 3 V). L'interrupteur de défaut est relié à une
5ᵉ voie. Le temps de rétablissement se lit directement sur l'enregistrement.

### Version du laboratoire (déjà écrite)

L'automate ESP32 du laboratoire `labo-ot` n'a besoin que de 3 LED :

```
  GPIO25 ──[220 Ω]──▶|── GND    Hôpital
  GPIO26 ──[220 Ω]──▶|── GND    Quartier résidentiel
  GPIO27 ──[220 Ω]──▶|── GND    Zone portuaire          (patte longue de la LED côté résistance)
```

## 9. Fabrication et mécanique

Résumé (étapes détaillées et réglages : [`docs/fabrication.md`](docs/fabrication.md)) :

1. **Plateau** : contreplaqué ou MDF 60 × 40 cm, plan de la ville dessiné ou imprimé et collé, emplacement des
   2 postes sources, des 4 quartiers et des 5 organes de coupure.
2. **Pièces imprimées en PETG** : maisons et bâtiments (hôpital, port, centre-ville) creux pour laisser
   passer la lumière, boîtiers des « postes » qui accueillent relais et INA219, supports de câbles.
3. **Lignes** : fil rigide 0,75 mm² (rouge = +, noir = −) entre des borniers à vis fixés sur le plateau.
4. **Coffret électrique** : alimentation, arrêt d'urgence, fusibles, convertisseur 5 V et ESP32 dans un
   boîtier ventilé, à part de la ville.
5. **Câblage** organe par organe, avec un essai à chaque organe ajouté (voir le plan, §11).
6. **Étiquettes** sur chaque organe (K1…K5), chaque fusible et chaque fil de mesure.

> **Statut :** la fabrication n'a pas commencé. L'accès à l'imprimante 3D et à l'outillage du fablab est
> **à confirmer**. Les photos de chaque étape iront dans `docs/photos/`, les plans dans `plans/`.

## 10. Programme

### Origine du code

Le dossier **`labo-ot`** du dépôt public `hamdiahmedmoussa/Engineering-Project` (branche
`claude/projets-ingenierie`) a été repris tel quel le 11/12/2026 :

- le code Python (PC) est dans [`logiciel/labo-ot/`](logiciel/labo-ot/) ;
- le code de l'automate ESP32 est dans [`firmware/automate-esp32/`](firmware/automate-esp32/), et son
  test sur ordinateur dans [`firmware/tests/`](firmware/tests/).

Il ne faut **aucun gros fichier** à télécharger : tout est en Python standard (aucune bibliothèque à
installer) et en Arduino (bibliothèque `WiFi` fournie avec la carte ESP32).

### Ce que fait le laboratoire existant

Un petit **poste électrique simulé** (3 départs : Hôpital, Quartier résidentiel, Zone portuaire) qui parle
Modbus TCP, protégé par un pare-feu qui **lit chaque message** :

```
   Supervision (page web)                Pare-feu Modbus                 Automate du poste
   http://127.0.0.1:8080   ──Modbus──►   port 5020          ──Modbus──►  port 5021 (PC) ou 502 (ESP32)
   depuis 127.0.0.2                      lit chaque message               3 départs
                                         et bloque l'anormal
                                         journal-pare-feu.jsonl
```

| Fichier | Rôle |
|---|---|
| `logiciel/labo-ot/modbus.py` | Le protocole Modbus TCP écrit à la main : lire, vérifier et fabriquer les trames |
| `logiciel/labo-ot/automate.py` | Le poste simulé : mémoire Modbus, courants, protection qui déclenche |
| `logiciel/labo-ot/regles.py` | Les règles du pare-feu (logique pure, testée) |
| `logiciel/labo-ot/pare_feu.py` | Le pare-feu : relaie, bloque et journalise |
| `logiciel/labo-ot/client.py` | Un client Modbus minimal |
| `logiciel/labo-ot/supervision.py` + `supervision.html` | La salle de contrôle (page web) |
| `logiciel/labo-ot/demonstration_attaque.py` | L'attaque, limitée au laboratoire (refuse toute adresse qui n'est pas locale ou privée, exige `--labo`) |
| `logiciel/labo-ot/tests/` | 13 tests : protocole, règles du pare-feu, scénario complet |
| `firmware/automate-esp32/poste.h` | Réponses Modbus de l'automate ESP32 (même mémoire que `automate.py`), testables sur ordinateur |
| `firmware/automate-esp32/automate-esp32.ino` | Réseau Wi-Fi « Labo-OT », serveur Modbus (4 clients), LED, protection |
| `firmware/tests/test_poste.cpp` | Test de `poste.h` sur ordinateur (g++) |

**Mémoire Modbus du poste du laboratoire :**

| Zone | Adresses | Contenu |
|---|---|---|
| Bobines | 0-2 | Disjoncteurs des 3 départs (1 = fermé) |
| Registres de maintien | 0-2 | Seuils de protection, en dixièmes d'ampère (2000 = 200,0 A) |
| Registres d'entrée | 0-2 | Courants des départs (dixièmes d'ampère) |
| Registres d'entrée | 3, 4 | Tension (dixièmes de volt), fréquence (centièmes de Hz) |

**Règles du pare-feu (`regles.py`) :**

| Règle | Ce qu'elle bloque |
|---|---|
| Seule la supervision (127.0.0.2) peut écrire | Un appareil inconnu qui donne des ordres |
| Seules les fonctions utiles (1, 3, 4, 5, 6, 15, 16) | Diagnostic, identification, fonctions exotiques |
| Seuils de protection dans une plage raisonnable, par départ | Le sabotage de la protection (seuils à 1 A) |
| Jamais plus d'un disjoncteur ouvert par commande | La coupure générale en un seul message |
| Au plus 6 écritures par minute | Un script qui mitraille les commandes |
| Trames mal formées refusées | Les messages abîmés ou fabriqués pour faire planter l'automate |

### Lancer le laboratoire sur PC

Ouvrir **3 terminaux** dans `logiciel/labo-ot` (Python 3.10 ou plus récent) :

```bash
python automate.py       # 1. le poste électrique (port 5021)
python pare_feu.py       # 2. le pare-feu, devant l'automate (port 5020)
python supervision.py    # 3. la salle de contrôle → ouvrir http://127.0.0.1:8080
```

Puis les 3 expériences, dans un 4ᵉ terminal :

```bash
python demonstration_attaque.py --labo                          # 1. attaque directe : tout est coupé, le pare-feu n'a rien vu
python demonstration_attaque.py --labo --port 5020              # 2. à travers le pare-feu : lecture permise, sabotage bloqué
python demonstration_attaque.py --labo --port 5020 --usurper    # 3. usurpation de l'adresse de la supervision : les autres règles tiennent
```

Après l'expérience 1 : bouton **« Rétablir les seuils normaux »** de la supervision, puis refermer les
3 disjoncteurs. Sous Windows, si la supervision n'arrive pas à se connecter depuis 127.0.0.2, la lancer
depuis un autre ordinateur du réseau local et mettre son adresse dans `ecrivains` (`regles.py`).

### Automate ESP32 du laboratoire

1. Dans `firmware/automate-esp32/`, copier `config.exemple.h` en **`config.h`** et **changer le mot de
   passe** du réseau « Labo-OT » (sinon le programme **refuse de compiler** : vérifié le 11/12/2026).
   `config.h` n'est jamais publié (`firmware/.gitignore`).
2. Téléverser `automate-esp32.ino` (carte « ESP32 Dev Module », paquet de cartes esp32 d'Espressif).
   En ligne de commande : `arduino-cli compile --fqbn esp32:esp32:esp32 firmware/automate-esp32`.
3. Connecter le PC au Wi-Fi **Labo-OT** ; l'automate est en **192.168.4.1:502**.
4. Sur le PC :

```bash
python pare_feu.py --automate 192.168.4.1:502
python supervision.py
python demonstration_attaque.py --labo --hote 192.168.4.1 --port 502   # attaque directe : les LED s'éteignent
python demonstration_attaque.py --labo --port 5020                     # via le pare-feu : bloquée
```

Le moniteur série (115200 bauds) affiche chaque disjoncteur ouvert et chaque déclenchement de la protection.
Simulation Wokwi : possible pour les LED, mais le serveur Modbus demande un client sur le même réseau
Wi-Fi, ce que Wokwi gratuit ne permet pas facilement : **non essayé**.

### Vérifications faites le 11/12/2026 (sur l'ordinateur du coordinateur)

| Vérification | Commande | Résultat |
|---|---|---|
| Tests Python | `python -P -m unittest discover -s tests -t .` (dans `logiciel/labo-ot`) | **13/13 réussis** avec `PYTHONIOENCODING=utf-8`. Sans cette variable, quand la sortie est redirigée (console Windows en cp1252), **2 tests échouent** : le pare-feu plante en affichant la flèche « → » de son alerte et ferme la connexion (`UnicodeEncodeError`). Voir §16. |
| Compilation de l'automate ESP32 | `arduino-cli compile --fqbn esp32:esp32:esp32` (carte esp32 4.0.0), avec un `config.h` d'essai | **Réussie** : 973 596 octets (74 %) de mémoire programme, 51 356 octets (15 %) de mémoire vive |
| Garde du mot de passe | Même compilation avec le `config.h` d'exemple | **Refusée comme prévu** : « static assertion failed: Change RESEAU_LABO_MOT_DE_PASSE dans config.h. » |
| Test C++ de `poste.h` | `g++ -std=c++17 -o test firmware/tests/test_poste.cpp && ./test` | **Non vérifié** ce jour-là : g++ n'était pas installé sur cet ordinateur (vérifié le 19/12/2026, voir ci-dessous) |

### Vérifications faites le 19/12/2026 (relecture, Linux, Python 3.13.18, g++ 13.3.0)

| Vérification | Commande | Résultat |
|---|---|---|
| Tests Python | `python3 -P -m unittest discover -s tests -t .` (dans `logiciel/labo-ot`) | **13 tests, 13 réussis (OK)**, 0,06 s |
| Même tests, sortie en cp1252 | `PYTHONIOENCODING=cp1252` devant la même commande | **13 tests, 2 erreurs** (`UnicodeEncodeError`, « → » du pare-feu) : le problème décrit en §16 est reproduit |
| Test C++ de `poste.h` | `g++ -std=c++17 -o test firmware/tests/test_poste.cpp && ./test` | Compile sans erreur ; affiche **« Tous les tests passent. »** (code de sortie 0) |
| Compilation ESP32 | — | Non faite ce jour-là ; **refaite le 26/12/2026 : réussie**, 973 556 octets (74 %) de mémoire programme, 51 356 octets (15 %) de mémoire vive ; mot de passe d'exemple refusé |

Ces vérifications ne prouvent rien sur le matériel : l'automate ESP32 n'a **jamais été essayé sur une carte**.
### La ville qui se répare (écrit le 28/12/2026, jamais essayé sur la maquette)

**1. Sur le PC : `logiciel/ville/`** (Python 3 seul, aucune bibliothèque)

```bash
cd logiciel/ville
python ville.py              # ville simulée ; page http://127.0.0.1:8081 ; 1 à 4 = défaut, f1 à f4 = fugitif, r = réparé, n = réseau normal
python ville.py --essais     # essais T2, T5, T6 et T7 sur la ville simulée (≈ 1 min 30)
python ville.py --automates 192.168.4.11:502,192.168.4.12:502,192.168.4.13:502      # la vraie maquette
```

| Fichier | Rôle |
|---|---|
| `reseau.py` | La boucle simulée : courants, tensions, protections et verrouillages des trois automates |
| `flisr.py` | La logique pure : localiser le défaut, isoler, réalimenter, revenir à la normale |
| `controleur.py` | Interroge les automates 5 fois par seconde, exécute le plan une manœuvre à la fois, vérifie chacune |
| `regles_ville.py` | Le pare-feu : des droits différents pour la supervision et pour le contrôleur |
| `ville.py`, `ville.html` | Lance tout : automates, trois pare-feux, contrôleur, page de supervision ; essais automatiques |

**2. Sur les ESP32 : `firmware/automate-poste/`.** Un seul programme pour les trois automates ; `ROLE` se choisit dans `config.h`. La protection tourne
1 000 fois par seconde dans sa propre tâche, **sans dépendre du Wi-Fi**. Adresses fixes : A = 192.168.4.11, B = .12, C = .13, sur un point d'accès dédié.

**Qui empêche quoi ?**

| Danger | Première barrière | Deuxième barrière |
|---|---|---|
| Réglage de protection dangereux | Pare-feu (1,0 à 1,5 A ; 0,3 à 2 s) | L'automate refuse aussi |
| Tout ouvrir d'un coup | Pare-feu : une manœuvre par commande, une ouverture par minute dans toute la ville pour la supervision | L'automate ne connaît pas l'écriture multiple |
| Fermer K3 avec les deux postes sous tension | L'automate refuse (il mesure les deux côtés) | — |
| Refermer un disjoncteur sur le défaut | L'automate refuse tant que le tronçon n'est pas isolé | La protection rouvre en ≈ 10 ms, puis verrouille |
| Créer un défaut par le réseau | Aucune commande n'existe (exigence X10) | — |

**Ce que le contrôleur ne fait jamais :** deviner. Si les indicateurs se contredisent, si un automate ne répond pas ou si une manœuvre échoue, il s'arrête et
prévient. Le retour au réseau normal est demandé par une **personne**, une fois le défaut réparé.

**Résultats en simulation (28/12/2026)**, vrais échanges Modbus à travers le pare-feu, sur un PC :

| Essai | Résultat |
|---|---|
| Défaut permanent, 4 positions × 5 | Bon tronçon et quartiers sains réalimentés 20/20 ; 0,8 à 1,0 s en moyenne, 1,4 s au plus |
| Défaut fugitif | Le réenclenchement suffit, aucun organe isolé |
| 8 scénarios d'attaque (A1 à A8) | 8 bloqués sur 8 ; 0 commande normale bloquée sur 50 |
| Retard du pare-feu | ≈ 1 ms sur ce PC (sans Wi-Fi) |

Automate ESP32 : Compilation ESP32 (carte 4.0.0) réussie sur les serveurs de GitHub : vrai montage 997 121 octets (76 %), simulation 996 653 octets (76 %) ; tests de la logique réussis. **Ces chiffres ne prouvent rien sur la maquette :** T3 à T7 restent à faire.

**Limites :** un pirate qui se fait passer pour la supervision peut encore ouvrir **un** organe par minute (rien ne le distingue d'un ordre normal) ; deux défauts à
la fois peuvent laisser un quartier sain sans courant (le programme le dit) ; Modbus n'a pas de mot de passe : le réseau doit rester isolé.

**Tests :** `python -m unittest discover -s tests -t .` dans `logiciel/ville` ; `firmware/tests/test_poste_ville.cpp`, exécuté par le compilateur.

## 11. Plan de réalisation

> Heures de travail, calendrier semaine par semaine et répartition des rôles : [`docs/planning.md`](docs/planning.md).

Du plus simple au plus complet. Une étape n'est finie que lorsque son essai passe. Les durées sont des
**estimations** à ajuster avec l'équipe ; les dates réelles sont **à compléter**.

| Étape | Contenu | Preuve que c'est fini | Durée estimée | Dépend de |
|---|---|---|---|---|
| 0 | Faire tourner le laboratoire Modbus sur PC, comprendre chaque fichier, refaire les 3 expériences | Essai T0 : 13 tests passent ; les 3 expériences donnent le résultat décrit | 1 semaine | — (**tests faits le 11/12/2026**) |
| 1 | Automate ESP32 du laboratoire avec 3 LED, sur son propre Wi-Fi | Essai T1 : attaque directe = LED éteintes ; via pare-feu = bloquée | 1 semaine | ESP32 reçu |
| 2 | Simulateur de la boucle + logique de rétablissement en Python, **sans matériel** (**fait** le 28/12/2026) | Essai T2 : tous les tests de `test_flisr.py` passent (4 positions de défaut, défaut fugitif) | 2-3 semaines | Étape 0 |
| 3 | Un seul tronçon réel : alimentation, fusible, 1 relais, 1 INA219, 1 quartier, résistance de défaut, protection locale | Essai T3 (mesures vs multimètre) et T4 (coupure < 20 ms, 0 déclenchement intempestif en 30 min) | 2 semaines | Matériel reçu |
| 4 | Maquette complète câblée sur **un seul ESP32** (5 relais, 5 INA219), logique de rétablissement dans l'ESP32 ou pilotée par le PC | Essai T5 : bon tronçon isolé, 3 quartiers sur 4 réalimentés en ≤ 5 s | 3-4 semaines | Étapes 2 et 3, plateau fabriqué |
| 5 | Répartir sur 3 automates ESP32 en Modbus TCP + contrôleur Python | Essais T5 (refait) et T6 (défaut fugitif) | 2-3 semaines | Étape 4 |
| 6 | Pare-feu adapté à la maquette, supervision avec schéma de la boucle, scénarios d'attaque | Essai T7 : 100 % des attaques bloquées, 0 faux positif | 2 semaines | Étape 5 |
| 7 | Option : pare-feu sur Raspberry Pi à deux interfaces ; automates en Ethernet | Essai T8 : l'automate n'est joignable que par le pare-feu | 1-2 semaines | Étape 6 |
| 8 | Endurance, démonstration finale, rapport chiffré | Essai T9 + démonstration devant les encadrants | 2 semaines | Tout |

Jalons proposés : **J1** fin de l'étape 2 (le principe marche en simulation) ; **J2** fin de l'étape 4 (la
maquette se répare seule) ; **J3** fin de l'étape 6 (la maquette résiste à l'attaque). Dates : à compléter.

## 12. Essais

Fiches à remplir : [`docs/essais.md`](docs/essais.md). Les protocoles sont écrits **avant** les essais.

| N° | Essai | Méthode (résumé) | Résultat attendu | Statut |
|---|---|---|---|---|
| T0 | Tests du logiciel `labo-ot` | `python -P -m unittest discover -s tests -t .` | 13/13 | **Fait** le 11/12/2026 (Windows) et le 19/12/2026 (Linux) : 13/13 ; sortie en cp1252 : 2 erreurs (voir §16) |
| T0b | Compilation de l'automate ESP32 | `arduino-cli compile` (esp32 4.0.0) | Compile ; refuse le mot de passe d'exemple | **Réussi**, refait le 26/12/2026 : 973 556 octets (74 %) |
| T0c | Test C++ de `poste.h` | g++ | « Tous les tests passent » | **Fait le 19/12/2026** : compile, « Tous les tests passent. » |
| T1 | Laboratoire avec l'ESP32 et 3 LED | 3 expériences d'attaque | Directe : LED éteintes ; via pare-feu : bloquée | À faire |
| T2 | Logique de rétablissement simulée | Tests Python, 4 positions + fugitif | Bonnes manœuvres dans le bon ordre | **Réussi** le 28/12/2026 : 20/20 |
| T3 | Mesures des INA219 | Comparaison au multimètre à 0,1 / 0,2 / 0,8 / 2,4 A | Écart < 5 % | À faire |
| T4 | Protection locale | Défaut à l'interrupteur ; analyseur logique ; 30 min à pleine charge | Coupure < 20 ms ; 0 déclenchement intempestif | À faire |
| T5 | Auto-réparation | 4 positions de défaut × 5 essais | Bon tronçon 20/20 ; 3/4 quartiers ; ≤ 5 s | À faire |
| T6 | Défaut fugitif | Défaut retiré avant 0,5 s | Tout réalimenté par réenclenchement | À faire |
| T7 | Attaques via le pare-feu | Liste de scénarios + 50 commandes légitimes | 100 % bloquées ; 0 faux positif ; < 20 ms ajoutées | À faire |
| T8 | Isolement du réseau | Tentative de joindre les automates depuis un autre réseau | Injoignables | À faire |
| T9 | Endurance et chaleur | 2 h de fonctionnement, 20 défauts, température du coffret | Pas de dérive, coffret < 50 °C | À faire |

## 13. Sécurité

Le projet est en **très basse tension (12 V)** : pas de risque d'électrocution. Les risques réels sont
l'**échauffement** (court-circuit, résistance de défaut), le **feu** d'un fil sous-dimensionné, et le
risque **juridique et informatique** des essais d'attaque.

### Risques électriques et protections

| Risque | Protection prévue |
|---|---|
| Court-circuit franc sur le 12 V (fils qui se touchent) : fils qui chauffent, fondent | Fusible temporisé 1,25 A sur chaque départ, fil 0,75 mm² (supporte bien plus que 5 A), alimentation avec protection interne contre les courts-circuits |
| Résistance de défaut brûlante (≈ 23 à 26 W tant que le défaut dure) | Résistance en boîtier alu **vissée sur un support métallique** (modèle 50 W recommandé : marge), loin du PETG et du bois ; défaut **jamais laissé plus de 10 s** ; le fusible temporisé finit par couper si la protection logicielle échoue (de quelques secondes à plus de 2 minutes : voir `docs/calculs.md` §5) |
| Protection logicielle défaillante (bogue, ESP32 planté) | Fusibles de secours indépendants du programme ; bouton d'arrêt d'urgence coup de poing sur le + 12 V |
| Partie 230 V (entrée de l'alimentation) | Alimentation du commerce **fermée**, jamais ouverte ; branchée sur une prise protégée par un différentiel ; aucun fil 230 V sur la maquette |
| Mauvaise polarité | Code couleur (rouge +, noir −), diode de protection en série sur l'entrée 5 V des ESP32 si alimentés par borne |
| Relais : petits arcs en coupure continue | Courant coupé ≤ 2,6 A sous 12 V, très en dessous du calibre (10 A / 30 V continu) |

### Risques informatiques et cadre des essais d'attaque

C'est le **point de vigilance** du dossier : « rigueur des tests de sécurité (uniquement sur la maquette) ».

- Les essais d'attaque ne se font **que sur la maquette**, sur un **réseau isolé** (point d'accès dédié
  sans internet, ou Wi-Fi « Labo-OT » créé par l'ESP32), **avec l'accord écrit d'un encadrant** et
  **en présence** d'un encadrant ou d'une personne désignée par lui pour les séances d'attaque.
- Le script `demonstration_attaque.py` refuse toute adresse qui n'est pas locale ou privée et exige
  l'option `--labo`. **Ne jamais le modifier pour viser autre chose.** Viser un équipement réel (automate,
  poste, réseau de l'université, d'une entreprise ou d'Électricité de Djibouti) sans autorisation écrite
  est un **délit**, et sur un réseau électrique cela peut mettre des vies en danger.
- Ne jamais brancher la maquette sur le réseau de l'université ni sur internet. Pas de redirection de port.
- Mots de passe : uniquement dans `config.h` (non publié). Le programme refuse de compiler avec le mot de
  passe d'exemple. Changer le mot de passe pour chaque nouvelle équipe.
- Le journal du pare-feu (`journal-pare-feu.jsonl`) n'est pas publié (`.gitignore`).

### Règles pendant les essais

1. Arrêt d'urgence à portée de main ; un seul opérateur à la fois sur l'interrupteur de défaut.
2. Ne pas toucher la résistance de défaut pendant et 5 min après un essai.
3. Débrancher l'alimentation avant toute modification du câblage.
4. Ne jamais laisser la maquette sous tension sans surveillance.
5. Un extincteur (CO₂ ou poudre) accessible dans la salle.

## 14. Coût, énergie et impact

### Coût de fabrication

≈ 150 à 225 USD pour la version de base, jusqu'à ≈ 350 USD avec les options (**estimation**, §7).
Coût réel : **à compléter**.

### Coût d'utilisation

Puissance de la maquette ≈ 22 W (**estimation**) : une séance de 4 h consomme ≈ 0,09 kWh, soit
≈ 0,09 × 0,28 ≈ 0,025 USD ≈ **4,5 FDJ**. Négligeable.

### Service rendu (ordre de grandeur, à l'échelle réelle)

Exemple chiffré **hypothétique** pour montrer l'intérêt (aucune donnée réelle d'Électricité de Djibouti
n'a été utilisée ; à remplacer par des chiffres sourcés) :

- Un départ alimente 4 quartiers de ≈ 0,5 MW chacun (hypothèse).
- **Sans automatisation**, un défaut permanent coupe les 4 quartiers pendant ≈ 2 h :
  END = 4 × 0,5 MW × 2 h = **4 MWh**.
- **Avec rétablissement automatique**, seul le quartier en défaut reste coupé 2 h, les 3 autres ≈ 3 s :
  END ≈ 0,5 MW × 2 h + 1,5 MW × 3 s ≈ **1,0 MWh**.
- Énergie non coupée : ≈ 3 MWh par défaut, soit ≈ 3 000 kWh × 0,28 USD ≈ **840 USD** (≈ 150 000 FDJ) de
  ventes d'électricité préservées pour un seul défaut. Le coût pour l'économie (production arrêtée,
  aliments perdus, hôpital sur groupe électrogène) est bien plus élevé.

### À grande échelle à Djibouti

Des organes de manœuvre télécommandés et des détecteurs de passage de défaut sur les boucles urbaines
de Djibouti-ville réduiraient fortement la durée des coupures pour la plupart des clients. Le projet
forme aussi des techniciens et ingénieurs à la **cybersécurité industrielle** (normes IEC 62443), une
compétence rare et utile pour le port, l'eau, l'électricité et les télécommunications du pays.

## 15. Entretien et durabilité

| Contrainte | Effet | Mesure prévue |
|---|---|---|
| Chaleur (jusqu'à 40-45 °C dans une salle non climatisée) | PLA qui ramollit ; ESP32 et convertisseur qui chauffent | Pièces en **PETG** ; coffret ventilé, convertisseur loin des ESP32 ; ESP32 spécifiés jusqu'à 85 °C |
| Poussière | Faux contacts, contacts de relais encrassés | Coffret fermé avec grille filtrante ; housse sur la maquette entre deux séances ; dépoussiérage à l'air sec |
| Air salin | Oxydation des borniers et des pistes | Borniers étamés ou nickelés, vernis de protection (tropicalisation) sur les cartes à souder ; ranger la maquette au sec |
| Pièces d'usure | Contacts des relais (≈ 100 000 manœuvres électriques à charge nominale selon les fiches techniques courantes), fusibles | Garder 2 relais et 10 fusibles de rechange ; compter les manœuvres (registre « compteur de déclenchements ») |
| Logiciel | Mots de passe, versions des bibliothèques | Noter les versions (carte esp32 4.0.0, Python 3.10+) ; changer le mot de passe à chaque nouvelle équipe |

Entretien proposé : avant chaque démonstration, essai rapide T5 (un défaut en Q1) et vérification des fusibles.

## 16. Résultats et conclusion

**À compléter** au fil des essais. État au 19/12/2026 :

- **Ce qui marche (sur ordinateur seulement) :** le laboratoire Modbus sur PC (13 tests, dont un scénario complet
  automate + pare-feu + attaque) ; le test C++ de `poste.h` ; la compilation de l'automate ESP32 et son refus du
  mot de passe d'exemple (revérifiés le 26/12/2026). Rien n'a été essayé sur du matériel.
- **Ce qui reste à faire :** toute la partie « réseau qui se répare » (simulateur, logique de rétablissement,
  maquette, automates de poste), l'adaptation du pare-feu et les essais.
- **Problèmes relevés dans le code repris :**
  1. Sous Windows, quand la sortie du pare-feu est redirigée vers un fichier ou un tube (console en cp1252),
     l'affichage de la flèche « → » dans `journaliser()` provoque une `UnicodeEncodeError` ; la connexion
     est alors fermée et la commande n'est ni relayée ni refusée proprement. Contournement : lancer avec
     `PYTHONIOENCODING=utf-8` (ou `python -X utf8`). Correction possible : remplacer « → » par « -> » ou
     configurer la sortie en UTF-8 au démarrage.
  2. La limite de 6 écritures par minute du pare-feu est incompatible avec une séquence de rétablissement
     rapide (voir §5) : la règle doit être revue pour le contrôleur.
  3. Le poste du laboratoire représente des valeurs « réelles » (120-350 A) ; la maquette travaillera en mA.
     Il faudra deux cartes mémoire distinctes, ou une échelle explicite.
- **Écart entre estimations et mesures :** à compléter après les essais T3 à T9.
- **Suites possibles :** deuxième point d'ouverture (vrai maillage) ; logique de rétablissement
  décentralisée entre automates (sans contrôleur central) et comparaison des temps ; détection d'intrusion
  qui apprend le trafic normal ; Modbus/TCP Security (TLS) ; source solaire sur un des postes (lien avec U-09).

## 17. Journal d'avancement

| Date | Avancée |
|---|---|
| 2026-2027 (date à compléter) | Projet proposé dans le dossier de présentation (catégorie I, U-03), annoncé « conception en cours » |
| Date à compléter | Laboratoire Modbus `labo-ot` réalisé dans le dépôt `Engineering-Project` |
| 11/12/2026 | Création de ce dossier : reprise du code `labo-ot`, rapport en 18 rubriques, nomenclature, calculs, plan de réalisation et fiches d'essais. Tests Python 13/13 (avec `PYTHONIOENCODING=utf-8`), compilation ESP32 réussie, garde du mot de passe vérifiée. |
| 19 décembre 2026 | Relu et corrigé : calculs refaits : puissance dans la résistance de défaut ≈ 23-26 W (et non 30 W : pertes du chemin oubliées), fusible T 1,25 A : temps de coupure « quelques secondes » corrigé (de quelques s à > 2 min), résistance 50 W recommandée ; rapport « 1 000 fois plus court » corrigé (≈ 1 000 à 3 000) ; 6 INA219 nécessaires (K3 mesuré des deux côtés) au lieu de 5, budget ≈ 150-225 USD ; vérifications refaites : 13/13 tests Python, test C++ `poste.h` réussi (g++), 2 erreurs cp1252 reproduites ; compilation ESP32 non vérifiée ici. |
| 26 décembre 2026 | Compilation de l'automate ESP32 refaite (carte 4.0.0) : réussie, 973 556 octets (74 %) ; mot de passe d'exemple refusé. Appel obsolète `serveur.available()` remplacé par `serveur.accept()`. Pas encore essayé sur une carte. |
| 28 décembre 2026 | Auto-réparation écrite et testée en simulation (`logiciel/ville/`), programme des trois automates écrit (`firmware/automate-poste/`). Compilation ESP32 (carte 4.0.0) réussie sur les serveurs de GitHub : vrai montage 997 121 octets (76 %), simulation 996 653 octets (76 %). Rien d'essayé sur la maquette. |

Les séances importantes sont aussi notées dans `HISTORIQUE.md` à la racine (par le coordinateur).

## 18. Références et licences

**Code repris :**

- Laboratoire `labo-ot` (Python + ESP32) : dépôt public GitHub `hamdiahmedmoussa/Engineering-Project`,
  branche `claude/projets-ingenierie`, dossier `labo-ot/` (repris le 11/12/2026). Licence : **à compléter**
  (aucun fichier de licence trouvé dans le dossier ; à préciser par son auteur).
- Le document `SECURITE.md` et le fichier `commun/securite.h` du même dépôt concernent les boîtiers Wi-Fi
  d'autres projets ; ils ne sont pas utilisés par `labo-ot` (qui a sa propre garde de mot de passe), mais
  leurs principes (mots de passe d'exemple interdits, pas de mise à jour à distance) sont repris ici.

**Fiches techniques et normes :**

- Texas Instruments, *INA219 Zerø-Drift, Bidirectional Current/Power Monitor With I²C Interface* (fiche technique).
- Espressif Systems, *ESP32 Series Datasheet* et documentation du paquet de cartes Arduino-ESP32.
- Songle, fiche technique du relais SRD-05VDC-SL-C (temps de fermeture ≈ 10 ms, d'ouverture ≈ 5 ms).
- Modbus Organization, *MODBUS Application Protocol Specification V1.1b3* et *MODBUS Messaging on TCP/IP
  Implementation Guide V1.0b*.
- IEC 62443 (sécurité des systèmes d'automatisation industrielle) ; modèle de Purdue (zones et conduits).
- IEC 61850 (communication dans les postes électriques), citée pour la suite.

**Contexte et chiffres :**

- Africa Energy Portal : prix du kWh à Djibouti (≈ 0,28 USD en 2022).
- Trésor français, fiche pays Djibouti : importations d'électricité.
- FMO et African Business : parc éolien du Ghoubet (60 MW, 2023).
- SANS ICS et E-ISAC, *Analysis of the Cyber Attack on the Ukrainian Power Grid* (2016).

**Outils :** Python (licence PSF), Arduino IDE / arduino-cli (GPL), paquet de cartes esp32 d'Espressif
(LGPL / Apache 2.0), OpenPLC et pymodbus cités comme alternatives (non utilisés).
