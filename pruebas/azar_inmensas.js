// Grids whose shape does not fit in the processor, at random, against a model that keeps only what was written.
//   node pruebas/azar_inmensas.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')), lit = v => v < 0n ? `(JB ${-v})` : `${v}`;
// Around every edge of the representation: 2^61 (small integer), 2^63 and 2^64 (plain positions), and far away
const SIZES = [1n, 3n, 4n, 1000n, 2n ** 31n, 3037000500n, 2n ** 32n, 2n ** 61n - 1n, 2n ** 61n, 2n ** 62n, 2n ** 63n - 1n, 2n ** 63n, 2n ** 64n, 2n ** 64n + 1n, 10n ** 30n, 2n ** 200n];
const val = () => pick([BigInt(rnd(200) - 100), BigInt(rnd(5)), 2n ** 61n - BigInt(rnd(3)), -(3n ** BigInt(30 + rnd(60)))]);
let lines = 0;
for (let p = 0; p < N; p++) {
  const src = ['M principal'], out = [], vars = []; let id = 0;
  const S = [pick(SIZES), pick(SIZES), pick(SIZES)], pools = new Map();
  const at = n => { const k = String(n); if (!pools.has(k)) pools.set(k, [1n, n, ...Array.from({ length: 4 }, () => { let r = 0n; for (let i = 0; i < 8; i++) r = r << 30n | BigInt(rnd(1 << 23) * 128 + rnd(128)); return r % n + 1n; })]); return pick(pools.get(k)); };
  const coord = d => d.map(at), text = c => c.length === 1 ? `${c[0]}` : `(${c.join(', ')})`, get = (m, c) => m.v.get(c.join()) ?? m.def;
  const put = (m, c, x) => x === m.def ? m.v.delete(c.join()) : m.v.set(c.join(), x);
  const make = dims => { const m = { name: `g${id++}`, dims, def: rnd(3) ? 0n : val(), v: new Map() }; src.push(`F${['', 'I', 'II', 'III'][dims.length]} ${m.name} (${dims.join(', ')}) Z ${lit(m.def)} A`); vars.push(m);
    for (let k = rnd(25); k; k--) write(m); return m; };
  const write = m => { const c = coord(m.dims), x = rnd(4) ? val() : m.def; put(m, c, x); src.push(`FZ ${m.name} ${text(c)} ${lit(x)} A`); };
  const check = m => { for (let k = 0; k < 6; k++) { const had = [...m.v.keys()], c = k < 3 && had.length ? pick(had).split(',').map(BigInt) : coord(m.dims); src.push(`V LF ${m.name} ${text(c)} A`); out.push(get(m, c)); }
    const d = rnd(m.dims.length); src.push(`V FH (${m.name}, ${d + 1}) A`); out.push(m.dims[d]); };
  const together = (a, b, f) => { const r = { dims: a.dims, def: f(a.def, b.def), v: new Map() }; for (const k of new Set([...a.v.keys(), ...b.v.keys()])) put(r, k.split(','), f(a.v.get(k) ?? a.def, b.v.get(k) ?? b.def)); return r; };
  make([S[0], S[1]]); make([S[0], S[1]]); make([S[1], S[2]]); make([S[1], S[2]]); make([S[2], S[0]]); make([pick(SIZES)]); make([S[0], S[1], S[2]]); make([S[0], S[1], S[2]]);
  for (let s = 0; s < 25; s++) {
    const a = pick(vars), q = rnd(6), b = pick(vars.filter(m => m.dims.join() === a.dims.join())); let e, r;
    if (q === 0) { write(a); check(a); continue; }
    if (q === 1) { e = `${a.name} BJ ${b.name}`; r = together(a, b, (x, y) => x + y); }
    if (q === 2) { e = `${a.name} JB ${b.name}`; r = together(a, b, (x, y) => x - y); }
    if (q === 3) { const x = val(); e = `${a.name} BO ${lit(x)}`; r = together(a, a, y => y * x); }
    if (q === 5) { e = a.name; r = { dims: a.dims, def: a.def, v: new Map(a.v) }; }
    if (q === 4) { const m = vars.filter(m => m.dims.length === 2 && m.def === 0n), l = m.length && pick(m), o = l && pick(m.filter(x => x.dims[0] === l.dims[1]).concat(null)); if (!o) continue;
      e = `${l.name} BO ${o.name}`; r = { dims: [l.dims[0], o.dims[1]], def: 0n, v: new Map() };
      for (const [k, x] of l.v) for (const [h, y] of o.v) { const [i, j] = k.split(','), [f, g] = h.split(','); if (j === f) put(r, [i, g], (r.v.get(`${i},${g}`) ?? 0n) + x * y); } }
    const t = rnd(2) ? pick(vars.filter(m => m.dims.join() === r.dims.join()).concat(null)) : null;
    if (t) { src.push(`Z ${t.name} ${e} A`); t.def = r.def; t.v = r.v; check(t); } else { r.name = `g${id++}`; src.push(`Z ${r.name} ${e} A`); vars.push(r); check(r); for (let k = rnd(4); k; k--) { write(r); check(a); } }
  }
  src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => String(x) !== got[i]);
  if (bad >= 0 || r.status !== 0) { console.log('MAL', file, 'salida', bad + 1, 'quiero', String(out[bad]).slice(0, 90), 'dio', (got[bad] ?? '').slice(0, 90), r.status, r.signal, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones`);
