from planche import *


def creer():
    r = Lecture("u08.cpp")
    chocs = [r(2) for _ in range(6)]
    premier, trois = r(11), r(11)
    noms = ["Accident à 30 km/h", "Petit choc réel", "Freinage d'urgence", "Nid-de-poule", "Dos-d'âne trop rapide", "Coup de poing sur le boîtier"]
    lignes = [(n, dv, "→ alerte" if a else "→ rien", ORANGE if a else BLEU) for n, (dv, a) in zip(noms, chocs)]
    justes = sum(a == (i < 2) for i, (_, a) in enumerate(chocs))
    x = [5 * k for k in range(11)]
    return dict(
        code="U-08", titre="La sentinelle des routes isolées", question="Qui donne l'alerte quand un accident arrive là où le téléphone ne passe pas ?",
        chaine=[("Détecter", "Un boîtier dans le véhicule mesure le choc"), ("Laisser 15 secondes", "L'occupant peut annuler"), ("Relayer", "Radio LoRa, de borne en borne, sans téléphone"),
                ("Prévenir", "La passerelle envoie un SMS avec la position"), ("Vérifier", "Chaque message est signé ; un seul SMS par accident")],
        etat=ECRIT + " Les SMS ne vont qu'à des téléphones de test.",
        graphiques=[
            barres_h("Un accident déclenche l'alerte, pas un nid-de-poule", "Variation de vitesse calculée par le programme sur six chocs simulés", lignes, 9, "m/s", seuil=(2.5, "seuil : 2,5 m/s"),
                     legende=[("Alerte", ORANGE), ("Pas d'alerte", BLEU)]),
            graphique("Même avec une mauvaise radio, l'alerte arrive", "Véhicule, 3 bornes et passerelle ; 100 accidents simulés par point", x,
                      [("Au premier envoi", ORANGE, premier), ("Après 3 envois (2 min)", BLEU, trois)], 100, 25, [(v, f"{v} %") for v in range(0, 51, 10)], "alertes reçues, en %", x_titre="messages perdus sur chaque liaison"),
        ],
        chiffres=[("Chocs bien classés", f"{justes} sur 6", "accident ou fausse alerte"), ("Alertes reçues, 30 % de pertes", f"{nombre(trois[6])} %", "après 3 envois au plus"),
                  ("SMS envoyé par accident", "1 seul", "vérifié sur 100 alertes simulées"), ("Budget", "450 à 520 $", "prototype complet (estimation)")],
        source="Résultats de la vraie logique du programme (detection.h, protocole.h). Portée et chocs réels restent à mesurer.")
