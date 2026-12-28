"""Essai T2 : localisation, plans de manœuvres et auto-réparation complète, dans la ville simulée (temps simulé)."""
import unittest

import flisr
from controleur import Controleur
from flisr import Manoeuvre as M, localiser, plan_retablir, plan_retour
from modbus import decoder_requete, encoder_requete, decoder_reponse
from reseau import NORMAL, QUARTIERS, Ville, en_parallele, relies


class ClientDirect:
    """Parle à un automate simulé avec de vraies trames Modbus, sans réseau. Chaque échange prend 20 ms."""

    def __init__(self, ville, nom):
        self.ville, self.a = ville, ville.automates[nom]

    def _demander(self, f, adresse, n=1, v=None):
        req = encoder_requete(1, 1, f, adresse, n, v)
        self.ville.avancer(20)
        r = self.a.traiter(decoder_requete(req))
        return decoder_reponse(r, decoder_requete(req))

    def lire_bobines(self, a, n): return self._demander(1, a, n)
    def lire_mesures(self, a, n): return self._demander(4, a, n)
    def ecrire_bobine(self, a, v): self._demander(5, a, 1, [v])


def monter():
    v, journal = Ville(), []
    c = Controleur(lambda nom: ClientDirect(v, nom), journal.append, lambda s: v.avancer(round(s * 1000)), lambda: v.t_ms / 1000)
    return v, c, journal


def vivre(v, c, secondes):
    fin = v.t_ms + secondes * 1000
    while v.t_ms < fin:
        c.tour()
        v.avancer(200)


class TestLogique(unittest.TestCase):
    def test_localiser(self):
        n = NORMAL
        self.assertEqual(localiser("A", {"K1"}, n), "Q1")
        self.assertEqual(localiser("A", {"K1", "K2"}, n), "Q2")
        self.assertEqual(localiser("B", {"K5"}, n), "Q4")
        self.assertEqual(localiser("B", {"K5", "K4"}, n), "Q3")
        # Réseau déjà réparé une fois (K1 et K2 ouverts, K3 fermé) : le poste B alimente Q4, Q3, Q2.
        apres = {"K1": False, "K2": False, "K3": True, "K4": True, "K5": True}
        self.assertEqual(localiser("B", {"K5", "K4", "K3"}, apres), "Q2")
        # Indications impossibles : on ne décide rien.
        self.assertIsNone(localiser("A", {"K2"}, n))
        self.assertIsNone(localiser("A", set(), n))
        self.assertIsNone(localiser("A", {"K1", "K2", "K3"}, n))          # K3 était ouvert
        self.assertIsNone(localiser("B", {"K5", "K3"}, apres))            # K4 aurait dû le voir

    def test_plans(self):
        a, b = {**NORMAL, "K1": False}, {**NORMAL, "K5": False}
        self.assertEqual(plan_retablir(a, {"Q1"}), [M("K2", False), M("K3", True)])
        self.assertEqual(plan_retablir(a, {"Q2"}), [M("K2", False), M("K1", True)])
        self.assertEqual(plan_retablir(b, {"Q3"}), [M("K4", False), M("K5", True)])
        self.assertEqual(plan_retablir(b, {"Q4"}), [M("K4", False), M("K3", True)])

    def test_tous_les_plans_possibles(self):
        """Tous les états de départ × tous les ensembles de défauts : jamais de défaut réalimenté ni de postes en parallèle."""
        for n in range(32):
            etat = {f"K{i + 1}": bool(n >> i & 1) for i in range(5)}
            if en_parallele(etat):
                continue
            for d in range(1, 16):
                isoles = {q for i, q in enumerate(QUARTIERS) if d >> i & 1}
                e, isole = dict(etat), False
                for m in plan_retablir(etat, isoles):
                    if m.fermer:
                        isole = True
                    else:
                        self.assertFalse(isole)                           # on isole TOUT avant de refermer quoi que ce soit
                    e[m.organe] = m.fermer
                    self.assertFalse(en_parallele(e))
                fin = set(relies(e, "A")) | set(relies(e, "B"))
                self.assertFalse(fin & isoles)
                for q in set(QUARTIERS) - isoles:                         # un quartier sain encore isolé n'a aucun chemin
                    i = int(q[1])
                    gauche = all(f"Q{j}" not in isoles for j in range(1, i))
                    droite = all(f"Q{j}" not in isoles for j in range(i + 1, 5))
                    self.assertEqual(q in fin, gauche or droite, (etat, isoles, q))

    def test_plan_retour(self):
        self.assertEqual(plan_retour({"K1": False, "K2": False, "K3": True, "K4": True, "K5": True}), [M("K3", False), M("K1", True), M("K2", True)])
        self.assertEqual(plan_retour(NORMAL), [])


class TestAutoReparation(unittest.TestCase):
    PLANS = {"Q1": ["ouvrir K2", "fermer K3"], "Q2": ["ouvrir K2", "fermer K1"], "Q3": ["ouvrir K4", "fermer K5"], "Q4": ["ouvrir K4", "fermer K3"]}

    def test_quatre_positions(self):
        for q, plan in self.PLANS.items():
            with self.subTest(q):
                v, c, _ = monter()
                vivre(v, c, 2)
                self.assertEqual(v.alimentes(), QUARTIERS)
                v.creer_defaut(q)
                vivre(v, c, 6)
                self.assertEqual(v.alimentes(), [x for x in QUARTIERS if x != q])
                self.assertEqual(c.dernier["manoeuvres"], plan)
                self.assertLess(c.dernier["duree"], 5)                    # exigence X4
                self.assertFalse(v.parallele)
                avant = v.fermes()
                vivre(v, c, 20)
                self.assertEqual(v.fermes(), avant)                       # aucun bouclage
                # Réparé : retour à la normale, demandé par une personne.
                v.defaut = None
                self.assertTrue(c.retour_normal())
                vivre(v, c, 3)
                self.assertEqual((v.fermes(), v.alimentes(), c.alerte), (NORMAL, QUARTIERS, ""))
                self.assertFalse(v.parallele)

    def test_coupure_en_moins_de_20_ms(self):
        v = Ville()
        v.avancer(100)
        v.creer_defaut("Q1")
        v.avancer(5)
        self.assertFalse(v.fermes()["K1"])

    def test_defaut_fugitif(self):
        for q in QUARTIERS:
            v, c, _ = monter()
            vivre(v, c, 1)
            v.creer_defaut(q, 200)
            vivre(v, c, 8)
            self.assertEqual((v.fermes(), v.alimentes()), (NORMAL, QUARTIERS))
            self.assertIsNone(c.dernier)
            self.assertEqual(c.lire().vus, set())

    def test_second_defaut(self):
        v, c, _ = monter()
        vivre(v, c, 1)
        v.creer_defaut("Q1")
        vivre(v, c, 6)
        v.creer_defaut("Q3")                                              # Q1 reste isolé ; un autre défaut arrive
        vivre(v, c, 6)
        self.assertEqual(c.isoles, {"Q1", "Q3"})
        self.assertEqual(v.alimentes(), ["Q4"])                           # Q2 est pris entre deux défauts
        self.assertFalse(v.parallele)
        self.assertIn("Q2 sans courant", c.alerte)

    def test_reenclenchement_sur_un_defaut_non_repare(self):
        v, c, _ = monter()
        v.creer_defaut("Q1")
        vivre(v, c, 6)
        self.assertFalse(c.retour_normal())                               # le défaut est encore là
        self.assertIn("protection a déclenché", c.alerte)
        self.assertFalse(v.fermes()["K1"])

    def test_automate_muet(self):
        v, c, journal = monter()
        vivre(v, c, 1)
        v.automates["C"].en_panne = True
        v.creer_defaut("Q1")
        vivre(v, c, 6)
        self.assertIn("C ne répond pas", c.alerte)
        self.assertFalse(v.fermes()["K1"])                                # la protection locale a marché sans le contrôleur
        self.assertLess(len([x for x in journal if "ALERTE" in x]), 3)
        v.automates["C"].en_panne = False                                 # il revient : la réparation se fait
        vivre(v, c, 5)
        self.assertEqual(v.alimentes(), ["Q2", "Q3", "Q4"])

    def test_capteur_menteur(self):
        v, c, _ = monter()
        vivre(v, c, 1)
        v.creer_defaut("Q2")
        v.avancer(400)
        v.automates["A"].vus = [False, True]
        v.avancer(400)
        v.automates["A"].vus = [False, True]                              # K2 l'a vu, mais pas K1 : impossible
        avant = v.fermes()
        vivre(v, c, 5)
        self.assertEqual(v.fermes(), avant)                               # il ne touche à rien
        self.assertIn("contredisent", c.alerte)


class TestVerrouillages(unittest.TestCase):
    def test_manoeuvres_dangereuses_refusees(self):
        v = Ville()
        v.avancer(10)
        self.assertIn("deux côtés", v.automates["C"].manoeuvrer(0, True))              # A4 : K3 avec les deux postes
        v.creer_defaut("Q1")
        v.avancer(1)
        self.assertIsNone(v.automates["A"].manoeuvrer(1, False))                       # K2 ne porte que Q2 : permis
        v = Ville()
        v.creer_defaut("Q2")
        v.avancer(1)
        self.assertIn("courant de défaut", v.automates["A"].manoeuvrer(1, False))
        v.avancer(1000)
        self.assertTrue(v.automates["A"].verrouille)
        self.assertIn("isoler", v.automates["A"].manoeuvrer(0, True))                  # A5 : refermer sur le défaut
        self.assertFalse(v.parallele)


if __name__ == "__main__":
    unittest.main()
