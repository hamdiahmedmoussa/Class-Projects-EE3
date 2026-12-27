/*
  LE TABLEAU DE BORD (page web servie par l'ESP32 lui-même)
  Le téléphone ouvre l'adresse de l'ESP32 ; cette page demande la puissance (/mesures) chaque
  seconde, la facture et les appareils (/etat) toutes les 5 secondes. Pas d'internet nécessaire :
  tout reste dans la maison.

  Style : couleurs de sable et de terre cuite, coins arrondis, des PHRASES plutôt
  qu'un tableau de chiffres. Les réglages sont gardés dans le compteur, pas dans le téléphone.
*/
#pragma once

const char PAGE_TABLEAU[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#f6efe4">
<title>Compteur d'énergie</title>
<style>
  :root {
    --fond: #f6efe4;         /* sable */
    --carte: #fffaf3;
    --texte: #3a2e26;        /* brun doux, moins dur que le noir */
    --doux: #8a7769;
    --trait: #eadfce;
    --accent: #d9693a;       /* terre cuite */
    --accent-pale: #f6dccb;
    --mer: #2f7d78;          /* bleu-vert, pour ce qui est « bien » */
    --ombre: 0 1px 2px rgba(90, 60, 30, .06), 0 8px 24px rgba(90, 60, 30, .07);
    --arrondi: 22px;
    color-scheme: light;
  }
  @media (prefers-color-scheme: dark) {
    :root {
      --fond: #1f1a17; --carte: #2a2420; --texte: #f1e7db; --doux: #b3a293; --trait: #3b332d;
      --accent: #f08a5b; --accent-pale: #4a3022; --mer: #6cc3bb;
      --ombre: 0 1px 2px rgba(0,0,0,.3), 0 8px 24px rgba(0,0,0,.25); color-scheme: dark;
    }
  }
  * { box-sizing: border-box; }
  [hidden] { display: none !important; }
  body {
    margin: 0; padding: 20px 16px 32px; background: var(--fond); color: var(--texte);
    font-family: ui-rounded, "SF Pro Rounded", "Segoe UI", system-ui, sans-serif; line-height: 1.45;
  }
  main { max-width: 520px; margin: 0 auto; display: grid; gap: 14px; }

  header { padding: 4px 6px 6px; }
  .bonjour { margin: 0; color: var(--doux); font-size: .95rem; }
  /* Le nom de l'appareil se modifie directement dans le titre. */
  .appareil {
    width: 100%; margin: 2px 0 0; padding: 0; border: 0; border-bottom: 2px dashed transparent;
    background: none; color: var(--texte); font-family: inherit; font-size: 1.6rem; font-weight: 700; line-height: 1.2;
  }
  .appareil:hover, .appareil:focus { border-bottom-color: var(--accent-pale); outline: none; }
  .direct { display: flex; align-items: center; gap: 8px; margin: 6px 0 0; color: var(--doux); font-size: .85rem; }
  .direct::before { content: ""; width: 8px; height: 8px; border-radius: 50%; background: var(--mer); }
  .direct.perdu { color: var(--accent); }
  .direct.perdu::before { background: var(--accent); }

  .carte { padding: 18px 20px; border-radius: var(--arrondi); background: var(--carte); box-shadow: var(--ombre); }
  .titre-carte { margin: 0 0 6px; color: var(--doux); font-size: .9rem; }
  .grand { margin: 0; font-size: 3.4rem; font-weight: 700; line-height: 1; font-variant-numeric: tabular-nums; letter-spacing: -.02em; }
  .grand small { margin-left: 4px; font-size: 1.2rem; font-weight: 600; color: var(--doux); }
  .phrase { margin: 8px 0 0; font-size: 1rem; }
  .phrase strong { font-weight: 700; }
  .moyen { font-size: 2rem; font-weight: 700; margin: 0; font-variant-numeric: tabular-nums; }
  .cout { color: var(--accent); }

  .alerte { border-left: 5px solid var(--accent); }
  .alerte ul { margin: 0; padding-left: 1.1em; }
  .ligne { padding: 12px 0; border-top: 1px solid var(--trait); }
  .ligne:first-child { border-top: 0; padding-top: 4px; }
  .ligne p { margin: 0; display: flex; justify-content: space-between; gap: 10px; }
  .ligne small { color: var(--doux); }
  .barre { height: 8px; margin: 6px 0; border-radius: 4px; background: var(--trait); overflow: hidden; }
  .barre i { display: block; height: 100%; background: var(--mer); }
  .marche { color: var(--mer); font-weight: 700; }
  label { display: flex; align-items: center; justify-content: space-between; gap: 12px; margin-top: 10px; color: var(--doux); font-size: .9rem; }
  input {
    width: 7em; padding: 10px 12px; border: 1px solid var(--trait); border-radius: 14px;
    background: var(--fond); color: var(--texte); font: inherit; font-weight: 600; text-align: right;
  }
  input.nom { width: 100%; text-align: left; }
  input:focus, button:focus-visible, summary:focus-visible { outline: 2px solid var(--accent); outline-offset: 1px; }
  button { padding: 11px 16px; border: 0; border-radius: 14px; background: var(--accent-pale); color: var(--texte); font: inherit; font-weight: 600; cursor: pointer; }
  button.lien { padding: 4px 0; background: none; color: var(--doux); font-size: .85rem; font-weight: 400; text-decoration: underline; }
  .rangee { display: flex; gap: 10px; margin-top: 12px; }
  summary { cursor: pointer; font-weight: 600; }
  .tranche { display: grid; grid-template-columns: 1fr 1fr; gap: 10px; margin-top: 8px; }
  .tranche input { width: 100%; }
  a { color: var(--accent); }

  canvas { width: 100%; height: 130px; display: block; }
  .pied { margin: 4px 6px 0; color: var(--doux); font-size: .8rem; text-align: center; }
</style>
</head>
<body>
<main>
  <header>
    <p class="bonjour">Compteur d'énergie</p>
    <p class="direct" id="etat" role="status">Connexion au compteur…</p>
  </header>

  <section class="carte alerte" id="alertes" role="alert" hidden></section>

  <section class="carte" aria-labelledby="t-facture">
    <h2 class="titre-carte" id="t-facture">Ta prochaine facture</h2>
    <p class="grand cout"><span id="facture">–</span><small>FDJ</small></p>
    <p class="phrase" id="facture-detail"></p>
  </section>

  <section class="carte" aria-labelledby="t-maintenant">
    <h2 class="titre-carte" id="t-maintenant">En ce moment</h2>
    <p class="moyen"><span id="puissance">–</span> <small>W</small></p>
    <p class="phrase" id="electrique"></p>
    <canvas id="courbe" width="480" height="130" role="img" aria-label="Courbe de la puissance des 2 dernières minutes"></canvas>
  </section>

  <section class="carte" aria-labelledby="t-appareils">
    <h2 class="titre-carte" id="t-appareils">Qui consomme, depuis le dernier relevé</h2>
    <div id="appareils"></div>
    <div id="lecon"></div>
    <form id="apprendre" class="rangee">
      <input class="nom" id="nom" maxlength="20" placeholder="Nouvel appareil" aria-label="Nom de l'appareil à apprendre" required>
      <button>Apprendre</button>
    </form>
  </section>

  <section class="carte">
    <details>
      <summary>Réglages</summary>
      <form id="reglages">
        <p class="phrase">Recopie le tarif de ta facture d'électricité. Une seule tranche : laisse la limite vide.</p>
        <div id="tranches"></div>
        <label>Abonnement (FDJ par mois) <input name="abonnement" inputmode="decimal"></label>
        <label>Taxes (% du total) <input name="taxe" inputmode="decimal"></label>
        <label>Jour du relevé (1 à 28) <input name="releve" inputmode="numeric"></label>
        <label>kWh depuis le dernier relevé <input name="cycle" inputmode="decimal" placeholder="inchangé"></label>
        <label>Alerte au-dessus de (W, 0 = non) <input name="max" inputmode="numeric"></label>
        <div class="rangee"><button>Enregistrer</button></div>
      </form>
      <p class="phrase">Heure du compteur : <strong id="heure">–</strong></p>
      <div class="rangee"><button id="regler-heure">Prendre l'heure de ce téléphone</button></div>
      <p class="phrase">Fichiers pour Excel : <a href="/fichier?n=jours">jours</a>, <a href="/fichier?n=cycles">factures</a>, <a href="/fichier?n=evenements">allumages</a></p>
    </details>
  </section>

  <p class="pied" id="pied"></p>
</main>

<script>
  const $ = (id) => document.getElementById(id);
  const nombre = (v, d) => (v === null ? "–" : v.toLocaleString("fr-FR", { minimumFractionDigits: d, maximumFractionDigits: d }));
  /** Crée un élément. Le texte est toujours inséré comme TEXTE, jamais comme HTML. */
  function cree(balise, texte, classe) {
    const e = document.createElement(balise);
    if (texte !== undefined) e.textContent = texte;
    if (classe) e.className = classe;
    return e;
  }
  const historique = [];
  let etat = null, reglagesRemplis = false;

  async function commander(adresse, valeurs) {
    try {
      const r = await fetch(adresse, { method: "POST", headers: { "X-Tableau": "1" }, body: new URLSearchParams(valeurs) });
      if (!r.ok) alert(await r.text());
      await lireEtat();
      return r.ok;
    } catch (e) {
      alert("Le compteur ne répond pas.");
      return false;
    }
  }

  function dessiner() {
    const c = $("courbe"), ctx = c.getContext("2d"), s = getComputedStyle(document.documentElement);
    ctx.clearRect(0, 0, c.width, c.height);
    if (historique.length < 2) return;
    const max = Math.max(100, ...historique) * 1.2;
    const points = historique.map((p, i) => [(i / 119) * c.width, c.height - 4 - (p / max) * (c.height - 8)]);
    ctx.beginPath();
    points.forEach(([x, y], i) => (i ? ctx.lineTo(x, y) : ctx.moveTo(x, y)));
    ctx.lineTo(points[points.length - 1][0], c.height); ctx.lineTo(0, c.height); ctx.closePath();
    ctx.fillStyle = s.getPropertyValue("--accent-pale"); ctx.fill();
    ctx.beginPath();
    points.forEach(([x, y], i) => (i ? ctx.lineTo(x, y) : ctx.moveTo(x, y)));
    ctx.strokeStyle = s.getPropertyValue("--accent"); ctx.lineWidth = 2.5; ctx.lineJoin = "round"; ctx.stroke();
  }

  async function lire() {
    try {
      const m = await (await fetch("/mesures", { cache: "no-store" })).json();
      $("puissance").textContent = nombre(m.puissance, 0);
      $("electrique").textContent = `${nombre(m.courant, 1)} A sous ${nombre(m.tension, 0)} V` +
        (m.mesuree ? `, facteur de puissance ${nombre(m.facteur, 2)}` : " (tension supposée : la puissance d'une clim est surestimée)") +
        (m.cadence ? "" : ". Lecture trop lente : mesure peu sûre.");
      $("etat").textContent = m.simulation ? "Simulation : maison imaginaire, 1 minute par seconde" : "En direct";
      $("etat").className = "direct";
      historique.push(m.puissance || 0);
      if (historique.length > 120) historique.shift();
      dessiner();
    } catch (e) {
      $("etat").textContent = "Le compteur ne répond plus… vérifie qu'il est allumé";
      $("etat").className = "direct perdu";
    }
  }

  function afficherAlertes(e) {
    const l = [];
    if (e.alertes & 1) l.push("La puissance est trop élevée depuis plus d'une minute.");
    if (e.alertes & 2) for (const a of e.appareils) if (a.allume && a.max && a.depuis >= a.max) l.push(`${a.nom} est allumé depuis ${a.depuis} min.`);
    if (e.alertes & 4) l.push(`Aujourd'hui : déjà ${nombre(e.jour, 1)} kWh, pour ${nombre(e.moyenne, 1)} kWh par jour d'habitude.`);
    if (e.alertes & 8) l.push("Heure inconnue : règle-la en bas de la page, sinon la facture ne peut pas être prévue.");
    const ul = cree("ul");
    l.forEach((t) => ul.append(cree("li", t)));
    $("alertes").replaceChildren(ul);
    $("alertes").hidden = !l.length;
  }

  function afficherFacture(e) {
    const p = e.prevision;
    $("facture").textContent = p ? nombre(p.facture, 0) : "–";
    $("facture-detail").textContent = (p
      ? `au relevé du ${p.releve.split("-").reverse().join("/")}, pour ${nombre(p.kwh, 0)} kWh. `
      : "Prévision après 1 heure de mesures, avec l'heure réglée. ") +
      `Déjà consommé : ${nombre(e.cycle, 1)} kWh, soit ${nombre(e.coutCycle, 0)} FDJ.` +
      (p && p.provisoire ? " Prévision encore peu sûre : attends un jour complet." : "");
  }

  function afficherAppareils(e) {
    const zone = $("appareils");
    if (zone.contains(document.activeElement)) return;     // ne pas effacer ce qu'on est en train de taper
    const connus = e.appareils.reduce((s, a) => s + a.cycle, 0), total = Math.max(e.cycle, connus, 0.001);
    const cout = (kwh) => (e.cycle > 0 ? (kwh / e.cycle) * e.coutCycle : 0);
    const lignes = e.appareils.map((a) => {
      const d = cree("div", undefined, "ligne"), p = cree("p"), nom = cree("strong", a.nom), barre = cree("div", undefined, "barre"), part = cree("i");
      if (a.allume) nom.append(cree("span", " allumé", "marche"));
      p.append(nom, cree("span", `${nombre(cout(a.cycle), 0)} FDJ`));
      part.style.width = `${Math.min(100, (a.cycle / total) * 100)}%`;
      barre.append(part);
      const l = cree("label", "Alerte après (min, 0 = non) "), champ = cree("input");
      champ.value = a.max;
      champ.inputMode = "numeric";
      champ.onchange = () => { champ.blur(); commander("/appareil", { n: a.n, max: champ.value }); };
      l.append(champ);
      const oublier = cree("button", "Oublier cet appareil", "lien");
      oublier.onclick = () => { oublier.blur(); if (confirm(`Oublier ${a.nom} ?`)) commander("/appareil", { n: a.n, oublier: 1 }); };
      d.append(p, barre, cree("small", `${nombre(a.cycle, 1)} kWh, dont ${nombre(a.jour, 1)} aujourd'hui · ${nombre(a.w, 0)} W`), l, oublier);
      return d;
    });
    const autres = cree("div", undefined, "ligne"), p = cree("p");
    p.append(cree("strong", "Tout le reste"), cree("span", `${nombre(cout(Math.max(0, e.cycle - connus)), 0)} FDJ`));
    autres.append(p, cree("small", `${nombre(Math.max(0, e.cycle - connus), 1)} kWh`));
    zone.replaceChildren(...lignes, autres);

    const lecon = $("lecon");
    lecon.replaceChildren();
    $("apprendre").hidden = !!e.lecon;
    if (e.lecon) {
      const annuler = cree("button", "Annuler", "lien");
      annuler.onclick = () => commander("/apprendre", { nom: "" });
      lecon.append(cree("p", `${e.lecon.nom} : allume-le puis éteins-le, 10 secondes à chaque fois, sans toucher aux autres appareils. Allumages reconnus : ${e.lecon.n} sur 3.`, "phrase"), annuler);
    }
  }

  function remplirReglages(r) {
    if (reglagesRemplis) return;                           // une seule fois : ne pas effacer la saisie
    reglagesRemplis = true;
    r.prix.forEach((prix, i) => {
      const d = cree("div", undefined, "tranche");
      const champ = (nom, valeur, indication) => {
        const x = cree("input");
        x.name = nom; x.value = valeur || ""; x.placeholder = indication; x.inputMode = "decimal";
        x.setAttribute("aria-label", `Tranche ${i + 1} : ${indication}`);
        return x;
      };
      d.append(champ("p" + i, prix, "FDJ par kWh"));
      if (i < r.prix.length - 1) d.append(champ("l" + i, r.jusqua[i], "jusqu'à (kWh)"));
      $("tranches").append(d);
    });
    for (const n of ["abonnement", "taxe", "releve", "max"]) $("reglages").elements[n].value = r[n];
  }

  async function lireEtat() {
    try {
      etat = await (await fetch("/etat", { cache: "no-store" })).json();
      afficherAlertes(etat);
      afficherFacture(etat);
      afficherAppareils(etat);
      remplirReglages(etat.reglages);
      $("heure").textContent = etat.date || "inconnue";
      $("pied").textContent = `${nombre(etat.total, 1)} kWh depuis l'installation · ${etat.demarrages} démarrages`;
    } catch (e) {}
  }

  $("apprendre").onsubmit = (e) => {
    e.preventDefault();
    commander("/apprendre", { nom: $("nom").value.trim() }).then((ok) => { if (ok) $("nom").value = ""; });
  };
  $("reglages").onsubmit = async (e) => {
    e.preventDefault();
    const v = {};
    for (const [cle, valeur] of new FormData(e.target)) v[cle] = valeur.replace(/\s/g, "").replace(",", ".");
    if (await commander("/reglages", v)) { e.target.elements.cycle.value = ""; alert("Réglages enregistrés."); }
  };
  // L'heure de Djibouti = heure universelle + 3 h, quel que soit le réglage du téléphone.
  $("regler-heure").onclick = () => commander("/heure", { t: Math.floor(Date.now() / 1000) + 3 * 3600 });

  lire();
  lireEtat();
  setInterval(lire, 1000);
  setInterval(lireEtat, 5000);
</script>
</body>
</html>
)rawliteral";
