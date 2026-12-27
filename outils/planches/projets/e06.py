from planche import *


def creer():
    garde = ICI / "donnees" / "e06.json"
    if not garde.exists():
        s = subprocess.run(["node", "--experimental-strip-types", "--no-warnings", str(ICI / "donnees" / "e06.mjs")], capture_output=True, text=True, encoding="utf-8")
        if s.returncode:
            sys.exit(s.stderr[:2000])
        garde.write_text(s.stdout, encoding="utf-8")
    d = json.loads(garde.read_text(encoding="utf-8"))
    vol, perdu = d["vol"], d["perdu"]
    x = [i / 10 for i in range(141)]
    reperes = [(s, f"{s} s") for s in range(0, 15, 2)]
    zones = [(1, 4, "main ouverte"), (6, 7.5, "index"), (9.5, 11, "deux doigts")]
    return dict(
        code="E-06", titre="Le drone piloté par les doigts", question="Peut-on piloter un appareil volant d'un simple geste de la main ?",
        chaine=[("Filmer la main", "La caméra du PC ; l'image n'en sort jamais"), ("Trouver les doigts", "21 points suivis en direct"), ("Reconnaître", "5 gestes : ouvrir, incliner, index, deux doigts, poing"),
                ("Voler", "D'abord dans un simulateur 3D"), ("Se poser", "Poing fermé ou main perdue : atterrissage")],
        etat="Simulateur et reconnaissance des gestes écrits et testés. La liaison avec le vrai drone (Tello) reste à écrire.",
        graphiques=[
            graphique("Un vol complet, sans toucher une manette", "Décoller, aller à droite, monter, revenir, descendre, se poser", x, [("Hauteur", BLEU, vol["altitude"]), ("Position à droite", ORANGE, vol["x"])], 3, 1, reperes, "mètres",
                      y_min=-1, zones=zones + [(11, 14, "poing")]),
            graphique("Main perdue : le drone se pose tout seul", "La main sort de l'image à 5,5 s ; 0,8 s d'attente, puis atterrissage", x, [("Hauteur", BLEU, perdu["altitude"])], 1.5, 0.5, reperes, "mètres", decimales=1,
                      zones=[(5.5, 6.3, "attente")], notes=[(perdu["pose"], 0, f"posé à {nombre(perdu['pose'], 1)} s", "haut-droite")]),
        ],
        chiffres=[("Gestes reconnus", "5", "faciles à apprendre"), ("Main perdue", "0,8 s", "avant l'atterrissage automatique"), ("Réponse estimée", "0,4 à 0,8 s", "avec le vrai drone, à mesurer"), ("Budget", "250 à 290 $", "estimation")],
        source="Trajectoires calculées par le vrai simulateur du projet (simulateur.ts), gestes programmés. Aucun vol réel pour l'instant.")
