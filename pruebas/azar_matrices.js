// Whole lists and matrices at random (dense, sparse, big numbers), compared with BigInt.
//   node pruebas/azar_matrices.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const EDGES = [2n ** 61n - 1n, -(2n ** 61n), 2n ** 60n, 2n ** 31n, 2n ** 31n - 1n, -(2n ** 31n), 2n ** 29n, -(2n ** 29n), 2n ** 29n - 1n, 2n ** 80n, -(2n ** 130n), 2n ** 30n];
// A whole matrix around one size, so the gate of the product and the additions side by side meet their edges
let near = 0; const WIDTHS = [28, 29, 30, 31, 32, 45, 59, 60, 61];
const val = big => { if (near) { const v = 2n ** BigInt(near) - BigInt(rnd(3)); return rnd(4) ? (near === 61 ? v - 1n : v) : -v; }  const q = rnd(big ? 6 : 40); return q === 0 ? pick(EDGES) + BigInt(rnd(3) - 1) : q === 1 && big ? BigInt(rnd(1e6)) * BigInt(rnd(1e6)) * BigInt(rnd(1e6)) : BigInt(rnd(2001) - 1000); };
const lit = v => v < 0n ? `JB ${-v}` : `${v}`, OPS = { BJ: (a, b) => a + b, JB: (a, b) => a - b, BO: (a, b) => a * b, JO: (a, b) => a / b, OJ: (a, b) => a % b };
let lines = 0;
for (let p = 0; p < N; p++) {
  const vars = [], src = ['M doble', 'L m FII INT A', 'TAG m BJ m A', 'M principal'], out = []; let id = 0;
  const vol = d => d.reduce((a, b) => a * b, 1), D = [1 + rnd(9), 1 + rnd(9), 1 + rnd(9)];
  const show = m => { const c = m.dims[m.dims.length - 1]; for (let i = 0; i < m.v.length; i += c) { if (i && m.dims.length === 3 && i % (c * m.dims[1]) === 0) out.push(''); out.push(m.v.slice(i, i + c).join(' ')); } };
  const make = () => { // a literal, or a grid with a few places written
    const n = 1 + rnd(3), dims = n === 1 ? [pick(D)] : Array.from({ length: n }, () => pick(D)), big = !rnd(3), name = `m${id++}`, F = 'F' + ['', 'I', 'II', 'III'][n];
    near = rnd(2) ? pick(WIDTHS) : 0;
    let v; if (rnd(2)) { v = Array.from({ length: vol(dims) }, () => val(big));
      const w = (d, at) => d === n - 1 ? v.slice(at * dims[d], (at + 1) * dims[d]).map(x => x < 0n ? `(${lit(x)})` : lit(x)).join(' ') : Array.from({ length: dims[d] }, (_, i) => `(${w(d + 1, at * dims[d] + i)})`).join(' '); src.push(`${F} ${name} ${w(0, 0)} A`); }
    else { const def = rnd(2) ? 0n : val(big); v = Array(vol(dims)).fill(def); src.push(`${F} ${name} (${dims.join(', ')}) Z ${lit(def)} A`);
      for (let k = rnd(vol(dims) * (rnd(2) ? 1 : 0) + 3); k; k--) { let i = rnd(v.length), c = [], x = val(big); v[i] = x; for (let d = n - 1; d >= 0; d--) { c.unshift(i % dims[d] + 1); i = Math.floor(i / dims[d]); } src.push(`FZ ${name} ${n === 1 ? c[0] : `(${c.join(', ')})`} ${lit(x)} A`); } }
    near = 0; vars.push({ name, dims, v }); };
  const same = (a, b) => a.dims.join() === b.dims.join();
  const expr = d => { // [text, dims, values]
    if (!d || !rnd(4)) { const m = pick(vars); return [m.name, m.dims, m.v]; }
    const a = expr(d - 1), q = rnd(9);
    if (q < 3) { const o = pick(vars.filter(m => m.dims.join() === a[1].join())), k = rnd(3) ? null : a, s = pick(['BJ', 'JB']), b = k ?? (o ? [o.name, o.dims, o.v] : a); return [`(${a[0]} ${s} ${b[0]})`, a[1], a[2].map((x, i) => OPS[s](x, b[2][i]))]; }
    if (q < 6 && a[1].length === 2) { const o = pick(vars.filter(m => m.dims.length === 2 && m.dims[0] === a[1][1])); if (o) { const [n, m] = a[1], c = o.dims[1], v = Array(n * c).fill(0n); for (let i = 0; i < n; i++) for (let k = 0; k < m; k++) for (let j = 0; j < c; j++) v[i * c + j] += a[2][i * m + k] * o.v[k * c + j]; return [`(${a[0]} BO ${o.name})`, [n, c], v]; } }
    if (q === 6) return [`(JB ${a[0]})`, a[1], a[2].map(x => -x)];
    if (q === 7) { const x = val(!rnd(3)) || 3n, s = pick(['JO', 'OJ', 'BO']); return [`(${a[0]} ${s} (${lit(x)}))`, a[1], a[2].map(y => OPS[s](y, x))]; }
    const x = val(!rnd(3)); return [`((${lit(x)}) BO ${a[0]})`, a[1], a[2].map(y => y * x)]; };
  const mul = (a, b) => { const [n, m] = a.dims, c = b.dims[1], v = Array(n * c).fill(0n); for (let i = 0; i < n; i++) for (let k = 0; k < m; k++) for (let j = 0; j < c; j++) v[i * c + j] += a.v[i * m + k] * b.v[k * c + j]; return v; };
  const common = () => { // two products that share a matrix, first or last, without parentheses
    const two = vars.filter(m => m.dims.length === 2), a = two.length && pick(two); if (!a) return null; const right = rnd(2);
    const os = two.filter(m => right ? m.dims[0] === a.dims[1] : m.dims[1] === a.dims[0]), b = os.length && pick(os), c = b && pick(os.filter(m => same(m, b))); if (!b) return null;
    const s = pick(['BJ', 'JB']), x = right ? mul(a, b) : mul(b, a), y = right ? mul(a, c) : mul(c, a);
    return [right ? `(${a.name} BO ${b.name} ${s} ${a.name} BO ${c.name})` : `(${b.name} BO ${a.name} ${s} ${c.name} BO ${a.name})`, right ? [a.dims[0], b.dims[1]] : [b.dims[0], a.dims[1]], x.map((v, i) => OPS[s](v, y[i]))]; };
  for (let k = 5 + rnd(5); k; k--) make();
  for (let s = 0; s < 14; s++) {
    const e = rnd(4) ? expr(1 + rnd(3)) : common() ?? expr(1), q = rnd(6), m = { dims: e[1], v: e[2] };
    if (q === 0) { src.push(`V ${e[0]} A`); show(m); }
    else if (q === 1) { const name = `m${id++}`; src.push(`Z ${name} ${e[0]} A`, `V ${name} A`); vars.push({ name, ...m }); show(m); }
    else if (q === 2) { const o = pick(vars.filter(x => same(x, m))); if (o) { src.push(`Z ${o.name} ${e[0]} A`); o.v = m.v; src.push(`V ${o.name} A`); show(o); } }
    else if (q === 3) { const o = pick(vars.filter(x => x.dims.length === 2)); if (o) { src.push(`V MI doble (${o.name}) A`); show({ dims: o.dims, v: o.v.map(x => 2n * x) }); } }
    else if (q === 4) { // a loop that adds, long enough for the shortcuts
      const o = pick(vars), b = pick(vars.filter(x => same(x, o))), n = rnd(2) ? 60 : rnd(5), k = `i${id++}`, w = rnd(3); src.push(`Z ${k} 1 A`, `G ${k} H<= ${n}`, `Z ${o.name} ${o.name} BJ ${w ? `${k} BO ` : ''}${b === o ? `${o.name}` : b.name} A`, `Z ${k} ${k} BJ 1 A`, 'TAA', `V ${o.name} A`);
      if (b === o && n > 9) { src.splice(-6); } else { for (let i = 1; i <= n; i++) o.v = o.v.map((x, j) => x + (w ? BigInt(i) : 1n) * (b === o ? x : b.v[j])); show(o); } }
    else { // a table where the order of the products counts
      const sq = vars.filter(x => x.dims.length === 2 && x.dims[0] === x.dims[1]), a = pick(sq), b = a && pick(sq.filter(x => same(x, a))), t = a && pick(sq.filter(x => same(x, a) && x !== a && x !== b)); if (!t) continue;
      const i = `i${id++}`, j = `j${id++}`, c = a.dims[0], r = 33; src.push(`Z ${i} 1 A`, `Z ${j} 1 A`, `G ${i} H<= ${r}, ${j} H<= ${r}`, `Z ${t.name} ${t.name} BJ (${i} BO ${a.name} BJ ${b.name}) BO (${j} BO ${a.name} BJ ${b.name}) A`, 'TAA', `V ${t.name} A`);
      const mul = (x, y) => { const v = Array(c * c).fill(0n); for (let f = 0; f < c; f++) for (let k = 0; k < c; k++) for (let g = 0; g < c; g++) v[f * c + g] += x[f * c + k] * y[k * c + g]; return v; }, S = BigInt(r * (r + 1) / 2), R = BigInt(r);
      const aa = mul(a.v, a.v), ab = mul(a.v, b.v), ba = mul(b.v, a.v), bb = mul(b.v, b.v); t.v = t.v.map((x, q) => x + S * S * aa[q] + R * S * (ab[q] + ba[q]) + R * R * bb[q]); show(t); }
    for (const m of vars) if (m.v.some(x => x > 2n ** 900n || x < -(2n ** 900n))) { src.push(`Z ${m.name} ${m.name} OJ 1000003 A`); m.v = m.v.map(x => x % 1000003n); }
  }
  src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status !== 0) { console.log('MAL', file, 'salida', bad + 1, 'quiero', (out[bad] ?? '').slice(0, 90), 'dio', (got[bad] ?? '').slice(0, 90), r.status, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones`);
