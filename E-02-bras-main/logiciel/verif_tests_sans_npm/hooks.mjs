const shim = new URL("./vitest-shim.mjs", import.meta.url).href;
export async function resolve(spec, ctx, next) {
  if (spec === "vitest") return { url: shim, shortCircuit: true };
  if (spec.startsWith("./") && !/\.[a-z]+$/.test(spec)) { try { return await next(spec + ".ts", ctx); } catch {} }
  return next(spec, ctx);
}
