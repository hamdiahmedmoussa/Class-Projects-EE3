/*
  UN RÉSERVOIR IMAGINAIRE pour essayer le programme sans matériel (logique pure).
  Une seconde simulée à la fois : soleil de 6 h à 18 h, pompe de 50 W / 15 L/min, trois tirages
  d'eau par jour. On peut provoquer une fuite, une cuve vide, etc. (touches du Moniteur série).
  Ce sont des valeurs INVENTÉES pour tester la logique, pas une prévision de production.
*/
#pragma once

struct Simulation {
  float capaciteL = 200;
  float litres = 60;
  double pompeL = 0, distribueL = 0;
  float debitPompe = 0, debitDistribue = 0;     // L/min
  float tensionV = 0, puissanceW = 0;
  // Pannes provoquées
  float fuiteLh = 0;
  bool cuveVide = false, vanneFermee = false, nuages = false, robinetOuvert = false;
};

constexpr void avancerSimulation(Simulation& s, bool relais, float heure) {
  const float e = (heure - 12.0f) / 6.0f;
  float disponible = (heure > 6 && heure < 18) ? 80.0f * (1.0f - e * e) : 0.0f;   // W que le panneau peut donner
  if (s.nuages) disponible *= 0.1f;

  const bool alimentee = relais && !s.cuveVide && s.litres < 0.97f * s.capaciteL;   // les flotteurs coupent aussi
  if (alimentee) {
    s.puissanceW = disponible < 50 ? disponible : 50;
    s.tensionV = disponible >= 50 ? 17.5f : 8.0f + disponible * 0.18f;              // la tension s'écroule sans soleil
  } else {
    s.puissanceW = 0;
    s.tensionV = disponible > 1 ? 20.0f : 0.0f;                                     // panneau à vide
  }
  s.debitPompe = (alimentee && !s.vanneFermee && s.puissanceW >= 12) ? 15.0f * s.puissanceW / 50.0f : 0.0f;

  const bool tirage = (heure >= 7 && heure < 8) || (heure >= 12 && heure < 13) || (heure >= 19 && heure < 20);
  s.debitDistribue = ((tirage || s.robinetOuvert) && s.litres > 1) ? 1.2f : 0.0f;

  s.pompeL += s.debitPompe / 60.0;
  s.distribueL += s.debitDistribue / 60.0;
  s.litres += (s.debitPompe - s.debitDistribue) / 60.0f - s.fuiteLh / 3600.0f;
  if (s.litres < 0) s.litres = 0;
}
