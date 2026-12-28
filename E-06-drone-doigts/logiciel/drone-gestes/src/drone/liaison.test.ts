import { afterEach, describe, expect, it } from "vitest";
import { COMMANDE_NEUTRE } from "../gestes/reconnaitre";
import { commandeFinale, demanderArret, finUrgence, pilotage } from "../pilotage";
import { ecrireCommande, lireEtat, type EtatReel } from "./liaison";
import { droneAuSol } from "./simulateur";

const EN_VOL: EtatReel = { phase: "vol", batterie: 80, hauteur: 90, message: "En vol.", autorise: true, simulation: false };

describe("liaison avec la passerelle", () => {
  afterEach(() => {
    pilotage.reel = null;
    pilotage.urgence = pilotage.couper = false;
    pilotage.drone = droneAuSol();
  });

  it("écrit tous les champs attendus par la passerelle", () => {
    const m = JSON.parse(ecrireCommande({ ...COMMANDE_NEUTRE, lateral: -0.5 }, false, 7, 1000));
    expect(m).toEqual({ vertical: 0, lateral: -0.5, decoller: false, atterrir: false, couper: false, numero: 7, heure: 1000 });
  });

  it("ignore un état illisible", () => {
    expect(lireEtat(JSON.stringify(EN_VOL))).toEqual(EN_VOL);
    expect(lireEtat("{")).toBeNull();
    expect(lireEtat('{"phase":"danse","message":""}')).toBeNull();
    expect(lireEtat("null")).toBeNull();
  });

  it("garde l'urgence tant que le VRAI drone vole, même si le drone simulé est posé", () => {
    pilotage.reel = EN_VOL;
    demanderArret();
    finUrgence();
    expect(commandeFinale().atterrir).toBe(true);
    pilotage.reel = { ...EN_VOL, phase: "pose" };
    finUrgence();
    expect(pilotage.urgence).toBe(false);
  });

  it("coupe les moteurs seulement au deuxième appui, et seulement pour un vrai drone en l'air", () => {
    pilotage.reel = EN_VOL;
    demanderArret();
    expect(pilotage.couper).toBe(false);
    demanderArret();
    expect(pilotage.couper).toBe(true);
    pilotage.couper = false;
    pilotage.reel = null;
    demanderArret();
    expect(pilotage.couper).toBe(false);
  });
});
