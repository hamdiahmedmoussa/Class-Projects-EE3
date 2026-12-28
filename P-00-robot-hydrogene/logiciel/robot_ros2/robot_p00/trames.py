"""Les messages échangés par USB avec les ESP32 : $contenu*HH, où HH est le OU exclusif des caractères."""
from __future__ import annotations

from dataclasses import dataclass

CAUSES_ROUES = ["aucune", "à armer", "arrêt d'urgence", "pare-chocs", "inclinaison", "roue bloquée", "codeur inversé", "trop vite"]
ETATS_PILE = ["arrêt", "ventilation", "démarrage", "pile", "fermeture", "alarme"]


def somme(contenu: str) -> int:
    s = 0
    for o in contenu.encode("ascii"):
        s ^= o
    return s


def trame(contenu: str) -> bytes:
    return f"${contenu}*{somme(contenu):02X}\n".encode("ascii")


def ouvrir(ligne: str) -> list[str] | None:
    """Les champs d'une trame juste, ou None."""
    ligne = ligne.strip()
    if len(ligne) < 5 or ligne[0] != "$" or ligne[-3] != "*" or not ligne.isascii():
        return None
    contenu = ligne[1:-3]
    return contenu.split(",") if ligne[-2:] == f"{somme(contenu):02X}" else None


@dataclass
class Roues:
    x: float
    y: float
    cap: float
    vitesse: float
    rotation: float
    avant: float        # m, NaN si le laser est muet
    arriere: float
    cause: int
    limite: int


@dataclass
class Energie:
    etat: int
    cause: int
    refus: int
    arme: bool
    litres: float
    soc: float
    sur: bool
    wh: float
    bus: float
    batterie_a: float
    pile_w: float
    traction_w: float
    bras_g_w: float
    bras_d_w: float
    pile_c: float


@dataclass
class Bras:
    cote: str
    arrive: bool
    relache: bool
    angles: tuple[int, ...]


@dataclass
class Gant:
    geste: int          # 0 rien, 1 « viens », 2 « stop »
    numero: int         # augmente à chaque nouveau geste
    age: float          # s depuis le dernier message du gant
    gauche: float       # distances en m, NaN si inconnues
    droite: float


def lire(ligne: str) -> Roues | Energie | Bras | Gant | None:
    c = ouvrir(ligne)
    try:
        if c and c[0] == "O" and len(c) == 10:
            return Roues(*map(float, c[1:8]), int(c[8]), int(c[9]))
        if c and c[0] == "E" and len(c) == 16:
            return Energie(int(c[1]), int(c[2]), int(c[3]), c[4] == "1", float(c[5]), float(c[6]), c[7] == "1", *map(float, c[8:]))
        if c and c[0] == "B" and len(c) == 13:
            return Bras(c[1], c[2] == "1", c[3] == "1", tuple(map(int, c[4:])))
        if c and c[0] == "G" and len(c) == 6:
            return Gant(int(c[1]), int(c[2]), *map(float, c[3:]))
    except ValueError:
        pass
    return None


def ordre_vitesse(v: float, w: float, accostage: bool) -> bytes:
    return trame(f"V,{v:.3f},{w:.3f},{int(accostage)}")


def ordre_pile(marche: bool) -> bytes:
    return trame(f"P,{int(marche)}")


def ordre_litres(nl: float) -> bytes:
    return trame(f"C,{nl:.2f}")


def ordre_bras(angles) -> bytes:
    return trame("A " + " ".join(str(int(a)) for a in angles))
