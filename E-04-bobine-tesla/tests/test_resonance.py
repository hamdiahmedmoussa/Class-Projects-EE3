"""Tests de l'outil de résonance :  python tests/test_resonance.py"""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "logiciel"))
import resonance as r


class Tests(unittest.TestCase):
    def test_circuit_de_calculs_md(self):
        """L = 19 mH, C = 14 pF, R = 200 ohms : f0 proche de 310 kHz (± 5 %) et Q proche de 190."""
        f0, bas, haut, q = r.analyser([(f, r.courant(f, 0.019, 14e-12, 200)) for f in range(300000, 318000, 100)])
        self.assertAlmostEqual(f0, 308600, delta=100)
        self.assertAlmostEqual(q, 184, delta=3)
        self.assertTrue(bas < f0 < haut)

    def test_lecture(self):
        self.assertEqual(r.lire(["kHz;V", "310,5;2,1", "309.5;1.5", "", "bruit"]), [(309500.0, 1.5), (310500.0, 2.1)])

    def test_mesures_insuffisantes(self):
        with self.assertRaises(ValueError):
            r.analyser([(1, 1), (2, 2)])
        with self.assertRaises(ValueError):
            r.analyser([(k, k) for k in range(10)])                     # pas de pic
        with self.assertRaises(ValueError):
            r.analyser([(k, 10 - abs(k - 5) * 0.1) for k in range(10)])  # balayage trop étroit

    def test_avertissement(self):
        points = [(f, r.courant(f, 0.019, 14e-12, 200)) for f in range(300000, 318000, 700)]
        self.assertIn("Attention", r.rapport(points, 0.019))


if __name__ == "__main__":
    unittest.main()
