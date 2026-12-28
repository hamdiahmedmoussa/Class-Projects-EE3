"""L'ÉCHANGE D'UNE CARTOUCHE par les deux bras. Chaque étape est vérifiée avant la suivante.

Les angles viennent de config/positions.json. Ils ne peuvent être trouvés que sur le vrai robot (essai R7) :
tant qu'une seule position manque, l'échange est refusé.
"""
from __future__ import annotations

import json
from dataclasses import dataclass
from pathlib import Path

NL_CARTOUCHE, NB_CARTOUCHES = 20.0, 4
DELAI_ETAPE = 20.0
PRISE_W = 1.0               # un doigt qui serre consomme : au-dessous, la main est vide (à régler à l'essai B1)

# nom de la position, bras, la main doit-elle tenir quelque chose après l'étape ?
SEQUENCE = [
    ("devant_vide", "D", None), ("saisir_vide", "D", True), ("deconnecter_vide", "D", True), ("poser_vide", "D", True), ("lacher_vide", "D", False),
    ("devant_pleine", "D", None), ("saisir_pleine", "D", True), ("presenter_pleine", "D", True), ("connecter_pleine", "D", True), ("lacher_pleine", "D", False),
    ("degager", "D", None),
]


def charger_positions(fichier: Path) -> dict[str, list[int]]:
    """ValueError si une position manque ou n'a pas 9 angles."""
    positions = json.loads(fichier.read_text(encoding="utf-8"))
    manque = [n for n, _, _ in SEQUENCE if not (isinstance(positions.get(n), list) and len(positions[n]) == 9 and all(isinstance(a, int) for a in positions[n]))]
    if manque:
        raise ValueError("positions des bras à enregistrer : " + ", ".join(manque))
    return positions


def litres_apres(litres: float) -> float:
    """Les 4 cartouches se vident ensemble : en changer une enlève un quart du reste et ajoute 20 NL."""
    return min(NL_CARTOUCHE * NB_CARTOUCHES, litres * (NB_CARTOUCHES - 1) / NB_CARTOUCHES + NL_CARTOUCHE)


@dataclass
class Demande:
    """Ce que l'échange demande à cet instant."""
    pile: bool = False
    angles: tuple[str, list[int]] | None = None      # (bras, 9 angles), une seule fois par étape
    litres: float | None = None                      # une seule fois


class Echange:
    """etat : fermer, bouger, verifier_gaz, fini, echec."""

    def __init__(self, positions: dict[str, list[int]]):
        self.positions = positions
        self.etat, self.duree, self.n, self.message = "fermer", 0.0, 0, ""
        self._envoye = False

    def _suite(self, etat: str) -> None:
        self.etat, self.duree, self._envoye = etat, 0.0, False

    def _echec(self, message: str) -> Demande:
        self.message = message
        self._suite("echec")
        return Demande()

    def avancer(self, dt: float, pile_etat: int, litres: float, arrive: bool, puissance_bras: float) -> Demande:
        """pile_etat : 0 = arrêt (vanne fermée), 3 = pile en marche, 5 = alarme."""
        self.duree += dt
        if self.etat in ("fini", "echec"):
            return Demande(pile=self.etat == "fini")
        if pile_etat == 5:
            return self._echec("alarme de la pile")
        if self.etat == "fermer":                                    # jamais toucher une cartouche vanne ouverte
            if pile_etat == 0:
                self._suite("bouger")
            elif self.duree > 60:
                return self._echec("la vanne ne se ferme pas")
            return Demande()
        if self.etat == "bouger":
            nom, bras, tient = SEQUENCE[self.n]
            if pile_etat != 0:
                return self._echec("vanne ouverte pendant l'échange")
            if not self._envoye:
                self._envoye = True
                return Demande(angles=(bras, self.positions[nom]))
            if self.duree > DELAI_ETAPE:
                return self._echec(f"le bras n'arrive pas : {nom}")
            if arrive and self.duree > 1.0:                          # 1 s : la mesure de puissance se stabilise
                if tient is not None and tient != (puissance_bras >= PRISE_W):
                    return self._echec(("la main est vide : " if tient else "la main n'a pas lâché : ") + nom)
                self.n += 1
                if self.n < len(SEQUENCE):
                    self._suite("bouger")
                else:
                    self._suite("verifier_gaz")
                    return Demande(litres=litres_apres(litres))
            return Demande()
        # La pile doit redémarrer : c'est la preuve que le raccord laisse passer l'hydrogène.
        if pile_etat == 3:
            self._suite("fini")
        elif self.duree > 60:
            return self._echec("la pile ne redémarre pas : raccord mal enfoncé ?")
        return Demande(pile=True)
