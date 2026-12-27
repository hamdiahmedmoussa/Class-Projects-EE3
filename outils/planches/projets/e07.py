from planche import *


def creer():
    r = Lecture("e07.cpp")
    tours, sortie = r(301), r(301)
    charge, coupure, t5, t10, _ = r(5)
    n = min(300, int(coupure + t5 + 60))
    x = list(range(n + 1))
    reperes = [(s, f"{s} s") for s in range(0, n + 1, 30)]
    zones = [(coupure, coupure + t5, "coupure : le volant alimente")]
    return dict(
        code="E-07", titre="Le volant d'inertie", question="Peut-on stocker de l'électricité dans un mouvement de rotation ?",
        chaine=[("Accélérer", "Un moteur lance un disque d'acier de 5 kg"), ("Garder", "Le disque tourne à 3 000 tr/min, dans un carter"), ("Détecter la coupure", "En quelques millièmes de seconde"),
                ("Rendre", "Le moteur devient générateur"), ("Comparer", "Avec une batterie, sur le même banc")],
        etat=ECRIT + " Carter obligatoire, encadrant présent.",
        graphiques=[
            graphique("Le disque se charge, puis rend son énergie", "Charge, 20 s d'attente, puis coupure du réseau", x, [("Vitesse", BLEU, tours[:n + 1])], 4000, 1000, reperes, "tours par minute", zones=zones),
            graphique("La lampe ne s'éteint pas pendant la coupure", "Tension de sortie, lampe de 5 W", x, [("Sortie", ORANGE, sortie[:n + 1])], 15, 5, reperes, "volts", zones=zones, notes=[(coupure + t5, 12, f"{nombre(t5)} s de secours", "haut")]),
        ],
        chiffres=[("Secours à 5 W", f"{nombre(t5)} s", "objectif : 45 s au moins"), ("Secours à 10 W", f"{nombre(t10)} s", "objectif : 30 s au moins"), ("Temps de charge", f"{nombre(charge)} s", "objectif : 2 min au plus"),
                  ("Budget", "≈ 575 $", "avec imprévus, hors transport (estimation)")],
        source="Volant simulé selon docs/calculs.md, piloté par la vraie logique (banc.h). Pertes et énergie réelles restent à mesurer.")
