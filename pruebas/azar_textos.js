// Texts at random, against a model: who keeps each one, and that none is given back while somebody still has it.
//   node pruebas/azar_textos.js [programs] [seed] [compiler]
// With a compiler that spoils what is given back (see documentacion/bitacora.md), a text used too late shows at once.
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 60); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')), TURNS = 4, LONGEST = 20000;
const letters = ['a', 'b', ' ', '0', 'ñ', '€', '|', 'Z', '😀'], KEEP = 3, vars = ['a', 'b', 'c'], functions = `M eco
L x TX A
TAG x A
M doble
L x TX A
I r TX A
Z r x OB x A
TAG r A
M cambia
L x TX, y TX A
Z x y OB "." A
Z y x A
TAG y A
M elige
L x TX, y TX A
S x H== y T
TAG x A
TAA
TAG y A
M guarda
L x TX A
F l x A
FB l x OB "!" A
Z l2 l A
FZ l2 1 LF l 2 A
FJ l A
TAG LF l2 1 A
M vueltas
L x TX A
I r TX A
Z i 1 A
G i H<= 3
Z r x OB i A
S i H== 3 T TAG r A TAA
Z i i BJ 1 A
TAA
TAG r A
M principal`.split('\n');
let lines = 0, programs = 0;
while (programs < N) {
  let len = { L: KEEP, M: KEEP };                       // lengths known while writing; each turn starts and ends with the same
  const body = [], say = (code, run) => body.push([code, run]);
  const literal = () => { const t = Array.from({ length: rnd(4) ? rnd(9) : rnd(200) }, () => pick(letters)).join(''); return [`"${t}"`, () => t]; };
  const call = (name, f, args) => [`MI ${name} (${args.map(x => x[0]).join(', ')})`, s => f(...args.map(x => x[1](s)))];
  const joined = d => { const p = [...Array.from({ length: 1 + rnd(3) }, () => text(d - 1)), ['n', s => String(s.n)]]; if (rnd(2)) p.reverse(); return [`(${p.map(x => x[0]).join(' OB ')})`, s => p.map(x => x[1](s)).join('')]; };
  const text = d => { const q = rnd(d > 0 ? 16 : 8);
    if (q < 2) return literal(); if (q < 5) { const v = pick(vars); return [v, s => s[v]]; }
    if (q < 6) { const l = pick(['L', 'M']), i = rnd(len[l]); return [`LF ${l.toLowerCase()}l ${i + 1}`, s => s[l][i]]; }
    if (q < 7) { const g = pick(['G', 'H']), i = rnd(9); return [`LF ${g.toLowerCase()}g (${1 + (i / 3 | 0)}, ${1 + i % 3})`, s => s[g][i]]; }
    if (q < 8) { const k = rnd(2); return [`LF mapa (k${k} dato TX)`, s => s.P.find(r => r[0] === `k${k}` && r[1] === 'dato')[2]]; }
    if (q < 11) return joined(d);
    const x = text(d - 1), y = () => text(d - 1);
    return pick([() => call('eco', x => x, [x]), () => call('doble', x => x + x, [x]), () => call('cambia', (x, y) => y + '.', [x, y()]), () => call('elige', (x, y) => y, [x, y()]), () => call('guarda', x => x + '!', [x]), () => call('vueltas', x => x + '3', [x])])(); };
  const add = (s, r) => { if (!s.P.some(q => q.every((w, i) => w === r[i]))) s.P.push(r); };
  say('Z ml ll A', s => { s.M = [...s.L]; }); say('I t TX A', s => { s.t = ''; });
  for (let i = 0; i < 60; i++) {
    const q = rnd(26), v = pick([...vars, 't']), [c, f] = text(2), l = pick(['L', 'M']), ln = l.toLowerCase() + 'l', g = pick(['G', 'H']), at = rnd(9), place = `(${1 + (at / 3 | 0)}, ${1 + at % 3})`;
    if (q < 6) say(`Z ${v} ${c} A`, s => { s[v] = f(s); });
    else if (q < 8) { say(`FB ${ln} ${c} A`, s => { s[l].push(f(s)); }); len[l]++; }
    else if (q < 10) { const j = rnd(len[l]); say(`FZ ${ln} ${j + 1} ${c} A`, s => { s[l][j] = f(s); }); }
    else if (q < 11) { if (len[l] > KEEP) { len[l]--; say(`FJ ${ln} A`, s => { s[l].pop(); }); } }
    else if (q < 13) say(`FZ ${g.toLowerCase()}g ${place} ${c} A`, s => { s[g][at] = f(s); });
    else if (q < 14) { const o = l === 'L' ? 'M' : 'L'; len[l] = len[o]; say(`Z ${ln} ${o.toLowerCase()}l A`, s => { s[l] = [...s[o]]; }); }
    else if (q < 15) say('Z hg gg A', s => { s.H = [...s.G]; });
    else if (q < 16) { say(`FII d${i} (${rnd(2) ? '3, 3' : '40, 40'}) Z ${c} A`, s => { s[`d${i}`] = f(s); }); const [c2, f2] = text(1); say(`FZ d${i} (2, 2) ${c2} A`, s => { s.x = f2(s); }); say(`Z e${i} d${i} A`, () => {}); say(`FZ d${i} (2, 2) LF d${i} (1, 1) A`, () => {}); say(`V LF e${i} (2, 2), LF e${i} (1, 1), LF d${i} (2, 2) A`, (s, out) => out.push(`${s.x} ${s[`d${i}`]} ${s[`d${i}`]}`)); }
    else if (q < 18) { const k = rnd(2); say(`FZ mapa (k${k} dato) ${c} A`, s => { const w = f(s); if (s.P.some(r => r[0] === `k${k}` && r[1] === 'dato' && r[2] === w)) return; s.P = s.P.filter(r => r[0] !== `k${k}` || r[1] !== 'dato'); s.P.push([`k${k}`, 'dato', w]); }); }
    else if (q < 20) { const [c2, f2] = text(1); say(`FB mapa ((${c}) une (${c2})) A`, s => add(s, [f(s), 'une', f2(s)])); }
    else if (q < 21) { say(`V LF mapa ((${c}) une) A`, (s, out) => { const w = f(s); out.push(s.P.filter(r => r[0] === w && r[1] === 'une').map(r => r[2]).join(' ')); }); if (rnd(2)) say(`FJ mapa ((${c}) une) A`, s => { const w = f(s); s.P = s.P.filter(r => r[0] !== w || r[1] !== 'une'); }); }
    else if (q < 22) { say('Z otro mapa A', () => {}); if (rnd(2)) say('Z mapa otro A', () => {}); }
    else if (q < 23) { const [c2, f2] = rnd(2) ? text(1) : [c, f]; say(`V ${c[0] === '(' ? `MI eco ${c}` : c} H== ${c2} A`, /* two unions compare their pieces */ (s, out) => out.push(f(s) === f2(s) ? 'si' : 'no')); }
    else if (q < 24) { const [c2, f2] = rnd(2) ? text(1) : [c, f]; say(`U ${c} X ${c2} Z ${v} ${c} A V ${v} A DE Z ${v} "" A TAA`, (s, out) => { if (f(s) === f2(s)) { s[v] = f(s); out.push(s[v]); } else s[v] = ''; }); }
    else say(`V ${c}, ${v} A`, (s, out) => out.push(`${f(s)} ${s[v]}`));
  }
  for (const l of ['L', 'M']) while (len[l] > KEEP) { len[l]--; say(`FJ ${l.toLowerCase()}l A`, s => { s[l].pop(); }); }
  // reset, so that nothing grows without end; and everything that is kept, shown
  say('V a, b, c, t, ll, ml, gg, hg A', (s, out) => out.push([s.a, s.b, s.c, s.t, ...s.L, ...s.M].join(' '), ...[s.G, s.H].flatMap(g => [0, 3, 6].map(i => g.slice(i, i + 3).join(' ')))));
  for (const v of vars) if (rnd(2)) { const [c, f] = literal(); say(`Z ${v} ${c} A`, s => { s[v] = f(s); }); }
  const src = [...functions, 'Z a "uno" A', 'Z b "dos" A', 'Z c "" A', 'F ll "x" "y" "z" A', 'Z ml ll A', 'FII gg (3, 3) Z "g" A', 'Z hg gg A', 'FW mapa A', 'FW otro A', 'FZ mapa (k0 dato) "d" A', 'FZ mapa (k1 dato) "e" A', 'Z n 0 A', `G n H< ${TURNS}`, ...body.map(x => x[0]), 'Z n n BJ 1 A', 'TAA', 'TGA'].map(x => x.replace(/^I t TX A$/, 'I t TX A'));
  const s = { n: 0, a: 'uno', b: 'dos', c: '', L: ['x', 'y', 'z'], M: ['x', 'y', 'z'], G: Array(9).fill('g'), H: Array(9).fill('g'), P: [['k0', 'dato', 'd'], ['k1', 'dato', 'e']] }, out = [];
  let long = false;
  for (; s.n < TURNS && !long; s.n++) for (const [, run] of body) { run(s, out); if ([s.a, s.b, s.c, s.t ?? '', ...s.L, ...s.M, ...s.G].some(x => x.length > LONGEST)) { long = true; break; } }
  if (long) continue;
  programs++;
  const file = path.join(dir, 'p.adn'), exe = path.join(dir, `p${programs}.exe`); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status !== 0) { console.log('MAL', file, 'salida', bad + 1, 'quiero', String(out[bad]).slice(0, 200), 'dio', (got[bad] ?? '').slice(0, 200), r.status, r.signal, r.stderr); process.exit(1); }
  fs.unlinkSync(exe); lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones`);
