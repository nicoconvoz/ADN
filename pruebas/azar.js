// Differential test: random expressions compiled by ADN against the same expression evaluated here with BigInt.
// Usage: node azar.js [programs] [expressions per program] [seed]
const { execFileSync } = require('child_process'), fs = require('fs'), os = require('os'), path = require('path');
const [programs = 40, each = 100, seed0 = 1] = process.argv.slice(2).map(Number);
let seed = seed0; const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) >>> 0; return Math.floor(seed / 4294967296 * n); };
const bad = () => { throw 'bad'; }, fit = v => v;
// Any size, and often on the edges where a carry or a wrong guess of the long division shows
const wide = () => { let v = 0n; for (let i = 1 + rnd(5); i > 0; i--) v = v << 64n | [0n, 1n, 2n ** 63n, 2n ** 64n - 1n, 2n ** 64n - 2n, 2n ** 61n, BigInt(rnd(1e9)) * 18446744073n][rnd(7)];
  return rnd(2) ? v : -v; };
const vars = { a: 7n, b: -3n, c: 1000003n, d: 0n, e: 9223372036854775807n, f: 2305843009213693951n, g: -2305843009213693952n, h: 2n ** 64n - 1n, i: -(2n ** 192n) };
const num = d => {
  const k = rnd(d > 0 ? 9 : 2);
  if (k === 0 && !rnd(3)) { const v = wide(); return [String(v), () => v]; }
  if (k === 0) { const v = BigInt(rnd(2000) - 1000) * (rnd(6) ? 1n : 987654321987n); return [String(v), () => v]; }
  if (k === 1) { const n = 'abcdefghi'[rnd(9)]; return [n, () => vars[n]]; }
  if (k === 2) { const [t, f] = num(d - 1); return [`JB (${t})`, () => fit(-f())]; }
  const [s, f] = num(d - 1), [t, g] = num(d - 1);
  return [[`(${s}) BJ (${t})`, () => fit(f() + g())], [`(${s}) JB (${t})`, () => fit(f() - g())],
    [`(${s}) BO (${t})`, () => fit(f() * g())], [`(${s}) JO (${t})`, () => { const x = f(), y = g(); return y === 0n ? bad() : fit(x / y); }],
    [`(${s}) OJ (${t})`, () => { const x = f(), y = g(); return y === 0n ? bad() : x % y; }],
    [`MI mas (${s}, ${t})`, () => fit(f() + g())]][k - 3];
};
const log = d => {
  const k = rnd(d > 0 ? 5 : 1);
  if (k < 2) { const [s, f] = num(d), [t, g] = num(d), o = rnd(6);
    return [`(${s}) ${['H==', 'P', 'H<', 'H>', 'H<=', 'H>='][o]} (${t})`,
      () => { const x = f(), y = g(); return [x === y, x !== y, x < y, x > y, x <= y, x >= y][o]; }]; }
  const [s, f] = log(d - 1);
  if (k === 2) return [`P (${s})`, () => !f()];
  const [t, g] = log(d - 1);
  return k === 3 ? [`(${s}) C (${t})`, () => f() && g()] : [`(${s}) NQ (${t})`, () => f() || g()];
};
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')); let total = 0;
for (let p = 0; p < programs; p++) {
  const src = ['M mas', 'L a INT, b INT A', 'TAG a BJ b A', 'M principal'], want = [];
  for (const n in vars) src.push(`Z ${n} ${vars[n]} A`);
  while (want.length < each) {
    const isNum = rnd(2);
    const [t, f] = (isNum ? num : log)(4);
    let v; try { v = f(); } catch (x) { if (x !== 'bad') throw x; continue; }
    if (isNum) src.push(`V ${t} A`);
    else src.push(`S ${t} T V ${t} A Y V no A TAA`);
    want.push(isNum ? String(v) : v ? 'si' : 'no');
  }
  src.push('TGA');
  const f = path.join(dir, 'p.adn'), exe = path.join(dir, `p${p}.exe`);
  fs.writeFileSync(f, src.join('\n'));
  let got; try { execFileSync(path.join(__dirname, '../compilador/adn.exe'), [f, exe]); got = execFileSync(exe).toString().trimEnd().split('\n'); }
  catch (x) { console.log('MAL', String(x.stdout), String(x.stderr), f); process.exit(1); }
  want.forEach((w, i) => { if (w !== got[i]) { console.log('MAL', src.filter(l => /^[VS] /.test(l))[i], 'quiero', w, 'dio', got[i]); process.exit(1); } });
  total += want.length;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${total} expresiones`);
