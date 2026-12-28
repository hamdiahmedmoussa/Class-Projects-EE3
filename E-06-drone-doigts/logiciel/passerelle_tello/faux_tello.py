"""UN FAUX TELLO : répond comme le vrai (guide « Tello SDK »), pour tout essayer sans drone et sans danger."""
from __future__ import annotations

import asyncio


class FauxTello(asyncio.DatagramProtocol):
    def __init__(self, port_etat: int, batterie: float = 90, sourd: bool = False):
        self.port_etat, self.batterie, self.sourd = port_etat, batterie, sourd      # sourd : n'obéit pas à « land » la première fois
        self.hauteur, self.moteurs, self.cible = 0.0, False, 0.0
        self.x = 0.0
        self.rc = (0, 0, 0, 0)
        self.ordres: list[str] = []
        self.client = None
        self.muet = False

    def connection_made(self, transport):
        self.transport = transport
        self.tache = asyncio.get_running_loop().create_task(self.vivre())

    def fermer(self):
        self.tache.cancel()
        self.transport.close()

    def datagram_received(self, donnees, adresse):
        ordre = donnees.decode()
        self.client = adresse
        if not ordre.startswith("rc "):
            self.ordres.append(ordre)
        repondre = lambda texte, delai=0.0: asyncio.get_running_loop().call_later(delai, self.envoyer, texte, adresse)
        if ordre == "command":
            repondre("ok")
        elif ordre == "takeoff":
            if self.batterie < 10:
                return repondre("error")
            self.moteurs, self.cible = True, 80.0
            repondre("ok", 1.0)
        elif ordre == "land":
            if self.sourd:
                self.sourd = False
                return
            self.cible = 0.0
            repondre("ok", 1.0)
        elif ordre == "emergency":
            self.moteurs, self.cible, self.hauteur = False, 0.0, 0.0
        elif ordre.startswith("rc "):
            self.rc = tuple(int(v) for v in ordre.split()[1:])
            if self.moteurs and self.hauteur > 30 and self.cible > 0:
                self.cible = max(20.0, self.cible + self.rc[2] * 0.08)
                self.x += self.rc[0] * 0.08

    def envoyer(self, texte, adresse):
        if not self.transport.is_closing():
            self.transport.sendto(texte.encode(), adresse)

    async def vivre(self):
        while True:
            await asyncio.sleep(0.1)
            pas = max(-12.0, min(12.0, self.cible - self.hauteur))
            self.hauteur += pas if self.moteurs else 0
            if self.cible == 0 and self.hauteur < 1:
                self.hauteur, self.moteurs = 0.0, False
            if self.moteurs:
                self.batterie -= 0.012
            if self.client and not self.muet:
                self.envoyer(f"pitch:0;roll:0;yaw:0;vgx:0;vgy:0;vgz:0;templ:60;temph:62;tof:10;h:{int(self.hauteur)};bat:{int(self.batterie)};baro:0.0;time:0;agx:0;agy:0;agz:0;\r\n",
                             (self.client[0], self.port_etat))


async def demarrer(port: int, port_etat: int, **options) -> FauxTello:
    _, faux = await asyncio.get_running_loop().create_datagram_endpoint(lambda: FauxTello(port_etat, **options), local_addr=("127.0.0.1", port))
    return faux
