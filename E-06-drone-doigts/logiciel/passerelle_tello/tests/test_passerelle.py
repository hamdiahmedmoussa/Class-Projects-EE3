"""La vraie passerelle, avec de vrais échanges réseau : fausse page (WebSocket) et faux Tello (UDP)."""
import asyncio
import csv
import json
import os
import tempfile
import time
import unittest
from pathlib import Path

import faux_tello
from passerelle import Passerelle
from regles import Pilote

WEB, ORDRES, ETAT = 28765, 28889, 28890


def masquer(texte: str) -> bytes:
    cle, c = os.urandom(4), texte.encode()
    n = bytes([0x80 | len(c)]) if len(c) < 126 else bytes([0xFE]) + len(c).to_bytes(2, "big")
    return b"\x81" + n + cle + bytes(o ^ cle[i % 4] for i, o in enumerate(c))


class Page:
    """Comme la page du simulateur : un message toutes les 50 ms."""

    async def ouvrir(self, origine="http://localhost:5173"):
        self.lecteur, self.ecrivain = await asyncio.open_connection("127.0.0.1", WEB)
        self.ecrivain.write(f"GET / HTTP/1.1\r\nHost: localhost\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nOrigin: {origine}\r\n"
                            "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nSec-WebSocket-Version: 13\r\n\r\n".encode())
        self.reponse = (await self.lecteur.readuntil(b"\r\n\r\n")).decode()
        self.numero, self.commande = 0, {}
        return self

    async def tenir(self, duree, **commande):
        fin = time.monotonic() + duree
        while time.monotonic() < fin:
            self.numero += 1
            self.ecrivain.write(masquer(json.dumps(dict(dict(vertical=0, lateral=0, decoller=False, atterrir=False, couper=False), **commande,
                                                        numero=self.numero, heure=time.time() * 1000))))
            await asyncio.sleep(0.05)

    def fermer(self):
        self.ecrivain.close()


class Essais(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.faux = await faux_tello.demarrer(ORDRES, ETAT)
        self.p = Passerelle(Pilote(autorisation_permanente=True), ("127.0.0.1", ORDRES), ETAT, WEB, Path(self.temp.name) / "j")
        await self.p.demarrer()
        await asyncio.sleep(0.4)

    async def asyncTearDown(self):
        await self.p.arreter()
        self.faux.fermer()
        await asyncio.sleep(0.05)
        self.temp.cleanup()

    async def voler(self):
        page = await Page().ouvrir()
        await page.tenir(0.3)
        await page.tenir(3, decoller=True)
        self.assertEqual(self.p.pilote.phase, "vol", self.p.pilote.message)
        return page

    async def test_vol_complet(self):
        page = await self.voler()
        self.assertIn("s3pPLMBiTxaQ9kYGzzhZRbK+xOo=", page.reponse)            # exemple de la norme RFC 6455
        x = self.faux.x
        await page.tenir(0.5, lateral=1)
        self.assertGreater(self.faux.x, x)
        self.assertEqual(self.faux.rc, (30, 0, 0, 0))
        await page.tenir(4, atterrir=True)
        self.assertEqual((self.p.pilote.phase, self.faux.moteurs), ("pose", False))
        page.fermer()
        self.p.fichier.flush()
        with open(self.p.fichier.name, encoding="utf-8") as f:
            lignes = list(csv.DictReader(f, delimiter=";"))
        self.assertTrue(any(l["ordre"] == "takeoff" for l in lignes))
        retards = [int(l["envoye_ms"]) - int(l["geste_navigateur_ms"]) for l in lignes if l["ordre"].startswith("rc 30")]
        print(f"\nRetard ajouté par la passerelle : {sum(retards) / len(retards):.0f} ms en moyenne, {max(retards)} ms au plus")
        self.assertLess(sum(retards) / len(retards), 100)

    async def test_page_fermee(self):
        page = await self.voler()
        await page.tenir(0.3, lateral=1)
        page.fermer()
        debut = time.monotonic()
        while self.faux.rc != (0, 0, 0, 0):
            await asyncio.sleep(0.01)
            self.assertLess(time.monotonic() - debut, 2)
        arret = time.monotonic() - debut
        while "land" not in self.faux.ordres:
            await asyncio.sleep(0.01)
            self.assertLess(time.monotonic() - debut, 3)
        atterrit = time.monotonic() - debut
        print(f"\nPage fermée : arrêt après {arret:.2f} s, atterrissage après {atterrit:.2f} s")
        self.assertLess(arret, 0.5)                                            # exigence de l'essai D2
        self.assertLess(atterrit, 1.5)

    async def test_drone_sourd(self):
        page = await self.voler()
        self.faux.sourd = True                                                 # le premier « land » se perd
        await page.tenir(5, atterrir=True)
        self.assertEqual((self.p.pilote.phase, self.faux.moteurs), ("pose", False))
        self.assertGreaterEqual(self.faux.ordres.count("land"), 2)
        page.fermer()

    async def test_arret_de_la_passerelle(self):
        page = await self.voler()
        await self.p.arreter()
        self.assertFalse(self.faux.moteurs)
        page.fermer()

    async def test_autre_site_refuse(self):
        for origine in ("https://exemple.com", "http://localhost:5173.exemple.com", "null"):
            page = await Page().ouvrir(origine)
            self.assertIn("403", page.reponse)
            page.fermer()

    async def test_une_seule_page(self):
        un, deux = await Page().ouvrir(), await Page().ouvrir()
        await deux.tenir(0.3)
        await un.tenir(0.3, lateral=0.5)
        self.assertEqual(self.p.pilote.commande.lateral, 0.5)
        un.fermer()
        deux.fermer()


if __name__ == "__main__":
    unittest.main()
