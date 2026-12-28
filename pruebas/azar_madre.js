// The mother: seeds at random. The sequence that each child carries is grown again here, with BigInt, and has to say the same.
//   node pruebas/azar_madre.js [seeds] [seed] [compiler]
//   node pruebas/azar_madre.js suerte [births] [compiler]     how even the luck is
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const lucky = process.argv[2] === 'suerte', N = +(process.argv[lucky ? 3 : 2] ?? (lucky ? 200 : 12)); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')), file = path.join(dir, 's.adn'), exe = path.join(dir, 's.exe');
const bad = (...x) => { console.log('MAL', file, ...x); process.exit(1); };
const run = (...a) => { const r = spawnSync(...a, { encoding: 'utf8', timeout: 20000 }); return { ok: r.status === 0, text: ((r.stdout ?? '') + (r.stderr ?? '')).replace(/\r/g, '').trimEnd() }; };
const clear = () => { for (const f of fs.readdirSync(dir)) fs.rmSync(path.join(dir, f)); };

// letter, what happens to the rows, how it is told, and the operation; the ones with two take the rows of another cell
const near = f => x => x.slice(1).map((y, i) => f(x[i], y)), ends = f => x => x.slice(0, x.length >> 1).map((y, i) => f(y, x[x.length - 1 - i]));
const genes = {
  suma_vecinos: ['BJ', '-', t => `${t}, de a dos vecinos`, near((a, b) => a + b)],
  suma_espejo: ['BJ', '/', t => `${t}, juntando las puntas`, ends((a, b) => a + b)],
  acumula: ['BJ', '=', t => `${t}, acumulado`, x => { let s = 0n; return x.map(v => s += v); }],
  total: ['BJ', '1', t => `total de ${t}`, x => [x.reduce((a, b) => a + b, 0n)]],
  suma_dos: ['BJ', '=', (t, u) => `${t} más ${u}`, (x, y) => x.map((v, i) => v + y[i]), 2],
  cambia: ['JB', '-', t => `cuánto cambia ${t}`, near((a, b) => b - a)],
  puntas: ['JB', '/', t => `diferencia entre las puntas de ${t}`, ends((a, b) => b - a)],
  falta: ['JB', '=', t => `lo que falta para el mayor en ${t}`, x => { const m = x.reduce((a, b) => b > a ? b : a); return x.map(v => m - v); }],
  resta_dos: ['JB', '=', (t, u) => `${t} menos ${u}`, (x, y) => x.map((v, i) => v - y[i]), 2],
  por: ['BO', '=', (t, u) => `${t} por ${u}`, (x, y, ten) => x.map((v, i) => v * y[i]), 2] };
const poolOf = letters => letters.flatMap(l => Object.keys(genes).filter(g => genes[g][0] === l));
// a value is [number, how many tenths it carries]: products add them
const show = (v, places) => { const s = v < 0n ? '-' : '', a = String(v < 0n ? -v : v).padStart(places + 1, '0'), f = places ? a.slice(-places).replace(/0+$/, '') : ''; return s + (places ? a.slice(0, -places) : a) + (f && '.' + f); };
const level = (x, from, to) => x.map(v => v * 10n ** BigInt(to - from));
const held = c => c.gene ? `(${c.title})` : c.title;
const grow = (dna, life, lists, names) => { // -> cells
  const cells = lists.map((l, i) => ({ id: i, title: l.name, v: l.vals, places: l.places, rows: lists.findIndex(x => x.vals.length === l.vals.length), names, life, pos: Math.floor(i * dna.length / lists.length), kids: [] }));
  for (let q = 0; q < cells.length; q++) { const c = cells[q]; if (!c.life || c.v.length < 2) continue;
    for (const pos of [c.pos, (c.pos + (dna.length >> 1) + q) % dna.length]) { const g = dna[pos], [letter, how, tell, op, two] = genes[g]; let mate = null;
      if (two) { for (let k = 1; k < cells.length && !mate; k++) { const x = cells[(q + k) % cells.length]; if (x.rows === c.rows && x.v.length === c.v.length) mate = x; } if (!mate) continue; }
      if (c.kids.some(k => k.gene === g && k.from === c && k.mate === mate)) continue;
      let places = c.places, v; if (!two) v = op(c.v); else if (letter === 'BO') { places += mate.places; v = op(c.v, mate.v); } else { places = Math.max(places, mate.places); v = op(level(c.v, c.places, places), level(mate.v, mate.places, places)); }
      const kid = { id: cells.length, gene: g, from: c, mate, title: two ? tell(held(c), held(mate)) : tell(held(c)), v, places, life: c.life - 1, pos: (pos + 1) % dna.length, kids: [], rows: c.rows, names: c.names };
      if (how === '-' || how === '/') { kid.rows = kid.id; kid.names = (how === '-' ? near : ends)((a, b) => `${a} y ${b}`)(c.names); }
      cells.push(kid); c.kids.push(kid); if (mate) mate.used = true; } }
  return cells; };
const speak = cells => cells.filter(c => !c.kids.length && !c.used).map(c => `${c.title}:\n` + c.v.map((v, i) => '    ' + (c.v.length === c.names.length ? `${c.names[i]}: ` : '') + show(v, c.places)).join('\n')).join('\n');
const G = 0x9E3779B97F4A7C15n, M = (1n << 64n) - 1n;
const hash = b => { let h = G; for (const x of b) h = (h ^ BigInt(x)) * G & M; return ((h << 32n | h >> 32n) & M).toString(16).padStart(16, '0'); };

const birth = () => { const c = run(adn, [file, exe]); if (!c.ok) bad(c.text);
  const m = c.text.match(/^(Nació|Vuelve) (s_([0-9a-f]{16})\.adn): (\d+) células(?:, de (.*))?$/m); if (!m) bad('no dice quién nació', c.text);
  const text = fs.readFileSync(path.join(dir, m[2])), told = text.toString().match(/^# .*\n# Secuencia: (.*)\n# Padres: (.*)\n\n/); if (!told) bad('no lleva su secuencia', m[2]);
  if (m[1] === 'Nació' ? told[2] !== m[5] : m[5]) bad('dice otros padres', told[2], m[5]); if (hash(text.subarray(Buffer.byteLength(told[0]))) !== m[3]) bad('ese no es su nombre', m[2]);
  return { again: m[1] === 'Vuelve', child: m[2], cells: +m[4], dna: told[1].split(' '), of: told[2] === 'la suerte' ? [] : told[2].split(' y '), turns: c.text.match(/^Suerte: (\d+) /m)?.[1] }; };

if (lucky) {
  fs.writeFileSync(file, 'BJ JB A\nedad 52 20 35 41 A\n'); const count = {}, turns = new Set(), kids = new Set(), all = poolOf(['BJ', 'JB']);
  for (let i = 0; i < N; i++) { const b = birth(); if (b.of.length) bad('no tiene padres'); fs.rmSync(path.join(dir, b.child)); for (const g of b.dna) count[g] = (count[g] ?? 0) + 1; turns.add(b.turns); kids.add(b.child); }
  const hope = N, chi = all.reduce((s, g) => s + ((count[g] ?? 0) - hope) ** 2 / hope, 0);
  console.log(`${N} nacimientos: ${kids.size} hijos distintos, ${turns.size} sumas distintas; genes: ${all.map(g => g + ' ' + count[g]).join(', ')}; chi ${chi.toFixed(1)}`);
  fs.rmSync(dir, { recursive: true });
  if (chi > 31.8 || turns.size < N * 0.9) { console.log('MAL: la suerte está cargada'); process.exit(1); } // 31.8 = one in 10,000 with 8 degrees
  process.exit(0);
}
let born = 0, whole = 0, heirs = 0, biggest = 0;
for (let p = 0; p < N; p++) {
  clear();
  const few = p % 4 === 0, n = 2 + rnd(few ? 1 : 7), letters = few ? [pick(['BJ', 'JB'])] : Array.from({ length: 1 + rnd(5) }, () => pick(['BJ', 'JB', 'BO']));
  const texts = rnd(3), words = ['Ana', 'Luis', 'eva', 'Ñandú', 'Tito_2', 'MARÍA', 'x', 'Mendoza', 'A1'], names = Array.from({ length: n }, () => []), lists = [], body = [];
  for (let t = 0; t < texts; t++) body.push(`texto${t} ` + names.map(x => { const w = pick(words), q = rnd(3); x.push(q ? w : w + ' B'); return q ? w : `"${w} B"`; }).join(pick([' ', '\n  ', ' # nada A 5\n'])) + ' A');
  if (!rnd(4)) body.push('casado ' + names.map(() => pick(['si', 'no'])).join(' ') + ' A');
  const many = few ? 1 : 1 + rnd(3) + (letters.includes('BO') ? 1 : 0), dec = !rnd(3);
  for (let l = 0; l < many; l++) {
    const name = pick(['edad', 'valor', 'total', 'suma_dos', 'año']) + l, tenth = dec && rnd(2), vals = [], said = [];
    for (let k = 0; k < n; k++) { let v = BigInt(rnd(pick([10, 100, 1e6])) - (rnd(3) ? 0 : 50)); if (!rnd(12)) v *= 10n ** 30n;
      if (tenth) { const s = show(v, 1); vals.push(v); said.push(k === 0 || rnd(4) ? s : `(${s} JO 1.0)`); if (k === 0 && !s.includes('.')) said[0] = s + '.0'; }
      else if (rnd(4)) { vals.push(v); said.push(String(v)); } else { const w = BigInt(rnd(50)); vals.push(v + w * 2n); said.push(`(${v} BJ (${w} BO 2))`); } }
    lists.push({ name, places: tenth ? 1 : 0, vals }); body.push(`${name} ${said.join(' ')} A`);
  }
  if (texts === 1 && rnd(2)) body.push(body.shift());
  fs.writeFileSync(file, `# semilla\n${letters.join(' ')} A\n${body.join('\n')}\n`);
  const pool = poolOf(letters), rows = names.map((x, i) => x.join(' ') || String(i + 1)), seen = new Map(), shape = d => grow(d, letters.length, lists, rows).map(c => `${c.gene}/${c.from?.id}/${c.mate?.id}`).join();
  let all = 0; if (few) { const s = new Set(), d = Array(pool.length).fill(0); for (;;) { const b = shape(d.map(i => pool[i])); if (b.includes('/0/')) s.add(b); let i = 0; while (i < d.length && ++d[i] === pool.length) d[i++] = 0; if (i === d.length) break; } all = s.size; whole++; }
  const times = few ? Math.min(all + 3, 30) : 6;
  for (let b = 0; b < times; b++) {
    const k = birth(), cells = grow(k.dna, letters.length, lists, rows); biggest = Math.max(biggest, cells.length);
    if (k.dna.some(g => !pool.includes(g)) || k.dna.length !== pool.length) bad('una secuencia de otra forma', k.dna);
    if (k.cells !== cells.length) bad('dice', k.cells, 'células y son', cells.length, k.child);
    if (seen.has(k.child) !== k.again) bad(k.child, k.again ? 'vuelve sin haber nacido' : 'nace dos veces');
    if (few && k.again && seen.size < all * 0.8) bad('vuelve cuando nacieron', seen.size, 'de', all);
    if (!k.again) { // two parents if there are, crossed at one point, and up to one gene of luck for each
      if (k.of.length !== Math.min(2, seen.size) || new Set(k.of).size !== k.of.length) bad('padres', k.of, 'de', seen.size);
      if (k.of.length) { const [x, y = x] = k.of.map(h => seen.get(`s_${h}.adn`)); if (!x || !y) bad('padres que no existen', k.of); let best = 99;
        for (let cut = 1; cut <= Math.max(1, x.length - 1); cut++) best = Math.min(best, k.dna.filter((g, i) => g !== (i < cut ? x : y)[i]).length); if (best > 2) bad('no se parece a sus padres', k.child); heirs++; }
      seen.set(k.child, k.dna); }
    const want = speak(cells), got = run(exe, []); if (!got.ok || got.text !== want) bad(k.child, '\nquiero', want, '\ndio', got.text);
    const c = run(adn, [path.join(dir, k.child), path.join(dir, 'k.exe')]); if (!c.ok) bad('el hijo solo no compila', c.text);
    if (run(path.join(dir, 'k.exe'), []).text !== want) bad('el hijo solo dice otra cosa', k.child); born++;
  }
}
// strange families: the shape changes, or someone touched the children
{ clear(); const put = shape => fs.writeFileSync(file, shape + ' A\nprecio 3 5 9 A\ncantidad 7 1 4 A\n'), kids = () => fs.readdirSync(dir).filter(f => /^s_.{16}\.adn$/.test(f));
  put('BJ'); for (let i = 0; i < 4; i++) birth(); put('JB BO'); const mine = poolOf(['JB', 'BO']);
  for (let i = 0; i < 6; i++) { const b = birth(); if (b.dna.some(g => !mine.includes(g))) bad('un gen que la forma no pide', b.dna); }
  const texts = ['', '# Secuencia:', '# Secuencia: nada por', '# Secuencia: por', '# hola\n# Secuencia:\n', '#', 'M principal', '\0\0', '# Secuencia: ' + 'por '.repeat(5000)];
  for (const f of kids()) fs.rmSync(path.join(dir, f)); texts.forEach((t, i) => fs.writeFileSync(path.join(dir, 's_' + String(i).padStart(16, '0') + '.adn'), t)); fs.mkdirSync(path.join(dir, 's_carpeta_carpeta.adn'));
  for (let i = 0; i < 25; i++) { const b = birth(); if (b.dna.some(g => !mine.includes(g))) bad('un gen inventado', b.dna); if (b.of.some(h => /^0{15}[01245678]$/.test(h) && ![2, 3, 8].includes(+h))) bad('un padre sin secuencia', b.of);
    const text = run(exe, []); if (!text.ok) bad('no corre', b.child); }
  texts.forEach((t, i) => { if (fs.readFileSync(path.join(dir, 's_' + String(i).padStart(16, '0') + '.adn'), 'utf8') !== t) bad('pisó un archivo que no es suyo', i); });
  fs.rmdirSync(path.join(dir, 's_carpeta_carpeta.adn')); }
// the genes stay in the compiler: they do not travel inside the programs
fs.writeFileSync(file, 'M principal\nV 1 A\nTGA\n'); if (!run(adn, [file, exe]).ok || fs.readFileSync(exe).includes('@BJ')) bad('los genes viajan en cada programa');
fs.rmSync(dir, { recursive: true });
if (!whole || !heirs && N > 1 || biggest < 9 && N > 5) { console.log('MAL: no se probó todo', whole, heirs, biggest); process.exit(1); }
console.log(`bien: ${N} semillas, ${born} nacimientos, ${heirs} con padres, ${whole} familias chicas, el mayor de ${biggest} células`);
