"""Les règles du pare-feu de la ville, puis les vrais serveurs : automates, pare-feu et contrôleur."""
import contextlib
import io
import unittest
from collections import deque

import ville
from modbus import Requete
from regles_ville import CONTROLEUR, SUPERVISION, GardienVille


def ecrire(a, v, f=5):
    return Requete(1, 1, f, a, 1, [v])


class TestRegles(unittest.TestCase):
    def test_sources(self):
        g = GardienVille(2)
        self.assertTrue(g.examiner(Requete(1, 1, 4, 0, 6), "10.0.0.9", 0).autorise)          # lire : tout le monde
        self.assertFalse(g.examiner(ecrire(0, 0), "10.0.0.9", 0).autorise)
        self.assertFalse(g.examiner(Requete(1, 1, 15, 0, 2, [0, 0]), CONTROLEUR, 0).autorise)
        self.assertFalse(g.examiner(ecrire(0, 1200, 6), CONTROLEUR, 0).autorise)             # le contrôleur ne règle rien
        self.assertTrue(g.examiner(ecrire(0, 1200, 6), SUPERVISION, 0).autorise)
        self.assertFalse(g.examiner(ecrire(0, 1501, 6), SUPERVISION, 0).autorise)
        self.assertFalse(GardienVille(1).examiner(ecrire(1, 1), CONTROLEUR, 0).autorise)     # l'automate C n'a qu'un organe

    def test_ouvertures_de_toute_la_ville(self):
        commun = deque()
        a, b = GardienVille(2, ouvertures=commun), GardienVille(2, ouvertures=commun)
        self.assertTrue(a.examiner(ecrire(0, 0), SUPERVISION, 0).autorise)                   # K1…
        self.assertFalse(b.examiner(ecrire(0, 0), SUPERVISION, 5).autorise)                  # … puis K5 : la ville serait dans le noir
        self.assertTrue(b.examiner(ecrire(0, 0), SUPERVISION, 61).autorise)

    def test_limites(self):
        g = GardienVille(2)
        self.assertTrue(all(g.examiner(ecrire(1, i % 2), CONTROLEUR, i * 0.1).autorise for i in range(8)))
        self.assertFalse(g.examiner(ecrire(1, 1), CONTROLEUR, 1).autorise)
        self.assertTrue(g.examiner(ecrire(1, 1), CONTROLEUR, 12).autorise)
        self.assertTrue(g.examiner(ecrire(0, 0), SUPERVISION, 0).autorise)
        self.assertFalse(g.examiner(ecrire(1, 0), SUPERVISION, 5).autorise)                  # éteindre la ville organe par organe
        self.assertTrue(g.examiner(ecrire(1, 0), SUPERVISION, 70).autorise)


class TestTout(unittest.TestCase):
    def test_essais_complets(self):
        """Vrais ports, vraies trames, vraie horloge (≈ 1 min 30)."""
        sortie = io.StringIO()
        with contextlib.redirect_stdout(sortie):
            ok = ville.essais()
        self.assertTrue(ok, sortie.getvalue())


if __name__ == "__main__":
    unittest.main()
