# Calculs et dimensionnement (U-10)

Toutes les valeurs ci-dessous sont des **estimations** : elles seront remplacées par les mesures des
essais (`essais.md`). Les formules restent valables.

## 1. Hypothèses

| Hypothèse | Valeur retenue | Source / à vérifier |
|---|---|---|
| Réseau | Monophasé 220 V (nominal retenu par le code ; la tension réelle peut être proche de 230 V), 50 Hz | Tension réelle à mesurer au multimètre (T6) et à saisir dans `TENSION_SECTEUR` ; arrivée triphasée possible dans certains logements : à vérifier pour le logement pilote |
| Prix du kWh | ≈ 0,28 $ ≈ **50 FDJ/kWh** (0,28 × 177,7 = 49,8) | Africa Energy Portal (2022) ; **grille EdD réelle à compléter** |
| Change | 1 $ ≈ 177,7 FDJ | Franc de Djibouti arrimé au dollar |
| Calibre du disjoncteur général d'un logement | 30 à 60 A (estimation) | À relever sur le logement pilote |
| ADC de l'ESP32 | 12 bits, atténuation 11 dB ; plage la plus précise ≈ 0,15 à 2,45 V (documentation Espressif) | Mesurable jusqu'à ≈ 3,1 V, mais moins précis au-delà de 2,45 V |

## 2. Décalage à 1,65 V (voie courant)

- Pont de deux résistances de 10 kΩ entre 3,3 V et GND : `U = 3,3 × 10 / (10 + 10) = 1,65 V`.
- Courant permanent du pont : `3,3 V / 20 kΩ = 165 µA` (négligeable).
- Résistance vue par le condensateur (Thévenin) : `10 kΩ // 10 kΩ = 5 kΩ`.
- Fréquence de coupure : `fc = 1 / (2π × R × C) = 1 / (2π × 5 000 × 10·10⁻⁶) ≈ 3,2 Hz`.
  Le 50 Hz est 15 fois plus haut : le point de 1,65 V ne « suit » pas le signal, il reste stable.

## 3. Choix de la pince et de la résistance de charge

### SCT-013-030 (sortie tension, 1 V pour 30 A, résistance intégrée)

- À 30 A efficaces : `U_eff = 1 V`, `U_crête = 1 × √2 = 1,414 V`.
- Signal sur l'ESP32 : `1,65 ± 1,414` → **0,24 V à 3,06 V**. Mesurable, mais le haut dépasse la zone la
  plus précise (2,45 V).
- Zone précise : crête ≤ 2,45 − 1,65 = 0,80 V → `U_eff ≤ 0,80 / √2 = 0,566 V` → `I ≤ 0,566 × 30 ≈ 17 A`.
- **Conclusion :** très bien pour un appareil (essais T4, T5), juste pour une maison entière.

### SCT-013-000 (sortie courant, 100 A : 50 mA, rapport 2 000) + résistance choisie

On veut qu'au courant maximal prévu la crête reste sous 0,80 V :

```
R_max = 0,80 V / (I_max × √2 / 2000)
```

| I_max prévu | Courant secondaire crête | R_max | Résistance normalisée retenue |
|---|---|---|---|
| 40 A | 28,3 mA | 28,3 Ω | 27 Ω |
| **60 A** | **42,4 mA** | **18,9 Ω** | **18 Ω** |
| 80 A | 56,6 mA | 14,1 Ω | 12 Ω |

**Choix : 18 Ω (pour 60 A)**, à adapter au calibre du disjoncteur du logement pilote.

- Facteur pour le programme : `AMPERE_PAR_VOLT = 2000 / R = 2000 / 18 ≈ 111,1 A/V`.
- À 60 A : crête sur l'ESP32 = `60 × √2 / 2000 × 18 ≈ 0,76 V` → signal de 0,89 à 2,41 V. ✔
- Puissance dissipée dans la résistance à 60 A : `(0,030 A)² × 18 Ω ≈ 16 mW` → une résistance 0,25 W suffit.
- Petit courant : un réfrigérateur de 120 W tire ≈ 0,55 A → `0,55 / 2000 × 18 ≈ 5 mV` efficaces. Le
  bruit de l'ADC de l'ESP32 est de l'ordre de quelques mV : **le seuil de bruit sera de l'ordre de
  0,1 à 0,3 A** (≈ 20 à 70 W) avec cette pince (estimation, à mesurer en T3). Les très petits
  appareils (chargeurs, veilles) iront dans « autres ».

## 4. Échantillonnage

- 1 échantillon toutes les 100 µs → 10 000 échantillons/s, soit 200 par période de 20 ms.
- 2 000 échantillons = 200 ms = **10 périodes entières** à 50 Hz. Mémoire : 2 000 × 4 octets = 8 ko.
- Si la fréquence du réseau vaut 49,8 Hz au lieu de 50 Hz, la fenêtre n'est plus un nombre entier de
  périodes : l'erreur sur la valeur efficace calculée est ≈ **0,2 %** (calcul fait en Python sur une
  sinusoïde de 0,5 V efficace : 0,50095 V au lieu de 0,50000 V). Négligeable.
- Version 2 : courant et tension lus en alternance → 5 000 couples/s, 100 par période. Les deux
  lectures sont décalées de ≈ 50 µs, soit `360° × 50 µs / 20 ms ≈ 0,9°` ; à corriger par
  interpolation (comme `PHASECAL` d'EmonLib) pour mesurer juste le facteur de puissance.

## 5. Voie tension (version 2)

- Adaptateur « 9 V AC » : souvent 10 à 12 V efficaces à vide (à mesurer). Crête à 12 V : `12 × √2 ≈ 17 V`.
- Diviseur 220 kΩ / 10 kΩ : rapport `(220 + 10) / 10 = 23` → crête `17 / 23 ≈ 0,74 V` ✔ (sous 0,80 V).
- Courant dans le diviseur : `12 V / 230 kΩ ≈ 52 µA` → aucune charge pour l'adaptateur.
- Tension efficace sur GPIO35 : `12 / 23 ≈ 0,52 V` (pour 12 V efficaces au secondaire).
- Facteur de calibration de la tension : `k_U = U_prise (multimètre) / U_eff mesurée sur GPIO35`
  (≈ 220 / 0,52 ≈ 420 avec ces valeurs ; ≈ 480 si l'adaptateur donne 10,6 V ; à mesurer en T6).

## 6. Puissance, énergie, coût

| Grandeur | Formule |
|---|---|
| Puissance apparente (v1) | `S = 220 V × I_eff` (VA) |
| Puissance active (v2) | `P = (1/N) × Σ u_k × i_k` (W) |
| Puissance apparente (v2) | `S = U_eff × I_eff` |
| Facteur de puissance | `FP = P / S` |
| Puissance réactive | `Q = √(S² − P²)` (var) |
| Énergie ajoutée chaque seconde | `ΔE = P × Δt / 3 600 000` (kWh, Δt en s) |
| Coût | `C = E × prix du kWh` (puis grille EdD) |

### Erreur de la version 1 (courant seul)

- Tension réelle ≠ 220 V : si elle vaut 230 V, l'erreur est de −4,3 % ; à 210 V, +4,8 %.
- Facteur de puissance : la v1 compte S au lieu de P. Pour une clim à FP = 0,85 : surestimation de
  `1 / 0,85 − 1 ≈ +18 %` ; à FP = 0,8 : **+25 %**. Pour un chauffe-eau (FP ≈ 1) : ≈ 0 %.
- Conclusion : la v1 suffit pour l'ordre de grandeur et la reconnaissance des gros appareils ; la v2 est
  nécessaire pour l'objectif « facture à ±10 % ». Correction possible en v1 : une fois l'appareil
  reconnu, multiplier par son FP mesuré une fois avec la prise wattmètre.

## 7. Exemple de foyer (estimation, pour fixer les ordres de grandeur)

| Appareil | Puissance | Usage | kWh/mois | FDJ/mois (50 FDJ/kWh) |
|---|---|---|---|---|
| Climatiseur | 1,2 kW (puissance moyenne en fonctionnement) | 10 h/jour | 1,2 × 10 × 30 = **360** | 18 000 |
| Chauffe-eau | 1,5 kW | 2 h/jour | 1,5 × 2 × 30 = **90** | 4 500 |
| Réfrigérateur | ≈ 1,2 kWh/jour | permanent | **36** | 1 800 |
| Éclairage, TV, ventilateurs, chargeurs | — | — | ≈ **25** | 1 250 |
| **Total** | | | **≈ 511** | **≈ 25 500** |

Ces chiffres serviront de repère ; les vrais viendront de l'essai T8 et de la facture du logement pilote.

## 8. Prévision de la facture

```
E_prévue  = E_cycle + P_moy7j × h_restantes / 1000         (kWh ; P en W)
P_moy7j   = (énergie des 7 derniers jours en kWh × 1000) / 168 h
Facture   = grille_EdD(E_prévue)       (par défaut : E_prévue × 50 FDJ/kWh)
```

Exemple (estimation) : au 20e jour d'un cycle de 30 jours, `E_cycle = 330 kWh`, les 7 derniers jours
ont consommé 126 kWh → `P_moy7j = 126 000 / 168 = 750 W`. Reste 10 jours = 240 h →
`E_prévue = 330 + 750 × 240 / 1000 = 510 kWh` → ≈ 25 500 FDJ au prix unique.

Sources d'erreur : changement de comportement en fin de mois, vague de chaleur, date de relevé
réelle de l'agent EdD (à saisir), erreur de mesure (§ 6). Objectif : ≤ 10 % (essai T11).

## 9. Reconnaissance des appareils : réglages de départ

| Réglage | Valeur de départ | Raison |
|---|---|---|
| `SEUIL_SAUT_W` | 60 W | Au-dessus du bruit de mesure de la maison entière (§ 3) ; le réfrigérateur (≈ 80 à 200 W) reste détectable |
| Durée de stabilité du nouveau palier | 3 s | Laisser passer le pic de démarrage d'un compresseur (≈ 0,5 à 2 s) |
| Tolérance de reconnaissance | ± 15 % sur ΔP (et ΔQ en v2) | Variations de tension et d'échauffement |
| Appareils appris | 10 au maximum | ≈ 10 × 32 octets en mémoire : négligeable |
| Allumages pour apprendre | 3 à 5 | Moyenne et écart-type de ΔP |

Distance utilisée (v2) : `d = √( ((ΔP − ΔP_app) / ΔP_app)² + ((ΔQ − ΔQ_app) / max(ΔQ_app, 50 var))² )`,
reconnu si `d < 0,15`. En v1, seulement le premier terme. Valeurs à régler sur de vraies courbes (T9).

## 10. Bilan d'énergie du boîtier

| Élément | Courant (5 V) | Puissance |
|---|---|---|
| ESP32 en Wi-Fi (moyenne) | ≈ 80 à 130 mA | ≈ 0,4 à 0,65 W |
| DS3231 | < 0,2 mA | négligeable |
| Ponts de décalage | 0,2 mA | négligeable |
| Pertes du chargeur USB (rendement ≈ 70 à 80 %) | — | ≈ 0,1 à 0,2 W |
| **Total** | | **≈ 0,5 à 0,8 W** |

Énergie : `0,8 W × 24 h × 30 j = 0,58 kWh/mois` → ≈ 29 FDJ/mois ; à 0,5 W : 0,36 kWh/mois → ≈ 18 FDJ/mois
(estimations, à mesurer en T3).
