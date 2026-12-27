// Loops at random with values next to the limits of the gate, compared with BigInt.
//   node pruebas/azar_puerta.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const near = () => { const p = pick([0, 3, 20, 29, 30, 31, 52, 57, 58, 59, 60, 61, 62, 63, 64, 90]); const v = (1n << BigInt(p)) + BigInt(rnd(9) - 4); return rnd(2) ? v : -v; };
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const div = (a, b) => a / b, OPS = { BJ: (a, b) => a + b, JB: (a, b) => a - b, BO: (a, b) => a * b };
let lines = 0;
for (let p = 0; p < N; p++) {
  const src = [], out = [], fns = [];
  for (let f = 0; f < 6; f++) {
    const way = rnd(3), names = ['i', 'n', 't', 'u', 'k'];
    const atom = () => rnd(3) ? (v => [v, e => e[v]])(pick(names)) : (c => [`${c}`, () => BigInt(c)])(rnd(12) - 5 < 0 ? 2 : 1 + rnd(1e6));
    const expr = d => { if (!d || !rnd(3)) return atom();
      if (!rnd(4)) { const a = expr(d - 1), m = 1 + rnd(1000), o = pick(['OJ', 'JO']); return [`(${a[0]}) ${o} ${m}`, e => o === 'OJ' ? a[1](e) % BigInt(m) : div(a[1](e), BigInt(m))]; }
      const a = expr(d - 1), b = expr(d - 1), o = pick(['BJ', 'JB', 'BO']); return [`(${a[0]}) ${o} (${b[0]})`, e => OPS[o](a[1](e), b[1](e))]; };
    const step = 1 + rnd(way ? 3 : 1), body = [], run = [];
    const sentence = () => { const v = pick(['t', 'u']), x = expr(2), k = rnd(5);
      if (k < 3) { const o = pick(['BJ', 'JB']); return [`Z ${v} ${v} ${o} (${x[0]}) A`, e => { e[v] = OPS[o](e[v], x[1](e)); }]; }
      if (k === 3) return [`Z ${v} (${x[0]}) OJ 1000003 A`, e => { e[v] = x[1](e) % 1000003n; }];
      return [`Z w ${x[0]} A Z ${v} ${v} BJ w A`, e => { e[v] += x[1](e); }]; };
    const move = [`Z i i ${way === 1 ? 'BJ' : 'JB'} ${step} A`, e => { e.i += way === 1 ? BigInt(step) : -BigInt(step); }];
    const all = Array.from({ length: 1 + rnd(3) }, sentence); all.splice(rnd(all.length + 1), 0, move);
    if (!rnd(3)) { const s = sentence(), c = expr(1); all.push([`S (${c[0]}) H< n T ${s[0]} TAA`, e => { if (c[1](e) < e.n) s[1](e); }]); }
    const eq = rnd(2), cond = way === 0 ? 'i' : way === 1 ? `i H<${eq ? '=' : ''} n` : `i H>${eq ? '=' : ''} n`;
    src.push(`M f${f}`, 'L i INT, n INT, t INT, u INT, k INT A', 'Z w 0 A', `G ${cond}`, ...all.map(s => s[0]), 'TAA', 'V i, t, u A', 'TAG i A');
    fns.push(e => { while (way === 0 ? e.i !== 0n : way === 1 ? (eq ? e.i <= e.n : e.i < e.n) : (eq ? e.i >= e.n : e.i > e.n)) for (const s of all) s[1](e);
      out.push(`${e.i} ${e.t} ${e.u}`); });
    fns[f].way = way;
  }
  src.push('M principal', 'Z z 0 A');
  for (let c = 0; c < 48; c++) {
    const f = rnd(6), way = fns[f].way, turns = BigInt(rnd(12)), n = near();
    const i = way === 0 ? turns : way === 1 ? n - turns : n + turns;
    const e = { i, n, t: near(), u: near(), k: near() };
    src.push(`Z z MI f${f}(${e.i}, ${e.n}, ${e.t}, ${e.u}, ${e.k}) A`); fns[f](e);
  }
  src.push('TGA');
  const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' });
  if (c.status) { console.log('MAL', file, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000 }), got = r.stdout.replace(/\r/g, '').trim().split('\n');
  const bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status) { console.log('MAL', file, 'salida', bad + 1, 'quiero', out[bad], 'dio', got[bad], r.status); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones`);
