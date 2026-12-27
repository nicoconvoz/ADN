// Differential test of whole programs: loops, branches, functions and repeated or mirrored operations,
// against the same program run here with BigInt. Usage: node azar_programas.js [programs] [seed]
const { execFileSync } = require('child_process'), fs = require('fs'), os = require('os'), path = require('path');
const [programs = 150, seed0 = 1] = process.argv.slice(2).map(Number);
let seed = seed0; const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) >>> 0; return Math.floor(seed / 4294967296 * n); };
const names = ['a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'k'];
let counter, funcs;
// Few names and few shapes, so the same operation shows up again, straight and mirrored
const expr = (d, vars, calls = true) => {
  const k = rnd(d > 0 ? 9 : 3);
  if (k < 2) { const n = vars[rnd(vars.length)]; return [n, s => s[n]]; }
  if (k === 2) { const v = BigInt(rnd(9) - 2); return [String(v), () => v]; }
  if (k === 8 && calls && funcs.length) {
    const f = funcs[rnd(funcs.length)], [s, x] = expr(d - 1, vars), [t, y] = expr(d - 1, vars);
    return [`MI ${f.name} (${s}, ${t})`, (e, out) => f.run(x(e, out), y(e, out), out)];
  }
  const [s, x] = expr(d - 1, vars, calls), [t, y] = expr(d - 1, vars, calls);
  if (k === 3) { // divisor never 0
    const c = BigInt(1 + rnd(9)), rem = rnd(2); return [`((${s}) ${rem ? 'OJ' : 'JO'} ${c})`, (e, o) => rem ? x(e, o) % c : x(e, o) / c]; }
  if (k === 4) return [`((${s}) JO ((${t}) BO (${t}) BJ 1))`, (e, o) => { const u = x(e, o), v = y(e, o); y(e, o); return u / (v * v + 1n); }];
  return [[`((${s}) BJ (${t}))`, (e, o) => x(e, o) + y(e, o)], [`((${s}) JB (${t}))`, (e, o) => x(e, o) - y(e, o)],
    [`((${s}) BO (${t}))`, (e, o) => x(e, o) * y(e, o)]][k % 3];
};
const cond = vars => { const [s, x] = expr(1, vars, false), [t, y] = expr(1, vars, false), o = rnd(4), r = [`${s} ${['H<', 'H==', 'P', 'H>='][o]} ${t}`, e => { const u = x(e, []), v = y(e, []); return [u < v, u === v, u !== v, u >= v][o]; }];
  if (rnd(3)) return r; const [q, z] = cond(vars), and = rnd(2); return [`(${r[0]}) ${and ? 'C' : 'NQ'} (${q})`, e => and ? r[1](e) && z(e) : r[1](e) || z(e)]; };
const block = (d, vars, n) => {
  const src = [], run = [];
  for (let i = 0; i < n; i++) {
    const k = rnd(d > 0 ? 6 : 3), v = vars[rnd(vars.length)];
    const w = vars[rnd(vars.length)], u = vars[rnd(vars.length)];
    if (rnd(5) === 0) { src.push(`Z ${v} ${w} A`); run.push(e => { e[v] = e[w]; }); continue; } // two names, one value
    if (rnd(5) === 0) { // the same shape both ways round: worth the same only if the operation mirrors
      const o = rnd(3), g = [(x, y) => x - y, (x, y) => x + y, (x, y) => x * y][o], n = ['JB', 'BJ', 'BO'][o];
      src.push(`V (${v} ${n} ${w}) BO ${u}, (${w} ${n} ${v}) BO ${u} A`);
      run.push((e, o) => o.push(`${g(e[v], e[w]) * e[u]} ${g(e[w], e[v]) * e[u]}`)); continue;
    }
    if (k < 2) { const [s, x] = expr(3, vars); src.push(`Z ${v} (${s}) OJ 97 A`); run.push((e, o) => { e[v] = x(e, o) % 97n; }); }
    else if (k === 2) { const [s, x] = expr(2, vars); src.push(`V ${s}, ${v} A`); run.push((e, o) => { const r = x(e, o); o.push(`${r} ${e[v]}`); }); }
    else if (k === 3) { const [c, t] = cond(vars), a = block(d - 1, vars, 1 + rnd(3)), b = block(d - 1, vars, 1 + rnd(2));
      src.push(`S ${c} T`, ...a[0], 'Y', ...b[0], 'TAA'); run.push((e, o) => t(e) ? a[1](e, o) : b[1](e, o)); }
    else if (k === 4) { const i = `i${counter++}`, m = 1 + rnd(5), b = block(d - 1, vars, 1 + rnd(4));
      src.push(`Z ${i} 0 A`, `G ${i} H< ${m}`, ...b[0], `Z ${i} ${i} BJ 1 A`, 'TAA'); run.push((e, o) => { for (let j = 0; j < m; j++) b[1](e, o); }); }
    else { const c = [rnd(5), rnd(5)], [s, x] = expr(1, vars, false), a = block(d - 1, vars, 1), b = block(d - 1, vars, 1);
      src.push(`U (${s}) OJ 5`, `X ${c[0]}, ${c[1]}`, ...a[0], 'DE', ...b[0], 'TAA'); run.push((e, o) => c.includes(Number(x(e, []) % 5n)) ? a[1](e, o) : b[1](e, o)); }
  }
  return [src, (e, o) => run.forEach(f => f(e, o))];
};
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')); let lines = 0;
for (let p = 0; p < programs; p++) {
  counter = 0; funcs = []; const src = [];
  for (let i = 0; i < 2; i++) {
    const vars = ['x', 'y', 'z'], b = block(1, vars, 3), [s, r] = expr(2, vars), name = 'fu' + i;
    src.push(`M ${name}`, 'L x INT, y INT A', 'Z x x OJ 97 A', 'Z y y OJ 97 A', 'Z z 3 A', ...b[0], `TAG (${s}) OJ 97 A`);
    funcs.push({ name, run: (x, y, o) => { const e = { x: x % 97n, y: y % 97n, z: 3n }; b[1](e, o); return r(e, o) % 97n; } });
  }
  const vars = names.slice(0, 3 + rnd(7)), b = block(3, vars, 8), e = {}, want = [];
  src.push('M principal'); vars.forEach((n, i) => { e[n] = BigInt(i * 7 - 9); src.push(`Z ${n} ${e[n]} A`); });
  src.push(...b[0], `V ${vars.join(', ')} A`, 'TGA'); b[1](e, want); want.push(vars.map(n => e[n]).join(' '));
  if (want.some(l => l.split(' ').some(v => BigInt(v) > 2n ** 60n || BigInt(v) < -(2n ** 60n)))) continue;
  const f = path.join(dir, 'p.adn'), exe = path.join(dir, `p${p}.exe`); fs.writeFileSync(f, src.join('\n'));
  let got; try { execFileSync(path.join(__dirname, '../compilador/adn.exe'), [f, exe]); got = execFileSync(exe, { maxBuffer: 1 << 28 }).toString().trimEnd().split('\n'); }
  catch (x) { console.log('MAL', x.status, String(x.stdout).slice(-300), String(x.stderr), f); process.exit(1); }
  for (let i = 0; i < want.length; i++) if (want[i] !== got[i]) { console.log('MAL', f, 'salida', i, 'quiero', want[i], 'dio', got[i]); process.exit(1); }
  lines += want.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${programs} programas, ${lines} renglones`);
