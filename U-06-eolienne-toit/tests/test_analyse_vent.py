"""Tests de l'analyse du vent :  python tests/test_analyse_vent.py"""
import math
import os
import random
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "logiciel"))
import analyse_vent as a


def minute(vent, **autres):
    l = {"date": "2026-12-25", "vent": str(vent).replace(".", ","), "secondes": "60", "nuit": "0", "rafale": "5",
         "turbulence": "", "direction": "90", "etat": "MARCHE", "eolien_W": "", "lambda": ""}
    l.update(autres)
    return l


class Tests(unittest.TestCase):
    def test_nombre(self):
        self.assertEqual(a.nombre("3,5"), 3.5)
        self.assertEqual(a.nombre("3.5"), 3.5)
        self.assertIsNone(a.nombre(""))

    def test_minutes_valides(self):
        self.assertEqual(len(a.minutes_valides([minute(5), minute(5, secondes="20"), minute("")])), 1)

    def test_weibull_retrouve_k_et_c(self):
        hasard = random.Random(1)
        for k, c in ((1.5, 5), (2, 5.64), (2.5, 7)):
            kk, cc = a.weibull([hasard.weibullvariate(c, k) for _ in range(50000)])
            self.assertAlmostEqual(kk, k, delta=0.06)
            self.assertAlmostEqual(cc, c, delta=0.06)
        self.assertEqual(a.weibull([4, 4, 4]), (None, None))

    def test_energie_comme_dans_calculs_md(self):
        """Vent moyen de 5 m/s, k = 2 : calculs.md donne environ 268 Wh par jour."""
        hasard = random.Random(2)
        vents = [hasard.weibullvariate(5 / math.gamma(1.5), 2) for _ in range(100000)]
        self.assertAlmostEqual(24 * sum(map(a.puissance_estimee, vents)) / len(vents), 268, delta=8)

    def test_rose(self):
        r = a.rose([minute(5, direction="359"), minute(5, direction="1"), minute(5, direction="180"), minute(0.5), minute(5, direction="")])
        self.assertAlmostEqual(r[0], 200 / 3)
        self.assertAlmostEqual(r[8], 100 / 3)

    def test_courbe_exclut_le_frein(self):
        c = a.courbe_puissance([minute(6.1, eolien_W="10", **{"lambda": "0,8"}), minute(6.4, eolien_W="14"),
                                minute(6.2, eolien_W="0", etat="FREIN_VENT_FORT")])
        self.assertEqual(c, {6.25: (2, 12.0, 0.8)})

    def test_p80(self):
        e = a.nuits([{"eolien_nuit_Wh": str(x), "heures_nuit": "12"} for x in range(100, 0, -10)] + [{"eolien_nuit_Wh": "999", "heures_nuit": "4"}])
        self.assertEqual(len(e), 10)
        self.assertEqual(a.p80(e), 30)          # 8 nuits sur 10 donnent au moins 30 Wh

    def test_rapport(self):
        texte = a.rapport([minute(6), minute(4, nuit="1")], [])
        self.assertIn("5,00 m/s", texte)
        self.assertIn("moins de 3 mois", texte)
        self.assertIn("Aucune minute", a.rapport([], []))


if __name__ == "__main__":
    unittest.main()
