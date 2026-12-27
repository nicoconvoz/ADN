// Roots of any index at random, against a model where each one is its primes with their exponents, which are fractions.
//   node pruebas/azar_exponentes.js [programs] [seed] [compiler]
// One program in three hides powers of primes too large to be found: there only what a value is worth is checked.
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 60); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const abs = x => x < 0n ? -x : x, gcd = (a, b) => { a = abs(a); b = abs(b); while (b) [a, b] = [b, a % b]; return a; };
const fr = (n, d = 1n) => { if (d < 0n) { n = -n; d = -d; } const g = gcd(n, d) || 1n; return [n / g, d / g]; };
const add = (a, b) => fr(a[0] * b[1] + b[0] * a[1], a[1] * b[1]), mul = (a, b) => fr(a[0] * b[0], a[1] * b[1]);
const PRIMES = [2n, 3n, 5n, 7n, 1009n, 65537n, 1000003n, 4294967311n];
const factor = n => { const f = new Map(); for (const p of PRIMES) while (n % p === 0n) { f.set(p, (f.get(p) ?? 0n) + 1n); n /= p; } if (n !== 1n) throw 'prime'; return f; };
// a root: 'p^a/b p^a/b', each exponent above 0 and below 1. A value: Map of root -> fraction
const read = k => k ? k.split(' ').map(x => { const [p, e] = x.split('^'), [a, b] = e.split('/'); return [BigInt(p), [BigInt(a), BigInt(b)]]; }) : [];
const key = list => { const m = new Map(); for (const [p, e] of list) m.set(p, add(m.get(p) ?? [0n, 1n], e)); let out = [1n, 1n]; const left = [];
  for (const [p, [a, b]] of [...m].sort((x, y) => x[0] < y[0] ? -1 : 1)) { let w = a / b, r = a % b; if (r < 0n) { r += b; w--; } out = mul(out, w < 0n ? [1n, p ** -w] : [p ** w, 1n]); if (r) left.push(`${p}^${r}/${b}`); } return [left.join(' '), out]; };
const value = list => { const m = new Map(); for (const [r, c] of list) { const s = add(m.get(r) ?? [0n, 1n], c); if (s[0]) m.set(r, s); else m.delete(r); } return m; };
const num = (n, d = 1n) => value([['', fr(n, d)]]);
const plus = (a, b) => value([...a, ...b]), times = (a, b) => value([...a].flatMap(([r, c]) => [...b].map(([s, d]) => { const [k, out] = key([...read(r), ...read(s)]); return [k, mul(mul(c, d), out)]; })));
const minus = a => times(a, num(-1n));
const root = (v, k) => { if (!v.size) return v; if (v.size > 1) throw 'sum'; const [[r, [n, d]]] = v; if (n < 0n && !(k[0] & 1n)) throw 'even';
  const e = [k[1], k[0]], list = [...read(r), ...[...factor(abs(n))].map(([p, a]) => [p, [a, 1n]]), ...[...factor(d)].map(([p, a]) => [p, [-a, 1n]])].map(([p, x]) => [p, mul(x, e)]), [s, out] = key(list);
  return value([[s, n < 0n && k[1] & 1n ? [-out[0], out[1]] : out]]); };
const inverse = v => { if (!v.size) throw 'zero'; let w = v, y = num(1n); const pairs = [];
  for (;;) { for (const p of pairs) { const c = w.get(p.r); if (c) { const m = value([['', [-c[0], c[1]]]]); w = plus(w, times(p.w, m)); y = plus(y, times(p.y, m)); } } const r = [...w.keys()].find(r => r); if (r === undefined) break;
    if (pairs.length > 12 || w.size > 14 || [...y.values(), ...w.values()].some(c => c[0].toString(16).length > 200)) throw 'large'; const [a, b] = w.get(r), m = num(b, a); w = times(w, m); y = times(y, m); pairs.push({ r, w, y }); y = w; w = times(w, v); }
  const [a, b] = w.get(''), out = times(y, num(b, a)), one = times(out, v); if (one.size !== 1 || String(one.get('')) !== '1,1') throw new Error('model'); return out; };
const whole = r => { const l = read(r); let n = 1n; for (const [, [, b]] of l) n = n / gcd(n, b) * b; return [l.reduce((s, [p, [a, b]]) => s * p ** (a * n / b), 1n), n]; };
const iroot = (x, n) => { if (x < 2n) return x; let y = 1n << (BigInt(x.toString(2).length) / n + 1n); for (;;) { const z = ((n - 1n) * y + x / y ** (n - 1n)) / n; if (z >= y) return y; y = z; } };
const DIGITS = 60, near = v => [...v].reduce((s, [r, [n, d]]) => { const [w, i] = whole(r); return s + (n < 0n ? -1n : 1n) * iroot(abs(n) ** i * w * 10n ** (BigInt(DIGITS) * i) / d ** i, i); }, 0n);
const rational = v => [...v.keys()].every(r => !r), frac = v => v.get('') ?? [0n, 1n];
const cut = (v, k) => { if (rational(v)) { const [n, d] = frac(v); return n * 10n ** BigInt(k) / d; } const x = near(v), e = 10n ** BigInt(DIGITS - k); if ((x - 99n) / e !== (x + 99n) / e) throw 'near'; return x / e; };
const sign = v => { if (!v.size) return 0; if (rational(v)) return frac(v)[0] < 0n ? -1 : 1; const x = near(v); if (abs(x) < 1000n) throw 'near'; return x < 0n ? -1 : 1; };
const showFraction = ([n, d]) => { const s = n < 0n ? '-' : ''; n = abs(n); if (d === 1n) return s + n; let e = d, two = 0, five = 0; while (e % 2n === 0n) { e /= 2n; two++; } while (e % 5n === 0n) { e /= 5n; five++; }
  const pre = Math.max(two, five); let rep = 0; if (e > 1n) { let r = 1n; do { rep++; r = r * 10n % e; } while (r !== 1n && pre + rep <= 40); if (pre + rep > 40) return `${s}${n}/${d}`; }
  const g = String(n % d * 10n ** BigInt(pre + rep) / d).padStart(pre + rep, '0'); return `${s}${n / d}.${g.slice(0, pre)}${rep ? `(${g.slice(pre)})` : ''}`; };
const show = v => [...v].map(([r, c]) => [r, c, r ? whole(r) : [1n, 2n]]).sort((a, b) => (a[2][1] - b[2][1] || (a[2][0] < b[2][0] ? -1n : 1n)) < 0n ? -1 : 1).map(([r, c, [w, i]], at) => { if (!r) return showFraction(c); const [n, d] = c, s = n < 0n ? '-' : at ? '+' : '', t = abs(n) === 1n ? '' : `${abs(n)}`, u = d === 1n ? '' : `/${d}`;
  if (i === 2n) return `${s}${t}√${w}${u}`; const up = [...factor(w).values()].reduce(gcd); return `${s}${t}${t && '*'}${iroot(w, up)}^(${up}/${i})${u}`; }).join('') || '0';
const small = v => v.size <= 6 && [...v].every(([r, c]) => { const [w, i] = whole(r); return i <= 30n && w < 10n ** 150n && String(c[0]).length + String(c[1]).length < 80; });
const ok = f => { const v = f(); if (!small(v)) throw 'large'; return v; };
let hidden = false, lines = 0, big = [];
const under = () => { let n = 1n; for (let i = rnd(3); i >= 0; i--) n *= pick(PRIMES.slice(0, 4)); if (hidden) for (const p of big) for (let k = rnd(5); k > 0; k--) n *= p; else if (!rnd(6)) n *= big[0]; return n; };
const index = () => rnd(5) ? [BigInt(1 + rnd(6)), 1n] : fr(BigInt(1 + rnd(6)), BigInt(1 + rnd(3))), write = ([n, d]) => d === 1n ? `${n}` : `(DEC ${n} JO ${d})`;
const literal = () => { const q = rnd(4); if (!q) { const n = BigInt(rnd(41) - 20); return [n < 0n ? `(DEC (JB ${-n}))` : `(DEC ${n})`, num(n)]; } if (q === 1) { const n = BigInt(rnd(400)); return [`${n / 100n}.${String(n % 100n).padStart(2, '0')}`, num(n, 100n)]; }
  const n = under(), d = rnd(3) ? 1n : pick([2n, 3n, 4n, 6n, 9n, 10n]), k = index(), s = k[0] & 1n && !rnd(3) ? -1n : 1n; return [`RZ (${s < 0n ? 'JB ' : ''}(DEC ${n} JO ${d}), ${write(k)})`, root(num(s * n, d), k)]; };
const leaf = names => { if (names.length && rnd(3)) { const n = pick(names); return { code: n, get: e => e[n] }; } const [code, v] = literal(); return { code, get: () => v }; };
const tree = (names, depth) => { if (!depth || !rnd(6)) return leaf(names); const q = rnd(14), a = tree(names, depth - 1);
  if (q === 0) return { code: `(JB (${a.code}))`, get: e => minus(a.get(e)) };
  if (q === 1) { const k = pick([0, 3, 12]); return { code: `DEC (${a.code}, ${k})`, get: e => num(cut(a.get(e), k), 10n ** BigInt(k)) }; }
  if (q === 2 && !hidden) { const k = index(); return { code: `RZ (${a.code}, ${write(k)})`, get: e => root(a.get(e), k) }; }
  if (q === 3) return { code: `(${a.code} BO ${a.code})`, get: e => times(a.get(e), a.get(e)) };
  const b = tree(names, depth - 1); if (q < 6) return { code: `(${a.code} JO (${b.code}))`, get: e => times(a.get(e), ok(() => inverse(b.get(e)))) };
  const o = pick(['BJ', 'JB', 'BO']); return { code: `(${a.code} ${o} ${b.code})`, get: e => o === 'BO' ? times(a.get(e), b.get(e)) : plus(a.get(e), o === 'BJ' ? b.get(e) : minus(b.get(e))) }; };
const good = (names, depth, env) => { for (;;) try { const x = tree(names, depth); ok(() => x.get(env)); return x; } catch (e) { if (typeof e !== 'string') throw e; } };
for (let p = 0; p < N; p++) {
  hidden = p % 3 === 2; big = hidden ? [pick(PRIMES.slice(5, 7)), PRIMES[7]] : [PRIMES[4]];
  const env = {}, names = [], out = [], src = ['M principal', 'F l DEC A']; const list = [];
  const literally = v => [...v].map(([r, [n, d]]) => { const [w, i] = whole(r); return `(DEC (${n < 0n ? `JB ${-n}` : n}) JO ${d})${r ? ` BO RZ (${w}, ${i})` : ''}`; }).join(' BJ ') || '0';
  const say = (code, v) => { if (!hidden) { src.push(`V ${code} A`); out.push(show(v)); } else { const digits = showFraction(fr(cut(v, 30), 10n ** 30n)); src.push(`V DEC (${code}, 30), (${code}) H== ${literally(v)} A`); out.push(`${digits} si`); } };
  for (let i = 0; i < 4; i++) { const x = good(names, 1, env), n = `v${i}`; src.push(`Z ${n} DEC (${x.code}) A`); env[n] = x.get(env); names.push(n); }
  for (let s = 0; s < 40; s++) try { const q = rnd(10), x = good(names, 2, env), v = x.get(env);
    if (q < 5) say(x.code, v);
    else if (q === 5) { const n = pick(names); src.push(`Z ${n} ${x.code} A`); env[n] = v; }
    else if (q === 6) { const y = good(names, 1, env), c = sign(plus(v, minus(y.get(env)))); src.push(`V (${x.code}) H< (${y.code}), (${x.code}) H== (${y.code}), (${x.code}) H> (${y.code}) A`); out.push([c < 0, c === 0, c > 0].map(b => b ? 'si' : 'no').join(' ')); }
    else if (q === 7) { if (list.length && rnd(2)) { const i = rnd(list.length); src.push(`FZ l ${i + 1} ${x.code} A`); list[i] = v; } else { src.push(`FB l ${x.code} A`); list.push(v); } if (!hidden) { src.push('V l A'); out.push(list.map(show).join(' ')); } }
    else if (q === 8) { src.push(`Z t${p}_${s} (${x.code}) OB "|" OB (${x.code}) A`); say(`LF t${p}_${s} (3 DEC)`, v); if (!hidden) { src.push(`V t${p}_${s} A`); out.push(`${show(v)}|${show(v)}`); } }
    else { const top = 1 + rnd(9), t = `t${p}_${s}`; let w = num(0n); for (let i = 1n; i <= BigInt(top); i++) w = plus(w, times(v, num(i))); src.push(`Z ${t} 0.0 A`, `Z i${t} 1 A`, `G i${t} H<= ${top}`, `Z ${t} ${t} BJ (${x.code}) BO i${t} A`, `Z i${t} i${t} BJ 1 A`, 'TAA'); say(t, w); }
  } catch (e) { if (typeof e !== 'string') throw e; }
  for (const n of names) say(n, env[n]);
  src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 5000, maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status !== 0) { const shows = src.map((l, i) => [l, i + 1]).filter(([l]) => /^V /.test(l)); console.log('MAL', file, 'salida', bad + 1, shows[bad], '\nquiero', String(out[bad]).slice(0, 300), '\ndio   ', (got[bad] ?? '').slice(0, 300), r.status, r.signal, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones`);
