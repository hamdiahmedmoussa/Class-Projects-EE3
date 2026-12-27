import random
from planche import *

VITESSE, LISSAGE, ZONE_MORTE = 2.0, 0.2, 2                 # mêmes règles que main_robotique_pca9685.ino, 50 fois par seconde
GESTES = [("Main ouverte", [0, 0, 0, 0, 0]), ("Poing", [100] * 5), ("Pointer", [100, 0, 100, 100, 100]), ("Paix", [100, 0, 0, 100, 100]), ("Rock", [100, 0, 100, 100, 0]), ("Main ouverte", [0] * 5)]
DOIGTS = ["Pouce", "Index", "Majeur", "Annulaire", "Auriculaire"]


def pas(position, cible):
    ecart = cible - position
    return cible if abs(ecart) <= VITESSE else position + (VITESSE if ecart > 0 else -VITESSE)


def sequence():
    """Position des 5 doigts (%), un geste toutes les 2 s."""
    p, t = [0.0] * 5, [[] for _ in range(5)]
    for i in range(12 * 50 + 1):
        cible = GESTES[min(i // 100, 5)][1]
        p = [pas(a, c) for a, c in zip(p, cible)]
        for k in range(5):
            t[k].append(p[k])
    return t


def suivi():
    """Un potentiomètre tremblant (± 3 %) et le doigt qui le suit."""
    random.seed(7)
    brut, doigt, filtre, cible, p = [], [], 0.0, 0, 0.0
    for i in range(6 * 50 + 1):
        s = i / 50
        voulu = 20 if s < 1.5 else 80 if s < 4 else 45
        lu = max(0, min(100, voulu + random.uniform(-3, 3)))
        filtre += LISSAGE * (lu - filtre)
        n = int(filtre + 0.5)
        if abs(n - cible) >= ZONE_MORTE or n in (0, 100):
            cible = n
        p = pas(p, cible)
        brut.append(lu)
        doigt.append(p)
    return brut, doigt


def bandes(t):
    g, L, h = 150, 1070, 36
    px = lambda i: g + i / 600 * L
    s = ['<svg viewBox="0 0 1244 258" width="1244" height="258">']
    for k, (nom, _) in enumerate(GESTES):
        s.append(f'<text x="{px(k*100+50):.1f}" y="16" class="cle" text-anchor="middle">{nom}</text>')
    for d in range(5):
        y = 26 + d * 42
        pts = [f"{px(i):.1f},{y+h-v/100*h:.1f}" for i, v in enumerate(t[d])]
        s.append(f'<rect x="{g}" y="{y}" width="{L}" height="{h}" fill="#f3f5f9"/><polygon points="{g},{y+h} {" ".join(pts)} {g+L},{y+h}" fill="{BLEU}"/>'
                 f'<text x="{g-12}" y="{y+24}" class="axe" text-anchor="end" style="fill:#191919">{DOIGTS[d]}</text>')
    for k in range(7):
        s.append(f'<line x1="{px(k*100):.1f}" x2="{px(k*100):.1f}" y1="24" y2="232" stroke="#fff" stroke-width="2"/><text x="{px(k*100):.1f}" y="252" class="axe" text-anchor="middle">{2*k} s</text>')
    return "".join(s) + "</svg>"


def creer():
    t = sequence()
    fermeture = next(i for i, v in enumerate(t[1][100:]) if v >= 100) / 50
    brut, doigt = suivi()
    x = [i / 50 for i in range(301)]
    stable = doigt[125:195]
    return dict(
        code="E-02", titre="Le bras et la main robotiques", question="Peut-on construire une main qui bouge comme la nôtre, avec une imprimante 3D ?",
        chaine=[("Commander", "Potentiomètres, gant ou caméra"), ("Filtrer", "Le programme enlève les tremblements"), ("Bouger en douceur", "50 petits pas par seconde"),
                ("Tirer les fils", "Un servo par doigt, comme un tendon"), ("Protéger", "Limites d'angle et arrêt d'urgence")],
        etat="Phase 1 : code de la main testé sur le simulateur Wokwi, matériel en commande. Gant conçu, pas encore essayé.",
        graphiques=[
            '<section class="carte"><div class="tete"><div><h2>Les cinq doigts passent d\'un geste à l\'autre sans à-coup</h2><p>Bleu plein : doigt fermé ; vide : doigt ouvert</p></div></div>' + bandes(t) + "</section>",
            graphique("Le doigt suit la main, sans trembler", "Commande tremblante de ± 3 %, vue à la loupe du temps", x, [("Commande lue", GRIS, brut), ("Position du doigt", ORANGE, doigt)], 100, 25,
                      [(s, f"{s} s") for s in range(0, 7)], "fermeture en %"),
        ],
        chiffres=[("Main ouverte → poing", f"{nombre(fermeture, 1)} s", "réglable ; objectif : 1 s environ"), ("Tremblement restant", f"± {nombre((max(stable) - min(stable)) / 2, 1)} %", "pour une commande qui tremble de ± 3 %"),
                  ("Charge visée", "500 g", "une bouteille de 0,5 L, à vérifier"), ("Budget", "150 à 275 $", "estimation")],
        source="Courbes calculées avec les règles du programme de la main (vitesse, lissage, zone morte). Aucune mesure sur la vraie main pour l'instant.")
