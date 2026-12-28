"""LES RÈGLES DE LA PASSERELLE : qui a le droit de faire voler le drone, et quand il doit s'arrêter.

Rien ici ne touche au réseau : tout est testé par tests/test_regles.py.

Phases : pose -> decollage -> vol -> atterrissage -> pose
La hauteur mesurée par le drone fait foi : un « ok » perdu sur le Wi-Fi ne trompe pas la passerelle.
"""
from __future__ import annotations

import json
import math
from dataclasses import dataclass

VITESSE_MAX = 30            # % de la commande rc. Rester à 30 jusqu'à l'essai D5 (docs/essais.md)
VITESSE_INTERDITE = 60      # jamais plus, même demandé
AGE_MAX = 0.2               # s : un message plus vieux est jeté
SILENCE_ARRET = 0.3         # s sans message : arrêt sur place
SILENCE_ATTERRIR = 1.0      # s sans message : atterrissage
ETAT_PERDU = 3.0            # s sans nouvelles du drone : atterrissage
BATTERIE_DECOLLAGE = 30     # %
BATTERIE_ATTERRIR = 20      # %
TEMPERATURE_MAX = 85        # °C, mesurée dans le drone (à ajuster à l'essai D1)
AUTORISATION = 30.0         # s : une autorisation de décoller non utilisée s'annule
PLAFOND_CM = 180            # au-dessus, la commande « monter » est ignorée
PLANCHER_CM = 40            # au-dessous, « descendre » est ignoré : pour se poser, on ferme le poing


@dataclass(frozen=True)
class Commande:
    numero: int
    heure: float            # s, horloge du navigateur (le même PC)
    vertical: float = 0.0
    lateral: float = 0.0
    decoller: bool = False
    atterrir: bool = False
    couper: bool = False


def lire_commande(texte: str, maintenant: float, dernier_numero: int = -1) -> Commande:
    """Transforme un message du navigateur en commande. ValueError si quelque chose est anormal."""
    if len(texte) > 500:
        raise ValueError("message trop long")
    try:
        m = json.loads(texte)
    except json.JSONDecodeError as e:
        raise ValueError("message illisible") from e
    if not isinstance(m, dict):
        raise ValueError("message illisible")

    def nombre(nom: str) -> float:
        v = m.get(nom)
        if isinstance(v, bool) or not isinstance(v, (int, float)) or not math.isfinite(v):
            raise ValueError(f"{nom} : nombre attendu")
        return float(v)

    def oui_non(nom: str) -> bool:
        v = m.get(nom)
        if not isinstance(v, bool):
            raise ValueError(f"{nom} : vrai ou faux attendu")
        return v

    vertical, lateral, heure = nombre("vertical"), nombre("lateral"), nombre("heure") / 1000
    numero = m.get("numero")
    if isinstance(numero, bool) or not isinstance(numero, int) or numero <= dernier_numero:
        raise ValueError("numéro de message déjà vu ou absent")
    if abs(vertical) > 1 or abs(lateral) > 1:
        raise ValueError("vitesse hors limites")
    if not -AGE_MAX <= maintenant - heure <= AGE_MAX:
        raise ValueError("message trop vieux")
    return Commande(numero, heure, vertical, lateral, oui_non("decoller"), oui_non("atterrir"), oui_non("couper"))


@dataclass
class EtatDrone:
    """Ce que le Tello annonce 10 fois par seconde environ."""
    batterie: int = 0
    hauteur: int = 0        # cm
    temperature: int = 0
    recu: float = -math.inf


def lire_etat(texte: str, maintenant: float) -> EtatDrone | None:
    champs = dict(c.split(":", 1) for c in texte.strip().split(";") if ":" in c)
    try:
        return EtatDrone(int(champs["bat"]), int(champs["h"]), int(champs["temph"]), maintenant)
    except (KeyError, ValueError):
        return None


class Pilote:
    """Appelé 20 fois par seconde : avancer() rend les ordres à envoyer au drone."""

    def __init__(self, vitesse: int = VITESSE_MAX, autorisation_permanente: bool = False):
        self.vitesse = max(5, min(VITESSE_INTERDITE, vitesse))
        self.permanente = autorisation_permanente          # simulation seulement
        self.autorise = autorisation_permanente
        self.phase = "pose"
        self.etat = EtatDrone()
        self.commande: Commande | None = None
        self.recue = -math.inf
        self.message = "Prêt."
        self.rc = (0, 0)
        self._autorise_a = 0.0
        self._relache = False           # il faut avoir vu « pas de décollage demandé » avant d'accepter une demande
        self._depuis = 0.0
        self._dernier_land = -math.inf
        self._bas_depuis: float | None = None
        self._decollage_ok = False
        self._echap = False
        self._couper = False

    # ------------------------------------------------------------------ ce qui arrive
    def recevoir(self, c: Commande, maintenant: float) -> None:
        self.commande, self.recue = c, maintenant
        if not c.decoller:
            self._relache = True
        if c.couper and self.phase != "pose":
            self._couper = True             # retenu : le message suivant ne doit pas l'effacer

    def autoriser(self, maintenant: float) -> None:
        """L'opérateur, au clavier du PC, autorise UN décollage, pendant 30 secondes."""
        if self.phase == "pose":
            self.autorise, self._autorise_a, self._relache = True, maintenant, False
            self.message = "Décollage autorisé pendant 30 s : fermer le poing, puis ouvrir la main."

    def echap(self) -> None:
        """Premier appui : atterrir. Deuxième appui : couper les moteurs, le drone TOMBE."""
        if self.phase == "pose":
            self.autorise = self.permanente
            self.message = "Autorisation retirée."
        elif self._echap:
            self._couper = True
        else:
            self._echap = True

    def reponse(self, ordre: str, ok: bool, maintenant: float) -> None:
        if ordre != "takeoff" or self.phase != "decollage":
            return
        if ok:
            self._decollage_ok = True
        else:
            self._atterrir("Le drone a refusé de décoller.", maintenant)

    # ------------------------------------------------------------------ ce qui part
    def refus(self, maintenant: float) -> str | None:
        """Pourquoi le décollage est refusé ; None s'il est permis."""
        e = self.etat
        if maintenant - e.recu > ETAT_PERDU:
            return "Décollage refusé : aucune nouvelle du drone."
        if e.batterie < BATTERIE_DECOLLAGE:
            return f"Décollage refusé : batterie à {e.batterie} % (il faut {BATTERIE_DECOLLAGE} %)."
        if e.temperature >= TEMPERATURE_MAX:
            return f"Décollage refusé : drone trop chaud ({e.temperature} °C)."
        if not self.autorise:
            return "Décollage refusé : l'opérateur doit appuyer sur A dans la fenêtre de la passerelle."
        return None

    def _passer(self, phase: str, maintenant: float) -> None:
        self.phase, self._depuis, self._bas_depuis = phase, maintenant, None

    def _atterrir(self, raison: str, maintenant: float) -> None:
        self.message = raison
        self._dernier_land = -math.inf
        self._passer("atterrissage", maintenant)

    def _raison_atterrir(self, maintenant: float) -> str | None:
        c, silence = self.commande, maintenant - self.recue
        if self._echap:
            return "Atterrissage demandé par l'opérateur."
        if c is None or silence > SILENCE_ATTERRIR:
            return "Atterrissage : plus de message du navigateur."
        if c.atterrir:
            return "Atterrissage demandé."
        if maintenant - self.etat.recu > ETAT_PERDU:
            return "Atterrissage : plus de nouvelles du drone."
        if self.etat.batterie < BATTERIE_ATTERRIR:
            return f"Atterrissage : batterie à {self.etat.batterie} %."
        if self.etat.temperature >= TEMPERATURE_MAX:
            return f"Atterrissage : drone trop chaud ({self.etat.temperature} °C)."
        return None

    def avancer(self, maintenant: float) -> list[str]:
        c, silence = self.commande, maintenant - self.recue
        self.rc = (0, 0)

        if self.phase != "pose" and self._couper:
            self._fin_de_vol("MOTEURS COUPÉS.", maintenant)
            return ["emergency"]

        if self.phase == "pose":
            if self.autorise and not self.permanente and maintenant - self._autorise_a > AUTORISATION:
                self.autorise = False
                self.message = "Autorisation expirée : appuyer de nouveau sur A."
            if c and c.decoller and self._relache and silence <= SILENCE_ARRET and not c.atterrir:
                self._relache = False                       # une demande = un essai
                refus = self.refus(maintenant)
                if refus:
                    self.message = refus
                    return []
                self.message = "Décollage."
                self._decollage_ok = False
                self._passer("decollage", maintenant)
                return ["takeoff"]
            return []

        if self.phase in ("decollage", "vol"):
            raison = self._raison_atterrir(maintenant)
            if raison:
                self._atterrir(raison, maintenant)

        if self.phase == "decollage":
            duree = maintenant - self._depuis
            if self.etat.hauteur >= 30 and (self._decollage_ok or duree > 6):
                self.message = "En vol."
                self._passer("vol", maintenant)
            elif duree > 10:
                self._atterrir("Le drone ne décolle pas.", maintenant)
            else:
                return []

        if self.phase == "vol":
            if self.etat.hauteur > 10:
                self._bas_depuis = None
            elif self._bas_depuis is None:
                self._bas_depuis = maintenant
            elif maintenant - self._bas_depuis > 2:
                self._atterrir("Le drone s'est posé seul.", maintenant)
                return []
            if silence <= SILENCE_ARRET:
                vertical = c.vertical
                if (vertical > 0 and self.etat.hauteur >= PLAFOND_CM) or (vertical < 0 and self.etat.hauteur <= PLANCHER_CM):
                    vertical = 0
                self.rc = (round(c.lateral * self.vitesse), round(vertical * self.vitesse))
            return [f"rc {self.rc[0]} 0 {self.rc[1]} 0"]

        # Atterrissage : « land » répété chaque seconde jusqu'à ce que le drone se dise au sol.
        if maintenant - self.etat.recu <= 1 and self.etat.hauteur <= 10:
            self._bas_depuis = self._bas_depuis if self._bas_depuis is not None else maintenant
            if maintenant - self._bas_depuis >= 1 and self._dernier_land > -math.inf:
                self._fin_de_vol(self.message + " Posé.", maintenant)
                return []
        else:
            self._bas_depuis = None
        if maintenant - self._dernier_land >= 1:
            self._dernier_land = maintenant
            return ["rc 0 0 0 0", "land"]
        return []

    def _fin_de_vol(self, message: str, maintenant: float) -> None:
        self.message = message
        self.autorise = self.permanente
        self._echap = self._couper = self._relache = False
        self._passer("pose", maintenant)
