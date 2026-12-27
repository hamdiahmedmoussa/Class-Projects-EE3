from planche import *


def creer():
    r = Lecture("e05.cpp")
    p, b = r(201), r(201)
    recu, conso = r(9), r(9)
    allumees, _ = r(2)
    x = [-10 + i / 2 for i in range(201)]
    zones, debut = [], 0
    for i in range(1, 202):
        if i == 201 or b[i] != b[debut]:
            if b[debut] and int(b[debut]) % 2:
                zones.append((x[debut], x[min(i, 200)], f"bobine {int(b[debut])}"))
            debut = i
    v = [0.1 + 0.05 * k for k in range(9)]
    return dict(
        code="E-05", titre="La route qui recharge", question="Un véhicule peut-il se recharger en roulant, sans jamais se brancher ?",
        chaine=[("Détecter", "Un aimant sous le véhicule signale sa place"), ("Allumer une bobine", "Seulement celle qui est sous le véhicule"), ("Transmettre", "L'énergie passe par un champ magnétique à 100 kHz"),
                ("Stocker", "Dans des supercondensateurs"), ("Mesurer", "Énergie donnée, énergie reçue, rendement")],
        etat=ECRIT,
        graphiques=[
            graphique("Chaque bobine s'allume à son tour", "Véhicule à 0,3 m/s, 8 bobines sous la piste (une sur deux en gris)", x, [("Puissance reçue", BLEU, p)], 6, 2, [(c, f"{c} cm") for c in range(0, 91, 10)], "watts", zones=zones),
            graphique("La piste d'essai ne suffit pas encore à compenser la consommation", "Par passage, selon la vitesse", v, [("Énergie consommée", ORANGE, conso), ("Énergie reçue", BLEU, recu)], 25, 5,
                      [(q / 10, f"{q / 10:.1f}".replace(".", ",") + " m/s") for q in range(1, 6)], "joules",
                      notes=[(0.3, conso[4], nombre(conso[4], 1), "haut"), (0.3, recu[4], nombre(recu[4], 1), "bas")]),
        ],
        chiffres=[("Bobines allumées", f"{nombre(allumees)} sur 8", "une seule à la fois"), ("Énergie reçue par passage", f"{nombre(recu[4], 1)} J", "à 0,3 m/s, cas prudent"), ("Énergie consommée", f"{nombre(conso[4], 1)} J", "à 0,3 m/s : il faut mieux coupler les bobines"),
                  ("Budget", "≈ 415 $", "avec imprévus, hors transport (estimation)")],
        source="Véhicule simulé selon docs/calculs.md, piste pilotée par la vraie logique (route.h). Le rendement réel reste à mesurer.")
