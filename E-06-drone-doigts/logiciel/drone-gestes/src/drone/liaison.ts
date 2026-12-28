/*
  LA LIAISON AVEC LE VRAI DRONE (facultative)
  Envoie la commande finale à la passerelle Python (logiciel/passerelle_tello) 20 fois par seconde.
  La page n'a aucun droit particulier : c'est la passerelle qui vérifie tout et qui décide.

  Onglet caché ou fermé : le navigateur ralentit ou arrête les messages, et la passerelle fait atterrir le drone.
*/
import type { Commande } from "../gestes/reconnaitre";
import { commandeFinale, pilotage } from "../pilotage";
import type { Phase } from "./simulateur";

export const ADRESSE = "ws://localhost:8765";
const PERIODE = 50; // ms

/** Ce que la passerelle dit du vrai drone, 10 fois par seconde. */
export interface EtatReel {
  phase: Phase;
  batterie: number | null;
  hauteur: number | null; // cm
  message: string;
  autorise: boolean;
  simulation: boolean; // la passerelle parle à un faux drone
}

const PHASES: Phase[] = ["pose", "decollage", "vol", "atterrissage"];

export function lireEtat(texte: string): EtatReel | null {
  try {
    const e = JSON.parse(texte) as EtatReel;
    return PHASES.includes(e.phase) && typeof e.message === "string" ? e : null;
  } catch {
    return null;
  }
}

export function ecrireCommande(c: Commande, couper: boolean, numero: number, heure: number): string {
  return JSON.stringify({ vertical: c.vertical, lateral: c.lateral, decoller: c.decoller, atterrir: c.atterrir, couper, numero, heure });
}

/** Ouvre la liaison et la rouvre si elle se coupe. Rend la fonction qui la ferme. */
export function connecterPasserelle(): () => void {
  let prise: WebSocket | null = null;
  let minuteur = 0;
  let reprise = 0;
  let fini = false;

  const ouvrir = () => {
    let numero = 0;
    prise = new WebSocket(ADRESSE);
    prise.onopen = () => {
      minuteur = window.setInterval(() => {
        if (prise?.readyState !== WebSocket.OPEN) return;
        prise.send(ecrireCommande(commandeFinale(), pilotage.couper, ++numero, Date.now()));
        pilotage.couper = false;
      }, PERIODE);
    };
    prise.onmessage = (e) => {
      const etat = lireEtat(String(e.data));
      if (etat) pilotage.reel = etat;
    };
    prise.onclose = () => {
      window.clearInterval(minuteur);
      pilotage.reel = null;
      if (!fini) reprise = window.setTimeout(ouvrir, 1000);
    };
  };
  ouvrir();

  return () => {
    fini = true;
    window.clearTimeout(reprise);
    window.clearInterval(minuteur);
    prise?.close();
    pilotage.reel = null;
  };
}
