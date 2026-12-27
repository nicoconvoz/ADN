// Loops in one line at random, with their ways, ends and keys, compared with BigInt.
//   node pruebas/azar_nidos.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const CMP = { 'H<': (a, b) => a < b, 'H<=': (a, b) => a <= b, 'H>': (a, b) => a > b, 'H>=': (a, b) => a >= b, 'H==': (a, b) => a === b, P: (a, b) => a !== b };
let lines = 0, opened = 0;
for (let p = 0; p < N; p++) {
  const src = ['M doble', 'L x INT A', 'TAG x BO 2 A', 'M principal', 'Z s 0 A', 'Z t 1 A', 'Z u 7 A', 'FI lista 3 1 4 1 5 A'], run = [], lista = [3n, 1n, 4n, 1n, 5n];
  let id = 0;
  const atom = v => rnd(3) ? (n => [n, e => e[n]])(pick(v)) : (c => [`${c}`, () => BigInt(c)])(rnd(12) - 3);
  const cond = v => { const a = atom(v), b = atom(v), o = pick(Object.keys(CMP));
    if (!rnd(5)) { const k = rnd(5) + 1; return [`LF lista ${k} ${o} ${b[0]}`, e => CMP[o](lista[k - 1], b[1](e))]; }
    if (!rnd(5)) return [`MI doble(${a[0]}) ${o} ${b[0]}`, e => CMP[o](2n * a[1](e), b[1](e))];
    return [`${a[0]} BO 2 BJ ${b[0]} ${o} (${b[0]} BJ 5)`, e => CMP[o](a[1](e) * 2n + b[1](e), b[1](e) + 5n)]; };
  const key = v => { const a = cond(v); if (rnd(2)) return a; const b = cond(v), c = rnd(2);
    return [`${a[0]} ${c ? 'C' : 'NQ'} ${rnd(2) ? b[0] : `(${b[0]})`}`, e => c ? a[1](e) && b[1](e) : a[1](e) || b[1](e)]; };
  const loop = (outer, d) => { // -> [lines, function]
    const n = 1 + rnd(3), items = [], pre = [], names = [...outer, 's', 't', 'u'];
    for (let k = 0; k < n; k++) {
      const name = `n${id++}`, way = pick(['', 'H<', 'H<=', 'H>', 'H>=']), start = BigInt(rnd(way ? 9 : 5) - 3), up = way.startsWith('H<');
      let end = null;
      if (way) { const c = BigInt(rnd(7) - 1), before = items.map(i => i.name);
        const b = rnd(3); end = b === 0 || (b === 1 && !before.length) ? [`${c}`, () => c] : b === 1 ? (m => [m, e => e[m]])(pick(before)) : (a => [`(${a[0]} OJ 5 BJ ${c < 0 ? 0 : c})`, e => a[1](e) % 5n + (c < 0n ? 0n : c)])(atom([...before, 's', 't'])); }
      pre.push([`Z ${name} ${start} A`, e => { e[name] = start; }]);
      items.push({ name, way, up, end });
    }
    const all = [...names, ...items.map(i => i.name)], born = `b${id++}`;
    const head = items.map((it, k) => { it.key = !rnd(3) || (n === 1 && !rnd(2)) || (n === 1) ? key([...all, born]) : null;
      return it.name + (it.way ? ` ${it.way} ${it.end[0]}` : '') + (it.key ? ` KR ${it.key[0]}` : ''); }).join(pick([', ', ',', ' ,\n  ']));
    const body = [], doit = [], put = (l, f) => { body.push(l); doit.push(f); };
    const a = atom(all), b = atom(all), m = pick(['s', 't']);
    put(`Z ${born} (${a[0]} BO 3 BJ ${b[0]}) OJ 50 A`, e => { e[born] = (a[1](e) * 3n + b[1](e)) % 50n; });
    put(`Z ${m} (${m} BJ ${a[0]} BO ${b[0]}) OJ 1000 A`, e => { e[m] = (e[m] + a[1](e) * b[1](e)) % 1000n; });
    if (rnd(2)) put(`Z u u BJ 3 BO ${b[0]} A`, e => { e.u += 3n * b[1](e); });
    if (rnd(2)) put(`V ${all.join(', ')} A`, (e, o) => o.push(all.map(x => e[x]).join(' ')));
    if (rnd(3) === 0) { const c = cond(all); put(`S ${c[0]} T Z s s BJ 1 A TAA`, e => { if (c[1](e)) e.s = e.s + 1n; }); }
    if (d && !rnd(3)) { const x = loop(all, d - 1); put(x[0].join('\n'), x[1]); }
    const go = (e, o) => { const open = items.map(() => false), first = items.map(i => e[i.name]);
      const turn = k => {
        if (k === n) { for (const f of doit) f(e, o); const w = items.findIndex(i => i.key && i.key[1](e)); if (w >= 0) { open[w] = true; opened++; } return; }
        const it = items[k]; if (k) e[it.name] = first[k];
        const end = it.end && it.end[0][0] === '(' ? (v => () => v)(it.end[1](e)) : it.end ? it.end[1] : () => 0n;
        open[k] = false;
        while (CMP[it.way || 'H>'](e[it.name], end(e))) { turn(k + 1); if (open.slice(0, k + 1).some(Boolean)) return; e[it.name] += it.up ? 1n : -1n; }
      };
      turn(0); };
    return [[...pre.map(x => x[0]), `G ${head}`, ...body, 'TAA', `V ${[...items.map(i => i.name), 's', 't', 'u'].join(', ')} A`],
      (e, o) => { for (const x of pre) x[1](e); go(e, o); o.push([...items.map(i => e[i.name]), e.s, e.t, e.u].join(' ')); }];
  };
  for (let k = 0; k < 5; k++) { const x = loop([], 1); src.push(...x[0]); run.push(x[1]); }
  src.push('TGA');
  const out = [], e = { s: 0n, t: 1n, u: 7n }; for (const f of run) f(e, out);
  const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' });
  if (c.status) { console.log('MAL', file, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000 }), got = r.stdout.replace(/\r/g, '').trim().split('\n');
  const bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status || got.length !== out.length) { console.log('MAL', file, 'salida', bad + 1, 'quiero', out[bad], 'dio', got[bad], r.status, got.length, out.length); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones, ${opened} llaves abiertas`);
