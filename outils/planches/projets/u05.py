from planche import *


def frise(x, lignes):
    """Une bande par ligne : pleine quand c'est vrai."""
    g, L, y = 250, 960, 12
    px = lambda v: g + (v - x[0]) / (x[-1] - x[0]) * L
    s = ['<svg viewBox="0 0 1244 250" width="1244" height="250">']
    for h in range(7, 20):
        s.append(f'<line x1="{px(h):.1f}" x2="{px(h):.1f}" y1="6" y2="212" stroke="{GRILLE}"/><text x="{px(h):.1f}" y="238" class="axe" text-anchor="middle">{h} h</text>')
    for nom, couleur, val in lignes:
        s.append(f'<text x="{g-18}" y="{y+34}" class="cle" text-anchor="end">{e(nom)}</text>')
        debut = None
        for a, v in list(zip(x, val)) + [(x[-1], 0)]:
            if v and debut is None:
                debut = a
            if not v and debut is not None:
                s.append(f'<rect x="{px(debut):.1f}" y="{y}" width="{px(a)-px(debut):.1f}" height="52" rx="4" fill="{couleur}"/>')
                debut = None
        y += 68
    return "".join(s) + "</svg>"


def creer():
    r = Lecture("u05.cpp")
    presence, sans, avec, k_sans, k_avec = (r(145) for _ in range(5))
    h_sans, h_avec, coupures, erreurs = r(4)
    x = [7 + i / 12 for i in range(145)]
    gagne = k_sans[-1] - k_avec[-1]
    return dict(
        code="U-05", titre="La clim qui s'éteint quand la salle est vide", question="Combien coûte une salle de classe vide et climatisée ?",
        chaine=[("Voir", "Un radar détecte même une personne immobile"), ("Attendre", "15 minutes sans personne avant d'agir"), ("Éteindre", "Par infrarouge, comme la télécommande"),
                ("Respecter", "Jamais de coupure devant des étudiants"), ("Compter", "Heures, kWh et francs économisés")],
        etat="Programme écrit et compilé, avec arrêt programmé, avertissement et bouton « prolonger ». Jamais essayé sur une carte, rien d'acheté.",
        graphiques=[
            '<section class="carte"><div class="tete"><div><h2>La clim suit la présence, pas l\'habitude</h2><p>Une journée de cours simulée</p></div></div>'
            + frise(x, [("Étudiants présents", GRIS, presence), ("Clim sans boîtier", ORANGE, sans), ("Clim avec boîtier", BLEU, avec)]) + "</section>",
            graphique("L'écart grandit à chaque heure vide", "Énergie consommée depuis le matin", x, [("Sans boîtier", ORANGE, k_sans), ("Avec boîtier", BLEU, k_avec)], 12, 3,
                      [(h, f"{h} h") for h in range(7, 20, 2)], "kWh", notes=[(x[-1], k_sans[-1], nombre(k_sans[-1], 1), "haut"), (x[-1], k_avec[-1], nombre(k_avec[-1], 1), "haut")]),
        ],
        chiffres=[("Clim inutile évitée", f"{nombre(h_sans - h_avec, 1)} h/jour", "dans cette journée simulée"), ("Énergie économisée", f"{nombre(gagne, 1)} kWh/jour", f"≈ {nombre(gagne * 22 * 49.8, 0)} FDJ par mois et par salle"),
                  ("Coupures devant des étudiants", nombre(erreurs), "objectif : 0"), ("Prix d'un boîtier", "≤ 30 $", "objectif du dossier")],
        source="Extinctions décidées par les vraies règles du programme (regles.h). Horaires et clim de 1,2 kW supposés. Aucune mesure réelle pour l'instant.")
