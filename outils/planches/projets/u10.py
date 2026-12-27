from planche import *


def creer():
    r = calculer("u10.cpp")["RESULTAT"]
    jour = [r[i * 144:(i + 1) * 144] for i in range(4)]
    reels, reconnus, kwh = r[576:579]
    prevu, consomme = r[579:611], r[611:643]
    facture = prevu[31]
    ecart = abs(prevu[20] - facture) / facture * 100
    heures = [(i + 0.5) / 6 for i in range(144)]
    clim = sum(jour[0]) / sum(map(sum, jour)) * 100
    return dict(
        code="U-10", titre="Le compteur qui prédit la facture", question="Qu'est-ce qui coûte cher à la maison, et combien vais-je payer à la fin du mois ?",
        chaine=[("Mesurer", "Pince autour du câble, sans couper de fil"), ("Calculer", "Puissance et kWh, chaque seconde"),
                ("Reconnaître", "Chaque appareil a sa « signature » en watts"), ("Prévoir", "Moyenne des 7 derniers jours × jours restants"),
                ("Informer", "Page web en FDJ, alertes, sans internet")],
        etat="Programme écrit et testé par simulation. Prochaine étape : essai sur une carte ESP32, puis avec la pince.",
        graphiques=[
            graphique("Qui consomme, et quand ?", "Une journée d'été simulée, séparée par le programme", heures,
                      [("Climatiseur", BLEU, jour[0]), ("Chauffe-eau", ORANGE, jour[1]), ("Réfrigérateur", AQUA, jour[2]), ("Reste", GRIS, jour[3])],
                      2000, 500, [(h, f"{h} h") for h in range(2, 24, 2)], "moyenne sur 10 min, en watts", empile=True),
            graphique("La facture prévue suit la réalité", "Un mois avec une vague de chaleur", list(range(1, 33)),
                      [("Facture prévue", BLEU, [None if v < 0 else v for v in prevu]), ("Déjà consommé", ORANGE, consomme)],
                      40000, 10000, [(j, f"jour {j}" if j == 1 else str(j)) for j in (1, 5, 10, 15, 20, 25, 31)], "francs de Djibouti (FDJ)",
                      zones=[(14, 19, "vague de chaleur")], notes=[(21, prevu[20], f"prévu après 20 jours : {nombre(prevu[20])}", "haut"), (32, facture, nombre(facture), "haut")]),
        ],
        chiffres=[("Allumages et extinctions reconnus", f"{nombre(reconnus)} sur {nombre(reels)}", "maison simulée ; objectif réel : 80 %"),
                  ("Écart de la prévision au 20e jour", f"{nombre(ecart, 1)} %", "objectif : 10 % au plus"),
                  ("Part du climatiseur", f"{nombre(clim)} %", f"sur {nombre(kwh, 1)} kWh dans la journée"),
                  ("Prix d'un boîtier", "30 à 45 $", "estimation, hors instruments de mesure")],
        source="Courbes calculées par la logique du programme (facture.h, signatures.h). Prix supposé : 50 FDJ/kWh. Aucune mesure réelle pour l'instant.")
