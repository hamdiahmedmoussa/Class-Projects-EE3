"""LE CHEF D'ORCHESTRE : attente, mission, venir, retour, accostage, plein, urgence (README 10.2).

Ne connaît ni ROS ni les capteurs : il reçoit une Situation et rend ce qu'il faut faire. Testé par tests/test_mission.py.
"""
from __future__ import annotations

import math
from collections.abc import Callable
from dataclasses import dataclass, field

from .accostage import Accostage, Vue
from .echange import Demande, Echange
from .retour import doit_rentrer
from .venir import VITESSE, Venir

Point = tuple[float, float, float]                  # x, y, cap
LIAISON_MAX = 1.0                                   # s sans nouvelles d'une carte
ESSAIS_NAVIGATION = 3


@dataclass
class Situation:
    dt: float
    x: float = 0.0
    y: float = 0.0
    age_roues: float = 0.0                          # s depuis le dernier message
    age_energie: float = 0.0
    cause_roues: int = 0
    pile_etat: int = 0
    pile_cause: int = 0
    litres: float = 80.0
    reste_wh: float = 200.0
    chemin: float | None = None                     # longueur du chemin vers la station
    navigation: str = "libre"                       # libre, en_route, arrive, echec
    v: float = 0.0
    w: float = 0.0
    avant: float = 3.0
    arriere: float = 3.0
    vue: Vue | None = None
    bras_arrive: bool = False
    bras_w: float = 0.0
    # Le gant (gant.py) : geste 1 = « viens », 2 = « stop »
    geste: int = 0
    numero_geste: int = 0
    age_gant: float = math.inf
    distances: tuple[float, float] = (math.nan, math.nan)
    gant: tuple[float, float, float] | None = None      # x, y, incertitude


@dataclass
class Action:
    aller: Point | None = None                      # nouveau but pour la navigation
    arreter: bool = False                           # annuler la navigation, vitesse nulle
    vitesse: tuple[float, float, bool] | None = None        # commande directe, pendant l'accostage
    pile: bool = True
    bras: Demande = field(default_factory=Demande)
    figer_bras: bool = False
    oublier_gant: bool = False                      # recommencer le calcul de la position du gant
    vitesse_max: float | None = None                # pendant que le robot s'approche d'une personne


class Mission:
    def __init__(self, station: Point, nouvel_echange: Callable[[], Echange]):
        self.station, self.nouvel_echange = station, nouvel_echange      # station : point d'approche, 1,5 m devant elle
        self.points: list[Point] = []
        self.n = 0
        self.etat, self.message = "attente", "Prêt."
        self.rates = 0
        self.en_route = False
        self.accostage: Accostage | None = None
        self.echange: Echange | None = None
        self.venir: Venir | None = None
        self.dernier_geste: int | None = None

    # ------------------------------------------------------------------ ordres d'une personne
    def commencer(self, points: list[Point]) -> bool:
        if self.etat != "attente" or not points:
            return False
        self.points, self.n = list(points), 0
        self._passer("mission", f"Mission de {len(points)} points.")
        return True

    def continuer(self) -> bool:
        """Reprend une mission interrompue par le geste « viens »."""
        if self.etat != "attente" or self.n >= len(self.points):
            return False
        self._passer("mission", "La mission continue.")
        return True

    def rentrer(self) -> None:
        if self.etat in ("attente", "mission"):
            self._passer("retour", "Retour demandé.")

    def reprendre(self) -> None:
        """Après une urgence, quand une personne a réglé le problème. Le robot attend un nouvel ordre."""
        if self.etat == "urgence":
            self._passer("attente", "Prêt.")

    def urgence(self, message: str) -> None:
        self._passer("urgence", message)

    def _passer(self, etat: str, message: str) -> None:
        self.etat, self.message, self.en_route, self.rates = etat, message, False, 0

    # ------------------------------------------------------------------ 10 fois par seconde
    def _danger(self, s: Situation) -> str | None:
        if s.age_roues > LIAISON_MAX:
            return "Liaison perdue avec les roues."
        if s.age_energie > 2 * LIAISON_MAX:
            return "Liaison perdue avec l'énergie."
        if s.pile_etat == 5:
            return f"Alarme de l'hydrogène ou de la pile (cause {s.pile_cause})."
        if s.cause_roues != 0:
            return f"Roues arrêtées (cause {s.cause_roues})."
        return None

    def _aller(self, but: Point, s: Situation) -> tuple[Action, bool]:
        """Vers un but, avec 3 essais. Vrai quand il est atteint."""
        if not self.en_route:
            self.en_route = True
            return Action(aller=but), False
        if s.navigation == "arrive":
            self.en_route, self.rates = False, 0
            return Action(arreter=True), True
        if s.navigation == "echec":
            self.en_route = False
            self.rates += 1
        return Action(), False

    def avancer(self, s: Situation) -> Action:
        if self.etat != "urgence" and self.etat != "attente":
            danger = self._danger(s)
            if danger:
                self.urgence(danger)
        # Un geste ne compte qu'une fois, et un geste fait avant l'allumage du robot ne compte pas.
        nouveau = self.dernier_geste is not None and s.numero_geste != self.dernier_geste
        self.dernier_geste = s.numero_geste
        if self.etat == "urgence":
            return Action(arreter=True, pile=False, figer_bras=True)
        if nouveau and s.geste == 1 and s.age_gant < 1 and self.etat in ("attente", "mission"):
            distance = math.hypot(self.station[0] - s.x, self.station[1] - s.y)
            danger = self._danger(s)
            if danger or doit_rentrer(s.reste_wh, s.chemin, distance):
                self.message = danger or "Je ne peux pas venir : énergie trop basse."
            else:
                self._passer("venir", "Je te cherche.")
                self.venir = Venir()
                return Action(arreter=True)
        if self.etat == "attente":
            return Action()

        if self.etat == "venir":
            but, directe = self.venir.avancer(s.dt, s.x, s.y, s.gant, s.distances, s.age_gant, s.geste == 2 and nouveau, s.navigation)
            self.message = self.venir.message
            if self.venir.etat in ("arrive", "arret"):
                self._passer("attente", self.venir.message)
                return Action(arreter=True)
            return Action(aller=but, vitesse=(*directe, False) if directe else None, vitesse_max=VITESSE, oublier_gant=self.venir.oublier,
                          arreter=self.venir.oublier)

        if self.etat == "mission":
            distance = math.hypot(self.station[0] - s.x, self.station[1] - s.y)
            if doit_rentrer(s.reste_wh, s.chemin, distance):
                self._passer("retour", f"Énergie : {s.reste_wh:.0f} Wh, il faut rentrer.")
                return Action(arreter=True)
            action, arrive = self._aller(self.points[self.n], s)
            if arrive or self.rates >= ESSAIS_NAVIGATION:
                if not arrive:
                    self.message = f"Point {self.n + 1} inaccessible, passé."
                self.n += 1
                self.en_route, self.rates = False, 0
                if self.n >= len(self.points):
                    self._passer("retour", "Mission finie, retour.")
                    self.points = []
            return action

        if self.etat == "retour":
            action, arrive = self._aller(self.station, s)
            if arrive:
                self._passer("accostage", "Accostage.")
                self.accostage = Accostage()
            elif self.rates >= ESSAIS_NAVIGATION:
                self.urgence("Impossible de rejoindre la station : aide demandée.")
            return action

        if self.etat == "accostage":
            v = self.accostage.avancer(s.dt, s.vue, s.v, s.w, s.avant, s.arriere)
            if self.accostage.etat == "echec":
                self.urgence("Accostage raté 3 fois : aide demandée.")
                return Action(arreter=True)
            if self.accostage.etat == "fini":
                try:
                    self.echange = self.nouvel_echange()
                except (ValueError, OSError) as e:
                    self._passer("attente", f"À la station. Échange impossible : {e}")
                    return Action(arreter=True)
                self._passer("plein", "Échange d'une cartouche.")
                return Action(arreter=True, pile=False)
            return Action(vitesse=v)

        demande = self.echange.avancer(s.dt, s.pile_etat, s.litres, s.bras_arrive, s.bras_w)
        if self.echange.etat == "echec":
            self.urgence(f"Échange arrêté : {self.echange.message}.")
            return Action(arreter=True, pile=False, figer_bras=True)
        if self.echange.etat == "fini":
            if s.litres < 60 and self.echange:                           # les cartouches suivantes
                self.echange = self.nouvel_echange()
            elif self.points and self.n < len(self.points):
                self._passer("mission", "Plein fait, la mission continue.")
            else:
                self._passer("attente", "Plein fait.")
        return Action(pile=demande.pile, bras=demande)
