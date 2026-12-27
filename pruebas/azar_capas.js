// Matrices with roots, whole against place by place: the same program is written twice, one with matrices and another one
// with a variable for each place, and both have to show the same.
//   node pruebas/azar_capas.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 60); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')), run = (name, src) => { const file = path.join(dir, name + '.adn'), exe = path.join(dir, name + '.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status) { console.log('MAL', file, c.stdout, c.stderr); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 8000, maxBuffer: 1 << 28 }); return { lines: r.stdout.replace(/\r/g, '').split('\n'), bad: r.status !== 0 && `${r.status} ${r.signal} ${r.stderr}` }; };
const HUGE = ['1000000', '777777', '31', '999983', '5', '64000'];
const MANY = [...Array(200).keys()].filter(x => x > 1 && [2, 3, 5, 7, 11, 13].every(d => x === d || x % d)).map(x => `RZ ${x}`); // more than the layers there may be
let lines = 0;
for (let p = 0; p < N; p++) {
  const kind = pick(['matrix', 'matrix', 'matrix', 'list', 'sparse']), n = 1 + rnd(rnd(4) ? 3 : kind === "sparse" ? 5 : 7); let len = { a: n, b: n, c: n, d: n };
  // few roots, to meet again, or many; and one time in four, squares too large to be found
  const hidden = rnd(4) ? 0 : 1; const roots = !hidden ? pick([['RZ 2'], ['RZ 2', 'RZ 3'], ['RZ (2, 3)', 'RZ (4, 3)'], ['RZ 2', 'RZ (2, 3)', 'RZ (5, 6)', 'RZ 6'], ['RZ 12', 'RZ 27', 'RZ 3'], MANY]) : ['RZ (1000003 BO 1000003 BO 5)', 'RZ 5', 'RZ 1000003', 'RZ (5 BO 1000003, 3)'];
  const fraction = () => pick(['0', '1', '1', '2', '3', '0.5', '0.25', '1.75', '(DEC 1 JO 3)', '(DEC 5 JO 7)', '(DEC (JB 2))', '(DEC (JB 5) JO 6)', '4611686018427387904', '(DEC 1 JO 18446744073709551629)']);
  const number = () => rnd(3) ? `(DEC ${fraction()} BO ${pick(roots)})` : rnd(4) ? `(DEC ${fraction()})` : `(${pick(roots)} BJ ${fraction()})`;
  const simple = () => rnd(2) ? `(DEC ${fraction()})` : number();
  const whole = ['M doble', 'L m FI DEC A', 'TAG m BJ m A', 'M doblada', 'L m FII DEC A', 'TAG m BJ m A', 'M principal'], loose = ['M principal'];
  const cells = kind === 'list' ? null : [...Array(n * n)].map((_, k) => [1 + (k / n | 0), 1 + k % n]);
  const at = k => kind === 'list' ? `${k + 1}` : kind === 'sparse' ? `(${HUGE[k % 6]}, ${HUGE[k / 6 | 0]})` : `(${cells[k]})`;
  const count = x => kind === 'list' ? len[x] : n * n, each = x => [...Array(count(x)).keys()], v = (x, k) => `${x}${k}`;
  const names = ['a', 'b', 'c', 'd'], put = (x, k, value) => { whole.push(`FZ ${x} ${at(k)} ${value} A`); loose.push(`Z ${v(x, k)} ${value} A`); };
  let turn = 0; const born = x => { len[x] = n; const zero = rnd(3) ? 'DEC 0' : number(), fresh = turn ? `n${turn}` : x; // a name keeps its type, so a new one goes through another variable
    if (kind === 'list') { const l = each(x).map(number); whole.push(turn ? `Z ${x} t A` : `F ${x} ${l.join(' ')} A`); if (turn) each(x).forEach(k => put(x, k, l[k])); else each(x).forEach(k => loose.push(`Z ${v(x, k)} DEC ${l[k]} A`)); }
    else if (kind === 'matrix' && !turn && rnd(2)) { const l = each(x).map(number), rows = [...Array(n).keys()].map(r => `(${l.slice(r * n, r * n + n).join(' ')})`); if (n < 2) return born(x); whole.push(`FII ${x} ${rows.join(' ')} A`); each(x).forEach(k => loose.push(`Z ${v(x, k)} DEC ${l[k]} A`)); }
    else { if (turn) whole.push(`Z ${x} t A`); else whole.push(`FII ${x} (${kind === 'sparse' ? '1000000, 1000000' : `${n}, ${n}`}) Z ${zero} A`); const z = turn ? 'DEC 0' : zero; each(x).forEach(k => loose.push(`Z ${v(x, k)} DEC ${z} A`)); each(x).forEach(k => { if (rnd(5)) put(x, k, number()); }); } };
  whole.push(kind === 'list' ? `F t ${Array(n).fill("0.0").join(" ")} A` : `FII t (${kind === 'sparse' ? '1000000, 1000000' : `${n}, ${n}`}) Z DEC 0 A`);
  names.forEach(born); turn = 1; const age = { a: 0, b: 0, c: 0, d: 0 };
  const show = x => { if (hidden) { if (!count(x)) return; const k = rnd(count(x)); whole.push(`V DEC (LF ${x} ${at(k)}, 25) A`); loose.push(`V DEC (${v(x, k)}, 25) A`); return; } if (kind === 'sparse') { whole.push(`V ${each(x).map(k => `LF ${x} ${at(k)}`).join(', ')} A`); loose.push(`V ${each(x).map(k => v(x, k)).join(', ')} A`); return; }
    if (!count(x)) return; whole.push(`V ${x} A`); const w = kind === 'list' ? count(x) : n; for (let r = 0; r < count(x); r += w) loose.push(`V ${each(x).slice(r, r + w).map(k => v(x, k)).join(', ')} A`); };
  const set = (x, code, f) => { whole.push(`Z ${x} ${code} A`); const e = [...Array(count(x)).keys()]; e.forEach(k => loose.push(`Z u${k} DEC (${f(k)}) A`)); e.forEach(k => loose.push(`Z ${v(x, k)} u${k} A`)); };
  for (let s = 0; s < 45; s++) { const x = pick(names), y = pick(names), z = pick(names), q = rnd(16);
    if (age[y] + age[z] > 4) { const w = age[y] > age[z] ? y : z; born(w); age[w] = 0; continue; }
    if (q < 4 && count(y) === count(z)) { const o = pick(['BJ', 'JB']); len[x] = len[y]; age[x] = Math.max(age[y], age[z]) + 0.5; set(x, `${y} ${o} ${z}`, k => `${v(y, k)} ${o} ${v(z, k)}`); }
    else if (q < 6) { const t = simple(), o = pick(['BO', 'BO', 'JO']); if (o === 'JO') { if (/^\(DEC 0( |\))/.test(t)) continue; } len[x] = len[y]; age[x] = age[y] + 1; set(x, `${y} ${o} ${t}`, k => `${v(y, k)} ${o} ${t}`); }
    else if (q < 8 && kind === 'matrix') { age[x] = age[y] + age[z] + 1; set(x, `${y} BO ${z}`, k => [...Array(n).keys()].map(i => `${v(y, (k / n | 0) * n + i)} BO ${v(z, i * n + k % n)}`).join(' BJ ')); }
    else if (q === 8) { len[x] = len[y]; age[x] = age[y]; set(x, `(JB ${y})`, k => `(JB ${v(y, k)})`); }
    else if (q === 9) { len[x] = len[y]; age[x] = age[y]; set(x, kind === 'list' ? `MI doble (${y})` : `MI doblada (${y})`, k => `${v(y, k)} BJ ${v(y, k)}`); }
    else if (q === 10) { len[x] = len[y]; age[x] = age[y]; set(x, y, k => v(y, k)); }
    else if (q === 11) { const t = pick(['1', '0.5', '3', ...roots]); if (age[y] > 1) continue; len[x] = len[y]; age[x] = age[y] + 1; set(x, `${y} OJ ${t}`, k => `${v(y, k)} OJ ${t}`); }
    else if (q === 12 && kind === 'list') { const f = rnd(3); if (f === 0 && len[x] > 1) { whole.push(`FJ ${x} A`); len[x]--; } else { const t = number(); whole.push(`FB ${x} ${t} A`); loose.push(`Z ${v(x, len[x])} DEC ${t} A`); len[x]++; } }
    else if (count(x) && q < 15) { const k = rnd(count(x)); if (rnd(2) || !count(y)) put(x, k, simple()); else { const j = rnd(count(y)); age[x] = Math.max(age[x], age[y]); whole.push(`FZ ${x} ${at(k)} LF ${y} ${at(j)} A`); loose.push(`Z ${v(x, k)} ${v(y, j)} A`); } }
    if (rnd(2)) show(x); }
  names.forEach(show);
  whole.push('TGA'); loose.push('TGA'); const a = run('whole', whole), b = run('loose', loose), bad = b.lines.findIndex((l, i) => l !== a.lines[i]);
  if (b.bad && !a.bad) { console.log('MAL loose', dir, b.bad); process.exit(1); }
  if (bad >= 0 || a.bad) { console.log('MAL', kind, dir, 'renglón', bad + 1, '\nquiero', (b.lines[bad] ?? '').slice(0, 300), '\ndio   ', (a.lines[bad] ?? '').slice(0, 300), a.bad, b.bad); process.exit(1); }
  lines += b.lines.length - 1;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} programas, ${lines} renglones`);
