"""Tests des outils PC :  python tests/test_logiciel.py"""
import os
import random
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "logiciel"))
import enregistrer
import entrainer as e


def faux(repetitions=6, bruit=1.0, graine=1):
    """Gestes inventés, bien séparés quand le bruit est faible."""
    h = random.Random(graine)
    centres = {g: [h.uniform(0, 10) for _ in range(12)] for g in e.GESTES}
    return [(g, ("f", str(r)), [c + h.gauss(0, bruit) for c in centres[g]]) for r in range(repetitions) for g in e.GESTES for _ in range(10)]


class Tests(unittest.TestCase):
    def test_resoudre(self):
        a = [[0, 2, 1], [1, 1, 0], [3, 0, 1]]                 # premier pivot nul exprès
        x = e.resoudre(a, [7, 3, 6])
        for ligne, b in zip(a, [7, 3, 6]):
            self.assertAlmostEqual(sum(p * q for p, q in zip(ligne, x)), b)

    def test_reconnaissance(self):
        self.assertGreater(e.taux(e.valider(faux())), 0.97)

    def test_hasard_pur_donne_un_taux_faible(self):
        """Des étiquettes au hasard doivent donner environ 20 % : sinon la validation triche."""
        h = random.Random(3)
        exemples = [(h.choice(e.GESTES), ("f", str(i % 8)), [h.gauss(0, 1) for _ in range(12)]) for i in range(400)]
        self.assertLess(e.taux(e.valider(exemples)), 0.32)

    def test_export_identique_au_calcul(self):
        modele = e.entrainer(faux())
        texte = e.exporter(modele, 3)
        self.assertIn("true, 3,", texte)
        self.assertEqual(texte.count("{"), texte.count("}"))
        self.assertIn("{true, true, true, true, true}", texte)
        sans_pince = e.exporter(e.entrainer([x for x in faux() if x[0] != "pince"]), 3)
        self.assertIn("{true, true, true, false, true}", sans_pince)

    def test_lecture(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, "V01_x.csv")
            entete = "geste;repetition;qualite;" + ";".join(f"v{j}" for j in range(1, 13))
            v = ";".join(str(j) for j in range(1, 13))
            with open(p, "w", encoding="utf-8") as f:
                f.write(f"{entete}\nfermer;1;0;{v}\nfermer;1;2;{v}\npince;1;0;{v}\nouvrir;1;16;{v}\n")
            exemples, ecartes = e.lire([p], ["ouvrir", "fermer"], 2)
        self.assertEqual((len(exemples), ecartes, len(exemples[0][2])), (2, 1, 8))

    def test_ligne_radio(self):
        self.assertIsNone(enregistrer.decoder("GESTE;1;2"))
        self.assertIsNone(enregistrer.decoder("APP;1;0;" + ";".join(["x"] * 15)))
        q, v = enregistrer.decoder("APP;12;3;" + ";".join(str(i) for i in range(15)) + "\r\n")
        self.assertEqual((q, len(v), v[11]), (3, 12, 11.0))

    def test_programme(self):
        p = enregistrer.programme(["repos", "fermer"], 5, random.Random(1))
        self.assertEqual(len(p), 10)
        for r in range(1, 6):
            self.assertEqual({g for rr, g in p if rr == r}, {"repos", "fermer"})


if __name__ == "__main__":
    unittest.main()
