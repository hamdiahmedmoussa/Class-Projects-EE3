"""
LE CONTRÔLEUR DE RÉTABLISSEMENT : il interroge les trois automates, et répare quand un disjoncteur se verrouille.

Règles : une manœuvre à la fois, chacune vérifiée ; au moindre doute, il s'arrête et prévient (aucune boucle).
Il ne crée jamais de défaut, et ne change jamais un réglage de protection.
"""
from __future__ import annotations

import time
from dataclasses import dataclass, field

from flisr import Manoeuvre, localiser, plan_retablir, plan_retour, quartiers_attendus
from reseau import AUTOMATES, NORMAL, ORGANES, SOUS_TENSION_MV
from modbus import ErreurModbus

SOURCE = {"K1": "A", "K5": "B"}


@dataclass
class Etat:
    fermes: dict[str, bool] = field(default_factory=dict)
    vus: set[str] = field(default_factory=set)
    verrouilles: set[str] = field(default_factory=set)
    declenchements: dict[str, int] = field(default_factory=dict)
    tensions: dict[str, int] = field(default_factory=dict)
    courants: dict[str, int] = field(default_factory=dict)

    def alimentes(self) -> list[str]:
        return [q for q, v in sorted(self.tensions.items()) if v > SOUS_TENSION_MV]


class Echec(Exception):
    pass


class Controleur:
    def __init__(self, connecter, noter=print, dormir=time.sleep, horloge=time.monotonic) -> None:
        """connecter(nom) → client Modbus de cet automate (rouvert après une panne)."""
        self.connecter, self.noter, self.dormir, self.horloge = connecter, noter, dormir, horloge
        self.clients: dict = {}
        self.avant = dict(NORMAL)                           # dernier état sain : nécessaire pour localiser
        self.traites: set[str] = set()                      # disjoncteurs verrouillés déjà pris en charge
        self.isoles: set[str] = set()
        self.alerte = ""
        self.dernier: dict | None = None                    # résultat du dernier rétablissement
        self.depuis: float | None = None                    # première seconde où un quartier manque
        self.vus_depuis: float | None = None

    # ---------- Parler aux automates ----------
    def _client(self, nom: str):
        if nom not in self.clients:
            self.clients[nom] = self.connecter(nom)
        return self.clients[nom]

    def _demander(self, nom: str, action):
        try:
            return action(self._client(nom))
        except OSError as e:
            self.clients.pop(nom, None)
            raise Echec(f"l'automate {nom} ne répond pas") from e

    def lire(self) -> Etat:
        e = Etat()
        for nom, organes in AUTOMATES.items():
            bobines = self._demander(nom, lambda c: c.lire_bobines(0, 2))
            m = self._demander(nom, lambda c: c.lire_mesures(0, 6))
            for i, k in enumerate(organes):
                e.fermes[k] = bool(bobines[i])
                e.courants[k] = m[i] - 0x10000 if m[i] & 0x8000 else m[i]
                if m[4] >> i & 1:
                    e.vus.add(k)
            if m[4] >> 4 & 1:
                e.verrouilles.add(organes[0])
            e.declenchements[nom] = m[5]
            for q, v in zip({"A": ("Q1", "Q2"), "B": ("Q4", "Q3"), "C": ("Q2", "Q3")}[nom], m[2:4]):
                e.tensions[q] = v
        return e

    def manoeuvrer(self, m: Manoeuvre) -> None:
        nom = next(n for n, ks in AUTOMATES.items() if m.organe in ks)
        i = AUTOMATES[nom].index(m.organe)
        avant = self.lire().declenchements
        try:
            self._demander(nom, lambda c: c.ecrire_bobine(i, int(m.fermer)))
        except ErreurModbus as e:
            raise Echec(f"{m} : refusé par l'automate ou le pare-feu") from e
        if m.fermer:
            self.dormir(0.2)                                # laisser à la protection le temps de réagir
        apres = self.lire()
        if apres.declenchements != avant:
            raise Echec(f"{m} : une protection a déclenché, on ne recommence pas")
        if apres.fermes[m.organe] != m.fermer:
            raise Echec(f"{m} : l'organe n'a pas bougé")
        self.noter(f"✔ {m}")

    def acquitter(self) -> None:
        for nom in AUTOMATES:
            try:
                self._demander(nom, lambda c: c.ecrire_bobine(2, 1))
            except ErreurModbus as e:
                raise Echec(f"indicateurs de l'automate {nom} non effacés : refusé") from e

    # ---------- Un tour : 5 fois par seconde ----------
    def tour(self) -> Etat | None:
        try:
            e = self.lire()
        except Echec as x:
            self._alerter(str(x))
            return None
        attendus = quartiers_attendus(self.isoles)
        if set(attendus) <= set(e.alimentes()):
            self.depuis = None
        elif self.depuis is None:
            self.depuis = self.horloge()
        self.traites &= e.verrouilles                       # réarmé : on pourra traiter le prochain défaut
        nouveaux = e.verrouilles - self.traites
        try:
            if nouveaux:
                self.traites |= nouveaux
                self._retablir(e, sorted(nouveaux))
                return self.lire()
            if not e.verrouilles and all(e.fermes[k] == self.avant[k] for k in ORGANES) and self.depuis is None:
                self._oublier_fugitif(e)
            if self.depuis is None and not e.vus:
                self.avant = dict(e.fermes)
                if not self.isoles:
                    self.alerte = ""
        except Echec as x:
            self._alerter(str(x))
        return e

    def _oublier_fugitif(self, e: Etat) -> None:
        if not e.vus:
            self.vus_depuis = None
        elif self.vus_depuis is None:
            self.vus_depuis = self.horloge()
        elif self.horloge() - self.vus_depuis > 3:
            self.noter("Défaut fugitif : le réenclenchement a suffi, indicateurs effacés")
            self.acquitter()
            self.vus_depuis = None

    def _retablir(self, e: Etat, disjoncteurs: list[str]) -> None:
        debut = self.depuis if self.depuis is not None else self.horloge()
        for k in disjoncteurs:
            quartier = localiser(SOURCE[k], e.vus, self.avant)
            if quartier is None:
                raise Echec(f"{k} verrouillé, mais les indicateurs se contredisent ({', '.join(sorted(e.vus)) or 'aucun'}) : attendre un technicien")
            self.isoles.add(quartier)
            self.noter(f"⚠ {k} verrouillé : défaut localisé en {quartier}")
        plan = plan_retablir(e.fermes, self.isoles)
        for m in plan:
            self.manoeuvrer(m)
        fin = self.lire()
        manquants = [q for q in quartiers_attendus(self.isoles) if q not in fin.alimentes()]
        self.avant = dict(fin.fermes)
        self.dernier = {"quartiers": sorted(self.isoles), "manoeuvres": [str(m) for m in plan], "duree": self.horloge() - debut, "manquants": manquants}
        self.depuis = None
        if manquants:
            raise Echec(f"rétablissement incomplet : {', '.join(manquants)} sans courant")
        self.acquitter()
        self.alerte = f"Défaut isolé en {', '.join(sorted(self.isoles))} : technicien à envoyer"
        self.noter(f"✔ Quartiers sains réalimentés en {self.dernier['duree']:.2f} s")

    def retour_normal(self) -> bool:
        """À demander par une PERSONNE, une fois le défaut réparé."""
        try:
            e = self.lire()
            for m in plan_retour(e.fermes):
                self.manoeuvrer(m)
            self.acquitter()
        except Echec as x:
            self._alerter(str(x))
            return False
        self.isoles, self.traites, self.avant, self.alerte = set(), set(), dict(NORMAL), ""
        self.noter("✔ Réseau revenu à la normale")
        return True

    def _alerter(self, texte: str) -> None:
        if texte != self.alerte:
            self.noter(f"⚠ ALERTE : {texte}")
        self.alerte = texte
