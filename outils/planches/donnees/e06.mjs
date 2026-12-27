// E-06 : un vol commandé par gestes dans le vrai simulateur du projet, puis « main perdue ».
import { droneAuSol, mettreAJour } from "../../../E-06-drone-doigts/logiciel/drone-gestes/src/drone/simulateur.ts";
const N = { decoller: false, atterrir: false, lateral: 0, vertical: 0 };
const geste = (t) => t < 1 ? N : t < 4 ? { ...N, decoller: true } : t < 6 ? { ...N, lateral: 0.7 } : t < 7.5 ? { ...N, vertical: 1 }
  : t < 9.5 ? { ...N, lateral: -0.7 } : t < 11 ? { ...N, vertical: -1 } : { ...N, atterrir: true };
const perdu = (t) => t < 1 ? N : t < 4 ? { ...N, decoller: true } : t < 5.5 ? { ...N, lateral: 0.7 } : t < 6.3 ? N : { ...N, atterrir: true };
const voler = (g) => {
  let d = droneAuSol();
  const r = { altitude: [], x: [], pose: -1 };
  for (let i = 0; i <= 1400; i++) {
    const t = i / 100;
    d = mettreAJour(d, g(t), 0.01);
    if (i % 10 === 0) { r.altitude.push(d.altitude); r.x.push(d.x); }
    if (t > 5 && d.phase === "pose" && r.pose < 0) r.pose = t;
  }
  return r;
};
console.log(JSON.stringify({ vol: voler(geste), perdu: voler(perdu) }));
