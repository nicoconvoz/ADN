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

// exact numbers, a numerator and a denominator of 64 bits as the mother has them; null is what she does not know
let wide = false; // the programs have no limit: they are followed apart
const TOP = (1n << 63n) - 1n, fit = (...x) => wide || x.every(v => v <= TOP && v >= -TOP), gcd = (a, b) => { a = a < 0n ? -a : a; while (b) [a, b] = [b, a % b]; return a; };
const less = ([n, d]) => { if (!fit(n, d) || !d) return null; if (d < 0n) [n, d] = [-n, -d]; const g = gcd(n, d); return [n / g, d / g]; };
const add = (a, b) => fit(a[0] * b[1], b[0] * a[1], a[1] * b[1]) ? less([a[0] * b[1] + b[0] * a[1], a[1] * b[1]]) : null, sub = (a, b) => add(a, [-b[0], b[1]]);
const mul = (a, b) => less([a[0] * b[0], a[1] * b[1]]), div = (a, b) => b[0] ? less([a[0] * b[1], a[1] * b[0]]) : null;
const mod = (a, b) => { if (!b[0] || !fit(a[0] * b[1], a[1] * b[0])) return null; const q = a[0] * b[1] / (a[1] * b[0]); return fit(b[0] * q) ? sub(a, [b[0] * q, b[1]]) : null; };
const all = (n, f) => { const r = []; for (let i = 0; i < n; i++) { const v = f(i, r); if (!v) return null; r.push(v); } return r; }, sum = x => x.reduce((a, b) => a && add(a, b));
const near = f => x => all(x.length - 1, i => f(x[i + 1], x[i])), ends = f => x => all(x.length >> 1, i => f(x[x.length - 1 - i], x[i])), two = f => (x, y) => all(x.length, i => f(x[i], y[i]));
// letter, what happens to the rows, how it is told, and the operation; the ones with two take the rows of another cell
const genes = {
  suma_dos: ['BJ', '=', (t, u) => `${t} más ${u}`, two(add), 2], por: ['BO', '=', (t, u) => `${t} por ${u}`, two(mul), 2],
  resta_dos: ['JB', '=', (t, u) => `${t} menos ${u}`, two(sub), 2], divide_dos: ['JO', '=', (t, u) => `${t} dividido ${u}`, two(div), 2],
  sobra_dos: ['OJ', '=', (t, u) => `lo que sobra de ${t} dividido ${u}`, two(mod), 2],
  acumula: ['BJ', '=', t => `${t}, acumulado`, x => all(x.length, (i, r) => i ? add(x[i], r[i - 1]) : x[0])],
  cuadrado: ['BO', '=', t => `${t} por sí mismo`, x => all(x.length, i => mul(x[i], x[i]))],
  falta: ['JB', '=', t => `lo que falta para el mayor en ${t}`, x => { const m = x.reduce((a, b) => b[0] * a[1] > a[0] * b[1] ? b : a); return all(x.length, i => sub(m, x[i])); }],
  porcentaje: ['JO', '=', t => `qué porcentaje del total es ${t}`, x => { const s = sum(x); return s && all(x.length, i => { const c = mul(x[i], [100n, 1n]); return c && div(c, s); }); }],
  de_a_dos: ['OJ', '=', t => `lo que sobra de ${t} de a dos`, x => all(x.length, i => mod(x[i], [2n, 1n]))],
  cambia: ['JB', '-', t => `cuánto cambia ${t}`, near(sub)], crece: ['JO', '-', t => `cuántas veces el anterior es ${t}`, near(div)],
  suma_vecinos: ['BJ', '-', t => `${t}, de a dos vecinos`, near(add)], sobra_vecinos: ['OJ', '-', t => `lo que sobra de ${t} dividido el anterior`, near(mod)],
  suma_espejo: ['BJ', '/', t => `${t}, juntando las puntas`, ends(add)], puntas: ['JB', '/', t => `diferencia entre las puntas de ${t}`, ends(sub)],
  total: ['BJ', '1', t => `total de ${t}`, x => { const s = sum(x); return s && [s]; }], promedio: ['JO', '1', t => `promedio de ${t}`, x => { const s = sum(x), p = s && div(s, [BigInt(x.length), 1n]); return p && [p]; }] };
// the ones that draw and the ones that write. A sentence takes the rows with their names, and what it is about
const best = (x, f) => x.reduce((g, v, i) => f(v[0] * x[g][1] - x[g][0] * v[1]) ? i : g, 0), sign = v => v[0] > 0n ? 1 : v[0] < 0n ? -1 : 0, diffs = x => near(sub)(x).map(sign), letter = s => [...s];
const draws = (told, two) => ['FV', 'd', told, null, two], again = (told, two) => ['FV', 'D', told, null, two], says = (told, op, two) => ['V', 't', told, op, two];
Object.assign(genes, { camino: draws(t => `camino que avanza y dobla con ${t}`), camino_dos: draws((t, u) => `camino que avanza con ${t} y dobla con ${u}`, 2), flor: draws(t => `flor de ${t}`), anillos: draws(t => `anillos de ${t}`),
  telar: draws(t => `telar de ${t}`), lazos: draws((t, u) => `lazos entre ${t} y ${u}`, 2), ciudad: draws(t => `ciudad de ${t}`), gira_tres: again(t => `${t}, tres veces en ronda`), gira_cinco: again(t => `${t}, cinco veces en ronda`),
  gira_ocho: again(t => `${t}, ocho veces en ronda`), espejo: again(t => `${t}, con su espejo`), adentro: again(t => `${t}, una adentro de otra`), ramas: again(t => `${t}, en tres ramas`), juntos: again((t, u) => `${t} encima de ${u}`, 2),
  gana: says(t => t, (t, n, x) => `Nadie le gana a ${n[best(x, d => d > 0n)]} en ${t}.`), ultimo: says(t => t, (t, n, x) => `En ${t}, nadie es más chico que ${n[best(x, d => d < 0n)]}, y no le importa.`),
  baile: says(t => t, (t, n, x) => { const w = diffs(x).map(s => ['baja', 'descansa', 'sube'][s + 1]), z = w.pop(); return `${t}: ${w.length ? w.join(', ') + ' y ' : ''}${z}.`; }),
  solo: says(t => t, (t, n, x) => { const g = best(x, d => d > 0n), s = sign(sub(add(x[g], x[g]), sum(x))); return `En ${t}, ` + (s > 0 ? `${n[g]} solo pasa a los demás juntos.` : s ? `los demás juntos pasan a ${n[g]}.` : `${n[g]} vale igual que los demás juntos.`); }),
  cruza: says(t => t, (t, n, x) => { const a = letter(n[best(x, d => d > 0n)]), b = letter(n[best(x, d => d <= 0n)]); return `Si se cruzan ${a.join('')} y ${b.join('')}, nace ${a.slice(0, a.length + 1 >> 1).join('')}${b.slice(b.length >> 1).join('')}.`; }),
  a_la_par: says(t => t, (t, n, x, u, y) => { const a = diffs(x), b = diffs(y); return `${t} y ${u} van para el mismo lado ${a.filter((s, i) => s === b[i]).length} de ${a.length} veces.`; }, 2) });
const poolOf = letters => letters.flatMap(l => Object.keys(genes).filter(g => genes[g][0] === l));
const show = v => { let [n, d] = v, x = n < 0n ? -n : n, i = x / d, r = x % d, f = '', k = 0; for (; r && k < 9; k++) { r *= 10n; f += r / d; r %= d; } if (r) f = f.slice(0, 2); f = f.replace(/0+$/, ''); return (n < 0n && (i || f) ? '-' : '') + i + (f && '.' + f); };
const held = c => c.gene ? `(${c.title})` : c.title, same = (x, y) => x && y && x.length === y.length && x.every((v, i) => v[0] === y[i][0] && v[1] === y[i][1]);
// what each list is made of, as {list: times}: the same first word is the same thing, and what she learned says the rest
const key = k => Object.keys(k).filter(x => k[x]).sort().map(x => x + '^' + k[x]).join(' '), join = (a, b, s) => { const k = { ...a }; for (const x in b) k[x] = (k[x] ?? 0) + s * b[x]; return k; };
const after = (g, a, b) => { const [l, how, , , two] = genes[g]; return l === 'BO' ? join(a, b ?? a, 1) : l === 'JO' && how !== '1' ? join(a, two ? b : a, -1) : a; };
const kindsOf = (lists, facts) => {
  const k = lists.map(l => ({ [l.name.split('_')[0]]: 1 })), swap = (x, y) => { const a = key(x), b = key(y); if (a === b) return x; const to = k.some(z => key(z) === b) ? [b, x] : [a, y]; k.forEach((z, i) => { if (key(z) === to[0]) k[i] = to[1]; }); return to[1]; };
  const of = e => { if (typeof e === 'number') return k[e]; const a = of(e[1]), b = e.length > 2 ? of(e[2]) : null; return after(e[0], b && !['BO', 'JO'].includes(genes[e[0]][0]) ? swap(a, b) : a, b); };
  for (const f of facts) if (f.list !== undefined) swap(of(f.is), k[f.list]); return k; };
const parse = (text, lists) => { const t = text.match(/[\p{L}\d_]+|[(),]/gu); let i = 0; const one = () => { const w = t[i++]; if (t[i] !== '(') return lists.findIndex(l => l.name === w); i++; const r = [w, one()]; if (t[i] === ',') { i++; r.push(one()); } i++; return r; }; return one(); };
const value = (e, lists) => { if (typeof e === 'number') return lists[e].vals; const x = value(e[1], lists), y = e.length > 2 && value(e[2], lists); return x && y !== null ? genes[e[0]][3](x, y) : null; };
const spell = (e, lists) => typeof e === 'number' ? lists[e].name : genes[e[0]][2](...e.slice(1).map(x => typeof x === 'number' ? lists[x].name : `(${spell(x, lists)})`));
const grow = (dna, life, lists, names, facts) => { // -> cells
  const kinds = kindsOf(lists, facts), known = kinds.map(key);
  const cells = lists.map((l, i) => ({ id: i, title: l.name, n: l.count, v: l.vals, w: l.vals, k: kinds[i], rows: lists.findIndex(x => x.count === l.count), names, life, pos: Math.floor(i * dna.length / lists.length), kids: [] }));
  for (let q = 0; q < cells.length; q++) { const c = cells[q]; if (!c.life || c.n < 2) continue;
    for (let pos of [c.pos, (c.pos + (dna.length >> 1) + q) % dna.length]) { const hers = p => (genes[dna[p]][1] === 'D') === !!c.drawing; let left = dna.length; while (left && !hers(pos)) { pos = (pos + 1) % dna.length; left--; } if (!left) continue; // the first one that is for her
      const g = dna[pos], [letter, how, tell, op, two] = genes[g], other = 'dDt'.includes(how); let mate = null;
      const fits = x => other || (letter === 'BO' ? !Object.keys(c.k).some(y => c.k[y] && x.k[y]) : key(c.k) === key(x.k) || letter === 'JO' && known.includes(key(join(c.k, x.k, -1))));
      if (two) { for (let k = 1; k < cells.length && !mate; k++) { const x = cells[(q + k) % cells.length]; if (x.rows === c.rows && x.n === c.n && fits(x)) mate = x; } if (!mate) continue; }
      if (c.kids.some(k => k.gene === g && k.from === c && k.mate === mate)) continue;
      if (other) { const kid = { id: cells.length, gene: g, from: c, mate, title: how === 'D' ? tell(c.title, mate?.title) : tell(held(c), mate && held(mate)), n: how === 't' ? 1 : 2, k: c.k, life: c.life - 1, pos: (pos + 1) % dna.length, kids: [], rows: how === 't' ? -2 : -1, names: [], drawing: how !== 't' };
        if (how === 't') { wide = true; kid.says = op(c.title, c.names, c.w, mate?.title, mate?.w); wide = false; } cells.push(kid); c.kids.push(kid); if (mate) mate.used = true; continue; }
      const v = c.v && (!two || mate.v) ? op(c.v, mate?.v) : null, k = after(g, c.k, mate?.k);
      if (!v && ['JO', 'OJ'].includes(letter) && g !== 'promedio' && g !== 'de_a_dos') continue; // she cannot tell whether it divides by zero
      if (v && how === '=' && lists.some((l, i) => cells[i].rows === c.rows && key(k) === known[i] && same(v, l.vals))) continue; // that is already a list
      wide = true; const w = op(c.w, mate?.w); wide = false;
      const kid = { id: cells.length, gene: g, from: c, mate, w, title: two ? tell(held(c), held(mate)) : tell(held(c)), n: how === '-' ? c.n - 1 : how === '/' ? c.n >> 1 : how === '1' ? 1 : c.n, v, k, life: c.life - 1, pos: (pos + 1) % dna.length, kids: [], rows: c.rows, names: c.names };
      if (how === '-' || how === '/') { kid.rows = kid.id; kid.names = Array.from({ length: kid.n }, (_, i) => `${c.names[i]} y ${c.names[how === '-' ? i + 1 : c.n - 1 - i]}`); }
      cells.push(kid); c.kids.push(kid); if (mate) mate.used = true; } }
  return cells; };
const speak = (cells, lists, facts) => [...facts.map(f => f.list !== undefined ? `${lists[f.list].name} es ${spell(f.is, lists)}` : `${spell(f.is, lists)}: siempre ${show(f.always)}`),
  ...cells.filter(c => !c.kids.length && !c.used && c.w).map(c => `${c.title}:\n` + c.w.map((v, i) => '    ' + (c.w.length === c.names.length ? `${c.names[i]}: ` : '') + show(v)).join('\n')), ...cells.filter(c => c.says).map(c => c.says)].join('\n');
// what she says she learned: it has to be true
const factsOf = (text, lists) => [...text.matchAll(/^# Aprendió: (\S+) = (.*)$/gm)].map(([, a, b]) => { const is = parse(b, lists), v = value(is, lists), list = lists.findIndex(l => l.name === a);
  if (list >= 0) { if (!same(v, lists[list].vals)) bad('aprendió mal', a, b); return { list, is }; }
  const [n, d = '1'] = a.split('/'); const always = [BigInt(n), BigInt(d)]; if (!v || !v.every(x => same([x], [always]))) bad('no es siempre igual', a, b); return { is, always }; });
const G = 0x9E3779B97F4A7C15n, M = (1n << 64n) - 1n;
const hash = b => { let h = G; for (const x of b) h = (h ^ BigInt(x)) * G & M; return ((h << 32n | h >> 32n) & M).toString(16).padStart(16, '0'); };

const birth = () => { const c = run(adn, [file, exe]); if (!c.ok) bad(c.text);
  const m = c.text.match(/^(Nació|Vuelve) (s_([0-9a-f]{16})\.adn): (\d+) células(?:, de (.*))?$/m); if (!m) bad('no dice quién nació', c.text);
  const text = fs.readFileSync(path.join(dir, m[2])), told = text.toString().match(/^# .*\n# Secuencia: (.*)\n# Padres: (.*)\n\n/); if (!told) bad('no lleva su secuencia', m[2]);
  if (m[1] === 'Nació' ? told[2] !== m[5] : m[5]) bad('dice otros padres', told[2], m[5]); if (hash(text.subarray(Buffer.byteLength(told[0]))) !== m[3]) bad('ese no es su nombre', m[2]);
  return { again: m[1] === 'Vuelve', child: m[2], cells: +m[4], text: text.toString(), dna: told[1].split(' '), of: told[2] === 'la suerte' ? [] : told[2].split(' y '), turns: c.text.match(/^Suerte: (\d+) /m)?.[1] }; };

if (lucky) {
  fs.writeFileSync(file, 'BJ JB A\nedad 52 20 35 41 A\n'); const count = {}, turns = new Set(), kids = new Set(), all = poolOf(['BJ', 'JB']);
  for (let i = 0; i < N; i++) { const b = birth(); if (b.of.length) bad('no tiene padres'); fs.rmSync(path.join(dir, b.child)); for (const g of b.dna) count[g] = (count[g] ?? 0) + 1; turns.add(b.turns); kids.add(b.child); }
  const hope = N, chi = all.reduce((s, g) => s + ((count[g] ?? 0) - hope) ** 2 / hope, 0);
  console.log(`${N} nacimientos: ${kids.size} hijos distintos, ${turns.size} sumas distintas; genes: ${all.map(g => g + ' ' + count[g]).join(', ')}; chi ${chi.toFixed(1)}`);
  fs.rmSync(dir, { recursive: true });
  if (chi > 31.8 || turns.size < N * 0.9) { console.log('MAL: la suerte está cargada'); process.exit(1); } // 31.8 = one in 10,000 with 8 degrees
  process.exit(0);
}
process.env.ADN_SIN_VENTANA = '1'; let drawn = 0, strokes = 0, learned = 0, born = 0, whole = 0, heirs = 0, biggest = 0;
for (let p = 0; p < N; p++) {
  clear();
  const few = p % 4 === 0, n = 2 + rnd(few ? 1 : 7), letters = few ? [pick(['BJ', 'JB', 'OJ'])] : Array.from({ length: 1 + rnd(5) }, () => pick(['BJ', 'JB', 'BO', 'JO', 'OJ']));
  if (p % 4 === 1 || p % 4 === 2) letters.push('V'); if (p % 4 > 1) letters.splice(rnd(letters.length + 1), 0, 'FV');
  const texts = rnd(3), words = ['Ana', 'Luis', 'eva', 'Ñandú', 'Tito_2', 'MARÍA', 'x', 'Mendoza', 'A1'], names = Array.from({ length: n }, () => []), lists = [], body = [];
  for (let t = 0; t < texts; t++) body.push(`texto${t} ` + names.map(x => { const w = pick(words), q = rnd(3); x.push(q ? w : w + ' B'); return q ? w : `"${w} B"`; }).join(pick([' ', '\n  ', ' # nada A 5\n'])) + ' A');
  if (!rnd(4)) body.push('casado ' + names.map(() => pick(['si', 'no'])).join(' ') + ' A');
  const many = few ? 1 : 1 + rnd(4), dec = !rnd(3);
  for (let l = 0; l < many; l++) {
    const name = pick(['edad', 'valor', 'total', 'suma_dos', 'año']) + l, tenth = dec && rnd(2), vals = [], said = [];
    for (let k = 0; k < n; k++) { let v = BigInt(rnd(pick([10, 100, 1e6])) - (rnd(3) ? 0 : 50));       if (tenth) { const s = show([v, 10n]); vals.push(less([v, 10n])); said.push(k === 0 || rnd(4) ? s : pick([`(${s} JO 1.0)`, `(${s} BJ 1.5 JB 1.50)`, `((${s} BO 3) JO 3.0)`])); if (k === 0 && !s.includes('.')) said[0] = s + '.0'; }
      else if (rnd(4)) { vals.push([v, 1n]); said.push(String(v)); } else { const w = BigInt(rnd(50)); vals.push([v + w * 2n, 1n]); said.push(pick([`(${v} BJ (${w} BO 2))`, `(${v} BJ ${w} BO 2)`, `(${w} BO 2 JB (JB ${v}))`, `(${v} BJ (${w} BO 4 BJ 1) JO 2)`])); } }
    lists.push({ name, count: n, vals }); body.push(`${name} ${said.join(' ')} A`);
  }
  if (many > 1 && rnd(3)) { // one that comes from the others
    const [, , , op] = genes[pick(['suma_dos', 'por', 'resta_dos'])], vals = op(lists[0].vals, lists[1].vals); if (vals && vals.every(v => v[1] === 1n)) { lists.push({ name: 'hija', count: n, vals }); body.push(`hija ${vals.map(v => v[0]).join(' ')} A`); } }
  if (texts === 1 && rnd(2)) body.push(body.shift());
  const seedText = `# semilla\n${letters.join(' ')} A\n${body.join('\n')}\n`; fs.writeFileSync(file, seedText);
  const pool = poolOf(letters), rows = names.map((x, i) => x.join(' ') || String(i + 1)), seen = new Map(), shape = d => grow(d, letters.length, lists, rows, facts).map(c => `${c.gene}/${c.from?.id}/${c.mate?.id}`).join();
  let all = 0, facts = []; if (few) { facts = factsOf(birth().text, lists); clear(); fs.writeFileSync(file, seedText); const s = new Set(), d = Array(pool.length).fill(0); for (;;) { const b = shape(d.map(i => pool[i])); if (b.includes('/0/')) s.add(b); let i = 0; while (i < d.length && ++d[i] === pool.length) d[i++] = 0; if (i === d.length) break; } all = s.size; whole++; }
  const times = few ? Math.min(all + 3, 30) : 6;
  for (let b = 0; b < times; b++) {
    const k = birth(); facts = factsOf(k.text, lists); learned += facts.length; const cells = grow(k.dna, letters.length, lists, rows, facts); biggest = Math.max(biggest, cells.length);
    if (k.dna.some(g => !pool.includes(g)) || k.dna.length !== pool.length) bad('una secuencia de otra forma', k.dna);
    if (k.cells !== cells.length) bad('dice', k.cells, 'células y son', cells.length, k.child);
    if (seen.has(k.child) !== k.again) bad(k.child, k.again ? 'vuelve sin haber nacido' : 'nace dos veces');
    if (few && k.again && seen.size < all * 0.8) bad('vuelve cuando nacieron', seen.size, 'de', all);
    if (!k.again) { // two parents if there are, crossed at one point, and up to one gene of luck for each
      if (k.of.length !== Math.min(2, seen.size) || new Set(k.of).size !== k.of.length) bad('padres', k.of, 'de', seen.size);
      if (k.of.length) { const [x, y = x] = k.of.map(h => seen.get(`s_${h}.adn`)); if (!x || !y) bad('padres que no existen', k.of); let best = 99;
        for (let cut = 1; cut <= Math.max(1, x.length - 1); cut++) best = Math.min(best, k.dna.filter((g, i) => g !== (i < cut ? x : y)[i]).length); if (best > 2) bad('no se parece a sus padres', k.child); heirs++; }
      seen.set(k.child, k.dna); }
    // every drawing: strokes of five numbers, with colours, and never so much ink that it hides itself
    const shown = cells.filter(c => c.drawing && !c.kids.length && !c.used); if (shown.length) { const src = k.text.split('\n'), calls = src.filter(l => l.startsWith('MI dibujar'));
      if (calls.join('\n') !== shown.map((c, i) => `MI dibujar ("${c.title}", celula${c.id}, frases, ${i + 1}, ${shown.length}) A`).join('\n')) bad(k.child, 'muestra otros dibujos', calls.join('\n'));
      const out = path.join(dir, 'trazos.txt'), test = path.join(dir, 't.adn'); fs.writeFileSync(test, src.map(l => { const m = l.match(/^MI dibujar \(".*", (celula\d+),/); return m ? `FB "${out.replace(/\\/g, '/')}" ${m[1]} A` : l; }).join('\n')); fs.rmSync(out, { force: true });
      if (!run(adn, [test, path.join(dir, 't.exe')]).ok) bad('no compila para mirar los trazos', k.child); const r = run(path.join(dir, 't.exe'), []); if (!r.ok) bad(k.child, r.text);
      const lines = fs.readFileSync(out, 'utf8').trim().split('\n'); if (lines.length !== shown.length) bad(k.child, lines.length, 'dibujos y son', shown.length);
      lines.forEach((l, i) => { const n = l.trim().split(/\s+/).map(Number), t = shown[i].title; if (n.length % 5 || n.length < 5 || !n.every(Number.isInteger)) bad(k.child, t, 'no son trazos', l.slice(0, 200)); let ink = 0, lo = [1e9, 1e9], hi = [-1e9, -1e9];
        for (let j = 0; j < n.length; j += 5) { if (n[j + 4] <= 0 || n[j + 4] > 0xffffff) bad(k.child, t, 'color', n[j + 4]); for (const e of [0, 1]) { lo[e] = Math.min(lo[e], n[j + e], n[j + e + 2]); hi[e] = Math.max(hi[e], n[j + e], n[j + e + 2]); } }
        const side = Math.max(hi[0] - lo[0], hi[1] - lo[1], 1); for (let j = 0; j < n.length; j += 5) ink += Math.max(Math.abs(n[j] - n[j + 2]), Math.abs(n[j + 1] - n[j + 3])) * 320 / side;
        if (genes[shown[i].gene][1] === 'D' && ink > 320 * 320) bad(k.child, t, 'se tapa solo', ink); strokes += n.length / 5; }); drawn += shown.length; }
    const want = speak(cells, lists, facts), got = run(exe, []); if (!got.ok || got.text !== want) bad(k.child, '\nquiero', want, '\ndio', got.text);
    const c = run(adn, [path.join(dir, k.child), path.join(dir, 'k.exe')]); if (!c.ok) bad('el hijo solo no compila', c.text);
    if (run(path.join(dir, 'k.exe'), []).text !== want) bad('el hijo solo dice otra cosa', k.child); born++;
  }
}
// what is hidden in the numbers, and what is not
{ const see = (body, ...want) => { clear(); fs.writeFileSync(file, 'BJ A\n' + body); const got = [...birth().text.matchAll(/^# Aprendió: (.*)$/gm)].map(x => x[1]).join('; '); if (got !== want.join('; ')) bad('aprendió', got || 'nada', 'y era', want); };
  const p = 'precio 1200 1850 9400 5200 A\ncantidad 40 25 6 10 A\n';
  see(p); see(p + 'importe 48000 46250 56400 52000 A\n', 'importe = por (precio, cantidad)'); see(p + 'importe 48000 46250 56400 52001 A\n');
  see('lunes 12 7 30 A\nmartes 9 14 22 A\nsuma 21 21 52 A\n', 'suma = suma_dos (lunes, martes)'); see('venta 500 820 310 A\ncosto 320 610 95 A\nganancia 180 210 215 A\n', 'ganancia = resta_dos (venta, costo)');
  see('lado 3 5 8 11 A\narea 9 25 64 121 A\n', 'area = cuadrado (lado)'); see('nacio 1982 1987 1992 1997 2002 A\n', '5 = cambia (nacio)'); see('poblacion 3 6 12 24 48 96 192 A\n', '2 = crece (poblacion)'); see('poblacion 768 384 192 96 48 24 12 6 3 A\n', '1/2 = crece (poblacion)');
  see('entra 100 50 75 30 A\ncaja 100 150 225 255 A\n', 'caja = acumula (entra)'); see('kilos 1.5 0.75 2.2 A\nprecio 900 1200 350 A\npago 1350 900 770 A\n', 'pago = por (kilos, precio)');
  see('precio 12 18 94 52 A\ncantidad 40 25 6 10 A\nimporte 480 450 564 520 A\ncosto 300 210 400 333 A\ngana 180 240 164 187 A\n', 'importe = por (precio, cantidad)', 'gana = resta_dos (importe, costo)');
  let made = 0; // seeds that hide nothing: one invention in 1500 was measured, so two in 60 are too many
  for (let i = 0; i < 60; i++) { clear(); const n = 2 + rnd(5), small = i % 2, top = () => small ? 5 + rnd(5) : pick([10, 100, 1000, 100000]); fs.writeFileSync(file, 'BJ A\n' + Array.from({ length: 2 + rnd(3) }, (_, l) => { const most = top(), round = pick([1, 50]); return `l${l} ${Array.from({ length: n }, () => (1 + rnd(most)) * round).join(' ')} A\n`; }).join('')); if (/^# Aprendió/m.test(birth().text)) made++; }
  if (made > 1) bad('inventó', made, 'veces de 60'); }
// a body that never stops growing is not written
{ let big = false;
  for (let i = 0; i < 12 && !big; i++) { clear(); fs.writeFileSync(file, 'BJ BO JB BO '.repeat(7) + 'A\nprecio 731 212 943 374 565 626 A\ncantidad 5 14 3 22 11 6 A\n'); const c = run(adn, [file, exe]); if (!c.ok) { if (!c.text.includes('el cuerpo pasa de 8 MB')) bad(c.text); if (fs.readdirSync(dir).length > 1) bad('quedó algo escrito'); big = true; } }
  if (!big) bad('ningún cuerpo pasó de 8 MB en 12 nacimientos'); }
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
if (!whole || !heirs && N > 1 || !drawn && N > 5 || !learned && N > 20 || biggest < 9 && N > 5) { console.log('MAL: no se probó todo', whole, heirs, biggest); process.exit(1); }
console.log(`bien: ${N} semillas, ${born} nacimientos, ${heirs} con padres, ${whole} familias chicas, ${learned} veces aprendió algo, el mayor de ${biggest} células, ${drawn} dibujos con ${strokes} trazos`);
