"""OÙ EST LE GANT ? Position d'une personne à partir de deux distances radio (UWB) et des mouvements du robot.

Les deux balises du robot ne sont qu'à 40 cm l'une de l'autre : une seule mesure ne dit presque rien de la direction, et ne sait pas
distinguer l'avant de l'arrière. Mais quand le robot tourne ou avance, les balises se déplacent, et les distances finissent par se recouper.

Méthode : un nuage de points (« filtre à particules »). Chaque point est une position possible. À chaque mesure, on garde surtout
les points qui l'expliquent bien. Le nuage se resserre peu à peu autour de la personne.
"""
from __future__ import annotations

import math
import random

BALISES = ((0.0, 0.20), (0.0, -0.20))       # m, dans le repère du robot (devant, à gauche) : gauche puis droite
ERREUR = 0.15                               # m, erreur normale d'une distance. À MESURER avec les vrais modules (essai V1)
MARCHE = 0.25                               # m par racine de seconde : la personne peut bouger un peu
NB = 600


class Localisateur:
    def __init__(self, graine: int | None = None):
        self.h = random.Random(graine)
        self.points: list[tuple[float, float]] = []

    def oublier(self) -> None:
        self.points = []

    def mesurer(self, x: float, y: float, cap: float, distances, dt: float) -> None:
        """Pose du robot sur la carte, puis les deux distances en mètres (NaN si absente)."""
        c, s = math.cos(cap), math.sin(cap)
        lues = [(x + c * bx - s * by, y + s * bx + c * by, d) for (bx, by), d in zip(BALISES, distances) if math.isfinite(d) and 0 <= d < 50]
        if not lues:
            return
        g = self.h.gauss
        if not self.points:                                          # au départ : un anneau tout autour de la balise
            bx, by, d = lues[0]
            for _ in range(NB):
                a, r = self.h.uniform(-math.pi, math.pi), max(0.1, d + g(0, ERREUR))
                self.points.append((bx + r * math.cos(a), by + r * math.sin(a)))
        pas = MARCHE * math.sqrt(max(dt, 0.01))
        points = [(px + g(0, pas), py + g(0, pas)) for px, py in self.points]
        poids = []
        for px, py in points:
            p = 1.0
            for bx, by, d in lues:                                   # 5 % : une mesure fausse (reflet, corps devant la radio) n'élimine personne
                e = (math.hypot(px - bx, py - by) - d) / ERREUR
                p *= 0.05 + math.exp(-0.5 * e * e)
            poids.append(p)
        # Tirage régulier : un point très probable est gardé plusieurs fois, un point improbable disparaît.
        pas_tirage, u, i, cumul, self.points = sum(poids) / NB, self.h.random(), 0, poids[0], []
        for n in range(NB):
            seuil = (n + u) * pas_tirage
            while cumul < seuil and i < NB - 1:
                i += 1
                cumul += poids[i]
            self.points.append(points[i])

    def position(self) -> tuple[float, float, float] | None:
        """x, y et incertitude (m) : grande tant que l'on hésite entre plusieurs directions."""
        if not self.points:
            return None
        mx, my = sum(p[0] for p in self.points) / NB, sum(p[1] for p in self.points) / NB
        return mx, my, math.sqrt(sum((p[0] - mx) ** 2 + (p[1] - my) ** 2 for p in self.points) / NB)
