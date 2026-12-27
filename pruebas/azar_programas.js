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
const atom = vars => { const n = vars[rnd(vars.length)], v = BigInt(rnd(9) - 2); return rnd(4) ? [n, e => e[n]] : [String(v), () => v]; };
const block = (d, vars, n) => {
  const src = [], run = [];
  for (let i = 0; i < n; i++) {
    const k = rnd(d > 0 ? 6 : 3), v = vars[rnd(vars.length)];
    const w = vars[rnd(vars.length)], u = vars[rnd(vars.length)];
    if (rnd(6) === 0) { // products with a factor in common, first or last, sometimes broken by a division
      const k = atom(vars); let t = '', fs = [];
      for (let j = 2 + rnd(3); j > 0; j--) {
        const [x, X] = rnd(3) ? atom(vars) : [`(${u} BJ ${v})`, e => e[u] + e[v]], op = rnd(3) ? 'BJ' : 'JB', q = rnd(9) ? k : atom(vars), cut = !rnd(8), sg = t && op === 'JB' ? -1n : 1n;
        t += `${t ? ` ${op} ` : ''}${rnd(2) ? `${q[0]} BO ${x}` : `${x} BO ${q[0]}`}${cut ? ' JO 3' : ''}`; fs.push(e => sg * (cut ? q[1](e) * X(e) / 3n : q[1](e) * X(e)));
      }
      src.push(`V ${t}, ${w} BJ ${t} A`); run.push((e, o) => { const r = fs.reduce((n, g) => n + g(e), 0n); o.push(`${r} ${e[w] + r}`); }); continue;
    }
    if (d > 1 && rnd(5) === 0) { // a variable born in a loop and accumulated by another one inside
      const i = `i${counter++}`, j = `j${counter}`, x = `x${counter}`, t = `t${counter}`, m = 1 + rnd(4), n = 1 + rnd(4), p = atom(vars), q = atom([...vars, i, j]), r = atom([...vars, i]);
      src.push(`Z ${t} 0 A`, `Z ${i} 0 A`, `G ${i} H< ${m}`, `Z ${t} ${t} BJ ${p[0]} BO ${i} A`, `Z ${x} 1 A`, `Z ${j} 0 A`, `G ${j} H< ${n}`,
        `Z ${x} ${x} BJ ${q[0]} BO ${r[0]} A`, `Z ${j} ${j} BJ 1 A`, 'TAA', `V ${x}, ${t} BJ ${x} A`, `Z ${i} ${i} BJ 1 A`, 'TAA', `V ${t} A`);
      run.push((e, o) => { let s = 0n; for (e[i] = 0n; e[i] < m; e[i]++) { s += p[1](e) * e[i]; let y = 1n; for (e[j] = 0n; e[j] < n; e[j]++) y += q[1](e) * r[1](e); o.push(`${y} ${s + y}`); } o.push(`${s}`); }); continue;
    }
    if (d > 0 && rnd(4) === 0) { // a loop that accumulates products; other sentences may touch the accumulator or the factor
      const i = `i${counter++}`, acc = [`p${counter}`, `q${counter}`], m = 1 + rnd(5), all = [...vars, i], body = [], go = [];
      for (let j = 1 + rnd(4); j > 0; j--) {
        const t = acc[rnd(2)], x = atom(all), y = atom(all), sg = rnd(3) ? 1n : -1n, k = rnd(9);
        const add = [`Z ${t} ${t} ${sg > 0 ? 'BJ' : 'JB'} ${x[0]} BO ${y[0]} A`, e => { e[t] += sg * x[1](e) * y[1](e); }];
        const [q, g] = k < 5 ? add : k === 5 ? [`S ${v} H< ${w} T ${add[0]} TAA`, e => { if (e[v] < e[w]) add[1](e); }]
          : k === 6 ? [`V ${t} A`, (e, o) => o.push(`${e[t]}`)] : k === 7 ? [`Z ${v} ${i} BJ 2 A`, e => { e[v] = e[i] + 2n; }] : [`Z ${t} ${t} BJ 1 A`, e => { e[t] += 1n; }];
        body.push(q); go.push(g);
      }
      src.push(`Z ${i} 0 A`, ...acc.map(t => `Z ${t} 5 A`), `G ${i} H< ${m}`, ...body, `Z ${i} ${i} BJ 1 A`, 'TAA', `V ${acc.join(', ')} A`);
      run.push((e, o) => { for (const t of acc) e[t] = 5n; for (e[i] = 0n; e[i] < m; e[i]++) go.forEach(g => g(e, o)); o.push(acc.map(t => e[t]).join(' ')); }); continue;
    }
    if (rnd(5) === 0) { src.push(`Z ${v} ${w} A`); run.push(e => { e[v] = e[w]; }); continue; } // two names, one value
    if (rnd(5) === 0) { // the same shape both ways round: worth the same only if the operation mirrors
      const o = rnd(3), g = [(x, y) => x - y, (x, y) => x + y, (x, y) => x * y][o], n = ['JB', 'BJ', 'BO'][o];
      src.push(`V (${v} ${n} ${w}) BO ${u}, (${w} ${n} ${v}) BO ${u} A`);
      run.push((e, o) => o.push(`${g(e[v], e[w]) * e[u]} ${g(e[w], e[v]) * e[u]}`)); continue;
    }
    if (k < 2) { const [s, x] = expr(3, vars), m = rnd(4) ? 97n : 10n ** 40n; src.push(`Z ${v} (${s}) OJ ${m} A`); run.push((e, o) => { e[v] = x(e, o) % m; }); }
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
  const f = path.join(dir, 'p.adn'), exe = path.join(dir, `p${p}.exe`); fs.writeFileSync(f, src.join('\n'));
  let got; try { execFileSync(path.join(__dirname, '../compilador/adn.exe'), [f, exe]); got = execFileSync(exe, { maxBuffer: 1 << 28 }).toString().trimEnd().split('\n'); }
  catch (x) { console.log('MAL', x.status, String(x.stdout).slice(-300), String(x.stderr), f); process.exit(1); }
  for (let i = 0; i < want.length; i++) if (want[i] !== got[i]) { console.log('MAL', f, 'salida', i, 'quiero', want[i], 'dio', got[i]); process.exit(1); }
  lines += want.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${programs} programas, ${lines} renglones`);
