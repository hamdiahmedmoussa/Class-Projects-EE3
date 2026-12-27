from planche import *


def creer():
    r = Lecture("u04.cpp")
    dehors, piece = r(85), r(85)
    soleil, conso, reseau = r(85), r(85), r(85)
    glace, soir, r_clair, r_gris, c_clair, c_gris, confort = r(7)
    x = [7 + i / 6 for i in range(85)]
    reperes = [(h, f"{h} h") for h in range(7, 22, 2)]
    part = 100 * (1 - r_clair / c_clair)
    return dict(
        code="U-04", titre="Le climatiseur solaire hybride", question="Pourquoi payer la clim au prix fort, alors qu'elle tourne surtout quand il y a du soleil ?",
        chaine=[("Produire", "Deux panneaux solaires et une petite batterie"), ("Refroidir à midi", "La pièce descend à 23 °C quand le soleil est gratuit"),
                ("Faire de la glace", "Le surplus de soleil est stocké en froid"), ("Rendre le froid le soir", "La glace refroidit, compresseur arrêté"), ("Compléter", "Le réseau n'aide que s'il manque du soleil")],
        etat=ECRIT + " D'abord une maquette, puis une vraie pièce.",
        graphiques=[
            graphique("La pièce reste fraîche, même après le coucher du soleil", "Maquette, journée de soleil simulée", x, [("Dehors", ORANGE, dehors), ("Dans la pièce", BLEU, piece)],
                      40, 5, reperes, "degrés Celsius", y_min=20, seuils=[(27, "confort : 27 °C")]),
            graphique("Le soleil paie la climatisation", "La même journée", x[:-1], [("Soleil", JAUNE, soleil[:-1]), ("Consommé", BLEU, conso[:-1]), ("Réseau", ENCRE, reseau[:-1])],
                      160, 40, reperes, "watts, moyenne sur 10 min"),
        ],
        chiffres=[("Part du soleil, jour clair", f"{nombre(part)} %", "objectif : 80 % au moins"), ("Froid sans compresseur le soir", f"{nombre(soir, 1)} h", "de 18 h à 21 h, objectif : 3 h"),
                  ("Glace fabriquée", f"{nombre(glace, 1)} kg", "avec le soleil seulement ; objectif : 1,5 kg"), ("Réseau, jour gris", f"{nombre(r_gris)} Wh", f"sur {nombre(c_gris)} Wh consommés : le secours marche")],
        source="Modèle simple de la maquette, piloté par la vraie logique du programme (froid.h). Ce n'est pas une prévision de performance.")
