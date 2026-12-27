// Decimals at random, against a model with two integers of any size.
//   node pruebas/azar_decimales.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 60); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const abs = x => x < 0n ? -x : x, gcd = (a, b) => { a = abs(a); while (b) [a, b] = [b, a % b]; return a; };
// a value is { n, d, t }: t = its type
const make = (n, d, t) => { if (d === 0n) throw 'zero'; if (d < 0n) { n = -n; d = -d; } const g = gcd(n, d) || 1n; return { n: n / g, d: d / g, t }; };
const ops = {
  BJ: (a, b) => [a.n * b.d + b.n * a.d, a.d * b.d], JB: (a, b) => [a.n * b.d - b.n * a.d, a.d * b.d], BO: (a, b) => [a.n * b.n, a.d * b.d],
  JO: (a, b, t) => t === 'INT' ? [a.n / b.n, 1n] : [a.n * b.d, a.d * b.n], OJ: (a, b) => [(a.n * b.d) % (b.n * a.d), a.d * b.d] };
const run = (o, a, b) => { const t = a.t === 'DEC' || b.t === 'DEC' ? 'DEC' : 'INT'; if ((o === 'JO' || o === 'OJ') && !b.n) throw 'zero'; return make(...ops[o](a, b, t), t); };
const cmp = (a, b) => { const x = a.n * b.d - b.n * a.d; return x < 0n ? -1 : x > 0n ? 1 : 0; };
const holds = { 'H<': c => c < 0, 'H<=': c => c <= 0, 'H>': c => c > 0, 'H>=': c => c >= 0, 'H==': c => c === 0, P: c => c !== 0 };
const show = ({ n, d }) => {
  const sign = n < 0n ? '-' : ''; n = abs(n); if (d === 1n) return sign + n;
  let e = d, two = 0, five = 0; while (e % 2n === 0n) { e /= 2n; two++; } while (e % 5n === 0n) { e /= 5n; five++; }
  const pre = Math.max(two, five); let rep = 0;
  if (e > 1n) { let r = 1n; do { rep++; r = r * 10n % e; } while (r !== 1n && pre + rep <= 40); if (pre + rep > 40) return `${sign}${n}/${d}`; }
  const digits = String(n % d * 10n ** BigInt(pre + rep) / d).padStart(pre + rep, '0');
  return `${sign}${n / d}.${digits.slice(0, pre)}${rep ? `(${digits.slice(pre)})` : ''}`; };
// literals: [source, value]
const digits = n => Array.from({ length: n }, () => rnd(10)).join('');
const size = () => pick([1, 1, 1, 2, 3, 9, 18, 25]);
const whole = () => { const s = String(BigInt(rnd(3) ? String(rnd(30)) : digits(size()))); return [s, make(BigInt(s), 1n, 'INT')]; };
const decimal = () => { const a = rnd(3) ? String(rnd(20)) : String(BigInt(digits(size()))), k = rnd(4) ? 1 + rnd(3) : rnd(22), b = digits(k), r = rnd(4) && k ? '' : digits(1 + rnd(rnd(3) ? 2 : 12));
  const all = BigInt(a + b + r), d = 10n ** BigInt(k); return r ? [`${a}.${b}(${r})`, make(all - BigInt(a + b), d * (10n ** BigInt(r.length) - 1n), 'DEC')] : [`${a}.${b}`, make(all, d, 'DEC')]; };
const literal = () => rnd(2) ? decimal() : whole();
// an expression: { code, get(names) }
const small = v => String(v.n).length + String(v.d).length < 400;
const leaf = names => names.length && rnd(3) ? (n => ({ code: n, get: e => e[n] }))(pick(names)) : (([code, v]) => ({ code, get: () => v }))(literal());
const tree = (names, depth) => {
  if (!depth || !rnd(4)) return leaf(names);
  const q = rnd(12);
  if (q === 0) { const a = tree(names, depth - 1); return { code: `(JB (${a.code}))`, get: e => { const v = a.get(e); return { ...v, n: -v.n }; } }; }
  if (q === 1) { const a = tree(names, depth - 1); return { code: `(INT (${a.code}))`, get: e => { const v = a.get(e); return make(v.n / v.d, 1n, 'INT'); } }; }
  if (q === 2) { const a = tree(names, depth - 1); return { code: `(DEC (${a.code}))`, get: e => ({ ...a.get(e), t: 'DEC' }) }; }
  if (q === 4 && depth < 3) { const big = () => BigInt(1 + rnd(1 << 22)) * (rnd(3) ? 1n : BigInt(1 + rnd(1 << 11))), g = big(), a = g * big(), b = g * big(), o = pick(['BJ', 'JB']), one = make(1n, 1n, 'DEC'); // denominators with something in common
    return { code: `((DEC 1 JO ${a}) ${o} (DEC 1 JO ${b}))`, get: () => run(o, run('JO', one, make(a, 1n, 'INT')), run('JO', one, make(b, 1n, 'INT'))) }; }
  if (q === 3) { const f = leaf(names), a = leaf(names), b = leaf(names), o = pick(['BJ', 'JB']); // a relation in common
    return { code: `(${a.code} BO ${f.code} ${o} ${b.code} BO ${f.code})`, get: e => run(o, run('BO', a.get(e), f.get(e)), run('BO', b.get(e), f.get(e))) }; }
  const o = pick(['BJ', 'BJ', 'JB', 'BO', 'BO', 'JO', 'OJ']), a = tree(names, depth - 1), b = tree(names, depth - 1);
  return { code: `(${a.code} ${o} ${b.code})`, get: e => { const v = run(o, a.get(e), b.get(e)); if (!small(v)) throw 'large'; return v; } }; };
const good = (names, depth, env) => { for (;;) { const x = tree(names, depth); try { x.get(env); return x; } catch (e) { if (typeof e !== 'string') throw e; } } };
// what the keyboard may bring: what V shows can be read, and anything else is said
{ const file = path.join(dir, 'l.adn'), exe = path.join(dir, 'l.exe'); fs.writeFileSync(file, 'M principal\nL x DEC A\nV x A\nTGA\n'); spawnSync(adn, [file, exe]);
  const reads = { '1.5': '1.5', ' 1,5 ': '1.5', '007': '7', '-0': '0', '-0.0(0)': '0', '0.(9)': '1', '6/-3': 0, '-6/4': '-1.5', '0/5': '0', '1/0': 0, '1/': 0, '/2': 0, '1/2/3': 0, '1/2x': 0, '1.5x': 0, '0.(3)4': 0, '0.(3': 0, '0.()': 0, '0.(': 0, '1.2.3': 0, '1.': 0, '.5': 0, '-': 0, '': 0, x: 0, '--1': 0, '1.(3/2': 0 };
  for (const [line, want] of Object.entries(reads)) { const r = spawnSync(exe, { encoding: 'utf8', input: line + '\n' }), ok = want ? r.stdout.trim() === want : r.status === 1 && r.stderr.includes('se esperaba un número'); if (!ok) { console.log('MAL lee', JSON.stringify(line), r.status, r.stdout, r.stderr); process.exit(1); } } }
let lines = 0, loops = 0, turns = 0;
for (let p = 0; p < N; p++) {
  const env = {}, out = [], input = [], names = [];
  const src = ['M doble', 'L x DEC, y DEC A', 'I z DEC A', 'Z z x BO y BJ 0.5 A', 'TAG z JB x A', 'M parte', 'L x DEC A', 'S x H< 1 T TAG 0 A TAA', 'TAG x JO 3 A', 'M eco', 'L x TX A', 'TAG x A', 'M principal'];
  const fed = Array.from({ length: 3 }, (_, i) => { const [c, v] = decimal(), n = rnd(2) ? v : { ...v, n: -v.n }; env[`e${i}`] = n; names.push(`e${i}`); input.push(rnd(3) ? show(n) : (n === v ? c : `-${c}`).replace('.', rnd(2) ? ',' : '.')); return `e${i} DEC`; });
  src.push(`L ${fed.join(', ')} A`, 'F l DEC A', 'FW mapa A', 'FII grilla (3, 4) Z e0 BO 0.5 A'); const list = []; const grid = Array(12).fill(run('BO', env.e0, make(1n, 2n, 'DEC')));
  const say = (code, v) => { src.push(`V ${code} A`); out.push(typeof v === 'string' ? v : show(v)); };
  for (let i = 0; i < 4; i++) { const x = good(names, 2, env), n = `v${i}`; src.push(`Z ${n} ${x.code} A`); env[n] = x.get(env); names.push(n); }
  const fit = (v, t) => v.t === t || t === 'DEC' && v.t === 'INT';
  for (let s = 0; s < 60; s++) {
    const q = rnd(14);
    if (q < 3) { const x = good(names, 3, env); say(x.code, x.get(env)); }
    else if (q < 5) { const n = `v${rnd(4)}`, x = good(names, 2, env), v = x.get(env); if (!fit(v, env[n].t)) continue; src.push(`Z ${n} ${x.code} A`); env[n] = { ...v, t: env[n].t }; }
    else if (q < 7) { const a = good(names, 2, env), b = rnd(3) ? good(names, 2, env) : { code: `(${a.code} BJ 0.0)`, get: a.get }, c = pick(Object.keys(holds)), ok = holds[c](cmp(a.get(env), b.get(env)));
      if (rnd(2)) say(`${a.code} ${c} ${b.code}`, ok ? 'si' : 'no'); else { src.push(`S ${a.code} ${c} ${b.code} T V 1 A Y V 2 A TAA`); out.push(ok ? '1' : '2'); } }
    else if (q === 7) { const x = good(names, 1, env), y = good(names, 1, env), a = x.get(env), b = y.get(env), D = v => ({ ...v, t: 'DEC' });
      say(`MI doble (${x.code}, ${y.code})`, run('JB', run('BJ', run('BO', D(a), D(b)), make(1n, 2n, 'DEC')), a));
      say(`MI parte (${x.code})`, cmp(a, make(1n, 1n, 'INT')) < 0 ? make(0n, 1n, 'DEC') : run('JO', D(a), make(3n, 1n, 'INT'))); }
    else if (q === 8) { const x = good(names, 2, env), v = { ...x.get(env), t: 'DEC' }; if (list.length && rnd(2)) { const i = rnd(list.length); src.push(`FZ l ${i + 1} ${x.code} A`); list[i] = v; } else { src.push(`FB l ${x.code} A`); list.push(v); }
      const i = rnd(list.length); say(`LF l ${i + 1} JO 2`, run('JO', list[i], make(2n, 1n, 'INT'))); if (!rnd(4)) say('l', list.map(show).join(' ')); }
    else if (q === 9) { const x = good(names, 2, env), i = rnd(12); src.push(`FZ grilla (${(i >> 2) + 1}, ${(i & 3) + 1}) ${x.code} A`, 'Z copia grilla A', 'FZ copia (1, 1) 7 A'); grid[i] = x.get(env); const j = rnd(12); say(`LF grilla (${(j >> 2) + 1}, ${(j & 3) + 1})`, grid[j]); }
    else if (q === 10) { const x = good(names, 2, env), y = good(names, 1, env), a = x.get(env), b = y.get(env); src.push(`Z tira (${x.code}) OB "|" OB (${y.code}) A`);
      say(`tira, LF tira (1 DEC), LF tira (3 DEC) BO 2, tira H== (DEC (${x.code})) OB "|" OB (${y.code})`, `${show(a)}|${show(b)} ${show(a)} ${show(run('BO', b, make(2n, 1n, 'INT')))} si`);
      say(`MI eco (tira), MI eco ("" OB LF tira (1 DEC) OB LF tira (3 DEC))`, `${show(a)}|${show(b)} ${show(a)}${show(b)}`); }
    else if (q === 11) { const x = good(names, 2, env), y = good(names, 1, env), v = x.get(env); src.push(`FZ mapa (caja (${y.code})) (${x.code}) A`); if (cmp(v, y.get(env))) say(`LF mapa (caja (${y.code}) DEC), LF mapa (caja (${y.code})), LF mapa ((${y.code}) (${x.code}))`, `${show(v)} ${show(v)} caja`); src.push('FJ mapa (caja) A'); }
    else { // loops: the totals, the last turn, the half of a table, and the counters, whole or not
      loops++; const id = `${p % 7}x${s}`.replace('x', '_'), up = rnd(2), step = rnd(3) ? whole()[1].n % 4n + 1n : 0n, near = n => rnd(2) ? make(BigInt(n), 1n, 'INT') : make(BigInt(n) * 4n + BigInt(rnd(4)), 4n, 'DEC');
      const lit = v => v.t === 'INT' ? String(v.n) : v.d === 1n ? `${v.n}.0` : show(v), by = step ? make(step, 1n, 'INT') : make(BigInt(1 + rnd(5)), 4n, 'DEC');
      const two = !rnd(3), span = rnd(two ? 45 : 130), lo = near(rnd(5)), hi = near(rnd(5) + span), from = up ? lo : hi, to = up ? hi : lo, way = up ? pick(['H<', 'H<=']) : pick(['H>', 'H>=']);
      const i = `i${id}`, j = `j${id}`, t = `t${id}`, u = `u${id}`, e = { ...env }, c = pick(names), keep = rnd(3) ? { ...env[c] } : env[c];
      if (!two && by.t === 'DEC' && from.t === 'INT') from.t = 'DEC';
      const inner = [i, ...(two ? [j] : []), c], bodyOf = () => pick([
        () => leaf(inner), () => { const o = pick(['BJ', 'JB', 'BO']), a = leaf(inner), b = leaf(inner); return { code: `(${a.code} ${o} ${b.code})`, get: f => run(o, a.get(f), b.get(f)) }; },
        () => { const a = leaf([i]), d = 1 + rnd(5); return { code: `(${a.code} JO ${d})`, get: f => run('JO', a.get(f), make(BigInt(d), 1n, 'INT')) }; },
        () => two ? { code: `(${i} BO ${j})`, get: f => run('BO', f[i], f[j]) } : { code: `(${i} BO ${c} BJ 1)`, get: f => run('BJ', run('BO', f[i], f[c]), make(1n, 1n, 'INT')) },
        () => two ? { code: `(${i} JO 2 BJ ${j} JO 2)`, get: f => run('BJ', run('JO', f[i], make(2n, 1n, 'INT')), run('JO', f[j], make(2n, 1n, 'INT'))) } : leaf(inner)])();
      const body = bodyOf(), last = bodyOf(), adds = rnd(3), other = two && !rnd(3) ? near(rnd(5)) : from; if (two && !up) other.n = from.n, other.d = from.d, other.t = from.t;
      e[i] = { ...from, t: from.t }; e[j] = { ...other }; e[t] = make(0n, 1n, 'DEC'); e[u] = make(0n, 1n, 'DEC');
      src.push(`Z ${t} 0.0 A`, `Z ${u} 0.0 A`, `Z ${i} ${lit(from)} A`); if (two) src.push(`Z ${j} ${lit(other)} A`);
      const end = rnd(2) ? lit(to) : (src.push(`Z f${id} ${lit(to)} A`), `f${id}`), text = [], turn = () => { turns++; if (adds) e[t] = { ...run('BJ', e[t], body.get(e)), t: 'DEC' }; if (adds !== 1) e[u] = { ...last.get(e), t: 'DEC' }; };
      if (adds) text.push(`Z ${t} ${t} BJ ${body.code} A`); if (adds !== 1) text.push(`Z ${u} ${last.code} A`);
      const one = make(up ? 1n : -1n, 1n, 'INT'), go = v => holds[way](cmp(v, to));
      if (two) { src.push(`G ${i}, ${j} ${way} ${end}`, ...text, 'TAA'); const oneEnd = make(0n, 1n, 'INT');
        // alone, the first number would go down to 0: both have the same comparison here
        src[src.length - text.length - 2] = `G ${i} ${way} ${end}, ${j} ${way} ${end}`;
        for (; go(e[i]); e[i] = { ...run('BJ', e[i], one), t: e[i].t }) for (e[j] = { ...other }; go(e[j]); e[j] = { ...run('BJ', e[j], one), t: e[j].t }) turn(); }
      else { src.push(`G ${i} ${way} ${end}`, ...text, `Z ${i} ${i} ${up ? 'BJ' : 'JB'} ${lit(by)} A`, 'TAA'); for (; go(e[i]); e[i] = run(up ? 'BJ' : 'JB', e[i], by)) turn(); }
      say(`${t}, ${u}, ${i}`, `${show(e[t])} ${show(e[u])} ${show(e[i])}`); }
  }
  for (const n of names) say(n, env[n]);
  src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28, input: input.join('\n') + '\n' }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status !== 0) { const shows = src.map((l, i) => [l, i + 1]).filter(([l]) => /\bV /.test(l)); console.log('MAL', file, 'salida', bad + 1, shows[bad], '\nquiero', String(out[bad]).slice(0, 300), '\ndio   ', (got[bad] ?? '').slice(0, 300), r.status, r.signal, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones, ${loops} bucles de ${turns} vueltas`);
