/*
  LE TABLEAU DE BORD DU BANC (page web servie par l'ESP32)
  /etat est lu chaque seconde, /courbe toutes les 30 secondes, /fichiers à la demande.
*/
#pragma once

const char PAGE_BANC[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Banc solaire</title>
<style>
  :root {
    --fond: #f6efe4; --carte: #fffaf3; --texte: #3a2e26; --doux: #75645a; --trait: #eadfce; --alerte: #b8431a; --mer: #23706b;
    --v0: #2a78d6; --v1: #c2571b; --v2: #1a8a5f; --v3: #7a52c7; color-scheme: light;
  }
  @media (prefers-color-scheme: dark) {
    :root { --fond: #1f1a17; --carte: #2a2420; --texte: #f1e7db; --doux: #b3a293; --trait: #3b332d; --alerte: #ff9a70; --mer: #6cc3bb;
      --v0: #6aa8f0; --v1: #f0935a; --v2: #55c194; --v3: #b195ee; color-scheme: dark; }
  }
  * { box-sizing: border-box; }
  body { margin: 0; padding: 18px 14px 32px; background: var(--fond); color: var(--texte); font: 16px/1.45 "Segoe UI", system-ui, sans-serif; }
  main { max-width: 760px; margin: 0 auto; display: grid; gap: 14px; }
  h1 { margin: 0; font-size: 1.5rem; } h2 { margin: 0 0 10px; font-size: 1.05rem; }
  p { margin: 6px 0 0; } .doux { color: var(--doux); font-size: .88rem; }
  section { padding: 16px 18px; border-radius: 18px; background: var(--carte); }
  .alerte { border: 2px solid var(--alerte); } .alerte h2 { color: var(--alerte); }
  .voies { display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 12px; }
  .voie { padding: 10px 12px; border-radius: 12px; border: 1px solid var(--trait); border-top: 5px solid var(--c); }
  .voie b { display: block; font-size: 1.6rem; font-variant-numeric: tabular-nums; }
  dl { display: grid; grid-template-columns: 1fr auto; gap: 8px 14px; margin: 0; }
  dd { margin: 0; font-weight: 700; text-align: right; font-variant-numeric: tabular-nums; }
  svg { width: 100%; height: auto; display: block; } svg text { fill: var(--doux); font-size: 12px; }
  .legende { display: flex; flex-wrap: wrap; gap: 6px 16px; font-size: .88rem; }
  .legende span::before { content: ""; display: inline-block; width: 14px; height: 4px; margin-right: 6px; border-radius: 2px; vertical-align: 4px; background: var(--c); }
  button { margin: 12px 8px 0 0; padding: 11px 16px; border: 0; border-radius: 12px; background: var(--mer); color: var(--carte); font: inherit; font-weight: 700; cursor: pointer; }
  button.second { background: none; color: var(--texte); border: 1px solid var(--doux); }
  button:focus-visible, a:focus-visible { outline: 3px solid var(--v0); outline-offset: 2px; }
  a { color: inherit; } ul { margin: 8px 0 0; padding: 0; list-style: none; max-height: 260px; overflow: auto; }
  li { display: flex; justify-content: space-between; padding: 7px 0; border-bottom: 1px solid var(--trait); }
</style>
</head>
<body>
<main>
  <header><h1>Banc solaire</h1><p class="doux" id="heure" role="status">Connexion au boîtier…</p></header>

  <section class="alerte" id="bloc-alarme" hidden><h2>À vérifier</h2><p id="alarme"></p><button class="second" data-ordre="/vu">J'ai vu</button></section>

  <section><h2>Les quatre panneaux, en ce moment</h2><div class="voies" id="voies"></div><p class="doux" id="meteo"></p></section>

  <section>
    <h2>Ce que le banc a mesuré</h2>
    <dl>
      <dt>Perte due à la poussière<br><span class="doux">P2, jamais nettoyé, par rapport à P1</span></dt><dd id="poussiere"></dd>
      <dt>Gain du refroidissement<br><span class="doux">P3, avec dissipateur, par rapport à P1</span></dt><dd id="froid"></dd>
      <dt>Autre technologie<br><span class="doux">P4 par rapport à P1, à puissance d'étiquette égale</span></dt><dd id="techno"></dd>
      <dt>Gain du dernier nettoyage<br><span class="doux" id="depuis"></span></dt><dd id="gain"></dd>
    </dl>
    <p class="doux">Médianes de 10 h à 14 h, au dernier jour clair.</p>
  </section>

  <section>
    <h2>La brosse</h2><p id="brosse"></p><p class="doux" id="avis"></p>
    <button id="bouton" data-ordre="/brosse">Nettoyer maintenant</button>
    <button class="second" data-ordre="/propre" data-question="Tu as nettoyé les panneaux P1, P3 et P4 à la main ? Le banc va reprendre sa référence.">Nettoyé à la main</button>
  </section>

  <section><h2>Puissance des 24 dernières heures (W)</h2><svg id="courbe" viewBox="0 0 700 240" role="img" aria-label="Puissance des quatre panneaux"></svg><div class="legende" id="legende"></div></section>

  <section><h2>Les données (CSV)</h2><button class="second" id="voir">Voir les fichiers de la carte</button><ul id="fichiers"></ul></section>
</main>

<script>
  const $ = (id) => document.getElementById(id);
  const NOMS = ["P1 nettoyé", "P2 jamais nettoyé", "P3 refroidi", "P4 autre techno"];
  const fr = (v, d, unite = "") => v === null ? "–" : v.toLocaleString("fr-FR", { minimumFractionDigits: d, maximumFractionDigits: d }) + unite;
  const signe = (v) => v === null ? "pas encore" : (v > 0 ? "+" : "") + fr(v, 1, " %");
  const ETATS = { inconnue: "Pas à sa place. Vérifie que la voie est libre avant de la ranger.", rangee: "Rangée, hors des panneaux.", aller: "En mouvement : aller.",
    pause: "En mouvement.", retour: "En mouvement : retour.", alarme: "Arrêtée par sécurité." };

  $("voies").innerHTML = NOMS.map((n, i) => `<div class="voie" style="--c:var(--v${i})">${n}<b id="p${i}">–</b><span class="doux" id="d${i}"></span></div>`).join("");
  $("legende").innerHTML = NOMS.map((n, i) => `<span style="--c:var(--v${i})">${n}</span>`).join("");

  function afficher(e) {
    $("heure").textContent = e.heure + (e.simulation ? " · simulation, rien n'est branché" : "") + (e.carte ? "" : " · carte SD absente");
    $("bloc-alarme").hidden = !e.alarme;
    $("alarme").textContent = e.alarme;
    e.voies.forEach((v, i) => {
      $("p" + i).textContent = fr(v.p, 1, " W");
      $("d" + i).textContent = `${fr(v.u, 1)} V · ${fr(v.i, 2)} A · ${fr(v.t, 0)} °C · ${fr(v.wh, 0)} Wh`;
    });
    $("meteo").textContent = `Soleil ${fr(e.soleil, 0)} W/m² · air ${fr(e.air, 0)} °C · humidité ${fr(e.humidite, 0)} % · batterie ${fr(e.batterie, 1)} V`;
    $("poussiere").textContent = e.poussiere === null ? "pas encore" : fr(e.poussiere, 1, " %");
    $("froid").textContent = signe(e.froid);
    $("techno").textContent = signe(e.techno);
    $("gain").textContent = e.gain === null ? "pas mesuré" : signe(e.gain);
    $("depuis").textContent = e.depuis === null ? "aucun nettoyage enregistré" : e.depuis === 0 ? "aujourd'hui" : `il y a ${e.depuis} jour${e.depuis > 1 ? "s" : ""}`;
    $("brosse").textContent = e.panne || ETATS[e.brosse];
    $("avis").textContent = (e.perte1 === null ? "" : `Perte de P1 : ${fr(e.perte1, 1)} % (seuil ${fr(e.seuil, 1)} %). `) + e.avis;
    const bouge = ["aller", "pause", "retour"].includes(e.brosse);
    $("bouton").textContent = bouge ? "Arrêter la brosse" : e.brosse === "rangee" ? "Nettoyer maintenant" : "Ranger la brosse";
    $("bouton").dataset.question = bouge ? "" : "Personne ne touche au banc et la voie est libre ?";
    $("bouton").disabled = e.passage && !bouge;
  }

  function dessiner(points) {
    if (points.length < 2) { $("courbe").innerHTML = `<text x="10" y="120">La courbe se remplit peu à peu…</text>`; return; }
    const maxi = Math.max(5, Math.ceil(Math.max(...points.flatMap((p) => p.slice(1))) / 5) * 5);
    const x = (n) => 34 + n * 656 / (points.length - 1), y = (v) => 212 - v * 200 / maxi;
    let s = "";
    for (let v = 0; v <= maxi; v += 5) s += `<line x1="34" x2="690" y1="${y(v)}" y2="${y(v)}" stroke="var(--trait)"/><text x="28" y="${y(v) + 4}" text-anchor="end">${v}</text>`;
    points.forEach((p, n) => {
      const d = new Date((p[0] + 10800) * 1000);
      if (p[0] && d.getUTCHours() % 4 === 0 && d.getUTCMinutes() < 5) s += `<text x="${x(n)}" y="232" text-anchor="middle">${d.getUTCHours()} h</text>`;
    });
    for (let i = 0; i < 4; i++) {
      let chemin = "", leve = true;
      points.forEach((p, n) => { if (p[i + 1] === null) leve = true; else { chemin += (leve ? "M" : "L") + x(n).toFixed(1) + " " + y(p[i + 1]).toFixed(1); leve = false; } });
      s += `<path d="${chemin}" fill="none" stroke="var(--v${i})" stroke-width="2"/>`;
    }
    $("courbe").innerHTML = s;
  }

  const lire = async (url) => (await fetch(url, { cache: "no-store" })).json();
  async function etat() { try { afficher(await lire("/etat")); } catch (e) { $("heure").textContent = "Le boîtier ne répond plus. Vérifie qu'il est allumé."; } setTimeout(etat, 1000); }
  async function courbe() { try { dessiner(await lire("/courbe")); } catch (e) {} setTimeout(courbe, 30000); }

  document.querySelectorAll("[data-ordre]").forEach((b) => b.addEventListener("click", async () => {
    if (b.dataset.question && !confirm(b.dataset.question)) return;
    try {
      const r = await fetch(b.dataset.ordre, { method: "POST", headers: { "X-Tableau": "1" } });
      if (!r.ok) alert(await r.text());
    } catch (e) { alert("La commande n'est pas arrivée au boîtier."); }
  }));
  $("voir").addEventListener("click", async () => {
    let liste = [];
    try { liste = await lire("/fichiers"); } catch (e) {}
    liste.sort((a, b) => b.nom.localeCompare(a.nom));
    $("fichiers").innerHTML = liste.length ? liste.map((f) => `<li><a href="/fichier?nom=${f.nom}">${f.nom}</a><span class="doux">${fr(f.octets / 1000, 0, " ko")}</span></li>`).join("") : "<li>Aucun fichier (ou carte absente).</li>";
  });
  etat(); courbe();
</script>
</body>
</html>
)rawliteral";
