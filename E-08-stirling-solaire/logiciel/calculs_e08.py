#!/usr/bin/env python3
"""Calculs de dimensionnement du projet E-08 (moteur Stirling solaire).

Refait les chiffres de docs/calculs.md. Tous les résultats sont des ESTIMATIONS
(aucun essai n'a encore eu lieu). Lancer :  python3 logiciel/calculs_e08.py
Écrit le 19/12/2026 pour ce dossier ; aucun code repris d'ailleurs.
"""
import math

SIGMA = 5.67e-8  # W/m2/K4


def optique(dni=800.0, a=0.45, tau=0.85, rho=0.85, s=0.95, gam=0.85, alpha=0.92):
    eta = tau * rho * s * gam
    p_sol = dni * a
    p_foyer = p_sol * eta
    return {"eta": eta, "p_sol": p_sol, "p_foyer": p_foyer, "p_abs": alpha * p_foyer}


def tache(p_foyer=210.0, d_tache=0.035, a=0.45, alpha=0.92, eps=0.9, facteur_pic=1.0):
    surf = math.pi / 4 * d_tache ** 2
    q = facteur_pic * p_foyer / surf
    t_eq = (alpha * q / (eps * SIGMA)) ** 0.25
    return {"surface": surf, "flux_kW_m2": q / 1e3, "conc": q / 800.0,
            "conc_geom": a / surf, "T_eq_C": t_eq - 273.15}


def tete_chaude(t_c=450.0, t_a=35.0, p_abs=193.0, d=0.058, eps=0.9):
    af = math.pi / 4 * d ** 2
    tc, ta = t_c + 273.15, t_a + 273.15
    ray = eps * SIGMA * af * (tc ** 4 - ta ** 4)
    conv = (10 * af * (tc - ta), 20 * af * (tc - ta))
    cond = 16 * (math.pi * 0.059 * 0.001) * (t_c - 60) / 0.05
    flancs = 10.0
    gaz = (p_abs - ray - conv[1] - cond - flancs, p_abs - ray - conv[0] - cond - flancs)
    return {"ray": ray, "conv": conv, "cond": cond, "gaz": gaz}


def schmidt(t_c, t_f, vp=37.7e-6, vd=71.3e-6, v_reg=24e-6, v_mort_froid=16.1e-6,
            p_moy=101325.0, n=20000):
    """Analyse isotherme (gamma). Déplaceur en avance de 90 degrés.
    Volume chaud = partie du déplaceur côté chaud ; volume froid = reste + piston + volumes morts froids.
    Jeu annulaire = régénérateur à T moyenne logarithmique. Pression moyenne (arithmétique) = p_moy."""
    t_r = (t_c - t_f) / math.log(t_c / t_f)
    th = [2 * math.pi * i / n for i in range(n)]
    xp = [(1 - math.cos(t)) / 2 for t in th]
    xd = [(1 + math.cos(t + math.pi / 2)) / 2 for t in th]
    vh = [vd * x for x in xd]
    vc = [vd * (1 - x) + vp * y + v_mort_froid for x, y in zip(xd, xp)]
    p = [1.0 / (h / t_c + v_reg / t_r + c / t_f) for h, c in zip(vh, vc)]
    k = p_moy / (sum(p) / n)
    p = [k * x for x in p]
    w = sum(0.5 * (p[i] + p[(i + 1) % n]) * vp * (xp[(i + 1) % n] - xp[i]) for i in range(n))
    return {"p_min_kPa": min(p) / 1e3, "p_max_kPa": max(p) / 1e3, "W": abs(w), "P_8Hz": abs(w) * 8}


def west(f=8.0, fw=0.25, t_c=623.0, t_f=333.0, vp=37.7e-6, p=101325.0):
    return fw * p * f * vp * (t_c - t_f) / (t_c + t_f)


def beale(f=8.0, b=0.015, vp=37.7e-6, p=101325.0):
    return b * p * f * vp


def fuite(d_jeu_mm, dp=25e3, d=0.04, l=0.03, mu=1.9e-5):
    h = d_jeu_mm / 2 * 1e-3  # jeu radial en m
    return math.pi * d * h ** 3 * dp / (12 * mu * l)


def temps_chute(d_jeu_mm, masse=0.08, vol=25e-6, d=0.04, l=0.03, mu=1.9e-5):
    dp = masse * 9.81 / (math.pi / 4 * d ** 2)
    return vol / fuite(d_jeu_mm, dp=dp, d=d, l=l, mu=mu)


def flux_cone(p_refl=306.0, d_foyer=0.0, alpha_deg=37.0, d_tache=0.035):
    """Éclairement (W/m2) à la distance d du foyer, le long de l'axe, à l'intérieur du cône."""
    r = max(d_foyer * math.tan(math.radians(alpha_deg)), d_tache / 2)
    return p_refl / (math.pi * r ** 2)


def transmission_teinte(n):
    """Transmission lumineuse approchée d'un filtre de soudage de teinte n (EN 169) : n = 1 + 7/3 log10(1/tau)."""
    return 10 ** (-3 * (n - 1) / 7)


if __name__ == "__main__":
    o = optique()
    print("Optique:", {k: round(v, 3) for k, v in o.items()})
    assert abs(o["p_foyer"] - 210) < 1 and abs(o["eta"] - 0.58) < 0.005
    t = tache()
    print("Tache:", {k: round(v, 4) for k, v in t.items()})
    assert abs(t["T_eq_C"] - 1135) < 10
    t2 = tache(facteur_pic=2.0)
    print("Tache (pic x2):", round(t2["T_eq_C"]))
    h = tete_chaude()
    print("Tête chaude:", h)
    assert 100 < h["gaz"][0] < 105
    for tc, tf in [(573.15, 323.15), (623.15, 333.15), (673.15, 333.15), (723.15, 333.15), (623.15, 313.15)]:
        s = schmidt(tc, tf)
        print("Schmidt %d/%d degC: p %.1f-%.1f kPa, W %.3f J, P(8 Hz) %.2f W; Carnot %.1f %%" % (
            tc - 273.15, tf - 273.15, s["p_min_kPa"], s["p_max_kPa"], s["W"], s["P_8Hz"], 100 * (1 - tf / tc)))
    s = schmidt(623.15, 333.15)
    assert 0.9 < s["W"] < 1.0 and 78 < s["p_min_kPa"] < 81 and 128 < s["p_max_kPa"] < 130
    print("West F=0,25: %.2f W ; F=0,10: %.2f W ; Beale B=0,015: %.2f W" % (west(), west(fw=0.10), beale()))
    for j in (0.02, 0.04, 0.06, 0.10):
        print("Jeu %.2f mm : fuite %.2f cm3/s ; chute 20 mm en %.0f s" % (j, fuite(j) * 1e6, temps_chute(j)))
    assert 70 < temps_chute(0.06) < 90
    for d in (0.1, 0.13, 0.34, 0.42, 1.0, 2.0, 3.0, 5.0, 10.0):
        print("Cône à %.2f m du foyer : %.3g W/m2" % (d, flux_cone(d_foyer=d)))
    for n in (5, 10, 12, 14):
        print("Teinte %d : transmission ≈ %.4f %%" % (n, 100 * transmission_teinte(n)))
    print("Tout est cohérent (estimations).")
