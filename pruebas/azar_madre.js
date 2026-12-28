// The mother: seeds at random, and what each child says compared with the genes it claims to have, applied here with BigInt.
//   node pruebas/azar_madre.js [seeds] [seed] [compiler]
//   node pruebas/azar_madre.js suerte [births] [compiler]     how even the luck is
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const lucky = process.argv[2] === 'suerte', N = +(process.argv[lucky ? 3 : 2] ?? (lucky ? 200 : 12)); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')), file = path.join(dir, 's.adn'), exe = path.join(dir, 's.exe');
const bad = (...x) => { console.log('MAL', file, ...x); process.exit(1); };
const run = (...a) => { const r = spawnSync(...a, { encoding: 'utf8', timeout: 20000 }); return { ok: r.status === 0, text: ((r.stdout ?? '') + (r.stderr ?? '')).replace(/\r/g, '').trim() }; };

// what each gene does with rows [name, value]
const near = (rows, f) => rows.slice(1).map((y, i) => f(rows[i], y));
const mirror = (rows, f) => rows.slice(0, rows.length >> 1).map((x, i) => f(x, rows[rows.length - 1 - i]));
const more = (x, y) => [`(${x[0]}+${y[0]})`, x[1] + y[1]], less = (x, y) => [`(${y[0]}-${x[0]})`, y[1] - x[1]];
const genes = {
  'BJ vecinos': r => near(r, more), 'BJ espejo': r => mirror(r, more),
  'BJ escalera': r => { let s = 0n; return r.map(([n, v]) => [`hasta ${n}`, s += v]); },
  'BJ todo': r => [['todo', r.reduce((s, x) => s + x[1], 0n)]],
  'JB vecinos': r => near(r, less), 'JB espejo': r => mirror(r, less),
  'JB hasta el mayor': r => { const m = r.reduce((a, x) => x[1] > a ? x[1] : a, r[0][1]); return r.map(([n, v]) => [`a ${n} le falta`, m - v]); } };
const show = (v, tenths) => { if (!tenths) return String(v); const s = v < 0n ? '-' : '', a = v < 0n ? -v : v; return s + a / 10n + (a % 10n ? '.' + a % 10n : ''); };
const chains = (letters, n, most) => { // how many different children there can be
  const own = Object.keys(genes).filter(g => letters.includes(g.slice(0, 2))), rows = Array.from({ length: n }, () => ['', 0n]);
  const go = (r, left) => left && r.length > 1 ? own.reduce((s, g) => s + 1 + go(genes[g](r), left - 1), 0) : 0; return go(rows, most); };

const birth = () => { const c = run(adn, [file, exe]); if (!c.ok) bad(c.text);
  const m = c.text.match(/^(Nació|Vuelve) (s_[0-9a-f]{16}\.adn): (\S+), (.*)$/m); if (!m) bad('no dice quién nació', c.text);
  return { again: m[1] === 'Vuelve', child: m[2], list: m[3], way: m[4].split(', '), turns: c.text.match(/^Suerte: (\d+) /m)?.[1] }; };

if (lucky) {
  fs.writeFileSync(file, 'BJ JB A\nedad 52 20 35 41 A\n'); const first = new Map(), turns = new Set(), kids = new Set();
  for (let i = 0; i < N; i++) { const b = birth(); fs.rmSync(path.join(dir, b.child)); first.set(b.way[0], (first.get(b.way[0]) ?? 0) + 1); turns.add(b.turns); kids.add(b.child); }
  const hope = N / 7, chi = Object.keys(genes).reduce((s, g) => s + ((first.get(g) ?? 0) - hope) ** 2 / hope, 0);
  console.log(`${N} nacimientos: ${kids.size} hijos distintos, ${turns.size} sumas distintas; primer gen: ${[...first].map(x => x.join(' ')).join(', ')}; chi ${chi.toFixed(1)}`);
  fs.rmSync(dir, { recursive: true });
  if (chi > 27.9 || turns.size < N * 0.9) { console.log('MAL: la suerte está cargada'); process.exit(1); } // 27.9 = one in 10,000 with 6 degrees
  process.exit(0);
}
let born = 0, whole = 0;
for (let p = 0; p < N; p++) {
  for (const f of fs.readdirSync(dir)) fs.rmSync(path.join(dir, f));
  const few = p % 3 === 0, n = few ? 2 + rnd(2) : 2 + rnd(7), letters = few ? [pick(['BJ', 'JB'])] : Array.from({ length: 1 + rnd(5) }, () => pick(['BJ', 'JB']));
  const texts = rnd(3), words = ['Ana', 'Luis', 'eva', 'Ñandú', 'Tito_2', 'MARÍA', 'x', 'Mendoza', 'A1'], names = Array.from({ length: n }, () => []), lists = [], body = [];
  for (let t = 0; t < texts; t++) body.push(`texto${t} ` + names.map(x => { const w = pick(words), q = rnd(3); x.push(q ? w : w + ' B'); return q ? w : `"${w} B"`; }).join(pick([' ', '\n  ', ' # nada A 5\n'])) + ' A');
  if (!rnd(4)) body.push('casado ' + names.map(() => pick(['si', 'no'])).join(' ') + ' A');
  const many = few ? 1 : 1 + rnd(3);
  for (let l = 0; l < many; l++) {
    const tenths = rnd(3) === 0, name = pick(['edad', 'valor', 'i', 'suma1', 'año']) + l;
    const vals = names.map((_, k) => { const top = pick([10, 100, 1e6]); let v = BigInt(rnd(top) - (rnd(3) ? 0 : top)); if (!rnd(12)) v = v * 10n ** 30n; if (tenths) return [v, k === 1 || rnd(2) ? `${v < 0n ? '-' : ''}${(v < 0n ? -v : v) / 10n}.${(v < 0n ? -v : v) % 10n}` : (v = v / 10n * 10n, String(v / 10n)), v];
      const w = BigInt(rnd(50)); return [v, rnd(4) ? String(v) : `(${v} BJ (${w} BO 2))`, v]; }).map(x => { const m = x[1].match(/^\((-?\d+) BJ \((\d+) BO 2\)\)$/); return [m ? BigInt(m[1]) + 2n * BigInt(m[2]) : tenths && !x[1].includes('.') ? BigInt(x[1]) * 10n : x[0], tenths && !rnd(4) ? `(${x[1]} JO 1.0)` : x[1]]; });
    lists.push({ name, tenths, vals: vals.map(x => x[0]) }); body.splice(rnd(body.length + 1), 0, `${name} ${vals.map(x => x[1]).join(' ')} A`);
  }
  fs.writeFileSync(file, `# semilla\n${letters.join(' ')} A\n${body.join('\n')}\n`);
  const most = Math.max(3, letters.length), all = chains(letters, n, most) * lists.length, seen = new Set(), times = few && all <= 40 ? all + 1 : 5; if (times > 5) whole++;
  for (let b = 0; b < times; b++) {
    const k = birth(), l = lists.find(x => x.name === k.list); if (!l) bad('no es una lista', k.list);
    if (k.way.length > most || k.way.some(g => !genes[g] || !letters.includes(g.slice(0, 2)))) bad('genes de más', k.way);
    if (seen.has(k.child) !== k.again || k.again !== (seen.size === all)) bad('nacieron', seen.size, 'de', all, 'y', k.child, k.again ? 'vuelve' : 'nace'); seen.add(k.child);
    let rows = l.vals.map((v, i) => [names[i].join(' ') || `${l.name} ${i + 1}`, v]);
    for (const g of k.way) { if (rows.length < 2) bad('un gen sin pareja', k.way); rows = genes[g](rows); }
    const want = rows.map(([a, v]) => `${a}: ${show(v, l.tenths)}`).join('\n'), got = run(exe, []);
    if (!got.ok || got.text !== want) bad(k.list, k.way, '\nquiero', want, '\ndio', got.text);
    const kid = path.join(dir, k.child), c = run(adn, [kid, path.join(dir, 'k.exe')]); if (!c.ok) bad('el hijo solo no compila', c.text);
    if (run(path.join(dir, 'k.exe'), []).text !== want) bad('el hijo solo dice otra cosa', k.child); born++;
  }
}
// the genes stay in the compiler: they do not travel inside the programs
fs.writeFileSync(file, 'M principal\nV 1 A\nTGA\n'); if (!run(adn, [file, exe]).ok || fs.readFileSync(exe).includes('@BJ')) bad('los genes viajan en cada programa');
// a long shape makes long children: twelve that are all short would happen once in a million
for (const f of fs.readdirSync(dir)) fs.rmSync(path.join(dir, f));
fs.writeFileSync(file, 'JB JB JB JB JB JB A\nx 9 4 7 1 8 2 6 3 A\n');
if (!Array.from({ length: 12 }, birth).some(k => k.way.length > 3)) bad('la forma larga sólo tiene hijos cortos');
fs.rmSync(dir, { recursive: true });
if (!whole) { console.log('MAL: ninguna familia completa'); process.exit(1); }
console.log(`bien: ${N} semillas, ${born} nacimientos, ${whole} familias completas`);
