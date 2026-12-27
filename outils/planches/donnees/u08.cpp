// U-08 : les vrais tests du boîtier et de la chaîne de bornes, rejoués pour en garder les chiffres.
#include "../../../U-08-sentinelle-routes/tests/test_sentinelle.cpp"
struct Resultat {
  float choc[6][2] = {};                                   // variation de vitesse mesurée (m/s), alerte ou non
  float premier[11] = {}, trois[11] = {};                  // % d'alertes arrivées selon la perte radio (0 à 50 %)
};
constexpr Resultat calculer() {
  Resultat r;
  const Impulsion p[6] = {{0.1f, amplitude(8.3f, 0.1f), 2}, {0.05f, amplitude(2.8f, 0.05f), 0}, {0.9f, 1, 0}, {0.02f, 2, 6}, {0.06f, 1, 8}, {0.004f, 30, 10}};
  const float vibration[6] = {1, 0, 0, 0.5f, 0.5f, 0};
  for (int i = 0; i < 6; i++) {
    bool declenche = false;
    const Choc c = rejouer(p[i], vibration[i], declenche);
    r.choc[i][0] = c.deltaV;
    r.choc[i][1] = declenche && estChocViolent(c, 60);
  }
  for (int k = 0; k <= 10; k++) {
    Reseau n = chaine(5 * k);
    uint32_t t = 0;
    uint16_t numero = 1;
    int un = 0, trois = 0;
    for (uint16_t accident = 1; accident <= 100; accident++) {
      const int avant = n.sms;
      for (int essai = 0; essai < 3 && n.sms == avant; essai++) {
        emettre(n.noeud[4], alerte(numero++, accident), t);
        faireTourner(n, t, 60000);
        un += essai == 0 && n.sms > avant;
      }
      trois += n.sms > avant;
    }
    r.premier[k] = (float)un;
    r.trois[k] = (float)trois;
  }
  return r;
}
constexpr Resultat R = calculer();
extern "C" { extern const Resultat RESULTAT; const Resultat RESULTAT = R; }
