from planche import *


def creer():
    r = Lecture("u07.cpp")
    produit, glace = r(193), r(193)
    n, autonomie, mini, _, avance = r(5)
    n = int(n)
    x = [i / 24 for i in range(n)]
    reperes = [(j, f"jour {j + 1}") for j in range(0, int(x[-1]) + 1)]
    couvert = 3 + 16 / 24
    return dict(
        code="U-07", titre="Le réfrigérateur à vaccins sans batterie", question="Comment garder des vaccins au froid quand l'électricité disparaît la nuit ?",
        chaine=[("Capter", "Le panneau alimente le compresseur en direct"), ("Geler", "Le jour, on fabrique de la glace"), ("Garder", "La nuit, la glace garde le froid : pas de batterie"),
                ("Protéger", "Jamais sous 2 °C : le gel abîme les vaccins"), ("Prévenir", "Alarme avant de sortir de la plage 2-8 °C")],
        etat=ECRIT + " Prototype : flacons témoins seulement, aucun vrai vaccin.",
        graphiques=[
            graphique("Les vaccins restent entre 2 et 8 °C", "Trois jours de soleil, puis panneau couvert", x, [("Température", BLEU, produit[:n])], 10, 2, reperes, "degrés Celsius",
                      seuils=[(8, "maximum : 8 °C"), (2, "minimum : 2 °C")], zones=[(couvert, x[-1], "plus de soleil")]),
            graphique("La glace est la réserve de froid", "Le même essai", x, [("Glace", AQUA, glace[:n])], 16, 4, reperes, "kilogrammes", zones=[(couvert, x[-1], "plus de soleil")]),
        ],
        chiffres=[("Autonomie sans soleil", f"{nombre(autonomie)} h", "objectif : 24 h, visé 48 h"), ("Température la plus basse", f"{nombre(mini, 1)} °C", "jamais sous 2 °C"),
                  ("Alarme en avance de", f"{nombre(avance)} h", "avant d'atteindre 8 °C"), ("Budget", "≈ 1 750 $", "avec imprévus (estimation)")],
        source="Modèle simple du réfrigérateur, piloté par la vraie logique (froid.h). Il ne prouve pas la conservation : un essai réel est obligatoire.")
