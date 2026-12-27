// Unions at random, against a model that keeps a plain list of pieces.
//   node pruebas/azar_uniones.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
// a piece is [type, value]; numbers go around every power of two, where the length of the piece changes
const number = () => { const n = rnd(4) ? (1n << BigInt(rnd(rnd(3) ? 70 : 300))) + BigInt(rnd(5) - 2) : BigInt(rnd(20)); return ['INT', rnd(2) ? n : -n]; };
const letters = ['a', 'b', ' ', '0', 'ñ', '€', '|', 'Z', '😀'];
const text = () => ['TX', Array.from({ length: rnd(4) ? rnd(12) : rnd(300) }, () => pick(letters)).join('')];
const piece = () => pick([number, number, text, text, () => ['LOG', !!rnd(2)]])();
const lit = ([t, v]) => t === 'TX' ? `"${v}"` : t === 'LOG' ? (v ? 'si' : 'no') : v < 0n ? `(0 JB ${-v})` : String(v);
const shown = ([t, v]) => t === 'LOG' ? (v ? 'si' : 'no') : String(v), show = u => u.map(shown).join(''), same = (a, b) => a.length === b.length && a.every((p, i) => p[0] === b[i][0] && p[1] === b[i][1]);
let lines = 0, pieces = 0, equal = 0, texts = 0;
for (let p = 0; p < N; p++) {
  const src = ['M pegar', 'L t OB, u OB, x TX A', 'TAG t OB x OB u A', 'M sumar', 'L t OB, n INT A', 'Z otra t A', 'G i H<= n', '    FB otra i A', '    Z i i BJ 1 A', 'TAA', 'TAG otra A', 'M eco', 'L x TX A', 'TAG x A', 'M principal', 'Z tx "" A', 'F lista "" A', 'FW mapa A'];
  src.splice(6, 0, 'Z i 1 A'); const out = [], vars = []; let id = 0;
  const make = (code, u) => { const name = `u${id++}`; src.push(`Z ${name} ${code} A`); vars.push({ name, u }); };
  // an operand: a value, a variable, a union between parentheses, a piece of another, or a call
  const operand = depth => { const v = vars.length ? pick(vars) : null, q = rnd(10);
    if (v && q < 3) return [v.name, v.u]; if (v && q < 4 && v.u.length) { const i = rnd(v.u.length), x = v.u[i]; return [`LF ${v.name} (${i + 1} ${x[0]})`, [x]]; }
    if (depth && q < 5) { const [c, u] = chain(depth - 1); return [`(${c})`, u]; } if (v && q < 6) { const w = pick(vars), t = text(); return [`MI pegar (${v.name}, ${w.name}, ${lit(t)})`, [...v.u, t, ...w.u]]; }
    const x = piece(); return [lit(x), [x]]; };
  const chain = depth => { const all = Array.from({ length: 2 + rnd(4) }, () => operand(depth)); return [all.map(x => x[0]).join(' OB '), all.flatMap(x => x[1])]; };
  src.push('OB vacia A'); vars.push({ name: 'vacia', u: [] });
  for (let s = 0; s < 90; s++) {
    for (const v of vars) if (v.u.length > 150) { src.push(`Z ${v.name} vacia OB 1 A`); v.u = [...vars[0].u, ['INT', 1n]]; }
    const q = rnd(20), v = pick(vars);
    if (vars.length < 3 || q < 3) make(...chain(2));
    else if (q < 5) { const [c, u] = chain(1); src.push(`Z ${v.name} ${c} A`); v.u = u; }
    else if (q < 9) { const [c, u] = rnd(2) ? operand(1) : chain(1); src.push(`FB ${v.name} ${c} A`); v.u = [...v.u, ...u]; }
    else if (q < 12) { const [c, u] = rnd(2) ? [v.name, v.u] : chain(2); src.push(`V ${c} A`); out.push(show(u)); }
    else if (q < 16) { src.push(`V FH ${v.name} A`); out.push(v.u.length); for (let k = 0; k < 4 && v.u.length; k++) { const i = rnd(v.u.length), x = v.u[i]; src.push(`V LF ${v.name} (${i + 1} ${x[0]})${x[0] === 'INT' ? ' BJ 1' : ''} A`); out.push(x[0] === 'INT' ? String(x[1] + 1n) : shown(x)); pieces++; } }
    else if (q === 16) { // where a text is asked for
      const [c, u] = rnd(2) ? [v.name, v.u] : chain(1), t = show(u); texts++;
      const near = rnd(2) ? t : pick([t + 'a', t.slice(0, -1), `x${t.slice(1)}`]).replace(/[\ud800-\udbff]$/, ''), e = near === t;
      const uses = [
        () => { const swap = rnd(2), ne = rnd(2), l = `"${near}"`; src.push(`V ${swap ? l : c} ${ne ? 'P' : 'H=='} ${swap ? c : l} A`); out.push(e !== !!ne ? 'si' : 'no'); },
        () => { src.push(`V MI eco (${c}) A`); out.push(t); },
        () => { src.push(`Z tx ${c} A`, `V tx, tx H== ${c}, ${c} P tx A`); out.push(`${t} si no`); },
        () => { src.push(`FZ lista 1 ${c} A`, `FB lista ${c} A`, 'V LF lista (FH lista) H== LF lista 1, LF lista 1 A', 'FJ lista A'); out.push(`si ${t}`); },
        () => { src.push(`FZ mapa (eco (${c})) ${c} A`, `V LF mapa (eco "${t}" TX) A`); out.push(t); },
        () => { src.push(`U ${c} X "${near}" OB "" V 1 A X ${c} V 2 A TAA`); out.push(e ? 1 : 2); }];
      pick(uses)(); }
    else if (q < 18) { // equal ones made another way, or the ones that only look alike
      const u = v.u, cutAt = rnd(u.length + 1), part = a => a.length ? `(vacia OB ${a.map(lit).join(' OB ')})` : 'vacia'; if (vars[0].u.length) continue;
      const other = rnd(3) ? u : u.map((x, i) => i === rnd(u.length) ? ['TX', shown(x)] : x), c = `${part(other.slice(0, cutAt))} OB ${part(other.slice(cutAt))}`;
      const e = same(u, other); equal += e; src.push(`V ${v.name} H== ${c}, ${c} P ${v.name} A`); out.push(`${e ? 'si' : 'no'} ${e ? 'no' : 'si'}`); }
    else { const n = rnd(30); src.push(`Z ${v.name} MI sumar (${v.name}, ${n}) A`); v.u = [...v.u, ...Array.from({ length: n }, (_, i) => ['INT', BigInt(i + 1)])]; }
  }
  src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.status, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000, maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = out.findIndex((x, i) => String(x) !== got[i]);
  if (bad >= 0 || r.status !== 0) { console.log('MAL', file, 'salida', bad + 1, 'quiero', String(out[bad]).slice(0, 120), 'dio', (got[bad] ?? '').slice(0, 120), r.status, r.signal, r.stderr); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones, ${pieces} pedazos leídos, ${equal} uniones iguales, ${texts} usadas como texto`);
