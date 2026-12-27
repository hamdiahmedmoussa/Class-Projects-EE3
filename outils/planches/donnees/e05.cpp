// E-05 : un passage du véhicule sur les 8 bobines, puis l'énergie reçue selon la vitesse.
#include "../../../E-05-route-recharge/tests/test_route.cpp"
struct Trace {
  float puissance[201] = {}, bobine[201] = {};             // tous les 5 mm, de -0,1 à 0,9 m
  float recu[9] = {}, consomme[9] = {};                    // J, de 0,1 à 0,5 m/s par pas de 0,05
  float allumees = 0, ensemble = 0;
};
constexpr Trace tracer() {
  Trace r;
  {
    Route c;
    VehiculeSimule v;
    v.position = -0.1f;
    v.vitesse = 0.3f;
    Mesures m = bonnes();
    changerMode(c, Mode::Dynamique, 0, 0);
    for (uint32_t ms = 5; v.position < 0.9f; ms += 5) {
      const int n = avancer(v, c.bobine, 0.005f);
      m.puissanceRecueW = v.puissanceW;
      m.supercondV = v.supercondV;
      if (n) surCapteur(c, n, ms * 1000, ms, m);
      surveiller(c, m, ms);
      const int i = (int)((v.position + 0.1f) / 0.005f);
      if (i >= 0 && i <= 200) {
        r.puissance[i] = v.puissanceW;
        r.bobine[i] = (float)c.bobine;
      }
    }
  }
  for (int k = 0; k < 9; k++) {
    const float vitesse = 0.1f + 0.05f * k;
    const Passe p = passer(vitesse);
    r.recu[k] = p.r.recueJ;
    r.consomme[k] = 1.9f * 1.2f / vitesse;
    if (k == 4) r.allumees = (float)p.allumees;
  }
  return r;
}
constexpr Trace T = tracer();
extern "C" { extern const Trace RESULTAT; const Trace RESULTAT = T; }
