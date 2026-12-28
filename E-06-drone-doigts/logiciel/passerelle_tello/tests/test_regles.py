"""Les règles seules, sans réseau, avec une horloge simulée."""
import json
import unittest

from regles import Commande, EtatDrone, Pilote, lire_commande, lire_etat

NEUTRE = dict(vertical=0, lateral=0, decoller=False, atterrir=False, couper=False)


class Banc:
    """Un pilote, un drone idéal et une horloge."""

    def __init__(self, permanente=True, **options):
        self.p = Pilote(autorisation_permanente=permanente, **options)
        self.t, self.n, self.h, self.bat, self.temp = 100.0, 0, 0.0, 80, 60
        self.vivant, self.obeit = True, True
        self.envoyes, self.cible = [], 0

    def passer(self, duree, page=True, **commande):
        """Avance de 50 ms en 50 ms ; rend les ordres envoyés."""
        ici = []
        for _ in range(round(duree / 0.05)):
            self.t += 0.05
            if self.vivant:
                self.p.etat = EtatDrone(self.bat, int(self.h), self.temp, self.t)
            if page:
                self.n += 1
                self.p.recevoir(lire_commande(json.dumps({**NEUTRE, **commande, "numero": self.n, "heure": self.t * 1000}), self.t, self.n - 1), self.t)
            for o in self.p.avancer(self.t):
                ici.append(o)
                if o == "takeoff":
                    self.cible = 80
                    self.p.reponse("takeoff", True, self.t)
                if o == "land" and self.obeit:
                    self.cible = 0
            self.h += max(-5, min(5, self.cible - self.h))
        self.envoyes += ici
        return ici

    def voler(self):
        self.passer(0.2)
        self.passer(2, decoller=True)
        assert self.p.phase == "vol", self.p.message
        return self


class Messages(unittest.TestCase):
    def lire(self, **m):
        return lire_commande(json.dumps({**NEUTRE, "numero": 5, "heure": 100000, **m}), 100.05, 4)

    def test_correct(self):
        self.assertEqual(self.lire(lateral=-0.5).lateral, -0.5)

    def test_anormaux(self):
        for m in ({"lateral": 1.2}, {"lateral": "1"}, {"lateral": None}, {"vertical": True}, {"decoller": 1}, {"numero": 4}, {"numero": 5.5},
                  {"heure": 99700}, {"heure": 101000}, {"atterrir": None}):
            with self.subTest(m), self.assertRaises(ValueError):
                self.lire(**m)
        for texte in ("", "[]", "{", '{"vertical": NaN}', "x" * 600):
            with self.subTest(texte), self.assertRaises(ValueError):
                lire_commande(texte, 100)

    def test_etat(self):
        self.assertEqual(lire_etat("pitch:0;templ:60;temph:62;h:80;bat:77;\r\n", 1), EtatDrone(77, 80, 62, 1))
        self.assertIsNone(lire_etat("bat:x;h:1;temph:2", 1))
        self.assertIsNone(lire_etat("ok", 1))


class Decollage(unittest.TestCase):
    def test_autorisation(self):
        b = Banc(permanente=False)
        b.passer(0.2)
        self.assertEqual(b.passer(1, decoller=True), [])
        self.assertIn("appuyer sur A", b.p.message)
        b.p.autoriser(b.t)
        self.assertEqual(b.passer(1, decoller=True), [])                       # main restée ouverte : ne part pas tout seul
        b.passer(0.2)
        self.assertEqual(b.passer(2, decoller=True)[0], "takeoff")
        b.passer(4, atterrir=True)
        self.assertEqual(b.p.phase, "pose")
        b.passer(0.2)
        self.assertEqual(b.passer(1, decoller=True), [])                       # un vol = une autorisation

    def test_autorisation_expire(self):
        b = Banc(permanente=False)
        b.p.autoriser(b.t)
        b.passer(31)
        self.assertFalse(b.p.autorise)

    def test_refus(self):
        for nom, valeur in (("bat", 29), ("temp", 90), ("vivant", False)):
            b = Banc()
            setattr(b, nom, valeur)
            b.passer(0.2)
            self.assertEqual(b.passer(1, decoller=True), [], nom)
            self.assertIn("refusé", b.p.message)

    def test_un_seul_ordre(self):
        self.assertEqual(Banc().voler().envoyes.count("takeoff"), 1)

    def test_drone_qui_refuse(self):
        b = Banc()
        b.passer(0.2)
        b.passer(0.05, decoller=True)
        b.cible = 0
        b.p._decollage_ok = False
        b.p.reponse("takeoff", False, b.t)
        b.passer(3)
        self.assertEqual(b.p.phase, "pose")


class Vol(unittest.TestCase):
    def test_vitesse_limitee(self):
        b = Banc().voler()
        self.assertEqual(b.passer(0.05, lateral=1), ["rc 30 0 0 0"])
        self.assertEqual(b.passer(0.05, lateral=-0.5, vertical=1), ["rc -15 0 30 0"])
        self.assertEqual(Pilote(vitesse=100).vitesse, 60)

    def test_plafond_et_plancher(self):
        b = Banc().voler()
        b.h = b.cible = 185
        self.assertEqual(b.passer(0.1, vertical=1)[-1], "rc 0 0 0 0")
        self.assertEqual(b.passer(0.1, vertical=-1)[-1], "rc 0 0 -30 0")
        b.h = b.cible = 38
        self.assertEqual(b.passer(0.1, vertical=-1)[-1], "rc 0 0 0 0")

    def test_silence(self):
        b = Banc().voler()
        b.passer(0.2, lateral=1)
        ordres = b.passer(0.9, page=False)
        self.assertEqual(ordres[:5], ["rc 30 0 0 0"] * 5)
        self.assertEqual(set(ordres[7:]), {"rc 0 0 0 0"})
        self.assertIn("land", b.passer(0.3, page=False))
        b.passer(4, page=False)
        self.assertEqual(b.p.phase, "pose")

    def test_atterrissages(self):
        for nom, valeur in (("bat", 19), ("temp", 85)):
            b = Banc().voler()
            setattr(b, nom, valeur)
            self.assertIn("land", b.passer(0.2), nom)
        b = Banc().voler()
        self.assertIn("land", b.passer(0.1, atterrir=True))
        b = Banc().voler()
        b.vivant = False
        self.assertIn("land", b.passer(3.5))

    def test_atterrissage_ne_s_annule_pas(self):
        b = Banc().voler()
        b.passer(0.1, atterrir=True)
        self.assertEqual([o for o in b.passer(0.5, decoller=True, vertical=1) if o not in ("land", "rc 0 0 0 0")], [])

    def test_land_repete(self):
        b = Banc().voler()
        b.obeit = False
        self.assertEqual(b.passer(5, atterrir=True).count("land"), 5)
        b.obeit = True
        b.passer(4)
        self.assertEqual(b.p.phase, "pose")

    def test_echap(self):
        b = Banc().voler()
        b.p.echap()
        self.assertIn("land", b.passer(0.1, lateral=1))
        b.p.echap()
        self.assertEqual(b.passer(0.05), ["emergency"])
        b.passer(0.2)
        b2 = Banc().voler()
        self.assertEqual(b2.passer(0.05, couper=True), ["emergency"])
        b3 = Banc().voler()
        for couper in (True, False):                                           # deux messages entre deux décisions
            b3.p.recevoir(Commande(10**6 + couper, b3.t, couper=couper), b3.t)
        self.assertEqual(b3.p.avancer(b3.t), ["emergency"])

    def test_pose_seul(self):
        b = Banc().voler()
        b.cible = 0
        b.passer(6)
        self.assertEqual(b.p.phase, "pose")


if __name__ == "__main__":
    unittest.main()
