/*
  LA PAGE DU TÉLÉPHONE (servie par l'ESP32, sans internet). Elle demande /etat toutes les 2 secondes.
  Les commandes portent l'en-tête X-Tableau (voir securite.h).
*/
#pragma once

const char PAGE_TABLEAU[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Clim solaire</title>
<style>
  :root { --fond:#f6efe4; --carte:#fffaf3; --texte:#3a2e26; --doux:#766456; --trait:#eadfce; --lien:#2f7f93; --soleil:#d08a1d; --alerte:#b3391f; }
  @media (prefers-color-scheme: dark) {
    :root { --fond:#211b17; --carte:#2d2520; --texte:#f3e9dd; --doux:#b9a797; --trait:#453a32; --lien:#58adc2; --soleil:#e8ae4d; --alerte:#f08a6e; }
  }
  * { box-sizing:border-box; margin:0; }
  body { background:var(--fond); color:var(--texte); font:17px/1.5 system-ui,sans-serif; padding:20px 16px 40px; }
  main { max-width:460px; margin:auto; display:grid; gap:14px; }
  h1 { font-size:20px; }
  section { background:var(--carte); border:1px solid var(--trait); border-radius:16px; padding:16px; }
  #piece { font-size:44px; font-weight:700; line-height:1.1; }
  .doux { color:var(--doux); font-size:15px; }
  .barre { height:14px; border-radius:7px; background:var(--trait); overflow:hidden; margin:8px 0 4px; }
  #part { height:100%; width:0; background:var(--soleil); }
  dl { display:grid; grid-template-columns:1fr auto; gap:6px 12px; }
  dd { font-weight:600; font-variant-numeric:tabular-nums; text-align:right; }
  #alertes { border-color:var(--alerte); color:var(--alerte); font-weight:600; }
  button, select { font:inherit; padding:12px 14px; border-radius:12px; border:1px solid var(--doux); background:var(--carte); color:inherit; width:100%; margin-top:10px; }
  a { color:var(--lien); }
</style>
</head>
<body>
<main>
  <h1>Clim solaire <span class="doux" id="simu"></span></h1>
  <section id="alertes" hidden></section>
  <section>
    <div class="doux">Température de la pièce</div>
    <div id="piece">…</div>
    <p id="phrase"></p>
    <p class="doux" id="dehors"></p>
  </section>
  <section>
    <div>Aujourd'hui, <strong id="partTexte"></strong> de l'énergie vient du soleil</div>
    <div class="barre"><div id="part"></div></div>
    <dl>
      <dt>Acheté au réseau</dt><dd id="achete"></dd>
      <dt>Utilisé par la clim</dt><dd id="charges"></dd>
      <dt>Compresseur</dt><dd id="comp"></dd>
      <dt>Confort (10 h - 21 h)</dt><dd id="confort"></dd>
    </dl>
  </section>
  <section><p class="doux">En ce moment</p><dl>
    <dt>Panneaux</dt><dd id="ps"></dd>
    <dt>Réseau</dt><dd id="pr"></dd>
    <dt>Clim</dt><dd id="pc"></dd>
    <dt>Batterie</dt><dd id="soc"></dd>
    <dt>Bac de froid</dt><dd id="bac"></dd>
    <dt>Glace (estimée)</dt><dd id="glace"></dd>
  </dl></section>
  <section>
    <label for="choix">Fonctionnement</label>
    <select id="choix">
      <option value="0">Automatique, soleil d'abord</option>
      <option value="1">Journée de référence (réseau seul)</option>
      <option value="2">Arrêté</option>
    </select>
    <p class="doux" id="heure" style="margin-top:12px"></p>
    <button id="regler">Mettre le boîtier à l'heure du téléphone</button>
    <p style="margin-top:12px"><a href="/bilans">Bilans de tous les jours (CSV)</a></p>
    <p><a id="journal" href="#">Mesures du jour (CSV)</a></p>
  </section>
</main>
<script>
  const $ = (id) => document.getElementById(id);
  const n = (v, d = 0) => v === null ? "?" : v.toLocaleString("fr-FR", { minimumFractionDigits: d, maximumFractionDigits: d });

  async function lire() {
    try {
      const e = await (await fetch("/etat", { cache: "no-store" })).json();
      $("simu").textContent = e.simulation ? "· simulation, valeurs inventées" : "";
      $("piece").textContent = n(e.piece, 1) + " °C";
      $("phrase").textContent = e.mode + ", " + (e.comp ? "compresseur en marche" : "compresseur arrêté") + (e.pompe ? ", la pièce est refroidie." : ".");
      $("dehors").textContent = "Dehors : " + n(e.ext, 1) + " °C. Réseau " + (e.reseau ? "autorisé." : "interdit.");
      $("partTexte").textContent = e.part === null ? "…" : n(e.part) + " %";
      $("part").style.width = Math.max(0, Math.min(100, e.part || 0)) + "%";
      $("achete").textContent = e.pzem ? n(e.achete, 3) + " kWh" : "compteur absent";
      $("charges").textContent = n(e.charges) + " Wh";
      $("comp").textContent = n(e.compH, 1) + " h";
      $("confort").textContent = e.confort === null ? "—" : n(e.confort) + " %";
      $("ps").textContent = n(e.ps) + " W";
      $("pr").textContent = n(e.pr) + " W";
      $("pc").textContent = n(e.pc) + " W";
      $("soc").textContent = n(e.soc) + " %";
      $("bac").textContent = n(e.bac, 1) + " °C";
      $("glace").textContent = n(e.glace, 1) + " kg";
      if (document.activeElement !== $("choix")) $("choix").value = e.choix;
      $("heure").textContent = e.date ? "Heure du boîtier : " + e.date + " " + e.heure : "L'heure n'est pas réglée : la clim ne peut pas démarrer.";
      $("journal").href = "/journal?jour=" + e.date;
      $("journal").hidden = !e.date || e.simulation;
      $("regler").hidden = e.simulation;
      $("alertes").textContent = e.alarmes;
      $("alertes").hidden = !e.alarmes;
    } catch (x) {
      $("phrase").textContent = "Le boîtier ne répond plus. Ces valeurs sont anciennes.";
    }
  }
  async function commande(action, valeur) {
    const r = await fetch("/commande?action=" + action + "&valeur=" + valeur, { method: "POST", headers: { "X-Tableau": "1" } });
    if (!r.ok) alert(await r.text());
    lire();
  }
  $("choix").onchange = () => { const v = $("choix").value; $("choix").blur(); commande("choix", v); };
  $("regler").onclick = () => commande("heure", Math.floor(Date.now() / 1000));
  lire();
  setInterval(lire, 2000);
</script>
</body>
</html>
)rawliteral";
