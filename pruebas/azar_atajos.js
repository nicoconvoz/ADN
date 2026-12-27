// Tables that may be mirrored, loops where only the last turn may count and totals that may move evenly, at random, compared with BigInt.
//   node pruebas/azar_atajos.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const OPS = { BJ: (a, b) => a + b, JB: (a, b) => a - b, BO: (a, b) => a * b, OJ: (a, b) => a % b, JO: (a, b) => a / b };
const CMP = { 'H<': (a, b) => a < b, 'H<=': (a, b) => a <= b, 'H>': (a, b) => a > b, 'H>=': (a, b) => a >= b, 'H==': (a, b) => a === b, P: (a, b) => a !== b };
const minus = a => rnd(2) ? a : [`(JB ${a[0]})`, e => -a[1](e)];
// three values added or multiplied without parentheses, in any order
const chain = names => { const o = pick(['BJ', 'BO']), v = ['i', 'j', 'k', 'i', 'j'].slice(rnd(3)).sort(() => rnd(2) - 1).map(n => minus([n, e => e[n]])), q = v.map(() => o === 'BO' ? 'BO' : pick(['BJ', 'BJ', 'JB'])); return [`(${v.map((x, i) => (i ? q[i] + ' ' : '') + x[0]).join(' ')})`, e => v.slice(1).reduce((s, x, i) => OPS[q[i + 1]](s, x[1](e)), v[0][1](e))]; };
const swap = s => s.replace(/\b[ij]\b/g, c => c === 'i' ? 'j' : 'i');
const num = () => { const c = 1 + rnd(20); return [`${c}`, () => BigInt(c)]; };
const leaf = names => { const a = leaf1(names); return rnd(9) ? a : [`(JB ${a[0]})`, e => -a[1](e)]; };
const leaf1 = names => rnd(4) ? (n => [n, e => e[n]])(pick(names)) : num();
const expr = (names, d) => { if (!d || !rnd(4)) return leaf(names); const o = pick(['BJ', 'JB', 'BO', 'BJ', 'BO', 'OJ', 'JO']), a = expr(names, d - 1), b = o === 'OJ' || o === 'JO' ? num() : expr(names, d - 1); return [`(${a[0]} ${o} ${b[0]})`, e => OPS[o](a[1](e), b[1](e))]; };
const turned = f => e => f({ ...e, i: e.j, j: e.i });
// almost symmetric: one side is taken away, or it is worked out in another way
const crooked = names => { const a = expr(names, 1), b = [swap(a[0]), turned(a[1])], m = 2 + rnd(9), q = rnd(5), p = rnd(2) ? ['OJ', 'JO'] : ['JO', 'OJ'];
  const c = q < 2 ? [`(${a[0]} JB ${b[0]})`, e => a[1](e) - b[1](e)] : q === 2 ? [`(${a[0]} BJ ${m} BO ${b[0]})`, e => a[1](e) + BigInt(m) * b[1](e)]
    : q === 3 ? [`(${a[0]} ${p[0]} ${m} BJ ${b[0]} ${p[1]} ${m})`, e => OPS[p[0]](a[1](e), BigInt(m)) + OPS[p[1]](b[1](e), BigInt(m))] : [`(${a[0]} BJ (JB ${b[0]}))`, e => a[1](e) - b[1](e)];
  return rnd(2) ? c : [`(${c[0]} BO ${m})`, e => c[1](e) * BigInt(m)]; };
// half of them symmetric on purpose; the rest may be or not
const even = names => { if (!rnd(4)) return crooked(names); if (!rnd(4)) { const c = chain(names); return rnd(2) ? c : [`(${c[0]} BO ${c[0]})`, e => c[1](e) ** 2n]; } const a = expr(names, 2); if (rnd(4) === 0) return a; const o = pick(['BJ', 'BO']); const b = rnd(2) ? [swap(a[0]), turned(a[1])] : a;
  const s = b === a ? a : rnd(2) ? [`(${a[0]} ${o} ${b[0]})`, e => OPS[o](a[1](e), b[1](e))] : [`(${b[0]} ${o} ${a[0]})`, e => OPS[o](a[1](e), b[1](e))];
  if (rnd(3)) return s; const m = 2 + rnd(9), q = pick(['OJ', 'JO']); return [`(${s[0]} ${q} ${m})`, e => OPS[q](s[1](e), BigInt(m))]; };
const cond = names => { const c = cond1(names); return rnd(3) ? c : [`P (${c[0]})`, e => !c[1](e)]; };
const cond1 = names => { const a = even(names), k = rnd(4); if (k) { const c = rnd(9), o = pick(Object.keys(CMP)); return [`${a[0]} OJ 5 ${o} ${c - 2}`, e => CMP[o](a[1](e) % 5n, BigInt(c - 2))]; }
  const x = pick(['i', 'j']), y = x === 'i' ? 'j' : 'i', o = pick(Object.keys(CMP)); if (rnd(2)) return [`${x} ${o} ${y}`, e => CMP[o](e[x], e[y])];
  const l = pick(['C', 'NQ']), b = rnd(3) ? [`(${y} ${o} ${x})`, e => CMP[o](e[y], e[x])] : [`(${y} H> 3)`, e => e[y] > 3n]; return [`(${x} ${o} ${y}) ${l} ${b[0]}`, e => l === 'C' ? CMP[o](e[x], e[y]) && b[1](e) : CMP[o](e[x], e[y]) || b[1](e)]; };
let lines = 0;
for (let p = 0; p < N; p++) {
  const src = ['M principal', 'Z k 3 A', 'Z t 1 A', 'Z u 2 A', 'Z w 0 A', 'Z i 0 A', 'Z j 0 A', 'Z n 0 A'], out = [], e = { k: 3n, t: 1n, u: 2n, w: 0n, i: 0n, j: 0n, n: 0n };
  const set = (v, x) => { src.push(`Z ${v} ${x} A`); e[v] = BigInt(`${x}`.replace('JB ', '-')); };
  for (let b = 0; b < 14; b++) {
    const kind = rnd(8);
    if (kind > 4) { // a total
      const reads = !rnd(9), way = rnd(5), up = way < 2, bare = way === 4, step = 1 + rnd(4), turns = rnd(reads ? 90 : pick([5, 60, 900])), lo = rnd(9) - 4, hi = lo + turns;
      set('i', bare ? step * turns : up ? lo : hi); const end = up ? hi : lo, byName = rnd(2); if (byName) set('n', end);
      const cmp = ['H<=', 'H<', 'H>=', 'H>', ''][way], names = ['i', 'i', 'k', 'j', ...(reads ? ['t', 'u'] : [])], body = [], run = [];
      if (!rnd(4)) set('k', (rnd(2) ? '' : 'JB ') + '123456789012345678901234567890'); else set('k', 3 + rnd(9));
      const line = () => { const f = ['BJ', 'JB'], x = () => { if (reads) return leaf(names); const q = rnd(9), a = leaf(names.slice(2)), b = leaf(names), c = leaf(names.slice(2)); if (!q) return expr(names, 2);
          const o = pick(f), r = rnd(2); return r ? [`${a[0]} BO (${b[0]} ${o} ${c[0]})`, e => a[1](e) * OPS[o](b[1](e), c[1](e))] : [`(${c[0]} BO ${a[0]} ${o} ${b[0]})`, e => OPS[o](c[1](e) * a[1](e), b[1](e))]; };
        const v = pick(['t', 'u']), o = pick(f), p = x(), y = rnd(2) ? x() : null, z = pick(f);
        body.push(`Z ${v} ${v} ${o} ${p[0]}${y ? ` ${z} ${y[0]}` : ''} A`); run.push(e => { const was = { ...e }; e[v] = OPS[o](e[v], p[1](was)); if (y) e[v] = OPS[z](e[v], y[1](was)); }); };
      const m = 1 + rnd(3), at = rnd(m + 1), move = () => { body.push(`Z i i ${up ? 'BJ' : 'JB'} ${step} A`); run.push(f => { f.i += BigInt(up ? step : -step); }); };
      for (let s = 0; s < m; s++) { if (s === at) move(); line(); } if (at === m) move();
      src.push(`G i ${cmp} ${bare ? '' : byName ? 'n' : end}`, ...body, 'TAA');
      const go = x => bare ? x !== 0n : CMP[cmp](x, BigInt(end)); while (go(e.i)) for (const f of run) f(e);
      src.push('V i, t, u A'); out.push([e.i, e.t, e.u].join(' ')); src.push('Z k 3 A'); e.k = 3n;
    } else if (kind < 3) { // a table
      const lo = rnd(7) - 2, hi = lo + rnd(pick([4, 40, 70, 70])), ways = [], first = {};
      const item = (v, l, h) => { const w = rnd(5); set('n', w < 2 ? h : l); // n is only used by one of them
        const num = rnd(3); first[v] = 0;
        if (w === 0) { set(v, l); ways.push([v, `H<= ${h}`, x => x <= BigInt(h), 1n]); }
        else if (w === 1) { set(v, l); ways.push([v, `H< ${h + 1}`, x => x < BigInt(h + 1), 1n]); }
        else if (w === 2) { set(v, h); ways.push([v, `H>= ${l}`, x => x >= BigInt(l), -1n]); }
        else if (w === 3) { set(v, h); ways.push([v, `H> ${l - 1}`, x => x > BigInt(l - 1), -1n]); }
        else if (l === 1) { set(v, h); ways.push([v, '', x => x > 0n, -1n]); }
        else { set(v, l); ways.push([v, `H<= (${h - 5} BJ 5)`, x => x <= BigInt(h), 1n]); } };
      const same = rnd(5), order = rnd(2) ? ['i', 'j'] : ['j', 'i'];
      item(order[0], lo, hi); item(order[1], same ? lo : lo + rnd(2), same ? hi : hi + rnd(3) - 1);
      const names = ['i', 'j', 'i', 'j', 'k', ...(rnd(12) ? [] : ['w'])], body = [], run = [];
      const add = () => { const v = pick(['t', 'u']), o = pick(['BJ', 'JB']), x = even(names), y = rnd(3) ? null : even(names);
        return [`Z ${v} ${v} ${o} ${x[0]}${y ? ` BJ ${y[0]}` : ''} A`, f => { f[v] = OPS[o](f[v], x[1](f)) + (y ? y[1](f) : 0n); }]; };
      for (let s = 1 + rnd(3); s; s--) { const q = rnd(12);
        if (q < 6) { const a = add(); body.push(a[0]); run.push(a[1]); }
        else if (q < 11) { const c = cond(names), a = add(), z = rnd(2) ? add() : null; body.push(`S ${c[0]} T ${a[0]}${z ? ` Y ${z[0]}` : ''} TAA`); run.push(f => { if (c[1](f)) a[1](f); else if (z) z[1](f); }); }
        else { const x = even(names); body.push(`Z w ${x[0]} OJ 1009 A`); run.push(f => { f.w = x[1](f) % 1009n; }); } }
      src.push(`G ${ways.map(w => `${w[0]} ${w[1]}`.trim()).join(', ')}`, ...body, 'TAA');
      const [[a, , ca, sa], [c, , cc, sc]] = ways, start = e[c];
      while (ca(e[a])) { e[c] = start; while (cc(e[c])) { for (const f of run) f(e); e[c] += sc; } e[a] += sa; }
    } else { // one loop
      const way = rnd(5), step = 1 + rnd(3), lo = rnd(9) - 4, hi = lo + rnd(40) - 2, body = [], run = [], done = [];
      const cmp = ['H<=', 'H<', 'H>=', 'H>', ''][way], up = way < 2, bare = way === 4; set('i', bare ? step * rnd(20) : up ? lo : hi); const end = up ? hi : lo, byName = rnd(2); if (byName) set('n', end);
      const st = [`Z i i ${up ? 'BJ' : 'JB'} ${step} A`, f => { f.i += BigInt(up ? step : -step); }];
      const m = 1 + rnd(3), at = rnd(m + 1);
      for (let s = 0; s < m; s++) { if (s === at) { body.push(st[0]); run.push(st[1]); }
        const v = pick(['t', 'u', 'w']), names = ['i', 'i', 'k', ...done, ...(rnd(5) ? [] : ['t', 'u', 'w'])], x = expr(names, 3), c = rnd(8) ? null : [`i OJ 3 H== 0`, f => f.i % 3n === 0n];
        const line = `Z ${v} ${x[0]} OJ 1000003 A`, f1 = f => { f[v] = x[1](f) % 1000003n; };
        if (c) { body.push(`S ${c[0]} T ${line} TAA`); run.push(f => { if (c[1](f)) f1(f); }); } else { body.push(line); run.push(f1); done.push(v); }
        if (!rnd(9)) { body.push('V i A'); run.push((f, o) => o.push(`${f.i}`)); } }
      if (at === m) { body.push(st[0]); run.push(st[1]); }
      src.push(`G i ${cmp} ${bare ? '' : byName ? 'n' : end}`, ...body, 'TAA');
      const go = x => bare ? x !== 0n : CMP[cmp](x, BigInt(end));
      while (go(e.i)) for (const f of run) f(e, out);
    }
    src.push('V i, j, t, u, w A'); out.push([e.i, e.j, e.t, e.u, e.w].join(' '));
    src.push('Z t t OJ 1000003 A', 'Z u u OJ 1000003 A'); e.t %= 1000003n; e.u %= 1000003n;
  }
  src.push('TGA');
  for (let l = 0; l < src.length; l++) if (src[l].startsWith('G ')) src[l] = src[l].replace(/(H[<>]=?) -(\d+)/g, (m, c, n) => rnd(2) ? m : `${c} JB ${n}`); // the two ways to write it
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
