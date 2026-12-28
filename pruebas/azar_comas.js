// Loops that look for a divisor, at random and next to the limits of the counters with commas, compared with BigInt.
//   node pruebas/azar_comas.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const root = n => { if (n < 2n) return n < 0n ? 0n : n; let r = BigInt(Math.floor(Math.sqrt(Number(n)))); while (r * r > n) r--; while ((r + 1n) * (r + 1n) <= n) r++; return r; };
const big = () => { const p = pick([3, 6, 10, 16, 20, 22, 23, 24, 25, 29, 30, 31, 32, 40, 51, 52, 53, 54, 60, 62, 70]); return (1n << BigInt(p)) + BigInt(rnd(41) - 20); };
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const four = Buffer.from([0x0F, 0x5E, 0xD1, 0xF3, 0x0F, 0x5B, 0xDA]); // the division of four counters
let lines = 0, together = 0;
for (let p = 0; p < N; p++) {
  const src = [], out = [], fns = []; let expected = 0;
  for (let f = 0; f < 6; f++) {
    const square = rnd(2), strict = rnd(2), step = pick([1, 1, 2, 2, 3, 6, 1000, 70000]), same = rnd(2), flag = rnd(2), form = rnd(6), other = !rnd(4);
    // form 3 and 5: the question is in the condition; 4: the turn that does not find it comes first; open: no end is written
    const ask = form === 3 || form === 5, open = !rnd(5), decoy = ask && !rnd(4);
    // decoys look the same, and the counters must not go together there
    const no = decoy ? pick([['n OJ d H== 0', x => x === 0n], ['n OJ d H>= 0', x => x >= 0n], [open ? 'n OJ d H== 1' : 'n OJ m P 0', (x, e) => open ? x === 1n : e.n % e.m !== 0n], ['n OJ d P 1', x => x !== 1n], ['P n OJ d H> 0', x => x <= 0n]]) : pick([['n OJ d P 0', x => x !== 0n], ['n OJ d H> 0', x => x > 0n], ['P n OJ d H== 0', x => x !== 0n]]);
    const low = square ? 'd BO d' : 'd', top = same ? 'n' : 'm', limit = rnd(2) ? `${low} H<${strict ? '' : '='} ${top}` : `${top} H>${strict ? '' : '='} ${low}`;
    const parts = open ? [] : [limit]; if (open && !flag && !ask) parts.push('c H< 3'); if (flag) parts.splice(rnd(2), 0, 'sigue'); if (other) parts.splice(rnd(parts.length + 1), 0, 'k H< 3'); if (ask) parts.splice(rnd(parts.length + 1), 0, no[0]);
    // what is done when it divides, and the same here
    const [text, run] = pick([
      ['Z c c BJ 1 A', e => { e.c++; }],
      ['Z c c BJ d A', e => { e.c += e.d; }],
      ['Z k k BJ 1 A Z c c BO 3 BJ d A', e => { e.k++; e.c = e.c * 3n + e.d; }],
      ['Z n n JO d A Z c c BJ 1 A', e => { e.n /= e.d; e.c++; }],
      ['Z m m JB d A Z c c BJ d A', e => { e.m -= e.d; e.c += e.d; }],
      ['Z c c BJ 7 A Z d d BJ 5 A', e => { e.c += 7n; e.d += 5n; }]]);
    const stop = flag ? ' Z sigue no A' : '', or = !rnd(6), and = or ? ' NQ d OJ 5 H== 3' : !rnd(4) ? pick([' C c H< 5', ' C (d OJ 2 H== 0 NQ c H< 2)']) : '';
    const also = and === '' ? () => true : and.includes('NQ') ? e => e.d % 2n === 0n || e.c < 2n : e => e.c < 5n;
    const move = `Z d d BJ ${step} A`;
    const second = form === 2 ? ' S n OJ d H== 1 T Z c c BJ 100 A TAA' : '';
    const inside = [() => `S n OJ d H== 0${and} T ${text}${stop} TAA ${move}`, () => `S n OJ d H== 0${and} T ${text}${stop} Y ${move} TAA`,
      () => `S n OJ d H== 0${and} T ${text}${stop} TAA${second} ${move}`, () => move, () => `S ${no[0]} T ${move} Y ${text}${stop} TAA`, () => move][form]();
    src.push(`M f${f}`, 'L d INT, n INT, m INT A', 'Z c 0 A Z k 0 A Z sigue si A', `G ${parts.join(' C ')}`, inside, 'TAA', 'V d, c, n, m, k A', 'TAG c A');
    fns.push(e => { let sigue = true, turns = 0; e.c = e.k = 0n;
      const ok = () => { const a = square ? e.d * e.d : e.d, b = same ? e.n : e.m; return (open ? flag || ask || e.c < 3n : strict ? a < b : a <= b) && (!flag || sigue) && (!other || e.k < 3n) && (!ask || e.d !== 0n && no[1](e.n % e.d, e)); };
      if (e.d === 0n || decoy && e.m === 0n) return false;
      while (ok()) { if (++turns > 3000 || e.d === 0n) return false;
        if (ask) { e.d += BigInt(step); if (e.d === 0n) return false; continue; }
        const yes = form === 4 ? !no[1](e.n % e.d) : or ? e.n % e.d === 0n || e.d % 5n === 3n : e.n % e.d === 0n && also(e);
        if (yes) { run(e); if (flag) sigue = false; }
        if (form === 2 && e.d === 0n) return false;
        if (form === 2 && e.n % e.d === 1n) e.c += 100n;
        if (form !== 1 && form !== 4 || !yes) e.d += BigInt(step); }
      out.push(`${e.d} ${e.c} ${e.n} ${e.m} ${e.k}`); return true; });
    if (form !== 2 && !or && !decoy || ask && !decoy) expected++;
    Object.assign(fns[f], { square, step, same });
  }
  src.push('M principal', 'Z z 0 A');
  for (let c = 0; c < 60; c++) {
    const f = rnd(6), { square, step, same } = fns[f];
    let m = rnd(8) ? big() : BigInt(rnd(60) - 20), end = square ? root(m) : m, n = same ? m : rnd(8) ? big() : BigInt(rnd(9) - 4);
    let d = end - BigInt(rnd(30) * step + rnd(3)); if (!rnd(4)) d = BigInt(1 + rnd(6)); if (!rnd(9)) d = -BigInt(rnd(9));
    if (rnd(2) && d > 0n) { const x = d + BigInt(rnd(20) * step); n = x * (n / x + 1n); if (same) m = n; }
    if (d === 0n) d = 1n;
    const e = { d, n, m }, args = `${d}, ${n}, ${m}`;
    if (fns[f](e)) src.push(`Z z MI f${f}(${args}) A`);
  }
  src.push('TGA');
  const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
  const c = spawnSync(adn, [file, exe], { encoding: 'utf8' });
  if (c.status) { console.log('MAL', file, c.stdout, c.stderr); process.exit(1); }
  const code = fs.readFileSync(exe); let seen = 0;
  for (let at = code.indexOf(four); at >= 0; at = code.indexOf(four, at + 1)) seen++;
  if (seen) together++;
  if (!process.argv[5] && (seen < expected || seen > 2 * expected)) { console.log('MAL', file, 'juntan contadores', seen, 'y tendrían que ser entre', expected, 'y', 2 * expected); process.exit(1); }
  const r = spawnSync(exe, { encoding: 'utf8', timeout: 20000 }), got = r.stdout.replace(/\r/g, '').trim().split('\n');
  const bad = out.findIndex((x, i) => x !== got[i]);
  if (bad >= 0 || r.status) { console.log('MAL', file, 'salida', bad + 1, 'quiero', out[bad], 'dio', got[bad], r.status); process.exit(1); }
  lines += out.length;
}
fs.rmSync(dir, { recursive: true });
if (!lines || !together && !process.argv[5]) { console.log('MAL: no se probó nada'); process.exit(1); }
console.log(`bien: ${N} programas, ${lines} renglones, ${together} con comas`);
