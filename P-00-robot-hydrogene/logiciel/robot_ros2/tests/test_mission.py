"""Le robot entier en simulation : roues, énergie, caméra, bras. Sans ROS :  python -m unittest discover -s tests -t . -v"""
import json
import math
import random
import tempfile
import unittest
from pathlib import Path

from robot_p00 import trames
from robot_p00.accostage import Accostage, Vue, vers_station
from robot_p00.echange import SEQUENCE, Echange, charger_positions, litres_apres
from robot_p00.mission import Mission, Situation
from robot_p00.retour import RESERVE, doit_rentrer, energie_retour

POSITIONS = {n: [90] * 9 for n, _, _ in SEQUENCE}


class Trames(unittest.TestCase):
    def test_aller_retour(self):
        self.assertEqual(trames.ordre_pile(True), b"$P,1*4D\n")
        r = trames.lire(trames.trame("O,1.000,2.000,0.5,0.1,0.0,nan,3.00,0,1").decode())
        self.assertTrue(r.x == 1 and math.isnan(r.avant) and r.limite == 1)
        self.assertEqual(trames.lire(trames.trame("E,3,0,0,1,42.50,80.0,1,155.5,13.1,0.4,28,6,2,2.5,48").decode()).litres, 42.5)
        self.assertEqual(trames.lire(trames.trame("B,G,1,0,90,90,90,90,20,20,20,20,20").decode()).cote, "G")

    def test_abimees(self):
        bonne = trames.trame("O,1.000,2.000,0.5,0.1,0.0,1.0,3.00,0,1").decode()
        for m in ("", "$", "bonjour", bonne.replace("1.000", "1.001"), bonne[:-4], trames.trame("O,1,2").decode(), trames.trame("O,a,2,0,0,0,1,3,0,1").decode(), "$é*00"):
            self.assertIsNone(trames.lire(m), m)


class Retour(unittest.TestCase):
    def test_exemple_du_dossier(self):
        self.assertAlmostEqual(energie_retour(200), 24.8, delta=0.1)
        self.assertTrue(doit_rentrer(24, 200, 200))
        self.assertFalse(doit_rentrer(26, 200, 200))
        self.assertTrue(doit_rentrer(26, None, 200))                   # chemin inconnu : prudence
        self.assertTrue(doit_rentrer(math.nan, 10, 10))


class Robot:
    """Position dans le repère de la station : station en x = 0, le robot arrive par les x négatifs."""

    def __init__(self, graine, d=1.5, y=0.0, theta=0.0):
        self.h = random.Random(graine)
        self.x, self.y, self.t = -d, y, theta
        self.v = self.w = 0.0

    def rouler(self, v, w, dt):
        self.v += (v - self.v) * min(1, dt / 0.15)
        self.w += (w - self.w) * min(1, dt / 0.15)
        self.t += self.w * dt
        self.x += self.v * math.cos(self.t) * dt
        self.y += self.v * math.sin(self.t) * dt

    def voir(self):
        """Caméra : bruit, images manquées, champ de ± 30°, rien à moins de 25 cm."""
        dx, dy = -self.x, -self.y
        devant, gauche = dx * math.cos(self.t) + dy * math.sin(self.t), -dx * math.sin(self.t) + dy * math.cos(self.t)
        if devant < 0.25 or abs(math.atan2(gauche, devant)) > math.radians(30) or self.h.random() < 0.2:
            return None
        g = self.h.gauss
        return Vue(devant + g(0, 0.01 * devant), gauche + g(0, 0.004), self.t + g(0, 0.02))


def accoster(graine, aveugle=False, **depart):
    r, a = Robot(graine, **depart), Accostage()
    for _ in range(4000):
        v, w, _ = a.avancer(0.05, None if aveugle else r.voir(), r.v * 1.02, r.w * 0.98, max(0, -r.x), 3)
        r.rouler(v, w, 0.05)
        if a.etat in ("fini", "echec"):
            break
    return r, a


class EssaiAccostage(unittest.TestCase):
    def test_repere(self):
        r = Robot(1, d=1.2, y=0.2, theta=0.3)
        r.h.random, r.h.gauss = lambda: 1, lambda m, s: m
        for obtenu, vrai in zip(vers_station(r.voir()), (1.2, 0.2, 0.3)):
            self.assertAlmostEqual(obtenu, vrai)

    def test_cent_accostages(self):
        h, reussis, premier = random.Random(5), 0, 0
        for i in range(100):
            r, a = accoster(i, d=h.uniform(1.2, 1.8), y=h.uniform(-0.25, 0.25), theta=h.uniform(-0.25, 0.25))
            bon = a.etat == "fini" and abs(r.y) <= 0.02 and abs(r.t) <= math.radians(3)
            reussis += bon
            premier += bon and a.essai == 1
        print(f"\nAccostages réussis à ± 2 cm et ± 3° : {reussis} sur 100, dont {premier} au premier essai")
        self.assertGreaterEqual(reussis, 95)

    def test_sans_marqueur(self):
        self.assertEqual(accoster(1, aveugle=True)[1].etat, "echec")


class EssaiEchange(unittest.TestCase):
    def jouer(self, panne=None):
        e = Echange(POSITIONS)
        pile, litres, tient, t = 3, 8.0, False, 0
        for t in range(3000):
            nom = SEQUENCE[min(e.n, len(SEQUENCE) - 1)][0]
            if nom.startswith("saisir"):
                tient = panne != "main vide"
            if nom.startswith("lacher"):
                tient = False
            d = e.avancer(0.1, pile, litres, panne != "bras bloqué", 2.0 if tient else 0.2)
            if d.angles:
                self.assertEqual(pile, 0)                              # vanne toujours fermée quand un bras bouge
            litres = d.litres if d.litres is not None else litres
            if panne != "vanne bloquée":
                pile = 3 if d.pile and panne != "raccord" else 0
            if e.etat in ("fini", "echec"):
                break
        return e, litres

    def test_reussi(self):
        e, litres = self.jouer()
        self.assertEqual((e.etat, litres), ("fini", 26.0))
        self.assertEqual(litres_apres(80), 80)

    def test_pannes(self):
        for panne, mot in (("main vide", "vide"), ("bras bloqué", "n'arrive pas"), ("vanne bloquée", "vanne"), ("raccord", "raccord")):
            e, _ = self.jouer(panne)
            self.assertEqual(e.etat, "echec", panne)
            self.assertIn(mot, e.message)

    def test_positions_manquantes(self):
        with self.assertRaisesRegex(ValueError, "saisir_vide"):
            charger_positions(Path(__file__).parent.parent / "config" / "positions.json")
        with tempfile.TemporaryDirectory() as d:
            f = Path(d) / "p.json"
            f.write_text(json.dumps(POSITIONS))
            self.assertEqual(charger_positions(f), POSITIONS)


class Monde:
    """Une journée entière : le robot fait sa ronde jusqu'à devoir rentrer, accoste, change ses cartouches, repart."""

    def __init__(self, litres=20.0):
        self.m = Mission((-1.5, 0.0, 0.0), lambda: Echange(POSITIONS))
        self.r = Robot(3)
        self.litres, self.pile = litres, 3
        self.but, self.nav = None, "libre"
        self.arrivees, self.etats, self.tient = [], ["attente"], False
        self.pannes = {}

    def reste(self):
        return self.litres * 1.25 + 12.8                              # batterie tampon à 10 % seulement

    def pas(self, dt=0.1):
        m, r = self.m, self.r
        if m.etat == "plein" and m.echange and m.echange.etat == "bouger":
            nom = SEQUENCE[m.echange.n][0]
            self.tient = True if nom.startswith("saisir") else False if nom.startswith("lacher") else self.tient
        s = Situation(dt, r.x, r.y, litres=self.litres, reste_wh=self.reste(), pile_etat=self.pile, navigation=self.nav, v=r.v, w=r.w, avant=max(0, -r.x),
                      vue=r.voir() if m.etat == "accostage" else None, bras_arrive=True, bras_w=2 if self.tient else 0.2)
        for nom, valeur in self.pannes.items():
            setattr(s, nom, valeur)
        a = m.avancer(s)
        if a.aller:
            self.but, self.nav = a.aller, "en_route"
        if a.arreter:
            self.but, self.nav = None, "libre"
        self.pile = 3 if a.pile else 0
        if a.bras.litres is not None:
            self.litres = a.bras.litres
        if self.but:
            dx, dy = self.but[0] - r.x, self.but[1] - r.y
            d = math.hypot(dx, dy)
            if d < 0.1:
                r.t, self.nav, r.v, r.w = self.but[2] + r.h.uniform(-0.1, 0.1), "arrive", 0, 0
            else:                                                     # navigation simplifiée : toujours en ligne droite
                r.t, r.v = math.atan2(dy, dx), 0.4
                r.x, r.y = r.x + 0.4 * dt * dx / d, r.y + 0.4 * dt * dy / d
        else:
            r.rouler(*(a.vitesse[:2] if a.vitesse else (0, 0)), dt)
        self.litres = max(0, self.litres - 20 / 3600 * dt)            # 20 NL par heure
        if m.etat != self.etats[-1]:
            self.etats.append(m.etat)
            if m.etat == "accostage":
                self.arrivees.append(self.reste())
        return a


class EssaiMission(unittest.TestCase):
    def test_trois_cycles(self):
        w = Monde()
        ronde = [(-30.0, 10.0, 0.0), (-30.0, -10.0, 0.0)] * 400
        self.assertTrue(w.m.commencer(ronde))
        for _ in range(600000):
            w.pas()
            if w.etats.count("plein") == 3 and w.m.etat == "mission" or w.m.etat == "urgence":
                break
        self.assertNotIn("urgence", w.etats, w.m.message)
        self.assertEqual(w.etats[1:5], ["mission", "retour", "accostage", "plein"])
        self.assertEqual(w.etats.count("plein"), 3)
        print(f"\nTrois cycles : il reste {min(w.arrivees):.1f} Wh au plus bas en arrivant à la station (réserve : {RESERVE:.0f} Wh)")
        self.assertGreaterEqual(min(w.arrivees), RESERVE)

    def test_urgences(self):
        for panne in ({"age_roues": 1.5}, {"age_energie": 3}, {"pile_etat": 5}, {"cause_roues": 2}, {"cause_roues": 4}):
            w = Monde(80)
            w.m.commencer([(-20.0, 0.0, 0.0)])
            for _ in range(50):
                w.pas()
            w.pannes = panne
            a = w.pas()
            self.assertTrue(w.m.etat == "urgence" and a.arreter and not a.pile and a.figer_bras, panne)
            w.pannes = {}
            for _ in range(50):
                self.assertTrue(w.pas().arreter)                      # rien ne repart seul
            w.m.reprendre()
            self.assertEqual(w.m.etat, "attente")

    def test_navigation_bloquee(self):
        w = Monde(80)
        w.m.commencer([(-20.0, 0.0, 0.0)])
        w.pannes = {"navigation": "echec"}
        for _ in range(100):
            w.pas()
        self.assertEqual(w.m.etat, "urgence")
        self.assertIn("aide", w.m.message)

    def test_sans_positions(self):
        w = Monde(80)
        w.m.nouvel_echange = lambda: Echange(charger_positions(Path(__file__).parent.parent / "config" / "positions.json"))
        w.m.rentrer()
        for _ in range(3000):
            w.pas()
        self.assertEqual(w.m.etat, "attente")
        self.assertIn("positions des bras", w.m.message)


if __name__ == "__main__":
    unittest.main()
