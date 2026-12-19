// Mini-remplaçant de vitest (describe/it/expect) pour exécuter les tests sans npm install.
import { isDeepStrictEqual, inspect } from "node:util";
const tests = []; let prefix = [];
export function describe(nom, fn) { prefix.push(nom); fn(); prefix.pop(); }
export function it(nom, fn) { tests.push({ nom: [...prefix, nom].join(" > "), fn }); }
export const test = it;
function fail(msg) { throw new Error(msg); }
export function expect(v) {
  const m = (neg) => ({
    toBe: (e) => { if (Object.is(v, e) === neg) fail(`${inspect(v)} ${neg?"ne doit pas être":"devrait être"} ${inspect(e)}`); },
    toEqual: (e) => { if (isDeepStrictEqual(v, e) === neg) fail(`${inspect(v)} vs ${inspect(e)}`); },
    toBeCloseTo: (e, d = 2) => { const ok = Math.abs(v - e) < Math.pow(10, -d) / 2; if (ok === neg) fail(`${v} ~ ${e} (${d})`); },
    toBeGreaterThan: (e) => { if ((v > e) === neg) fail(`${v} > ${e}`); },
    toBeLessThan: (e) => { if ((v < e) === neg) fail(`${v} < ${e}`); },
  });
  const o = m(false); o.not = m(true); return o;
}
globalThis.__lancer = async () => {
  let ok = 0, ko = 0;
  for (const t of tests) { try { await t.fn(); ok++; console.log("  OK  " + t.nom); } catch (e) { ko++; console.log("  ÉCHEC " + t.nom + " : " + e.message); } }
  console.log(`${ok} réussis, ${ko} échoués, ${tests.length} au total`); process.exitCode = ko ? 1 : 0;
};
