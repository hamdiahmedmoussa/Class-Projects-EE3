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
<title>Réservoir</title>
<style>
  :root { --fond:#f6efe4; --carte:#fffaf3; --texte:#3a2e26; --doux:#766456; --trait:#eadfce; --eau:#2f7f93; --alerte:#b3391f; }
  @media (prefers-color-scheme: dark) {
    :root { --fond:#211b17; --carte:#2d2520; --texte:#f3e9dd; --doux:#b9a797; --trait:#453a32; --eau:#58adc2; --alerte:#f08a6e; }
  }
  * { box-sizing:border-box; margin:0; }
  body { background:var(--fond); color:var(--texte); font:17px/1.5 system-ui,sans-serif; padding:20px 16px 40px; }
  main { max-width:460px; margin:auto; display:grid; gap:14px; }
  h1 { font-size:20px; }
  section { background:var(--carte); border:1px solid var(--trait); border-radius:16px; padding:16px; }
  .cuve { display:flex; gap:18px; align-items:center; }
  .bac { width:92px; height:130px; border:3px solid var(--doux); border-radius:8px 8px 14px 14px; overflow:hidden; display:flex; align-items:flex-end; flex:none; }
  #eau { width:100%; height:0; background:var(--eau); transition:height .6s; }
  #litres { font-size:40px; font-weight:700; line-height:1.1; }
  .doux { color:var(--doux); font-size:15px; }
  dl { display:grid; grid-template-columns:1fr auto; gap:6px 12px; }
  dd { font-weight:600; font-variant-numeric:tabular-nums; text-align:right; }
  #alertes { border-color:var(--alerte); color:var(--alerte); font-weight:600; }
  button { font:inherit; padding:12px 14px; border-radius:12px; border:1px solid var(--doux); background:none; color:inherit; width:100%; margin-top:10px; }
  a { color:var(--eau); }
</style>
</head>
<body>
<main>
  <h1>Réservoir <span class="doux" id="mode"></span></h1>
  <section id="alertes" hidden><div id="texteAlertes"></div><button id="acquitter">J'ai vérifié, effacer l'alarme</button></section>
  <section class="cuve">
    <div class="bac"><div id="eau"></div></div>
    <div><div id="litres">…</div><div class="doux" id="pct"></div><p id="phrase"></p></div>
  </section>
  <section><dl>
    <dt>Débit pompé</dt><dd id="qp"></dd>
    <dt>Débit distribué</dt><dd id="qd"></dd>
    <dt>Puissance de la pompe</dt><dd id="w"></dd>
    <dt>Tension du panneau</dt><dd id="v"></dd>
    <dt>Batterie du boîtier</dt><dd id="bat"></dd>
  </dl></section>
  <section><p class="doux">Aujourd'hui</p><dl>
    <dt>Eau pompée</dt><dd id="jp"></dd>
    <dt>Eau distribuée</dt><dd id="jd"></dd>
    <dt>Énergie de la pompe</dt><dd id="je"></dd>
    <dt>Litres par kWh</dt><dd id="jr"></dd>
    <dt>Marche à vide évitée</dt><dd id="jv"></dd>
  </dl></section>
  <section>
    <p class="doux" id="heure"></p>
    <button id="regler">Mettre le boîtier à l'heure du téléphone</button>
    <button id="arret"></button>
    <p style="margin-top:12px"><a href="/bilans">Bilans de tous les jours (CSV)</a></p>
    <p><a id="journal" href="#">Mesures du jour, minute par minute (CSV)</a></p>
  </section>
</main>
<script>
  const $ = (id) => document.getElementById(id);
  const n = (v, d = 0) => v.toLocaleString("fr-FR", { minimumFractionDigits: d, maximumFractionDigits: d });
  let etat = null;

  async function lire() {
    try {
      const e = etat = await (await fetch("/etat", { cache: "no-store" })).json();
      $("mode").textContent = e.simulation ? "· simulation, valeurs inventées" : "";
      $("litres").textContent = e.litres === null ? "? L" : n(e.litres) + " L";
      $("pct").textContent = e.pct === null ? "niveau inconnu" : n(e.pct) + " % plein";
      $("eau").style.height = Math.min(100, e.pct || 0) + "%";
      $("phrase").textContent = e.etat + (e.cause ? " (" + e.cause + ")" : "");
      $("qp").textContent = n(e.qp, 1) + " L/min";
      $("qd").textContent = n(e.qd, 1) + " L/min";
      $("w").textContent = n(e.w, 1) + " W";
      $("v").textContent = n(e.v, 1) + " V";
      $("bat").textContent = e.simulation ? "—" : n(e.bat, 1) + " V";
      $("jp").textContent = n(e.jp) + " L";
      $("jd").textContent = n(e.jd) + " L";
      $("je").textContent = n(e.je) + " Wh";
      $("jr").textContent = e.jr ? n(e.jr) : "—";
      $("jv").textContent = n(e.jv / 3600, 1) + " h";
      $("heure").textContent = e.date ? "Heure du boîtier : " + e.date + " " + e.heure
        : "L'heure n'est pas réglée : pas de surveillance des fuites la nuit, pas de journal.";
      $("journal").href = "/journal?jour=" + e.date;
      $("journal").hidden = !e.date || e.simulation;
      $("regler").hidden = e.simulation;
      $("arret").textContent = e.force ? "Remettre la pompe en automatique" : "Arrêter la pompe";
      const a = [];
      if (e.defaut) a.push(e.etat + " (" + e.cause + ")");
      if (e.fuite) a.push(e.fuite + (e.fuiteLh ? " : environ " + n(e.fuiteLh, 1) + " L/h" : ""));
      if (e.batBasse) a.push("Batterie du boîtier presque vide");
      $("texteAlertes").textContent = a.join(". ");
      $("alertes").hidden = !a.length;
      $("acquitter").hidden = !e.defaut && !e.fuite;
    } catch (x) {
      $("phrase").textContent = "Le boîtier ne répond plus. Ces valeurs sont anciennes.";
    }
  }
  async function commande(action, valeur = "") {
    const r = await fetch("/commande?action=" + action + "&valeur=" + valeur, { method: "POST", headers: { "X-Tableau": "1" } });
    if (!r.ok) alert(await r.text());
    lire();
  }
  $("acquitter").onclick = () => commande("acquitter");
  $("arret").onclick = () => etat && commande(etat.force ? "reprise" : "arret");
  $("regler").onclick = () => commande("heure", Math.floor(Date.now() / 1000));
  lire();
  setInterval(lire, 2000);
</script>
</body>
</html>
)rawliteral";
