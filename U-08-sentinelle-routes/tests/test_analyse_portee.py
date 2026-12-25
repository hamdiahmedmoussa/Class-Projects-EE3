"""Tests du tableau de portée :  python tests/test_analyse_portee.py"""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "logiciel"))
import analyse_portee as a


class Tests(unittest.TestCase):
    def test_lecture(self):
        g = a.lire(["ÉCOUTE : d 1500", "PING;distance_m;sf;serie;total;numero;rssi;snr", "14:02 -> PING;1000;10;5;50;1;-101;4.5\n",
                    "PING;1000;10;5;50;1;-101;4.5", "PING;1000;10;5;50;3;-103;3.5", "PING;coupé"])
        self.assertEqual(list(g), [(1000, 10)])
        recus, envoyes, rssi, snr = a.resumer(g[(1000, 10)])
        self.assertEqual((recus, envoyes), (2, 50))          # le doublon ne compte qu'une fois
        self.assertLess(rssi, -101)

    def test_deux_series_a_la_meme_distance(self):
        g = a.lire([f"PING;500;7;{s};10;{n};-80;9" for s in (1, 2) for n in range(1, 11)])
        self.assertEqual(a.resumer(g[(500, 7)])[:2], (20, 20))

    def test_intervalle(self):
        bas, haut = a.intervalle(200, 200)
        self.assertAlmostEqual(bas, 0.981, delta=0.002)
        self.assertAlmostEqual(haut, 1.0, delta=1e-6)

    def test_portee(self):
        lignes = [f"PING;2000;10;1;20;{n};-100;5" for n in range(1, 21)] + [f"PING;4000;10;2;20;{n};-120;-5" for n in range(1, 11)]
        texte = a.tableau(a.lire(lignes))
        self.assertIn("95 % de messages reçus : 2000 m", texte)
        self.assertIn("50.0 %", texte)
        self.assertIn("Aucune ligne", a.tableau({}))


if __name__ == "__main__":
    unittest.main()
