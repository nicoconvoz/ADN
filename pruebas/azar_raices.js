// Roots at random, against a model that knows every prime under them.
//   node pruebas/azar_raices.js [programs] [seed] [compiler]
// One program in three hides squares of primes too large to be found: there only what a value is worth is checked, by
// comparing and by its digits, not how it is written.
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 60); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const abs = x => x < 0n ? -x : x, gcd = (a, b) => { a = abs(a); while (b) [a, b] = [b, a % b]; return a; };
const isqrt = n => { if (n < 2n) return n; let x = 1n << BigInt((n.toString(2).length + 1) >> 1); for (;;) { const y = (x + n / x) >> 1n; if (y >= x) return x; x = y; } };
// fractions [n, d], and values { t: type, m: Map of what is under the root -> its fraction }
const fr = (n, d = 1n) => { if (d < 0n) { n = -n; d = -d; } const g = gcd(n, d) || 1n; return [n / g, d / g]; };
const add = (a, b) => fr(a[0] * b[1] + b[0] * a[1], a[1] * b[1]), mul = (a, b) => fr(a[0] * b[0], a[1] * b[1]);
const value = (list, t = 'DEC') => { const m = new Map(); for (const [r, c] of list) { const s = add(m.get(r) ?? [0n, 1n], c); if (s[0]) m.set(r, s); else m.delete(r); } return { t, m }; };
const num = (n, d = 1n, t = 'DEC') => value([[1n, fr(n, d)]], t), rational = v => [...v.m.keys()].every(r => r === 1n), frac = v => v.m.get(1n) ?? [0n, 1n];
const type = (a, b) => a.t === 'DEC' || b.t === 'DEC' ? 'DEC' : 'INT';
const plus = (a, b) => value([...a.m, ...b.m], type(a, b)), times = (a, b) => value([...a.m].flatMap(([r, c]) => [...b.m].map(([s, d]) => { const g = gcd(r, s); return [r / g * (s / g), mul(mul(c, d), [g, 1n])]; })), type(a, b));
const minus = a => times(a, num(-1n, 1n, 'INT'));
// the inverse: for each prime, times the same number with that root turned around
let primes = [];
const factor = n => { const f = []; for (const p of primes) while (n % p === 0n) { f.push(p); n /= p; } for (let p = 2n; p * p <= n; p++) while (n % p === 0n) { f.push(p); n /= p; } if (n > 1n) f.push(n); return f; };
const root = v => { const [n, d] = frac(v); let out = 1n, under = 1n; for (const p of factor(n * d)) if (under % p === 0n) { under /= p; out *= p; } else under *= p; return value([[under, [out, d]]]); };
const inverse = v => { let up = num(1n); for (;;) { const r = [...v.m.keys()].find(r => r !== 1n); if (!r) { const [n, d] = frac(v); return times(up, num(d, n)); }
  const p = factor(r)[0], other = value([...v.m].map(([r, c]) => [r, r % p ? c : [-c[0], c[1]]])); up = times(up, other); v = times(v, other); } };
const DIGITS = 420n, TEN = 10n ** DIGITS;
const near = v => [...v.m].reduce((s, [r, [n, d]]) => s + (n < 0n ? -1n : 1n) * isqrt(n * n * r * TEN * TEN / (d * d)), 0n);
const cut = (v, k) => { if (rational(v)) { const [n, d] = frac(v); return n * 10n ** BigInt(k) / d; } const x = near(v), e = 10n ** (DIGITS - BigInt(k)); if ((x - 99n) / e !== (x + 99n) / e) throw 'model'; return x / e; };
const sign = v => { if (!v.m.size) return 0; const x = near(v); if (rational(v)) return frac(v)[0] < 0n ? -1 : 1; if (abs(x) < 1000n) throw 'model'; return x < 0n ? -1 : 1; };
const cmp = (a, b) => sign(plus(a, minus(b)));
const over = (a, b) => { if (!b.m.size) throw 'zero'; return type(a, b) === 'INT' ? num(frac(a)[0] / frac(b)[0], 1n, 'INT') : times(a, inverse(b)); };
const rest = (a, b) => { if (!b.m.size) throw 'zero'; const q = cut(times(a, inverse(b)), 0); return { ...plus(a, minus(times(b, num(q)))), t: type(a, b) }; };
const ops = { BJ: plus, JB: (a, b) => plus(a, minus(b)), BO: times, JO: over, OJ: rest };
const holds = { 'H<': c => c < 0, 'H<=': c => c <= 0, 'H>': c => c > 0, 'H>=': c => c >= 0, 'H==': c => c === 0, P: c => c !== 0 };
const showFraction = ([n, d]) => { const s = n < 0n ? '-' : ''; n = abs(n); if (d === 1n) return s + n; let e = d, two = 0, five = 0; while (e % 2n === 0n) { e /= 2n; two++; } while (e % 5n === 0n) { e /= 5n; five++; }
  const pre = Math.max(two, five); let rep = 0; if (e > 1n) { let r = 1n; do { rep++; r = r * 10n % e; } while (r !== 1n && pre + rep <= 40); if (pre + rep > 40) return `${s}${n}/${d}`; }
  const g = String(n % d * 10n ** BigInt(pre + rep) / d).padStart(pre + rep, '0'); return `${s}${n / d}.${g.slice(0, pre)}${rep ? `(${g.slice(pre)})` : ''}`; };
const show = v => [...v.m].sort((a, b) => a[0] < b[0] ? -1 : 1).map(([r, c], i) => { if (r === 1n) return showFraction(c); const [n, d] = c; return `${n < 0n ? '-' : i ? '+' : ''}${abs(n) === 1n ? '' : abs(n)}√${r}${d === 1n ? '' : `/${d}`}`; }).join('') || '0';
const small = v => v.m.size <= 8 && [...v.m].every(([r, c]) => String(r).length + String(c[0]).length + String(c[1]).length < 160);
const SMALL = [2n, 2n, 3n, 5n, 6n, 7n], LARGE = [65537n, 1000003n, 4294967311n, 5000000029n, 1000000000000000003n], isPrime = n => { for (let p = 3n; p * p <= n && p < 100000n; p += 2n) if (n % p === 0n) return false; return true; };
for (const p of LARGE) if (!isPrime(p)) throw `${p} has a divisor`;
let hidden = false, lines = 0, checks = 0;
const under = () => { let n = 1n; for (let i = rnd(3); i >= 0; i--) n *= pick(SMALL); if (rnd(3) === 0) { const f = BigInt(1 + rnd(40)); n *= f * f; }
  if (hidden) { for (const p of primes) for (let k = rnd(4); k > 0; k--) n *= p; } else if (!rnd(4)) n *= pick([primes[0], primes[0] * primes[0]]);
  if (!hidden && !rnd(12)) n *= 10n ** BigInt(2 * rnd(25)); return n; };
const literal = () => { const q = rnd(6); if (q === 0) { const n = BigInt(rnd(20)); return [String(n), num(n, 1n, 'INT')]; }
  if (q === 1) { const n = BigInt(rnd(400)); return [`${n / 100n}.${String(n % 100n).padStart(2, '0')}`, num(n, 100n)]; }
  if (q === 2) { const n = under(), d = BigInt(1 + rnd(30)); return [`(RZ (${n} JO DEC ${d}))`, root(num(n, d))]; }
  const n = under(); return [`(RZ ${n})`, root(num(n))]; };
const leaf = names => names.length && rnd(3) ? (n => ({ code: n, get: e => e[n] }))(pick(names)) : (([code, v]) => ({ code, get: () => v }))(literal());
const tree = (names, depth) => { if (!depth || !rnd(5)) return leaf(names); const q = rnd(16);
  if (q === 0) { const a = tree(names, depth - 1); return { code: `(JB (${a.code}))`, get: e => minus(a.get(e)) }; }
  if (q === 1) { const a = tree(names, depth - 1); return { code: `(INT (${a.code}))`, get: e => num(cut(a.get(e), 0), 1n, 'INT') }; }
  if (q === 2) { const a = tree(names, depth - 1), k = pick([0, 1, 5, 18, 40]); return { code: `(DEC (${a.code}, ${k}))`, get: e => num(cut(a.get(e), k), 10n ** BigInt(k)) }; }
  if (q === 3) { const a = tree(names, depth - 1); return { code: `(${a.code} BO ${a.code})`, get: e => { const v = a.get(e); return times(v, v); } }; }
  if (q === 4) { const f = leaf(names), a = leaf(names), b = leaf(names); return { code: `(${a.code} BO ${f.code} BJ ${b.code} BO ${f.code})`, get: e => plus(times(a.get(e), f.get(e)), times(b.get(e), f.get(e))) }; }
  if (q === 5) { const a = leaf(names), b = leaf(names); return { code: `(RZ (DEC (${a.code} BO ${b.code}, 1) BO DEC (${a.code}, 1) BO DEC (${a.code}, 1) BO DEC (${a.code} BO ${b.code}, 1)))`, get: e => { const x = a.get(e), p = num(cut(times(x, b.get(e)), 1), 10n), y = num(cut(x, 1), 10n), z = times(p, y); return sign(z) < 0 ? minus(z) : z; } }; }
  const o = pick(['BJ', 'BJ', 'JB', 'JB', 'BO', 'BO', 'JO', 'JO', 'OJ']), a = tree(names, depth - 1), b = tree(names, depth - 1);
  return { code: `(${a.code} ${o} ${b.code})`, get: e => { const v = ops[o](a.get(e), b.get(e)); if (!small(v)) throw 'large'; return v; } }; };
const good = (names, depth, env) => { for (;;) { const x = tree(names, depth); try { const v = x.get(env); if (!small(v)) continue; return x; } catch (e) { if (typeof e !== 'string') throw e; } } };
for (let p = 0; p < N; p++) {
  hidden = p % 3 === 2; primes = [pick(LARGE)]; if (hidden) { let q; do q = pick(LARGE); while (q === primes[0]); primes.push(q); }
  const env = {}, out = [], names = [];
  const src = ['M doble', 'L x DEC, y DEC A', 'I z DEC A', 'Z z x BO y BJ 0.5 A', 'TAG z JB x A', 'M principal', 'F l DEC A', 'FW mapa A', 'FII grilla (2, 2) Z RZ 2 A']; const list = [], grid = Array(4).fill(root(num(2n)));
  // what V writes, or if there may be a square hidden, 30 digits of it and that it is equal to what it has to be
  const say = (code, v) => { if (!hidden) { src.push(`V ${code} A`); out.push(show(v)); return; }
    src.push(`V DEC (${code}, 30), (${code}) H== ${[...v.m].map(([r, [n, d]]) => `(DEC (${n < 0n ? `JB ${-n}` : n}) JO ${d}) BO RZ ${r}`).join(' BJ ') || '0'} A`); out.push(`${showFraction(fr(cut(v, 30), 10n ** 30n))} si`); };
  for (let i = 0; i < 4; i++) { const x = good(names, 2, env), n = `v${i}`; src.push(`Z ${n} DEC (${x.code}) A`); env[n] = { ...x.get(env), t: 'DEC' }; names.push(n); }
  for (let s = 0; s < 40; s++) { const q = rnd(12);
    try {
    if (q < 3) { const x = good(names, 3, env); say(x.code, x.get(env)); }
    else if (q < 5) { const n = `v${rnd(4)}`, x = good(names, 2, env); src.push(`Z ${n} ${x.code} A`); env[n] = { ...x.get(env), t: 'DEC' }; }
    else if (q < 7) { const a = good(names, 2, env), v = a.get(env), k = pick([3, 12, 50]), b = pick([() => good(names, 2, env), () => ({ code: `DEC (${a.code}, ${k})`, get: () => num(cut(v, k), 10n ** BigInt(k)) }), () => ({ code: `(${a.code} BO RZ 7 JO RZ 7)`, get: () => v })])(), c = pick(Object.keys(holds)), ok = holds[c](cmp(v, b.get(env)));
      checks++; if (rnd(2)) { src.push(`V ${a.code} ${c} ${b.code} A`); out.push(ok ? 'si' : 'no'); } else { src.push(`S ${a.code} ${c} ${b.code} T V 1 A Y V 2 A TAA`); out.push(ok ? '1' : '2'); } }
    else if (q === 7) { const x = good(names, 1, env), y = good(names, 1, env), a = x.get(env), v = plus(plus(times(a, y.get(env)), num(1n, 2n)), minus(a)); if (small(v)) say(`MI doble (${x.code}, ${y.code})`, v); }
    else if (q === 8) { const x = good(names, 2, env), v = x.get(env); if (list.length && rnd(2)) { const i = rnd(list.length); src.push(`FZ l ${i + 1} ${x.code} A`); list[i] = v; } else { src.push(`FB l ${x.code} A`); list.push(v); } const i = rnd(list.length); say(`LF l ${i + 1} JO 2`, times(list[i], num(1n, 2n)));
      if (!hidden) { src.push('V l A'); out.push(list.map(show).join(' ')); } }
    else if (q === 9) { const x = good(names, 2, env), i = rnd(4), j = rnd(4); src.push(`FZ grilla (${(i >> 1) + 1}, ${(i & 1) + 1}) ${x.code} A`, 'Z copia grilla A', 'FZ copia (1, 1) RZ 3 A'); grid[i] = x.get(env); say(`LF grilla (${(j >> 1) + 1}, ${(j & 1) + 1})`, grid[j]); }
    else if (q === 10) { const x = good(names, 2, env), y = good(names, 1, env), a = x.get(env), b = y.get(env); src.push(`Z tira (${x.code}) OB "|" OB (${y.code}) A`); say('LF tira (1 DEC)', a); say('LF tira (3 DEC)', b); if (!hidden) { src.push('V tira A', `V tira H== "${show(a)}|${show(b)}" A`); out.push(`${show(a)}|${show(b)}`, 'si'); }
      if (!hidden && cmp(a, b)) { src.push(`FZ mapa (caja (${y.code})) (${x.code}) A`, `V LF mapa (caja (${y.code}) DEC), LF mapa ((${y.code}) (${x.code})) A`, 'FJ mapa (caja) A'); out.push(`${show(a)} caja`); } }
    else { const id = `${p}_${s}`, top = 1 + rnd(30), a = good(names, 1, env), r = a.get(env), way = rnd(3); let t = num(0n), u = num(0n); // a total, with what the shortcuts of the loops know how to do
      for (let i = 1n; i <= BigInt(top); i++) { t = plus(t, way === 0 ? times(r, num(i)) : way === 1 ? times(plus(r, num(i)), num(i)) : root(num(i))); u = plus(times(r, num(i)), num(1n)); }
      src.push(`Z t${id} 0.0 A`, `Z u${id} 0.0 A`, `Z i${id} 1 A`, `G i${id} H<= ${top}`, `Z t${id} t${id} BJ ${[`${a.code} BO i${id}`, `(${a.code} BJ i${id}) BO i${id}`, `RZ i${id}`][way]} A`, `Z u${id} ${a.code} BO i${id} BJ 1 A`, `Z i${id} i${id} BJ 1 A`, 'TAA'); say(`t${id}`, t); say(`u${id}`, u); }
    } catch (e) { if (typeof e !== 'string') throw e; } }
  for (const n of names) say(n, env[n]);
  src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status !== 0) { const shows = src.map((l, i) => [l, i + 1]).filter(([l]) => /\bV /.test(l)); console.log('MAL', file, 'salida', bad + 1, shows[bad], '\nquiero', String(out[bad]).slice(0, 300), '\ndio   ', (got[bad] ?? '').slice(0, 300), r.status, r.signal, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones, ${checks} comparaciones`);
