"""python -m unittest discover -s tests -t .    (dans logiciel/central)"""
import hashlib
import json
import re
import tempfile
import threading
import unittest
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path

import central

ETAT = {"salle": "Salle 12", "allumee": True, "presence": False, "sansPresence": 4, "consigne": 24, "temperature": 26.5, "alerte": False, "observation": False,
        "prix": 50.0, "taux": 0.8, "puissanceClim": 1200, "mois": [{"a": 2026, "m": 12, "allumee": 360000, "vide": 7200, "evite": 158400}]}


class FauxBoitier(BaseHTTPRequestHandler):
    """Demande un mot de passe Digest, comme le boîtier."""

    def do_GET(self):
        h = lambda t: hashlib.md5(t.encode()).hexdigest()
        a = dict(re.findall(r'(\w+)="?([^",]+)"?', self.headers.get("Authorization", "")))
        if a:
            attendu = h(":".join([h("responsable:Boitier:bon-mot-de-passe"), a["nonce"], a["nc"], a["cnonce"], a["qop"], h(f"GET:{self.path}")]))
        if not a or a["response"] != attendu:
            self.send_response(401)
            self.send_header("WWW-Authenticate", 'Digest realm="Boitier", qop="auth", nonce="abc", opaque="def"')
            self.end_headers()
            return
        self.send_response(200)
        self.end_headers()
        self.wfile.write(json.dumps(ETAT).encode())

    def log_message(self, *_):
        pass


class TestCentral(unittest.TestCase):
    def test_vrai_echange_avec_mot_de_passe(self):
        s = HTTPServer(("127.0.0.1", 0), FauxBoitier)
        threading.Thread(target=s.serve_forever, daemon=True).start()
        salle = {"nom": "S", "adresse": f"http://127.0.0.1:{s.server_port}", "utilisateur": "responsable", "mot_de_passe": "bon-mot-de-passe"}
        self.assertEqual(central.lire_boitier(salle)["salle"], "Salle 12")
        with self.assertRaises(Exception):
            central.lire_boitier({**salle, "mot_de_passe": "mauvais"})
        s.shutdown()
        s.server_close()

    def test_resumes(self):
        r = central.resumer("x", ETAT, 5)
        self.assertEqual((r["etat"], round(r["kwh"], 2), round(r["fdj"])), ("vide", 42.24, 2112))
        self.assertEqual(central.resumer("x", {**ETAT, "presence": True}, 5)["etat"], "occupee")
        self.assertEqual(central.resumer("x", {**ETAT, "allumee": False}, 5)["etat"], "eteinte")
        self.assertEqual(central.resumer("x", {**ETAT, "alerte": True}, 5)["etat"], "alerte")
        self.assertEqual(central.resumer("x", ETAT, 300)["etat"], "muette")
        self.assertEqual(central.resumer("x", None, None)["etat"], "muette")

    def test_une_salle_en_panne_n_arrete_pas_les_autres(self):
        t = [0.0]

        def lire(s):
            if s["nom"] == "B":
                raise OSError
            return {} if s["nom"] == "C" else ETAT                       # C : réponse incomplète
        d = Path(tempfile.mkdtemp())
        c = central.Central([{"nom": n} for n in "ABC"], lire, lambda: t[0], d / "h.csv")
        c.relever()
        self.assertEqual([x["etat"] for x in c.resume()["salles"]], ["vide", "muette", "muette"])
        self.assertAlmostEqual(c.resume()["fdj"], 2112, 0)
        self.assertTrue(c.ecrire_jour("2026-12-27") and not c.ecrire_jour("2026-12-27") and c.ecrire_jour("2026-12-28"))
        lignes = (d / "h.csv").read_text(encoding="utf-8-sig").splitlines()
        self.assertEqual((len(lignes), lignes[1]), (3, "2026-12-27;Salle 12;100,0;2,0;44,0;42,2;2112,0"))


if __name__ == "__main__":
    unittest.main()
