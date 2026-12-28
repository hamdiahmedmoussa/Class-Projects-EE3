from planche import *


def creer():
    r = Lecture("p00.cpp")
    jour = [r(97) for _ in range(4)]
    litres, solaire = r.un(), r.un()
    demande, reel, distance = r(121), r(121), r(121)
    h, s = [i / 4 for i in range(97)], [i / 10 for i in range(121)]
    return dict(
        code="P-00", titre="Le robot autonome à hydrogène vert", question="Un robot peut-il vivre du soleil et du vent, et rentrer seul faire le plein ?",
        chaine=[("Capter", "Panneaux solaires 200 Wc et petite éolienne"), ("Fabriquer l'hydrogène", "Électrolyseur, en journée, avec un encadrant"),
                ("Stocker", "Cartouches d'hydrures métalliques, basse pression"), ("Rouler", "Pile à combustible, roues, deux bras"),
                ("Rentrer seul", "Le robot calcule son énergie et change sa cartouche")],
        etat="Tous les programmes sont écrits et testés en simulation. Rien n'est acheté ; aucun hydrogène avant la procédure de sécurité signée.",
        graphiques=[
            graphique("La station fabrique l'hydrogène avec le soleil", "Une journée simulée, production lancée à 10 h", h,
                      [("Solaire", BLEU, jour[0]), ("Éolien", ORANGE, jour[1]), ("Électrolyseur", AQUA, jour[2])], 200, 50, [(i, f"{i} h") for i in range(0, 25, 4)], "watts"),
            graphique("Le robot s'arrête seul devant un obstacle", "On demande 0,5 m/s sans arrêt ; un mur est à 3 m", s,
                      [("Vitesse demandée", GRIS, demande), ("Vitesse réelle", BLEU, reel)], 0.6, 0.2, [(i, f"{i} s") for i in range(0, 13, 2)], "mètres par seconde", decimales=1,
                      notes=[(12, reel[120], f"arrêt à {nombre(distance[120] * 100)} cm du mur", "haut")]),
        ],
        chiffres=[("Hydrogène produit", f"{nombre(litres)} NL", "une cartouche, estimation"), ("Énergie solaire du jour", f"{nombre(solaire)} Wh", "objectif : 580 Wh au moins"),
                  ("Vitesse maximale", "0,5 m/s", "limite de sécurité du programme"), ("Budget du projet", "≈ 13 700 $", "sur 3 ans, avec imprévus (estimation)")],
        source="Courbes calculées par la logique des programmes (energie.h, traction.h). Aucune mesure réelle pour l'instant.")
