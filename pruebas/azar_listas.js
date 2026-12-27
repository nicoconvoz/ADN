// Differential test of lists and grids: random operations in ADN against a plain JavaScript model.
// Usage: node azar_listas.js [programs] [operations] [seed]
const { execFileSync } = require('child_process'), fs = require('fs'), os = require('os'), path = require('path');
const [programs = 30, ops = 1500, seed0 = 1] = process.argv.slice(2).map(Number);
let seed = seed0; const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) >>> 0; return Math.floor(seed / 4294967296 * n); };
const val = () => rnd(4) ? rnd(1000) : BigInt(1 + rnd(1000)) << BigInt(60 + rnd(90)); // some outgrow the processor
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')); let checks = 0;
for (let p = 0; p < programs; p++) {
  // Small grids turn dense, large ones stay sparse; the default changes too
  const dims = Array.from({ length: 2 + rnd(3) }, () => 1 + rnd([3, 8, 50000][p % 3])), def = [0, 7, -1, 2n ** 80n][rnd(4)];
  const src = ['M p', `F${['II', 'III', 'IV'][dims.length - 2]} g (${dims.join(', ')}) Z ${def} A`, 'FI l INT A'];
  const grid = new Map(), list = [], want = [], pool = [];
  const place = () => { if (pool.length > 5 && rnd(3)) return pool[rnd(pool.length)]; const c = dims.map(d => 1 + rnd(d)).join(', '); pool.push(c); return c; };
  // Phases of filling and emptying, so tables grow and shrink
  for (let i = 0; i < ops; i++) {
    const emptying = Math.floor(i / (ops / 4)) % 2, k = rnd(6);
    if (k < 2) { const c = place(), v = rnd(10) < (emptying ? 8 : 1) ? def : val(); grid.set(c, v); src.push(`FZ g (${c}) ${v} A`); }
    else if (k === 2) { const c = place(); src.push(`V LF g (${c}) A`); want.push(grid.has(c) ? grid.get(c) : def); }
    else if (k === 3 && list.length && (emptying || !rnd(4))) { list.pop(); src.push('FJ l A'); }
    else if (k === 4 && list.length) { const j = rnd(list.length), v = val(); list[j] = v; src.push(`FZ l ${j + 1} ${v} A`); }
    else { const v = val(); list.push(v); src.push(`FB l ${v} A`); }
  }
  for (const c of new Set(pool)) { src.push(`V LF g (${c}) A`); want.push(grid.has(c) ? grid.get(c) : def); }
  src.push('Z h g A', 'V FH l A', 'V l A', `V LF h (${pool[0]}) A`, 'TGA'); want.push(list.length, list.join(' '), grid.has(pool[0]) ? grid.get(pool[0]) : def);
  const f = path.join(dir, 'p.adn'), exe = path.join(dir, `p${p}.exe`); fs.writeFileSync(f, src.join('\n'));
  let got; try { execFileSync(path.join(__dirname, '../compilador/adn.exe'), [f, exe]); got = execFileSync(exe).toString().split('\n'); }
  catch (x) { console.log('MAL', x.status, String(x.stdout).slice(-300), String(x.stderr), f, dims); process.exit(1); }
  want.forEach((w, i) => { if (String(w) !== got[i]) { console.log('MAL', f, dims, 'linea', i, 'quiero', w, 'dio', got[i]); process.exit(1); } });
  checks += want.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${checks} lecturas en ${programs} programas`);
