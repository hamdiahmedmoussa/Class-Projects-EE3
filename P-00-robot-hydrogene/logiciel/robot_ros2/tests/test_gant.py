"""Le geste « viens » en simulation : distances bruitées, mesures fausses ou manquantes, personne qui marche."""
import math
import random
import unittest

from robot_p00 import trames
from robot_p00.echange import Echange
from robot_p00.gant import BALISES, Localisateur
from robot_p00.mission import Mission, Situation
from robot_p00.venir import TROP_PRES, VITESSE


class Scene:
    def __init__(self, graine, distance, angle, cap=0.0, marche=0.0):
        self.h = random.Random(graine)
        self.x = self.y = 0.0
        self.cap = cap
        self.px, self.py = distance * math.cos(angle), distance * math.sin(angle)
        self.marche, self.sens = marche, self.h.uniform(-math.pi, math.pi)
        self.m = Mission((-50.0, 0.0, 0.0), lambda: Echange({}))
        self.loc = Localisateur(graine)
        self.but, self.nav, self.numero, self.geste = None, "libre", 0, 0
        self.plus_pres, self.plus_loin, self.t = 99.0, 0.0, 0.0
        self.pannes = {}
        self.pas()

    def faire(self, geste):
        self.geste, self.numero = geste, self.numero + 1

    def distances(self):
        """Erreur de 10 cm, une mesure sur dix perdue, une sur dix trop longue (reflet, corps devant la radio)."""
        c, s, sortie = math.cos(self.cap), math.sin(self.cap), []
        for bx, by in BALISES:
            d = math.hypot(self.px - self.x - c * bx + s * by, self.py - self.y - s * bx - c * by) + self.h.gauss(0, 0.10)
            u = self.h.random()
            sortie.append(math.nan if u < 0.1 else d + self.h.uniform(0.3, 1.5) if u < 0.2 else max(0, d))
        return tuple(sortie)

    def pas(self, dt=0.1):
        self.t += dt
        self.px += self.marche * dt * math.cos(self.sens)
        self.py += self.marche * dt * math.sin(self.sens)
        d = self.distances()
        s = Situation(dt, self.x, self.y, navigation=self.nav, geste=self.geste, numero_geste=self.numero, age_gant=0.05, distances=d)
        for nom, valeur in self.pannes.items():
            setattr(s, nom, valeur)
        if self.m.etat == "venir":
            self.loc.mesurer(self.x, self.y, self.cap, s.distances, dt)
            s.gant = self.loc.position()
        else:
            self.loc.oublier()
        a = self.m.avancer(s)
        if a.oublier_gant:
            self.loc.oublier()
        if a.aller:
            self.but, self.nav = a.aller, "en_route"
        if a.arreter:
            self.but, self.nav = None, "libre"
        if a.vitesse:
            self.cap += a.vitesse[1] * dt
        elif self.but:                                                  # navigation idéale, à la vitesse permise
            bx, by, cap = self.but
            reste = math.hypot(bx - self.x, by - self.y)
            v = min(a.vitesse_max or 0.5, reste / dt)
            if reste < 0.05:
                self.nav, self.cap = "arrive", cap
            else:
                self.cap = math.atan2(by - self.y, bx - self.x)
                self.x, self.y = self.x + v * dt * math.cos(self.cap), self.y + v * dt * math.sin(self.cap)
        self.plus_pres, self.plus_loin = min(self.plus_pres, self.ecart()), max(self.plus_loin, self.ecart())
        return a

    def ecart(self):
        return math.hypot(self.px - self.x, self.py - self.y)

    def venir(self, duree=130):
        self.faire(1)
        self.pas()
        while self.m.etat == "venir" and self.t < duree:
            self.pas()
        return self


class EssaiViens(unittest.TestCase):
    def test_trame(self):
        g = trames.lire(trames.trame("G,1,3,0.05,2.41,nan").decode())
        self.assertTrue(g.geste == 1 and g.numero == 3 and g.gauche == 2.41 and math.isnan(g.droite))

    def test_cent_appels(self):
        h, bons, durees, ecarts, detour = random.Random(2), 0, [], [], 0.0
        for i in range(100):
            depart = h.uniform(2, 10)
            s = Scene(i, depart, h.uniform(-math.pi, math.pi), h.uniform(-math.pi, math.pi)).venir()
            bon = s.m.message == "Me voici." and 0.7 <= s.ecart() <= 1.6
            bons += bon
            durees.append(s.t)
            ecarts.append(s.ecart())
            detour = max(detour, s.plus_loin - depart)
            self.assertGreaterEqual(s.plus_pres, 0.6, i)
        print(f"\n« Viens » : {bons} arrivées sur 100, à {min(ecarts):.2f}-{max(ecarts):.2f} m de la personne, en {sum(durees) / 100:.0f} s en moyenne ; jamais éloigné de plus de {detour:.1f} m")
        self.assertLess(detour, 3.5)
        self.assertGreaterEqual(bons, 95)

    def test_personne_qui_marche(self):
        bons = sum(Scene(i, 5, 0.5 * i, marche=0.15).venir().m.message == "Me voici." for i in range(20))
        print(f"\nPersonne qui marche lentement : rejointe {bons} fois sur 20")
        self.assertGreaterEqual(bons, 17)

    def test_arrets(self):
        for panne, mot in (({"age_gant": 1.5}, "perdu"), ({"distances": (math.nan, math.nan)}, "Distance"), ({"navigation": "echec"}, "chemin")):
            s = Scene(4, 6, 1.0)
            s.faire(1)
            for _ in range(150):
                s.pas()
            self.assertEqual(s.m.etat, "venir")
            s.pannes = panne
            for _ in range(60):
                s.pas()
            self.assertEqual(s.m.etat, "attente", panne)
            self.assertIn(mot, s.m.message)
            self.assertIsNone(s.but)

    def test_main_ouverte(self):
        s = Scene(4, 6, 1.0)
        s.faire(1)
        for _ in range(100):
            s.pas()
        s.faire(2)
        a = s.pas()
        self.assertTrue(a.arreter and s.m.etat == "attente")             # à l'instant même
        for _ in range(50):
            s.pas()
        self.assertEqual(s.m.etat, "attente")                            # et rien ne repart

    def test_urgence_et_energie(self):
        s = Scene(4, 6, 1.0)
        s.faire(1)
        s.pas()
        s.pannes = {"cause_roues": 2}
        s.pas()
        self.assertEqual(s.m.etat, "urgence")
        s.pannes = {}
        s.faire(1)
        s.pas()
        self.assertEqual(s.m.etat, "urgence")                            # un geste ne lève jamais une urgence
        s = Scene(4, 6, 1.0)
        s.pannes = {"reste_wh": 15}
        s.faire(1)
        s.pas()
        self.assertEqual(s.m.etat, "attente")
        self.assertIn("énergie", s.m.message)

    def test_mission_interrompue(self):
        s = Scene(4, 3, 1.0)
        self.assertFalse(s.m.continuer())
        s.m.commencer([(30.0, 0.0, 0.0)])
        s.pas()
        s.venir()
        self.assertEqual(s.m.message, "Me voici.")
        self.assertTrue(s.m.continuer())
        self.assertEqual(s.m.etat, "mission")

    def test_vieux_geste(self):
        m = Mission((0, 0, 0), lambda: Echange({}))
        m.avancer(Situation(0.1, geste=1, numero_geste=7, age_gant=0.1))
        self.assertEqual(m.etat, "attente")                              # geste fait avant l'allumage
        self.assertTrue(TROP_PRES < 1 and VITESSE <= 0.3)


if __name__ == "__main__":
    unittest.main()
