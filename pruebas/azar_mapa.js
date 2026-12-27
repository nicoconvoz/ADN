// Maps of objects and relations at random, against a model that keeps a plain list of relations.
//   node pruebas/azar_mapa.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const same = (f, s, r, o) => f[0] === s && f[1] === r && f[2] === o, uniq = a => [...new Set(a)];
const isObj = (m, w) => m.some(f => f[0] === w || f[2] === w), isRel = (m, w) => m.some(f => f[1] === w);
// a word is a string: '#52' is the number, '!si' the LOG, and anything else a text
const shown = w => String(w).replace(/^[#!]/, ''), type = w => w[0] === '#' ? 'INT' : w[0] === '!' ? 'LOG' : 'TX';
const put = (m, a, r, v) => { const rest = m.filter(f => !(f[0] === a && f[1] === r && f[2] !== v)); return rest.some(f => same(f, a, r, v)) ? rest : [...rest, [a, r, v]]; };
const read = (m, w, comma) => { // how the flags make it be read
  if (w.some(x => !isObj(m, x) && !isRel(m, x))) return ''; if (comma) return 'entre';
  const n = w.length, a = isObj(m, w[0]), z = isObj(m, w[n - 1]);
  if (a && w.slice(1).every(x => isRel(m, x))) return 'ida'; if (z && w.slice(0, -1).every(x => isRel(m, x))) return 'vuelta';
  if (a && z && n === 2) return 'entre'; return a && z && w.slice(1, -1).every(x => isRel(m, x)) ? 'llega' : ''; };
const go = (m, from, r) => uniq(from.flatMap(x => m.filter(f => f[0] === x && f[1] === r).map(f => f[2])));
const back = (m, from, r) => uniq(from.flatMap(x => m.filter(f => f[2] === x && f[1] === r).map(f => f[0])));
const between = (m, a, b) => uniq([...m.filter(f => f[0] === a && f[2] === b), ...m.filter(f => f[0] === b && f[2] === a)].map(f => f[1]));
const ask = (m, w, comma) => { const n = w.length, last = w[n - 1];
  switch (read(m, w, comma)) { case 'ida': return w.slice(1).reduce((x, r) => go(m, x, r), [w[0]]); case 'vuelta': return w.slice(0, -1).reduceRight((x, r) => back(m, x, r), [last]);
    case 'entre': return between(m, w[0], w[1]); case 'llega': return w.slice(1, -1).reduce((x, r) => go(m, x, r), [w[0]]).includes(last) ? [last] : []; } return []; };
const cut = (m, w, comma) => { const [a, b, c] = w; if (w.length === 3) return m.filter(f => !same(f, a, b, c));
  if (w.length === 1) return isObj(m, a) ? m.filter(f => f[0] !== a && f[2] !== a) : m.filter(f => f[1] !== a);
  switch (read(m, w, comma)) { case 'ida': return m.filter(f => !(f[0] === a && f[1] === b)); case 'vuelta': return m.filter(f => !(f[1] === a && f[2] === b));
    case 'entre': return m.filter(f => !(f[0] === a && f[2] === b || f[0] === b && f[2] === a)); } return m; };
let lines = 0, typed = 0; const kinds = {};
for (let p = 0; p < N; p++) {
  const size = pick([3, 8, 60]), objects = Array.from({ length: size }, (_, i) => pick(['o', 'ñandú_', 'Casa de ', 'x']) + i), links = Array.from({ length: 1 + rnd(5) }, (_, i) => (rnd(4) ? 'r' : 'une a ') + i);
  const both = rnd(3) ? [] : ['mixta', '!si', objects[0], links[0]], values = ['!si', '!no', 'si', '52', ...Array.from({ length: 2 + rnd(size) }, () => '#' + pick([rnd(9), -rnd(300), 52, (2n ** 61n) - BigInt(rnd(3)), -(2n ** 61n) - BigInt(rnd(3)), 10n ** BigInt(20 + rnd(60)) + BigInt(rnd(3)), -(3n ** BigInt(60 + rnd(9)))]))];
  const O = [...objects, ...both, ...values], R = [...links, ...both];
  const src = ['M preguntar', 'L mapa FW, uno TX, dos TX A', 'TAG LF mapa ((uno) (dos)) A', 'M crecer', 'L mapa FW, uno TX, dos TX A', 'Z otro mapa A', 'FB otro ((uno) "crece hasta" (dos)) A', 'TAG otro A', 'M principal', 'Z valor "" A', 'Z otro_valor "" A'];
  const out = [], maps = []; let id = 0;
  const word = w => /^[#!]/.test(w) ? rnd(3) ? shown(w) : `(${shown(w)})` : /^(?!(si|no)$)[a-zñú_][a-zñú_0-9]*$/.test(w) && rnd(2) ? w : rnd(5) ? `"${w}"` : (src.push(`Z valor "${w}" A`), `(valor)`), words = w => { const t = []; let used = 0; for (const x of w) { let y = word(x); if (y === '(valor)' && used++) y = `"${x}"`; t.push(y); } return t; };
  const lit = w => /^[#!]/.test(w) ? shown(w) : `"${w}"`;
  // the value is written in the variable before the sentence, so only the last assignment counts
  const text = (w, comma) => { const t = words(w); const v = t.indexOf('(valor)'); if (v >= 0) src.push(`Z valor "${w[v]}" A`); text.type = ''; return `(${t.join(comma ? ', ' : ' ')})`; };
  const make = () => { const m = { name: `m${id++}`, f: [] }; src.push(`FW ${m.name} A`); maps.push(m); return m; };
  const question = m => { const q = rnd(10), f = m.f.length && rnd(5) ? pick(m.f) : [pick(O), pick(R), pick(O)], g = m.f.length ? pick(m.f) : f;
    return q < 3 ? [f[0], f[1]] : q < 5 ? [f[1], f[2]] : q < 6 ? [f[0], f[2]] : q < 7 ? [f[2], f[0]] : q < 8 ? [f[0], f[1], g[1]] : q < 9 ? [g[1], f[1], f[2]] : rnd(2) ? [f[0], f[1], f[2]] : [f[0], f[1], pick(R), pick(rnd(2) ? O : R)]; };
  make(); make();
  for (let s = 0; s < 150; s++) {
    if (!rnd(4)) { // a datum: it takes the place of the one there was
      const m = pick(maps), f = m.f.length && rnd(2) ? pick(m.f) : [pick(objects), pick(R), 0], v = pick(rnd(4) ? values : O), own = m.f.filter(x => x[0] === f[0] && x[1] === f[1]);
      if (own.length === 1 && type(own[0][2]) === 'INT' && rnd(2)) { src.push(`FZ ${m.name} (${lit(f[0])} ${lit(f[1])}) LF ${m.name} (${lit(f[0])} ${lit(f[1])} INT) BO 3 JB 1 A`); if (read(m.f, [f[0], f[1]]) !== 'ida') src.pop(); else m.f = put(m.f, f[0], f[1], '#' + (BigInt(shown(own[0][2])) * 3n - 1n)); }
      else { const t = text([f[0], f[1]]); src.push(`FZ ${m.name} ${t} ${rnd(2) ? lit(v) : `(${lit(v)})`} A`); m.f = put(m.f, f[0], f[1], v); }
      src.push(`V FH ${m.name} A`); out.push(m.f.length); }
    if (!rnd(12)) { // one object asked so many times that its ropes get sorted
      const m = pick(maps), f = m.f.length ? pick(m.f) : [pick(O), pick(R), pick(O)], w = rnd(2) ? [f[0], f[1]] : [f[1], f[2]], k = id++;
      src.push(`Z v${k} 1 A`, `G v${k} H<= 1500`, `Z x${k} LF ${m.name} (${lit(w[0])} ${lit(w[1])}) A`, `Z v${k} v${k} BJ 1 A`, 'TAA', `V LF ${m.name} (${lit(w[0])} ${lit(w[1])}) A`); out.push(ask(m.f, w).map(shown).join(' ')); }
    const m = pick(maps), q = rnd(20), emptying = Math.floor(s / 40) % 2;
    if (q < (emptying ? 3 : 10)) { const f = [pick(O), pick(R), pick(O)]; src.push(`FB ${m.name} ${text(f)} A`); if (!m.f.some(x => same(x, ...f))) m.f = [...m.f, f]; }
    else if (q < (emptying ? 9 : 11)) { const f = m.f.length && rnd(6) ? pick(m.f) : [pick(O), pick(R), pick(O)], k = rnd(8), w = k < 4 ? f : k < 5 ? [f[0], f[1]] : k < 6 ? [f[1], f[2]] : k < 7 ? [f[0], f[2]] : [pick(f)], c = w.length === 2 && !rnd(4); src.push(`FJ ${m.name} ${text(w, c)} A`); m.f = cut(m.f, w, c); src.push(`V FH ${m.name} A`); out.push(m.f.length); }
    else if (q < 17) { const w = question(m), c = w.length === 2 && !rnd(4), a = ask(m.f, w, c); kinds[read(m.f, w, c) || 'nada'] = (kinds[read(m.f, w, c) || 'nada'] ?? 0) + !!a.length; src.push(`V LF ${m.name} ${text(w, c)} A`); out.push(a.map(shown).join(' '));
      if (a.length === 1) { const t = text(w, c), k = type(a[0]), v = shown(a[0]); src.push(k === 'INT' ? `V LF ${m.name} ${t.slice(0, -1)} INT) BJ 1 A` : `V LF ${m.name} ${t.slice(0, -1)} ${k}) A`); out.push(k === 'INT' ? String(BigInt(v) + 1n) : v); typed++; } }
    else if (q < 18) { src.push(`V ${m.name} A`); out.push(...(m.f.length ? m.f.map(f => f.map(shown).join(' ')) : [''])); }
    else if (q < 19) { const t = rnd(2) ? pick(maps) : null, a = pick(objects), b = pick(objects), grow = rnd(2); src.push(`Z ${t ? t.name : `m${id}`} ${grow ? `MI crecer (${m.name}, "${a}", "${b}")` : m.name} A`); const g = grow && !m.f.some(x => same(x, a, 'crece hasta', b)) ? [...m.f, [a, 'crece hasta', b]] : m.f; if (t) t.f = g; else maps.push({ name: `m${id++}`, f: g }); }
    else { const w = question(m).slice(0, 2).map(x => /^[#!]/.test(x) ? pick(objects) : x), l = `l${id++}`, a = ask(m.f, w); src.push(`Z ${l} MI preguntar (${m.name}, "${w[0]}", "${w[1]}") A`, `V FH ${l}, ${l} A`); out.push(`${a.length} ${a.map(shown).join(' ')}`); }
  }
  src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => String(x) !== got[i]);
  if (bad >= 0 || r.status !== 0) { console.log('MAL', file, 'salida', bad + 1, 'quiero', String(out[bad]).slice(0, 120), 'dio', (got[bad] ?? '').slice(0, 120), r.status, r.signal, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones, ${typed} con tipo; con respuesta: ${Object.entries(kinds).map(x => x.join(' ')).join(', ')}`);
