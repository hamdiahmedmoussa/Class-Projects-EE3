/*
  LA PAGE DU TÉLÉPHONE (servie par l'ESP32 le jour, sans internet). Elle demande /etat toutes les 5 secondes.
  Les commandes portent l'en-tête X-Tableau (voir securite.h).
*/
#pragma once

const char PAGE_TABLEAU[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Réfrigérateur à vaccins</title>
<style>
  :root { --fond:#f6efe4; --carte:#fffaf3; --texte:#3a2e26; --doux:#766456; --trait:#eadfce; --lien:#2f7f93; --bon:#3f7d4e; --alerte:#b3391f; }
  @media (prefers-color-scheme: dark) {
    :root { --fond:#211b17; --carte:#2d2520; --texte:#f3e9dd; --doux:#b9a797; --trait:#453a32; --lien:#58adc2; --bon:#7fc48e; --alerte:#f08a6e; }
  }
  * { box-sizing:border-box; margin:0; }
  body { background:var(--fond); color:var(--texte); font:17px/1.5 system-ui,sans-serif; padding:20px 16px 40px; }
  main { max-width:460px; margin:auto; display:grid; gap:14px; }
  h1 { font-size:20px; }
  section { background:var(--carte); border:1px solid var(--trait); border-radius:16px; padding:16px; }
  #produit { font-size:48px; font-weight:700; line-height:1.1; }
  .bon { color:var(--bon); } .mauvais { color:var(--alerte); }
  .doux { color:var(--doux); font-size:15px; }
  /* Échelle de 0 à 10 °C : la zone permise (2 à 8 °C) est pleine. */
  .echelle { position:relative; height:14px; border-radius:7px; margin:14px 0 4px;
             background:linear-gradient(90deg, var(--trait) 20%, var(--bon) 20% 80%, var(--trait) 80%); }
  #repere { position:absolute; top:-5px; width:4px; height:24px; border-radius:2px; background:var(--texte); margin-left:-2px; }
  .bornes { display:flex; justify-content:space-between; padding:0 18%; }
  dl { display:grid; grid-template-columns:1fr auto; gap:6px 12px; }
  dd { font-weight:600; font-variant-numeric:tabular-nums; text-align:right; }
  #alertes { border-color:var(--alerte); color:var(--alerte); font-weight:600; white-space:pre-line; }
  button, input { font:inherit; padding:12px 14px; border-radius:12px; border:1px solid var(--doux); background:none; color:inherit; width:100%; margin-top:10px; }
  a { color:var(--lien); }
</style>
</head>
<body>
<main>
  <h1>Réfrigérateur <span class="doux" id="simu"></span></h1>
  <section id="alertes" hidden><div id="texteAlertes"></div><button id="acquitter">Couper le son de l'alarme</button></section>
  <section>
    <div class="doux">Température des produits</div>
    <div id="produit">…</div>
    <div class="echelle"><div id="repere"></div></div>
    <div class="bornes doux"><span>2 °C</span><span>8 °C</span></div>
    <p id="phrase" style="margin-top:8px"></p>
  </section>
  <section><p class="doux">Réserve de froid (estimation)</p><dl>
    <dt>Glace</dt><dd id="glace"></dd>
    <dt>Tiendrait sans soleil</dt><dd id="autonomie"></dd>
    <dt>Déjà sans soleil, entre 2 et 8 °C</dt><dd id="sans"></dd>
    <dt>Compresseur</dt><dd id="comp"></dd>
  </dl></section>
  <section><p class="doux">Aujourd'hui</p><dl>
    <dt>Plus froid / plus chaud</dt><dd id="minmax"></dd>
    <dt>Minutes hors de 2-8 °C</dt><dd id="hors"></dd>
    <dt>Énergie</dt><dd id="energie"></dd>
    <dt>Ouvertures du couvercle</dt><dd id="ouvertures"></dd>
  </dl></section>
  <section>
    <label for="jauge">Lecture de la jauge de glace (mm au-dessus du niveau sans glace)</label>
    <input id="jauge" type="number" min="0" max="8" step="0.5" inputmode="decimal">
    <button id="envoyerJauge">Enregistrer la jauge</button>
    <p class="doux" id="heure" style="margin-top:12px"></p>
    <button id="regler">Mettre le boîtier à l'heure du téléphone</button>
    <p style="margin-top:12px"><a href="/bilans">Bilans de tous les jours (CSV)</a></p>
    <p><a href="/evenements">Alarmes passées (CSV)</a></p>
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
      const bon = e.produit !== null && e.produit >= 2 && e.produit <= 8;
      $("produit").textContent = n(e.produit, 1) + " °C";
      $("produit").className = bon ? "bon" : "mauvais";
      $("repere").style.left = Math.max(0, Math.min(100, (e.produit ?? 0) * 10)) + "%";
      $("repere").hidden = e.produit === null;
      $("phrase").textContent = e.produit === null ? "La sonde des produits ne répond pas." : bon ? "Les produits sont dans la bonne plage." : e.produit < 2 ? "Trop froid : risque de gel." : "Trop chaud.";
      $("glace").textContent = n(e.glace, 1) + " kg";
      $("autonomie").textContent = "≈ " + n(e.autonomie) + " h";
      $("sans").textContent = n(e.sans, 1) + " h";
      $("comp").textContent = e.marche ? "en marche, " + n(e.watts) + " W" : e.comp;
      $("minmax").textContent = n(e.min, 1) + " / " + n(e.max, 1) + " °C";
      $("hors").textContent = n(e.hors);
      $("energie").textContent = n(e.wh) + " Wh";
      $("ouvertures").textContent = n(e.ouvertures);
      $("heure").textContent = e.date ? "Heure du boîtier : " + e.date + " " + e.heure : "L'heure n'est pas réglée : rien n'est enregistré.";
      $("journal").href = "/journal?jour=" + e.date;
      $("journal").hidden = !e.date || e.simulation;
      $("regler").hidden = e.simulation;
      $("texteAlertes").textContent = e.alarmes;
      $("alertes").hidden = !e.alarmes;
      $("acquitter").hidden = !e.sonne;
    } catch (x) {
      $("phrase").textContent = "Le boîtier ne répond plus (il dort la nuit). Ces valeurs sont anciennes.";
    }
  }
  async function commande(action, valeur = "") {
    const r = await fetch("/commande?action=" + action + "&valeur=" + valeur, { method: "POST", headers: { "X-Tableau": "1" } });
    if (!r.ok) alert(await r.text());
    lire();
  }
  $("acquitter").onclick = () => commande("acquitter");
  $("envoyerJauge").onclick = () => $("jauge").value !== "" && commande("jauge", $("jauge").value);
  $("regler").onclick = () => commande("heure", Math.floor(Date.now() / 1000));
  lire();
  setInterval(lire, 5000);
</script>
</body>
</html>
)rawliteral";
