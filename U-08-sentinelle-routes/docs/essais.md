# Fiches d'essais

**Aucun essai n'a encore été fait.** Toutes les fiches ont le statut **à faire** ; les champs « Date »,
« Mesures » et « Conclusion » restent **à compléter** après l'essai (aucun résultat n'est inventé). Les
numéros et les critères sont les mêmes que dans le tableau de la rubrique 12 du `README.md`. Photos et
vidéos : `docs/photos/`.

**Vérifications de code (25/12/2026) :** programme écrit, logique testée par le compilateur avec des chocs et une chaîne de bornes **simulés** (rubrique 10
du README). Aucun essai sur carte ni par radio.

**Règles communes aux essais sur route (T3, T4, T9, T11, T15) :** autorisation préalable, un encadrant
informé et présent ou désigné, au moins 3 personnes, gilets, véhicules hors de la chaussée, pas d'essai de nuit
ni aux heures les plus chaudes ; SMS **uniquement vers des téléphones de test** (rubrique 13 du README).

## Résumé

| N° | Essai | Résultat attendu | Statut |
|---|---|---|---|
| T0 | Détection sur PC | ≥ 95 % des crashs détectés, 0 faux sur les roulages | À faire |
| T1 | Liaison LoRa au labo | ≥ 99/100, RSSI/SNR notés | À faire |
| T2 | Portée en ville / campus et relevé réseau | Courbe taux / distance | À faire |
| T3 | **Portée réelle entre deux bornes sur route** | Distance à 95 % ≥ 5 km (objectif) | À faire |
| T4 | Portée véhicule → borne | ≥ 2,5 km | À faire |
| T5 | GPS | ≤ 10 m (95 %), ≤ 60 s à froid | À faire |
| T6 | Accéléromètres | ± 5 % ; 0 mesure perdue | À faire |
| T7 | Chariot sur rampe | Détecté au-dessus de 2,5 m/s, pas en dessous | À faire |
| T8 | Faux chocs au labo | 0 alerte confirmée sur 50 | À faire |
| T9 | **Roulages réels (taux de fausses alertes)** | 0 fausse alerte confirmée | À faire |
| T10 | Relais multi-sauts | 100/100, une seule fois, pas de boucle | À faire |
| T11 | **Délai choc → réception** | ≤ 60 s dans 90 % des cas | À faire |
| T12 | Autonomie solaire | ≤ 2 Wh/j ; batterie ≥ 50 % | À faire |
| T13 | Température dans la borne | Batterie ≤ 45 °C en charge | À faire |
| T14 | Coupure d'alimentation véhicule | ≥ 150 s de marche, ≥ 3 envois (0, 60, 120 s) | À faire |
| T15 | Endurance 1 mois dehors | Aucune panne, état reçu toutes les 6 h | À faire |
| T16 | Annulation | Pas d'envoi / message « annulé » reçu | À faire |
| T17 | Message forgé | Rejeté partout | À faire |

---

## T0 · Détection sur PC

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | ≥ 95 % des crashs détectés, 0 faux sur les roulages |
| Méthode (résumé) | Rejeu de crash-tests publics + nids-de-poule enregistrés |
| Matériel | PC (Python ou C++ hôte), `detection.h`, enregistrements d'accélération publics (conditions d'utilisation à vérifier) et enregistrements du boîtier |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Convertir chaque enregistrement au format du programme. 2. Rejouer dans la **même** fonction que l'ESP32. 3. Compter crashs détectés / total et alertes sur les enregistrements de roulage.

## T1 · Liaison LoRa au labo

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | ≥ 99/100, RSSI/SNR notés |
| Méthode (résumé) | 100 messages numérotés |
| Matériel | 2 ESP32 + RFM95W, antennes vissées, 2 m d'écart, programme en `ROLE_PING` |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Envoyer 100 messages numérotés (SF10, 125 kHz). 2. Compter les reçus. 3. Noter RSSI et SNR moyens.

## T2 · Portée en ville / campus et relevé réseau

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | Courbe taux / distance |
| Méthode (résumé) | Distance croissante, plusieurs SF |
| Matériel | 2 cartes en `ROLE_PING`, GPS de référence (téléphone), mètre ou carte ; téléphone en mode relevé de signal pour la partie réseau mobile |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Pour chaque distance (100 m, 250 m, 500 m, 1 km…) et SF (7, 9, 10, 12) : 50 messages. 2. Noter taux, RSSI, SNR. 3. Relever en parallèle la couverture du réseau mobile le long du trajet.

## T3 · Portée réelle entre deux bornes sur route

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | Distance à 95 % ≥ 5 km (objectif) |
| Méthode (résumé) | Mâts 3 m, 200 messages par point |
| Matériel | 2 bornes (ou cartes en `ROLE_PING` sur mâts de 3 m), GPS de référence, autorisation écrite, encadrant, ≥ 3 personnes |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Mât fixe à un bout, mât mobile à 1, 2, 3, 4, 5, 6, 8 km. 2. 200 messages par point (≈ 2 h 30 par point en SF10 avec la règle du 1 % ; 50 messages ≈ 40 min). 3. Noter taux, RSSI, SNR ; distance où le taux reste ≥ 95 %. 4. Comparer à ≈ 8,0 km (estimation).

## T4 · Portée véhicule → borne

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | ≥ 2,5 km |
| Méthode (résumé) | Véhicule qui s'éloigne, antenne intérieure / toit |
| Matériel | 1 borne sur mât 3 m, boîtier véhicule ou carte de test dans un véhicule, GPS de référence |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Véhicule qui s'éloigne par paliers, à l'arrêt hors chaussée. 2. 100 messages par palier, antenne dans l'habitacle puis sur le toit. 3. Noter la distance à ≥ 95 %. Comparer à ≈ 3,6 km (estimation).

## T5 · GPS

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | ≤ 10 m (95 %), ≤ 60 s à froid |
| Méthode (résumé) | Point connu, démarrage froid / chaud |
| Matériel | Boîtier GPS à l'extérieur, point de référence connu, chronomètre |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Démarrage à froid (module éteint ≥ 1 h) : temps jusqu'à la position valide. 2. Démarrage à chaud. 3. 100 positions sur le point connu : écart à 95 %.

## T6 · Accéléromètres

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | ± 5 % ; 0 mesure perdue |
| Méthode (résumé) | 1 g sur chaque axe, cadence |
| Matériel | ADXL375 et MPU-6050 sur la platine, support à angles connus |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Poser chaque axe vers le haut puis vers le bas : lire ±1 g, noter le décalage de zéro. 2. Compter les mesures reçues pendant 60 s à 800 et 1 600 Hz (FIFO) : aucune perdue, même pendant une émission radio.

## T7 · Chariot sur rampe

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | Détecté au-dessus de 2,5 m/s, pas en dessous |
| Méthode (résumé) | ΔV de 1 à 4 m/s |
| Matériel | Chariot d'essai (≤ 5 kg), rampe, butée en mousse, boîtier véhicule fixé au chariot, vidéo |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Lâcher le chariot de hauteurs correspondant à ΔV = 1, 1,5, 2, 2,5, 3, 4 m/s (5 essais chacun). 2. Noter détecté / non. 3. Vérifier que la butée arrête assez vite pour un pic ≥ 4 g.

## T8 · Faux chocs au labo

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | 0 alerte confirmée sur 50 |
| Méthode (résumé) | Chutes, coups, porte, secousses |
| Matériel | Boîtier véhicule en mode observation, table, porte |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Faire 50 faux chocs variés (chute de 30 cm sur mousse, coup de poing sur la table, porte claquée, secousses à la main). 2. Compter les alertes confirmées.

## T9 · Roulages réels (taux de fausses alertes)

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | 0 fausse alerte confirmée |
| Méthode (résumé) | Mode observation, ≥ 300 km |
| Matériel | Boîtier en mode observation (aucune émission), journal sur flash, véhicule, conducteur + passager |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Rouler ≥ 300 km (routes, pistes, ≥ 50 dos d'âne). 2. Le conducteur ne fait que conduire ; aucun freinage ou choc volontaire. 3. Relire les journaux : compter les alertes confirmées, noter le taux par 1 000 km. 4. Rappel : 0 sur 300 km ⇒ taux < 1 par 100 km à 95 % (règle de trois).

## T10 · Relais multi-sauts

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | 100/100, une seule fois, pas de boucle |
| Méthode (résumé) | 3 bornes, 100 alertes |
| Matériel | 3 cartes de relais + 1 passerelle de test, distances réduites (puissance baissée) |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Envoyer 100 alertes numérotées. 2. Compter les alertes reçues par la passerelle (une fois chacune) et les doublons. 3. Vérifier dans les journaux qu'aucun message ne revient en arrière.

## T11 · Délai choc → réception

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | ≤ 60 s dans 90 % des cas |
| Méthode (résumé) | 20 alertes, heures GPS / passerelle |
| Matériel | Chaîne complète (véhicule, 2 relais, passerelle, téléphone de test), journal série horodaté |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Déclencher 20 alertes (bouton SOS ou chariot, compte à rebours de 15 s compris). 2. Noter heure GPS du choc, heure de réception par la passerelle, heure d'arrivée du SMS. 3. Calculer la part des essais ≤ 60 s.

## T12 · Autonomie solaire

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | ≤ 2 Wh/j ; batterie ≥ 50 % |
| Méthode (résumé) | INA219 24 h + 7 jours dehors |
| Matériel | 1 borne, INA219, ordinateur, site ensoleillé |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Mesurer la consommation sur 24 h (en Wh). 2. Poser la borne dehors 7 jours : relever la tension de batterie dans les messages d'état. 3. Noter le niveau minimal atteint.

## T13 · Température dans la borne

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | Batterie ≤ 45 °C en charge |
| Méthode (résumé) | Sonde, plein soleil, été |
| Matériel | Borne complète, DS18B20 contre la batterie, sonde dans le boîtier |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Enregistrer la température de la batterie et de l'air du boîtier pendant 3 jours chauds. 2. Relever le maximum pendant la charge. 3. Vérifier que la charge se coupe au-dessus de 45 °C.

## T14 · Coupure d'alimentation véhicule

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | ≥ 150 s de marche, ≥ 3 envois (0, 60, 120 s) |
| Méthode (résumé) | Débrancher pendant l'alerte |
| Matériel | Boîtier véhicule sur alimentation de labo, passerelle ou récepteur de test |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Déclencher une alerte. 2. Débrancher l'alimentation 12 V (puis refaire à 24 V). 3. Compter les envois reçus à 0, 60 et 120 s et mesurer la durée de marche.

## T15 · Endurance 1 mois dehors

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | Aucune panne, état reçu toutes les 6 h |
| Méthode (résumé) | Bornes sur site |
| Matériel | 2 bornes installées (autorisation), passerelle |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Laisser les bornes dehors 1 mois. 2. Compter les messages d'état attendus (4 par jour) et reçus. 3. Inspecter : poussière, sel, eau dans le boîtier, état du panneau.

## T16 · Annulation

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | Pas d'envoi / message « annulé » reçu |
| Méthode (résumé) | Bouton pendant / après le compte à rebours |
| Matériel | Boîtier véhicule, récepteur de test |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Choc simulé, appui sur annuler pendant les 15 s : aucun envoi. 2. Choc simulé, appui après le départ de l'alerte : message « annulé » reçu.

## T17 · Message forgé

| | |
|---|---|
| Statut | **À faire** |
| Critère de réussite | Rejeté partout |
| Méthode (résumé) | Signature fausse |
| Matériel | Émetteur de test, 1 borne, passerelle |
| Date, lieu, personnes | À compléter |
| Montage | À compléter |
| Mesures | À compléter |
| Photos | À compléter (`docs/photos/`) |
| Conclusion (réussi / échec) | À compléter |

**Étapes :** 1. Envoyer un message à signature fausse puis un message à champ modifié. 2. Vérifier qu'il n'est ni relayé ni transformé en SMS. 3. Rejouer un ancien message : refusé.
