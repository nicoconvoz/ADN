// Whole matrices of decimals at random, mixed with ones of integers, against a model with two integers of any size. One
// program in three has roots: there each result is compared with the same operation written place by place.
//   node pruebas/azar_matrices_decimales.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 60); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const abs = x => x < 0n ? -x : x, gcd = (a, b) => { a = abs(a); while (b) [a, b] = [b, a % b]; return a; };
const fr = (n, d = 1n) => { if (d < 0n) { n = -n; d = -d; } const g = gcd(n, d) || 1n; return [n / g, d / g]; };
const ops = { BJ: (a, b) => fr(a[0] * b[1] + b[0] * a[1], a[1] * b[1]), JB: (a, b) => fr(a[0] * b[1] - b[0] * a[1], a[1] * b[1]), BO: (a, b) => fr(a[0] * b[0], a[1] * b[1]),
  JO: (a, b, t) => t === 'INT' ? fr(a[0] / b[0]) : fr(a[0] * b[1], a[1] * b[0]), OJ: (a, b) => fr((a[0] * b[1]) % (b[0] * a[1]), a[1] * b[1]) };
const show = ([n, d]) => { const s = n < 0n ? '-' : ''; n = abs(n); if (d === 1n) return s + n; let e = d, two = 0, five = 0; while (e % 2n === 0n) { e /= 2n; two++; } while (e % 5n === 0n) { e /= 5n; five++; }
  const pre = Math.max(two, five); let rep = 0; if (e > 1n) { let r = 1n; do { rep++; r = r * 10n % e; } while (r !== 1n && pre + rep <= 40); if (pre + rep > 40) return `${s}${n}/${d}`; }
  const g = String(n % d * 10n ** BigInt(pre + rep) / d).padStart(pre + rep, '0'); return `${s}${n / d}.${g.slice(0, pre)}${rep ? `(${g.slice(pre)})` : ''}`; };
const lit = ([n, d]) => { const s = n < 0n ? `JB ${-n}` : `${n}`; return d === 1n ? s : `(DEC (${s}) JO ${d})`; };
const both = (a, b) => a === 'DEC' || b === 'DEC' ? 'DEC' : 'INT';
const FEW = [2n, 4n, 5n, 10n, 100n], ODD = [3n, 7n, 9n, 11n, 13n, 21n], HUGE = [2n ** 61n - 1n, 10n ** 18n, 3n ** 38n, 2n ** 40n, 10n ** 25n, 1000000007n, 2n ** 64n + 1n, 2n ** 31n];
const F = n => 'F' + ['I', 'II', 'III'][n - 1], vol = d => d.reduce((a, b) => a * b, 1);
let lines = 0, checks = 0;
for (let p = 0; p < N; p++) {
  const roots = p % 3 === 2, vars = [], src = ['M doble', 'L m FII DEC A', 'TAG m BJ m A', 'M elige', 'L m FII INT, x INT A', 'S x H< 1 T TAG m A TAA', 'TAG m JO 2.5 A', 'M principal', 'Z malas 0 A'], out = []; let id = 0;
  const below = pick([FEW, FEW, ODD, [...FEW, ...ODD], [...FEW, ...HUGE]]), D = [1 + rnd(6), 1 + rnd(6), 1 + rnd(6)];
  const num = t => { const q = rnd(40), n = q === 0 ? pick([2n ** 61n - 1n, -(2n ** 61n), 2n ** 80n, 2n ** 31n, -(2n ** 63n)]) : q < 8 ? 0n : BigInt(rnd(401) - 200); return fr(n, t === 'DEC' && rnd(5) ? pick(below) : 1n); };
  const say = m => { const c = m.dims[m.dims.length - 1]; for (let i = 0; i < m.v.length; i += c) { if (i && m.dims.length === 3 && i % (c * m.dims[1]) === 0) out.push(''); out.push(m.v.slice(i, i + c).map(show).join(' ')); } };
  const at = (i, dims) => { const c = []; for (let d = dims.length - 1; d >= 0; d--) { c.unshift(i % dims[d] + 1); i = Math.floor(i / dims[d]); } return dims.length === 1 ? c[0] : `(${c.join(', ')})`; };
  const make = () => { const n = pick([1, 2, 2, 2, 3]), dims = Array.from({ length: n }, () => pick(D)), t = rnd(3) ? 'DEC' : 'INT', name = `m${id++}`; let v;
    const root = () => roots && t === 'DEC' && !rnd(3) ? `RZ ${pick([2, 3, 5, 8])}` : null, word = x => root() ?? lit(x);
    if (rnd(2)) { v = Array.from({ length: vol(dims) }, () => num(t)); if (t === 'DEC') v[0] = fr(1n, 2n);
      const w = (d, k) => d === n - 1 ? v.slice(k * dims[d], (k + 1) * dims[d]).map((x, i) => k + i === 0 ? lit(x) : `(${word(x)})`).join(' ') : Array.from({ length: dims[d] }, (_, i) => `(${w(d + 1, k * dims[d] + i)})`).join(' '); src.push(`${F(n)} ${name} ${w(0, 0)} A`); }
    else { const def = rnd(2) ? fr(0n) : num(t); v = Array(vol(dims)).fill(def); src.push(`${F(n)} ${name} (${dims.join(', ')}) Z ${t === 'DEC' ? 'DEC ' : ''}(${lit(def)}) A`);
      for (let k = rnd(vol(dims) * (rnd(2) ? 1 : 0) + 3); k; k--) { const i = rnd(v.length); v[i] = num(t); src.push(`FZ ${name} ${at(i, dims)} ${word(v[i])} A`); } }
    vars.push({ name, dims, t, v }); };
  const same = (a, b) => a.dims.join() === b.dims.join();
  const mul = (a, b) => { const [n, m] = a.dims, c = b.dims[1], v = Array(n * c).fill(fr(0n)); for (let i = 0; i < n; i++) for (let j = 0; j < c; j++) { let s = fr(0n); for (let k = 0; k < m; k++) s = ops.BJ(s, ops.BO(a.v[i * m + k], b.v[k * c + j])); v[i * c + j] = s; } return { dims: [n, c], t: both(a.t, b.t), v }; };
  const step = a => { // one operation on a = { text, dims, t, v } -> the same, and how each place is worked out alone
    const q = rnd(10);
    if (q < 3) { const o = pick(vars.filter(m => same(m, a))) ?? a, s = pick(['BJ', 'JB']), n = o.text ?? o.name; return { text: `(${a.text} ${s} ${n})`, dims: a.dims, t: both(a.t, o.t), v: a.v.map((x, i) => ops[s](x, o.v[i])), one: i => `LF ${a.text} ${i} ${s} LF ${n} ${i}` }; }
    if (q < 7 && a.dims.length === 2) { const o = pick(vars.filter(m => m.dims.length === 2 && m.dims[0] === a.dims[1])); if (o) return { ...mul(a, o), text: `(${a.text} BO ${o.name})`, sum: [a.text, o.name, a.dims[1]] }; }
    if (q === 7) return { ...a, text: `(JB ${a.text})`, v: a.v.map(x => ops.BO(x, fr(-1n))), one: i => `JB LF ${a.text} ${i}` };
    const t = rnd(2) ? 'DEC' : 'INT'; let x = num(t); if (!x[0]) x = fr(3n); const code = `(${t === 'DEC' ? 'DEC ' : ''}(${lit(x)}))`;
    if (q === 8) return { text: `(${code} BO ${a.text})`, dims: a.dims, t: both(a.t, t), v: a.v.map(y => ops.BO(x, y)), one: i => `${code} BO LF ${a.text} ${i}` };
    const s = pick(['JO', 'JO', 'OJ', 'BO']); return { text: `(${a.text} ${s} ${code})`, dims: a.dims, t: both(a.t, t), v: a.v.map(y => ops[s](y, x, both(a.t, t))), one: i => `LF ${a.text} ${i} ${s} ${code}` }; };
  for (let k = 5 + rnd(4); k; k--) make();
  const large = v => v.some(x => String(x[0]).length + String(x[1]).length > 300);
  for (let s = 0; s < 12; s++) { const m = pick(vars); let e = { ...m, text: m.name };
    if (roots) { // one operation, and the same place by place
      e = step(e); if (!e.one && !e.sum) continue; const n = `r${id++}`; src.push(`Z ${n} ${e.text} A`); const names = [];
      const sizes = e.dims.map((_, i) => { const k = `c${id++}`; src.push(`Z ${k} 1 A`); names.push(k); return `${k} H<= ${e.dims[i]}`; }), i = names.length === 1 ? `(${names[0]})` : `(${names.join(', ')})`;
      src.push(`G ${sizes.join(', ')}`);
      if (e.sum) { const [a, b, mid] = e.sum, k = `c${id++}`; src.push(`Z t DEC 0 A`, `Z ${k} 1 A`, `G ${k} H<= ${mid}`, `Z t t BJ LF ${a} (${names[0]}, ${k}) BO LF ${b} (${k}, ${names[1]}) A`, `Z ${k} ${k} BJ 1 A`, 'TAA', `S LF ${n} ${i} P t T Z malas malas BJ 1 A TAA`); }
      else src.push(`S LF ${n} ${i} P (${e.one(i)}) T Z malas malas BJ 1 A TAA`);
      if (names.length === 1) src.push(`Z ${names[0]} ${names[0]} BJ 1 A`);
      src.push('TAA', 'V malas A'); out.push('0'); checks += vol(e.dims); continue; }
    if (rnd(3)) { // one place at a time, in and out of the common denominator
      for (let k = 1 + rnd(4); k; k--) { const i = rnd(m.v.length), x = num(m.t); if (rnd(3)) { src.push(`FZ ${m.name} ${at(i, m.dims)} ${lit(x)} A`); m.v = m.v.slice(); m.v[i] = x; } else { const j = rnd(m.v.length); src.push(`V LF ${m.name} ${at(j, m.dims)}, LF ${m.name} ${at(i, m.dims)} BJ LF ${m.name} ${at(j, m.dims)} A`); out.push(`${show(m.v[j])} ${show(ops.BJ(m.v[i], m.v[j]))}`); } }
      e = { ...m, text: m.name }; }
    for (let k = 1 + rnd(3); k; k--) { const f = step(e); if (large(f.v)) break; e = f; }
    const q = rnd(7), t = { dims: e.dims, t: e.t, v: e.v };
    if (q < 2) { src.push(`V ${e.text} A`); say(e); }
    else if (q === 2) { const name = `m${id++}`; src.push(`Z ${name} ${e.text} A`, `V ${name} A`); vars.push({ name, ...t }); say(e); }
    else if (q === 3) { const o = pick(vars.filter(x => same(x, e) && (x.t === 'DEC' || e.t === 'INT'))); if (o) { src.push(`Z ${o.name} ${e.text} A`, `V ${o.name} A`); o.v = e.v; say(o); } }
    else if (q === 4) { const o = pick(vars.filter(x => x.dims.length === 2)); if (o) { src.push(`V MI doble (${o.name}) A`); say({ ...o, v: o.v.map(x => ops.BJ(x, x)) }); } }
    else if (q === 5) { const o = pick(vars.filter(x => x.dims.length === 2 && x.t === 'INT')); if (o) { const x = rnd(2); src.push(`V MI elige (${o.name}, ${x}) A`); say({ ...o, v: x ? o.v.map(y => ops.JO(y, fr(5n, 2n), 'DEC')) : o.v }); } }
    else { // a loop that adds, long enough for the shortcuts
      const o = pick(vars.filter(x => x.t === 'DEC')), b = o && pick(vars.filter(x => same(x, o) && x !== o)), n = rnd(2) ? 60 : rnd(5), k = `i${id++}`, w = rnd(2); if (!b) continue;
      src.push(`Z ${k} 1 A`, `G ${k} H<= ${n}`, `Z ${o.name} ${o.name} BJ ${w ? `${k} BO ` : ''}${b.name} A`, `Z ${k} ${k} BJ 1 A`, 'TAA', `V ${o.name} A`); const c = fr(BigInt(w ? n * (n + 1) / 2 : n)); o.v = o.v.map((x, i) => ops.BJ(x, ops.BO(c, b.v[i]))); say(o); } }
  if (!roots) { // a list that grows and shrinks between operations
    let v = [fr(1n, 2n), num('DEC')]; src.push(`F l ${v.map(x => `(${lit(x)})`).join(' ')} A`);
    for (let k = 12; k; k--) { const q = rnd(6), x = num('DEC'), t = x[0] ? x : fr(5n, 4n);
      if (q < 3) { src.push(`FB l ${lit(x)} A`); v.push(x); } else if (q === 3 && v.length > 1) { src.push('FJ l A'); v.pop(); }
      else if (q === 4) { src.push(`Z l l ${k & 1 ? 'JO' : 'BO'} (${lit(t)}) A`); v = v.map(y => ops[k & 1 ? 'JO' : 'BO'](y, t, 'DEC')); } else { src.push('Z l l BJ l A'); v = v.map(y => ops.BJ(y, y)); }
      src.push('V l A'); out.push(v.map(show).join(' ')); if (large(v)) break; } }
  src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status !== 0) { console.log('MAL', file, 'salida', bad + 1, 'quiero', (out[bad] ?? '').slice(0, 120), 'dio', (got[bad] ?? '').slice(0, 120), r.status, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones, ${checks} lugares con raíces`);
