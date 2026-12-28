from planche import *


def attaques():
    """Fait examiner par le vrai pare-feu (regles.py) dix attaques et cinquante commandes normales."""
    sys.path.insert(0, str(next(DEPOT.glob("U-03-*")) / "logiciel" / "labo-ot"))
    import modbus as m, regles
    import dataclasses, inspect
    def req(fonction, adresse, valeurs):
        champs = {c.name for c in dataclasses.fields(m.Requete)}
        d = dict(fonction=fonction, adresse=adresse, quantite=len(valeurs), valeurs=list(valeurs), transaction=1, unite=1, donnees=b"")
        return m.Requete(**{k: v for k, v in d.items() if k in champs})
    sup, pirate = "127.0.0.2", "192.168.4.66"
    B, Bs, R, Rs = m.ECRIRE_BOBINE, m.ECRIRE_BOBINES, m.ECRIRE_REGISTRE, m.ECRIRE_REGISTRES
    familles = [("Ouvrir les disjoncteurs", [(Bs, 0, [0, 0, 0], pirate), (B, 0, [0], pirate), (Bs, 0, [0, 0, 0], sup), (Bs, 0, [0, 0], sup)]),
                ("Fausser les protections", [(Rs, 0, [10, 10, 10], pirate), (Rs, 0, [10, 10, 10], sup), (R, 1, [65000], sup)]),
                ("Commandes interdites", [(8, 0, [0], pirate), (43, 0, [0], sup), (R, 9, [2000], sup)])]
    res = []
    for nom, liste in familles:
        bloquees = sum(not regles.Gardien().examiner(req(f, a, v), ip, 0.0).autorise for f, a, v, ip in liste)
        res.append((nom, bloquees, len(liste)))
    g = regles.Gardien()
    normales = sum(g.examiner(req(B, i % 3, [i % 2]), sup, i * 15.0).autorise for i in range(50))
    return res, normales


def barres(res):
    s, y = ['<svg viewBox="0 0 1244 250" width="1244" height="250">'], 16
    for nom, b, n in res:
        s.append(f'<text x="250" y="{y+30}" class="cle" text-anchor="end">{e(nom)}</text>')
        for i in range(n):
            ok = i < b
            s.append(f'<rect x="{276+i*150}" y="{y}" width="146" height="46" rx="6" fill="{BLEU if ok else ORANGE}"/>'
                     f'<text x="{349+i*150}" y="{y+30}" text-anchor="middle" style="font-size:18px;font-weight:600;fill:#fff">{"✓ bloquée" if ok else "✗ passée"}</text>')
        s.append(f'<text x="{290+n*150}" y="{y+30}" class="cle">{b} sur {n}</text>')
        y += 78
    s.append("</svg>")
    return ('<section class="carte"><div class="tete"><div><h2>Le pare-feu bloque les commandes dangereuses</h2>'
            '<p>Attaques de laboratoire examinées par le vrai programme (regles.py), y compris en usurpant l\'adresse de la supervision</p></div></div>' + "".join(s) + "</section>")


def creer():
    res, normales = attaques()
    x = [i / 100 for i in range(-50, 301)]
    avec = [4 if t < 0 else 3 if t >= 0.88 else 2 for t in x]
    sans = [4 if t < 0 else 2 for t in x]
    total = sum(n for *_, n in res)
    return dict(
        code="U-03", titre="La ville qui se répare seule", question="Un réseau peut-il rétablir le courant avant l'arrivée d'un technicien ?",
        chaine=[("Détecter", "Le disjoncteur de tête coupe le défaut en ≈ 10 ms"), ("Trouver", "Les automates disent quel tronçon est touché"), ("Isoler", "On ouvre de chaque côté du défaut"),
                ("Rétablir", "Les autres quartiers sont alimentés par l'autre côté de la boucle"), ("Protéger", "Un pare-feu lit chaque commande")],
        etat="Laboratoire de cybersécurité et automate écrits et testés sur ordinateur. Rétablissement automatique réussi en simulation, 20 fois sur 20. La maquette reste à construire.",
        graphiques=[
            graphique("Le quartier voisin retrouve le courant en moins d'une seconde", "Défaut permanent à l'hôpital (1 quartier sur 4), calcul du dossier", x,
                      [("Sans automates", GRIS, sans), ("Avec automates", BLEU, avec)], 5, 1, [(i, f"{i} s") for i in range(0, 4)], "quartiers alimentés",
                      notes=[(0.88, 3, "3 quartiers sur 4 à 0,9 s", "haut"), (2.2, 2, "sans automates : 1 à 3 h d'attente", "haut")]),
            barres(res),
        ],
        chiffres=[("Rétablissement", "≈ 1,1 s", "calcul, vérification comprise ; objectif : 5 s au plus"), ("Attaques bloquées", f"{sum(b for _, b, _ in res)} sur {total}", "objectif : 100 %"),
                  ("Commandes normales acceptées", f"{normales} sur 50", "une toutes les 15 secondes"), ("Budget", "150 à 225 $", "version de base (estimation)")],
        source="Rétablissement : calcul du dossier ; le programme simulé trouve 0,8 à 1,0 s en moyenne. Pare-feu : résultats du vrai programme. Aucune mesure sur maquette pour l'instant.")
