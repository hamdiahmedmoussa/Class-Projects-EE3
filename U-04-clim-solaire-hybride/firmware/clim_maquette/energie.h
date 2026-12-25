/*
  BATTERIE, GLACE ET COMPTEUR DU RÉSEAU (logique pure, testée dans tests/test_clim.cpp)
*/
#pragma once
#include <stddef.h>
#include "froid.h"

// ---------- État de charge de la batterie ----------
constexpr float CAPACITE_AH = 20, CAPACITE_WH = 256;

struct Batterie {
  float soc = 50;                      // %, inconnu au tout premier démarrage : 50 % en attendant une charge complète
  uint32_t pleineS = 0;
};

/**
 * La tension d'une LiFePO4 est trop plate pour donner la charge : on compte les ampères-heures.
 * courantA : ce qui entre dans la batterie (solaire + réseau − charges).
 */
constexpr void compterCharge(Batterie& b, float courantA, float tension, float secondes) {
  b.soc += 100 * courantA * secondes / 3600 / CAPACITE_AH;
  // Tension haute et presque plus de courant : fin de charge, on recale à 100 %.
  compter(b.pleineS, tension >= 14.0f && courantA > -0.2f && courantA < 1.0f);
  if (b.pleineS >= 60) b.soc = 100;
  if (tension < 12.5f && b.soc > 10) b.soc = 10;
  if (b.soc > 100) b.soc = 100;
  if (b.soc < 0) b.soc = 0;
}

// ---------- Glace estimée ----------
constexpr float COP_ESTIME = 1.3f;     // à remplacer par la mesure E2
constexpr float UA_GLACIERE = 0.35f, UA_PIECE = 1.2f;       // W/K, à remplacer par E2 et E3
constexpr float LIQUIDE_WH_K = 5.4f;   // 5 kg de liquide glycolé
constexpr float FUSION_WH_KG = 92.8f, GLACE_MAX_KG = 1.5f;

struct Glace {
  float kg = 0;
  float tBacAvant = ABSENT;
};

/**
 * Bilan de froid : ce que le compresseur apporte, moins les pertes et la pièce, fait geler l'eau ou
 * refroidit le liquide. C'est une ESTIMATION : la vraie masse se pèse en E5.
 */
constexpr void estimerGlace(Glace& g, float tBac, float tExt, float pCompresseur, float chaleurPieceW, float secondes) {
  if (!present(tBac) || !present(tExt)) return;
  if (present(g.tBacAvant)) {
    const float netWh = (COP_ESTIME * pCompresseur - UA_GLACIERE * (tExt - tBac) - chaleurPieceW) * secondes / 3600;
    g.kg += (netWh + LIQUIDE_WH_K * (tBac - g.tBacAvant)) / FUSION_WH_KG;
  }
  g.tBacAvant = tBac;
  if (g.kg < 0 || tBac > 5) g.kg = 0;
  if (g.kg > GLACE_MAX_KG) g.kg = GLACE_MAX_KG;
}

// ---------- PZEM-004T v3 (kWh achetés), protocole Modbus ----------
constexpr uint16_t crcModbus(const uint8_t* d, size_t n) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < n; i++) {
    crc ^= d[i];
    for (int k = 0; k < 8; k++) crc = crc & 1 ? (crc >> 1) ^ 0xA001 : crc >> 1;
  }
  return crc;
}

struct MesurePzem {
  bool ok = false;
  float volts = 0, watts = 0;
  uint32_t wh = 0;                     // compteur total du module
};
/** Réponse de 25 octets à la demande « registres 0 à 9 ». */
constexpr MesurePzem decoderPzem(const uint8_t* r, size_t n) {
  MesurePzem m;
  if (n != 25 || r[1] != 0x04 || r[2] != 20 || crcModbus(r, 23) != (r[23] | r[24] << 8)) return m;
  const auto mot = [r](int i) { return (uint32_t)(r[3 + 2 * i] << 8 | r[4 + 2 * i]); };
  m.ok = true;
  m.volts = mot(0) * 0.1f;
  m.watts = (mot(3) | mot(4) << 16) * 0.1f;
  m.wh = mot(5) | mot(6) << 16;
  return m;
}
