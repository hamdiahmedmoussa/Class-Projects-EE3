"""Tests du tracé p-V :  python tests/test_trace_pv.py"""
import math
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "logiciel"))
import trace_pv as t


def boucle(a, b, n=720):
    lignes = ["angle_deg;pression_kPa;volume_cm3"]
    for i in range(n):
        r = math.radians(i * 360 / n)
        lignes.append(f"{i * 360 / n};{101 + a * math.sin(r) + b * math.cos(r)};{18.85 * (1 - math.cos(r))}")
    return lignes


class Tests(unittest.TestCase):
    def test_travail_connu(self):
        self.assertAlmostEqual(t.travail(t.moyenner(t.lire(boucle(17, 18)))), math.pi * 17 * 18.85 / 1000, delta=0.005)
        self.assertAlmostEqual(t.travail(t.moyenner(t.lire(boucle(0, 18)))), 0, delta=0.001)

    def test_virgules_et_tour_incomplet(self):
        self.assertEqual(t.lire(["10,5;101,2;3,1"]), [(10.5, 101.2, 3.1)])
        with self.assertRaises(ValueError):
            t.moyenner(t.lire(boucle(17, 18)[:300]))

    def test_svg(self):
        s = t.svg(t.moyenner(t.lire(boucle(17, 18))), "essai")
        self.assertTrue(s.startswith("<svg") and s.endswith("</svg>"))


if __name__ == "__main__":
    unittest.main()
