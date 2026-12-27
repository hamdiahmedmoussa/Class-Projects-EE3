"""
PLANCHES DE SIMULATION (une image par projet, pour le jury).

    python outils/planches/planche.py u10

Les courbes ne sont pas dessinées à la main : elles sont calculées par la LOGIQUE DU PROGRAMME du projet
(fichiers .h), que le compilateur de l'ESP32 exécute pendant la compilation (donnees/*.cpp).
Image produite : <projet>/docs/images/planche-simulation.png (3840 × 2160), par Edge ou Chrome sans fenêtre.
"""
import glob, html, importlib, json, os, pathlib, re, shutil, struct, subprocess, sys, tempfile

ICI = pathlib.Path(__file__).resolve().parent
DEPOT = ICI.parent.parent
BLEU, ORANGE, AQUA, JAUNE = "#257de0", "#f47230", "#00b894", "#f2a600"      # palette vérifiée (daltonisme)
GRIS, ENCRE, DOUX, GRILLE = "#b9bec6", "#191919", "#5c6470", "#e6e8ec"


def calculer(fichier):
    """Les résultats sont gardés à côté (.json) : supprimer ce fichier pour refaire le calcul."""
    garde = ICI / "donnees" / fichier.replace(".cpp", ".json")
    if not garde.exists():
        garde.write_text(json.dumps({k: [round(x, 5) for x in v] for k, v in compiler(fichier).items() if len(v) > 1}), encoding="utf-8")
    return json.loads(garde.read_text(encoding="utf-8"))


def compiler(fichier):
    """Compile donnees/<fichier> et relit les tableaux « extern const float NOM[] »."""
    outil = sorted(glob.glob(os.environ["LOCALAPPDATA"] + "/Arduino15/packages/esp32/tools/esp-x32/*/bin/xtensa-esp32-elf-g++.exe"))[-1]
    r = subprocess.run([outil, "-std=c++17", "-O0", "-S", "-o", "-", "-fconstexpr-ops-limit=8000000000", "-fconstexpr-loop-limit=20000000",
                        str(ICI / "donnees" / fichier)], capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode:
        sys.exit(r.stderr[:3000])
    tableaux, nom = {}, None
    for l in r.stdout.split("\n"):
        l = l.strip()
        m = re.fullmatch(r"(\w+):", l)
        if m:
            nom = m[1]
            tableaux[nom] = []
        elif nom and l.startswith(".word"):
            valeur = l.split()[1]
            if re.fullmatch(r"-?(0x)?[0-9a-fA-F]+", valeur):      # le reste : des adresses, sans intérêt
                tableaux[nom].append(struct.unpack("<f", struct.pack("<I", int(valeur, 0) & 0xFFFFFFFF))[0])
        elif nom and l.startswith((".zero", ".space")):
            tableaux[nom] += [0.0] * (int(l.split()[1].split(",")[0]) // 4)
    return tableaux


class Lecture:
    """Lit RESULTAT (que des float) dans l'ordre de la structure C++."""

    def __init__(self, fichier):
        self.v, self.i = calculer(fichier)["RESULTAT"], 0

    def __call__(self, n):
        self.i += n
        return self.v[self.i - n:self.i]

    def un(self):
        return self(1)[0]


ECRIT = "Programme écrit et testé par simulation, rien d'acheté. Prochaine étape : essai sur une carte ESP32 seule."


def nombre(v, d=0):
    return f"{v:,.{d}f}".replace(",", "\u202f").replace(".", ",")


def e(t):
    return html.escape(str(t))


def graphique(titre, sous_titre, x, series, y_max, y_pas, x_reperes, unite, empile=False, seuils=(), notes=(), y_min=0, legende=True,
              x_titre="", largeur=1244, hauteur=258, decimales=0, zones=()):
    """series : (nom, couleur, valeurs). seuils : (valeur, texte). notes : (x, y, texte, côté). zones : (x1, x2, texte)."""
    g, d, h, b = 76, 30, 14, 34 if not x_titre else 58
    L, H = largeur - g - d, hauteur - h - b
    x0, x1 = min(x), max(x)
    px = lambda v: g + (v - x0) / (x1 - x0) * L
    py = lambda v: h + H - (v - y_min) / (y_max - y_min) * H
    s = [f'<svg viewBox="0 0 {largeur} {hauteur}" width="{largeur}" height="{hauteur}">']
    for a, c, texte in zones:
        s.append(f'<rect x="{px(a):.1f}" y="{h}" width="{px(c)-px(a):.1f}" height="{H}" fill="#f1f2f5"/>'
                 f'<text x="{(px(a)+px(c))/2:.1f}" y="{h+22}" class="note" text-anchor="middle">{e(texte)}</text>')
    v = y_min
    while v <= y_max + 1e-9:
        s.append(f'<line x1="{g}" x2="{g+L}" y1="{py(v):.1f}" y2="{py(v):.1f}" stroke="{GRILLE}"/>'
                 f'<text x="{g-10}" y="{py(v)+6:.1f}" class="axe" text-anchor="end">{nombre(v, decimales)}</text>')
        v += y_pas
    for v, t in x_reperes:
        s.append(f'<text x="{px(v):.1f}" y="{h+H+26}" class="axe" text-anchor="middle">{e(t)}</text>')
    if x_titre:
        s.append(f'<text x="{g+L/2}" y="{hauteur-6}" class="axe" text-anchor="middle">{e(x_titre)}</text>')
    if empile:                                   # en marches d'escalier : chaque valeur est une moyenne sur son intervalle
        pas = (x[1] - x[0]) / 2
        x = [v for a in x for v in (a - pas, a + pas)]
        series = [(n, c, [v for q in val for v in (q, q)]) for n, c, val in series]
        x0, x1 = x[0], x[-1]
        bas = [0.0] * len(x)
        for nom, couleur, val in series:
            haut = [p + q for p, q in zip(bas, val)]
            pts = [f"{px(a):.1f},{py(q):.1f}" for a, q in zip(x, haut)] + [f"{px(a):.1f},{py(q):.1f}" for a, q in zip(reversed(x), reversed(bas))]
            s.append(f'<polygon points="{" ".join(pts)}" fill="{couleur}" stroke="#fff" stroke-width="0.8" stroke-linejoin="round"/>')
            bas = haut
    for v, t in seuils:
        s.append(f'<line x1="{g}" x2="{g+L}" y1="{py(v):.1f}" y2="{py(v):.1f}" stroke="{DOUX}" stroke-width="1.5" stroke-dasharray="6 4"/>'
                 f'<text x="{g+L-4}" y="{py(v)-8:.1f}" class="note" text-anchor="end">{e(t)}</text>')
    if not empile:
        for nom, couleur, val in series:
            morceaux, actuel = [], []
            for a, q in zip(x, val):
                if q is None or q != q:
                    if actuel: morceaux.append(actuel)
                    actuel = []
                else:
                    actuel.append(f"{px(a):.1f},{py(q):.1f}")
            if actuel: morceaux.append(actuel)
            for m in morceaux:
                s.append(f'<polyline points="{" ".join(m)}" fill="none" stroke="{couleur}" stroke-width="3" stroke-linejoin="round" stroke-linecap="round"/>')
    for a, q, t, cote in notes:
        dx, dy, ancre = {"droite": (12, 6, "start"), "gauche": (-12, 6, "end"), "haut": (0, -14, "middle"), "haut-gauche": (-4, -14, "end"), "haut-droite": (6, -14, "start"), "bas": (0, 28, "middle")}[cote]
        if ancre == "middle" and px(a) > g + L - 60:
            ancre = "end"
        s.append(f'<circle cx="{px(a):.1f}" cy="{py(q):.1f}" r="6" fill="{ENCRE}" stroke="#fff" stroke-width="2"/>'
                 f'<text x="{px(a)+dx:.1f}" y="{py(q)+dy:.1f}" class="cle" text-anchor="{ancre}">{e(t)}</text>')
    s.append("</svg>")
    cle = "".join(f'<span><i style="background:{c}"></i>{e(n)}</span>' for n, c, _ in series) if legende and len(series) > 1 else ""
    return (f'<section class="carte"><div class="tete"><div><h2>{e(titre)}</h2><p>{e(sous_titre)} · {e(unite)}</p></div>'
            f'<div class="legende">{cle}</div></div>{"".join(s)}</section>')


def barres_h(titre, sous_titre, lignes, maxi, unite, decimales=1, seuil=None, marge=330, legende=()):
    """Barres horizontales. lignes : (nom, valeur, commentaire, couleur). seuil : (valeur, texte)."""
    L, pas = 1244 - marge - 330, 234 / len(lignes)
    ep = min(24, pas * 0.62)
    px = lambda v: marge + v / maxi * L
    s = ['<svg viewBox="0 0 1244 258" width="1244" height="258">']
    for i, (nom, v, texte, couleur) in enumerate(lignes):
        y = 20 + pas * i + (pas - ep) / 2
        w = max(px(v) - marge, 0)
        s.append(f'<text x="{marge-14}" y="{y+ep/2+6:.1f}" class="cle" text-anchor="end" style="font-weight:500">{e(nom)}</text>')
        if w > 0:
            r = min(4, w / 2)
            s.append(f'<path d="M{marge},{y:.1f}h{w-r:.1f}a{r},{r} 0 0 1 {r},{r}v{ep-2*r:.1f}a{r},{r} 0 0 1 -{r},{r}h-{w-r:.1f}z" fill="{couleur}"/>')
        debut = max(px(v), px(seuil[0]) if seuil and abs(px(seuil[0]) - px(v)) < 200 and px(v) < px(seuil[0]) else 0) + 12
        s.append(f'<text x="{debut:.1f}" y="{y+ep/2+6:.1f}" class="cle">{nombre(v, decimales if decimales is not None else 2 if v < 1 else 0)} {e(unite)}<tspan style="font-weight:400" fill="{DOUX}">  {e(texte)}</tspan></text>')
    s.append(f'<line x1="{marge}" x2="{marge}" y1="16" y2="256" stroke="{GRIS}"/>')
    if seuil:
        s.append(f'<line x1="{px(seuil[0]):.1f}" x2="{px(seuil[0]):.1f}" y1="20" y2="256" stroke="{DOUX}" stroke-width="1.5" stroke-dasharray="6 4"/>'
                 f'<text x="{px(seuil[0]):.1f}" y="12" class="note" text-anchor="middle">{e(seuil[1])}</text>')
    cle = "".join(f'<span><i style="background:{c}"></i>{e(n)}</span>' for n, c in legende)
    return (f'<section class="carte"><div class="tete"><div><h2>{e(titre)}</h2><p>{e(sous_titre)}</p></div><div class="legende">{cle}</div></div>{"".join(s)}</svg></section>')


STYLE = """
*{box-sizing:border-box;margin:0}
body{width:1920px;height:1080px;background:#f3f4f7;color:#191919;font-family:"Segoe UI",system-ui,sans-serif;padding:36px 44px 26px;display:flex;flex-direction:column;gap:20px;overflow:hidden}
header{display:flex;align-items:center;gap:26px}
.code{background:#0e3d7e;color:#fff;font-size:38px;font-weight:700;padding:14px 24px;border-radius:14px;white-space:nowrap}
h1{font-size:44px;line-height:1.1;letter-spacing:-.01em}
.question{font-size:23px;color:#5c6470;margin-top:4px}
.ecole{margin-left:auto;text-align:right;font-size:18px;color:#5c6470;line-height:1.45;white-space:nowrap}
.ecole b{color:#191919}
.corps{flex:1;display:grid;grid-template-columns:520px 1fr;gap:20px;min-height:0}
.gauche,.droite{display:flex;flex-direction:column;gap:20px;min-height:0}
.carte{background:#fff;border-radius:16px;padding:18px 24px;box-shadow:0 1px 3px rgba(20,30,60,.08)}
.droite .carte{flex:1}
h2{font-size:23px;line-height:1.25}
.tete{display:flex;justify-content:space-between;align-items:flex-start;gap:20px;margin-bottom:4px}
.tete p{font-size:17px;color:#5c6470;margin-top:2px}
.legende{display:flex;gap:18px;font-size:17px;padding-top:4px;white-space:nowrap}
.legende i{display:inline-block;width:14px;height:14px;border-radius:4px;margin-right:7px;vertical-align:-1px}
svg{display:block;width:100%;height:auto}
svg text{font-family:"Segoe UI",system-ui,sans-serif}
.axe{font-size:16px;fill:#5c6470}.note{font-size:16px;fill:#5c6470}.cle{font-size:18px;font-weight:600;fill:#191919;paint-order:stroke;stroke:#fff;stroke-width:5px}
.etapes{flex:1;display:flex;flex-direction:column}
.chaine{flex:1;display:flex;flex-direction:column;margin-top:12px}
.etape{display:flex;gap:16px;align-items:center;background:#f3f7fd;border-radius:12px;padding:10px 16px}
.etape .n{flex:none;width:38px;height:38px;border-radius:50%;background:#257de0;color:#fff;font-weight:700;font-size:20px;display:grid;place-items:center}
.etape b{display:block;font-size:19px;line-height:1.25}.etape small{font-size:16px;color:#5c6470;line-height:1.3;display:block}
.fleche{flex:1;min-height:8px;max-height:40px;margin-left:33px;width:3px;background:#84b9f3}
.chiffres{display:grid;grid-template-columns:repeat(4,1fr);gap:20px}
.chiffre{background:#fff;border-radius:16px;padding:14px 22px;box-shadow:0 1px 3px rgba(20,30,60,.08)}
.chiffre span{font-size:17px;color:#5c6470}.chiffre b{display:block;font-size:38px;font-weight:700;line-height:1.2}.chiffre small{font-size:16px;color:#5c6470}
.etat p{font-size:17px;line-height:1.4;margin-top:6px}
footer{display:flex;justify-content:space-between;font-size:16px;color:#5c6470}
footer b{color:#191919}
"""


def planche(p):
    chaine = '<div class="fleche"></div>'.join(
        f'<div class="etape"><div class="n">{i}</div><div><b>{e(a)}</b><small>{e(b)}</small></div></div>' for i, (a, b) in enumerate(p["chaine"], 1))
    chiffres = "".join(f'<div class="chiffre"><span>{e(a)}</span><b>{e(b)}</b><small>{e(c)}</small></div>' for a, b, c in p["chiffres"])
    return f"""<!doctype html><html lang="fr"><meta charset="utf-8"><style>{STYLE}</style><body>
<header><div class="code">{e(p["code"])}</div><div><h1>{e(p["titre"])}</h1><div class="question">{e(p["question"])}</div></div>
<div class="ecole"><b>Université de Djibouti</b><br>Electric Engineering 3 · 2026-2027</div></header>
<div class="corps"><div class="gauche"><section class="carte etapes"><h2>Comment ça marche</h2><div class="chaine">{chaine}</div></section>
<section class="carte etat"><h2>Où en est le projet</h2><p>{e(p["etat"])}</p></section></div>
<div class="droite">{"".join(p["graphiques"])}</div></div>
<div class="chiffres">{chiffres}</div>
<footer><span><b>SIMULATION.</b> {e(p["source"])}</span><span>Encadrants : Dr Fathi Farah Fadoul, Mme Hamda Abdi Atteyeh</span></footer>
</body></html>"""


def photographier(page, image):
    navigateur = next(c for c in (r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe", r"C:\Program Files\Google\Chrome\Application\chrome.exe",
                                  "/usr/bin/chromium", "/usr/bin/google-chrome") if os.path.exists(c))
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as t:
        f = pathlib.Path(t) / "planche.html"
        f.write_text(page, encoding="utf-8")
        image.parent.mkdir(parents=True, exist_ok=True)
        # Une image toute neuve à chaque fois : si le navigateur échoue, on le sait, et l'ancienne image reste en place.
        subprocess.run([navigateur, "--headless=new", "--disable-gpu", "--hide-scrollbars", "--force-device-scale-factor=2", "--window-size=1920,1080",
                        f"--user-data-dir={t}/profil", f"--screenshot={t}/image.png", f.as_uri()], capture_output=True, timeout=180)
        shutil.copyfile(f"{t}/image.png", image)


if __name__ == "__main__":
    sys.path.insert(0, str(ICI))
    for nom in sys.argv[1:]:
        p = importlib.import_module("projets." + nom).creer()
        dossier = next(DEPOT.glob(p["code"] + "-*"))
        image = dossier / "docs" / "images" / "planche-simulation.png"
        photographier(planche(p), image)
        print(image, image.stat().st_size // 1024, "ko")
