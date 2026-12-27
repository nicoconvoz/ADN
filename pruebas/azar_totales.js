// Programas al azar con bucles que suman decimales, contra un modelo en fracciones exactas de JavaScript
// uso: node azar_totales.js [programas] [semilla] [compilador]
const { execFileSync, spawnSync } = require('child_process'), fs = require('fs'), os = require('os'), path = require('path');
const N = +process.argv[2] || 40, SEED = +process.argv[3] || 1, ADN = process.argv[4] || path.join(__dirname, '../compilador/adn.exe');
let s = SEED * 2654435761 >>> 0;
const rnd = n => { s ^= s << 13; s >>>= 0; s ^= s >>> 17; s ^= s << 5; s >>>= 0; return s % n; };
const pick = a => a[rnd(a.length)];
const gcd = (a, b) => { a = a < 0n ? -a : a; while (b) [a, b] = [b, a % b]; return a; };
const F = (n, d = 1n) => { if (d < 0n) { n = -n; d = -d; } const g = gcd(n, d) || 1n; return [n / g, d / g]; };
const add = (a, b) => F(a[0] * b[1] + b[0] * a[1], a[1] * b[1]), mul = (a, b) => F(a[0] * b[0], a[1] * b[1]), neg = a => [-a[0], a[1]];
const DENS = [2n, 3n, 4n, 5n, 7n, 10n, 100n, 97n, 1000n, 2147483648n, 1000000007n, 1099511627776n, 1350851717672992089n, 2305843009213693951n, 2305843009213693952n, 18446744073709551617n];
const NUMS = [0n, 1n, 1n, 2n, 3n, 7n, 12n, 2305843009213693951n, 2305843009213693952n, 9223372036854775808n, 1180591620717411303424n];
const lit = v => (v[0] < 0n ? '(JB ' : '(') + `(DEC ${v[0] < 0n ? -v[0] : v[0]}) JO ${v[1]})`;
const literal = () => { const v = F(rnd(3) ? BigInt(rnd(200)) : pick(NUMS), rnd(3) ? DENS[rnd(9)] : pick(DENS)); return rnd(4) ? v : neg(v); };

// una expresión sin los totales: texto y su valor según las variables
function expr(vars, depth) {
  const k = rnd(depth ? 7 : 4);
  if (k === 0) { const v = literal(); return [lit(v), () => v]; }
  if (k === 1) { const n = rnd(50); return [`${n}`, () => F(BigInt(n))]; }
  if (k === 2) { const n = rnd(500); return [`${(n / 100).toFixed(2)}`, () => F(BigInt(n), 100n)]; }
  if (k === 3) { const v = pick(vars); return [v, e => e[v]]; }
  const [a, f] = expr(vars, depth - 1), [b, g] = expr(vars, depth - 1);
  if (k === 4) return [`(${a} BJ ${b})`, e => add(f(e), g(e))];
  if (k === 5) return [`(${a} JB ${b})`, e => add(f(e), neg(g(e)))];
  return [`(${a} BO ${b})`, e => mul(f(e), g(e))];
}
function program() {
  const out = [], totals = ['t', 'u', 'w'], env = {}; let id = 0;
  const put = (d, l) => out.push('    '.repeat(d) + l);
  put(0, 'M principal');
  for (const t of totals) { const v = rnd(2) ? F(0n) : literal(); put(0, `Z ${t} DEC 0 BJ ${lit(v)} A`); env[t] = v; }
  const want = [];
  const show = v => v[1] === 1n ? `${v[0]}` : `${v[0]}/${v[1]}`;
  // cada sentencia: escribe su texto una vez y devuelve cómo se ejecuta
  function block(d, vars, size) {
    const run = [];
    for (let q = 0; q < size; q++) {
      const k = rnd(d > 2 ? 6 : 10), t = pick(totals);
      if (k < 5) {
        const minus = rnd(3) === 0, [a, f] = expr(vars, 2), [b, g] = rnd(2) ? expr(vars, 1) : [null, () => F(0n)], bm = rnd(2);
        put(d, `Z ${t} ${t} ${minus ? 'JB' : 'BJ'} ${a}${b ? (bm ? ' JB ' : ' BJ ') + b : ''} A`);
        run.push(e => { let x = f(e); if (minus) x = neg(x); const y = g(e); e[t] = add(add(e[t], x), bm ? neg(y) : y); });
      } else if (k === 5) {                                 // se lee, o se escribe de otra manera
        const u = pick(totals), how = rnd(4);
        if (how === 0) { put(d, `Z ${t} ${u} BJ 0.5 A`); run.push(e => { e[t] = add(e[u], F(1n, 2n)); }); }
        else if (how === 1) { put(d, `Z ${t} ${t} BJ ${u} BO 0.5 A`); run.push(e => { e[t] = add(e[t], mul(e[u], F(1n, 2n))); }); }
        else if (how === 2) { put(d, `S ${t} H> 40 T Z ${t} ${t} JB 39.5 A TAA`); run.push(e => { if (e[t][0] > 40n * e[t][1]) e[t] = add(e[t], F(-79n, 2n)); }); }
        else { put(d, `Z ${t} ${t} BJ RZ 4 BO 0.25 A`); run.push(e => { e[t] = add(e[t], F(1n, 2n)); }); }
      } else if (k < 8) {
        const c = `i${id++}`, n = pick([0, 1, 2, 3, 5, 9, 60]), up = rnd(2), m = d > 1 ? n % 7 : n;
        put(d, `Z ${c} ${up ? 1 : m} A`); put(d, up ? `G ${c} H<= ${m}` : `G ${c}`);
        const body = block(d + 1, [...vars, c], 1 + rnd(3)); put(d + 1, `Z ${c} ${c} ${up ? 'BJ' : 'JB'} 1 A`); put(d, 'TAA');
        run.push(e => { for (let q = 0; q < m; q++) { e[c] = F(BigInt(up ? q + 1 : m - q)); body(e); } });
      } else if (vars.length) {
        const v = pick(vars), m = 2 + rnd(3), r = rnd(m); put(d, `S ${v} OJ ${m} H== ${r} T`);
        const a = block(d + 1, vars, 1 + rnd(2)); put(d, 'Y'); const b = block(d + 1, vars, 1); put(d, 'TAA');
        run.push(e => (e[v][0] % BigInt(m) === BigInt(r) ? a : b)(e));
      }
    }
    return e => { for (const f of run) f(e); };
  }
  put(0, 'Z k 3 A'); env.k = F(3n);
  for (let q = 0; q < 6; q++) {
    block(0, ['k'], 2)(env);
    // los numeradores y denominadores salen con cuentas del lenguaje, no como se muestran
    for (const t of totals) { const v = env[t]; put(0, `V ${t} BO ${v[1]} H== ${v[0] < 0n ? `(JB ${-v[0]})` : v[0]} A`); want.push(['si', `${t} = ${show(v)}`]); }
  }
  put(0, 'TGA');
  return [out.join('\n') + '\n', want];
}
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')); let lines = 0, bad = 0;
for (let p = 0; p < N && !bad; p++) {
  const [src, want] = program(), a = path.join(dir, 'p.adn'), x = path.join(dir, 'p.exe'); fs.writeFileSync(a, src);
  const c = spawnSync(ADN, [a, x], { encoding: 'utf8' });
  if (c.status) { bad = 1; console.log('MAL', a, 'no compila:', c.stderr || c.stdout); break; }
  const r = spawnSync(x, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28 }), got = r.stdout.trim().split(/\r?\n/);
  for (let q = 0; q < want.length; q++) { lines++; if (got[q] !== want[q][0]) { bad = 1; console.log('MAL', a, 'renglón', q + 1, want[q][1].slice(0, 200), 'dio', got[q], r.stderr); break; } }
}
if (!bad) { fs.rmSync(dir, { recursive: true, force: true }); console.log(`bien: ${N} programas, ${lines} totales`); }
process.exit(bad);
