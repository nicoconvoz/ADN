// Remainders of numbers that move with a loop, at random, compared with BigInt.
//   node pruebas/azar_restos.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const wide = () => { const v = (1n << BigInt(pick([0, 2, 5, 10, 20, 29, 30, 31, 40, 58, 59, 60, 61, 62, 70]))) + BigInt(rnd(9) - 4); return rnd(3) ? v : -v; };
const OPS = { BJ: (a, b) => a + b, JB: (a, b) => a - b, BO: (a, b) => a * b };
let lines = 0;
for (let p = 0; p < N; p++) {
  const src = [], fns = [], out = [];
  for (let f = 0; f < 6; f++) {
    const way = rnd(3), step = way ? 1 + rnd(4) : 1, eq = rnd(2);
    const atom = () => { const k = rnd(6); if (k === 5) { const v = pick(['t', 'u']); return [v, e => e[v]]; } if (k < 2) return ['i', e => e.i]; if (k === 2) return ['k', e => e.k]; if (k === 3) return ['m', e => e.m]; const c = rnd(3000) - 500; return [`${c}`, () => BigInt(c)]; };
    const flat = d => { if (!d || !rnd(4)) return atom(); const a = flat(d - 1), b = flat(d - 1), o = pick(['BJ', 'BJ', 'JB', 'BO']); return [`(${a[0]} ${o} ${b[0]})`, e => OPS[o](a[1](e), b[1](e))]; };
    const rest = () => { const a = flat(2), d = pick([1, 2, 3, 5, 7, 8, 10, 12, 97, 1000, 1000003, 536870911, 536870912, 2 ** 31]); const b = rnd(3) ? null : atom();
      return b ? [`${a[0]} BO ${b[0]} OJ ${d}`, e => (a[1](e) * b[1](e)) % BigInt(d)] : [`${a[0]} OJ ${d}`, e => a[1](e) % BigInt(d)]; };
    const sentence = () => { const r = rest(), k = rnd(7), c = rnd(4), q = rest(), v = pick(['t', 'u']);
      if (k === 0) return [`S ${r[0]} H== 0 T Z ${v} ${v} BJ 1 A TAA`, e => { if (r[1](e) === 0n) e[v] += 1n; }];
      if (k === 1) return [`S ${r[0]} P 0 C ${q[0]} H== 0 T Z ${v} ${v} BJ i A Y Z ${v} ${v} JB 1 A TAA`, e => { e[v] += r[1](e) !== 0n && q[1](e) === 0n ? e.i : -1n; }];
      if (k === 2) return [`S ${r[0]} H== ${c} T Z ${v} ${v} BJ 3 A Y Z ${v} ${v} BJ ${q[0]} A TAA`, e => { e[v] += r[1](e) === BigInt(c) ? 3n : q[1](e); }];
      if (k === 3) return [`Z ${v} (${v} BO 3 BJ ${r[0]}) OJ 10007 A`, e => { e[v] = (e[v] * 3n + r[1](e)) % 10007n; }];
      if (k === 4) return [`Z ${v} ${r[0]} BO 2 BJ ${q[0]} JB ${r[0]} A`, e => { e[v] = r[1](e) * 2n + q[1](e) - r[1](e); }];
      if (k === 5) return [`U ${r[0]} X 0 Z t t BJ 1 A X 1, 2 Z u u BJ 1 A DE Z t t BJ 2 A TAA`, e => { const x = r[1](e); if (x === 0n) e.t += 1n; else if (x === 1n || x === 2n) e.u += 1n; else e.t += 2n; }];
      return [`Z ${v} ${v} BJ ${r[0]} A`, e => { e[v] += r[1](e); }]; };
    const all = Array.from({ length: 1 + rnd(3) }, sentence); all.splice(rnd(all.length + 1), 0, [`Z i i ${way === 1 ? 'BJ' : 'JB'} ${step} A`, e => { e.i += BigInt(way === 1 ? step : -step); }]);
    const cond = way === 0 ? 'i' : way === 1 ? `i H<${eq ? '=' : ''} n` : `i H>${eq ? '=' : ''} n`;
    src.push(`M f${f}`, 'L i INT, n INT, k INT, m INT A', 'Z t 0 A', 'Z u 0 A', `G ${cond}`, ...all.map(s => s[0]), 'TAA', 'V i, t, u A', 'TAG i A');
    const go = e => { while (way === 0 ? e.i !== 0n : way === 1 ? (eq ? e.i <= e.n : e.i < e.n) : (eq ? e.i >= e.n : e.i > e.n)) for (const s of all) s[1](e); out.push(`${e.i} ${e.t} ${e.u}`); };
    go.way = way; go.step = BigInt(step); fns.push(go);
  }
  src.push('M principal', 'Z z 0 A');
  for (let c = 0; c < 48; c++) {
    const f = rnd(6), g = fns[f], turns = BigInt(rnd(pick([4, 60]))) * g.step, n = rnd(2) ? BigInt(rnd(200) - 100) : wide();
    const i = g.way === 0 ? turns : g.way === 1 ? n - turns : n + turns, e = { i, n, k: rnd(2) ? BigInt(rnd(20) - 9) : wide(), m: rnd(2) ? BigInt(rnd(2000)) : wide(), t: 0n, u: 0n };
    src.push(`Z z MI f${f}(${e.i}, ${e.n}, ${e.k}, ${e.m}) A`); g(e);
  }
  src.push('TGA');
  const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' });
  if (c.status) { console.log('MAL', file, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000 }), got = r.stdout.replace(/\r/g, '').trim().split('\n');
  const bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status) { console.log('MAL', file, 'salida', bad + 1, 'quiero', out[bad], 'dio', got[bad], r.status, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones`);
