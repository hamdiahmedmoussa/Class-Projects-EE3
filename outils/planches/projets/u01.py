from planche import *


def creer():
    r = Lecture("u01.cpp")
    mer, air = [v / 1000 for v in r(145)], [v / 1000 for v in r(145)]
    t = [r(145) for _ in range(3)]
    l_mer, l_air, soleil, _ = r.un(), r.un(), r.un(), r.un()
    x = [6 + i / 6 for i in range(145)]
    reperes = [(h, f"{h % 24} h") for h in range(6, 31, 3)]
    return dict(
        code="U-01", titre="De l'eau par le soleil, la mer et l'air", question="Peut-on produire de l'eau potable avec la seule énergie du soleil ?",
        chaine=[("Chauffer l'eau de mer", "Le soleil chauffe un distillateur à 5 étages"), ("Condenser", "La vapeur redevient de l'eau, sans le sel"),
                ("Capter l'eau de l'air", "Le gel de silice l'absorbe la nuit, le soleil la libère"), ("Traiter", "Filtration, minéraux, lampe UV-C"), ("Mesurer", "Balances, salinité, températures, chaque minute")],
        etat=ECRIT,
        graphiques=[
            graphique("L'eau produite pendant la journée", "Quantité cumulée, une journée claire simulée", x, [("Depuis la mer (0,25 m²)", BLEU, mer), ("Depuis l'air (0,5 m²)", ORANGE, air)],
                      3, 1, reperes, "litres", notes=[(x[-1], mer[-1], f"{nombre(mer[-1], 1)} L", "haut"), (x[-1], air[-1], f"{nombre(air[-1], 2)} L", "haut")]),
            graphique("Plus l'écart de température est grand, plus on produit", "La même journée", x, [("Absorbeur", ORANGE, t[0]), ("Condenseur", BLEU, t[1]), ("Air", GRIS, t[2])],
                      100, 25, reperes, "degrés Celsius"),
        ],
        chiffres=[("Eau tirée de la mer", f"{nombre(l_mer, 1)} L/jour", "objectif : 1,5 L au moins"), ("Eau tirée de l'air", f"{nombre(l_air, 2)} L/jour", "objectif : 0,1 L au moins"),
                  ("Électricité du réseau", "0 kWh", "l'eau est produite par la chaleur du soleil"), ("Budget", "≈ 860 $", "avec imprévus (estimation)")],
        source=f"Journée inventée ({nombre(soleil, 1)} kWh/m² de soleil), proche des calculs du dossier. Aucune mesure réelle pour l'instant.")
