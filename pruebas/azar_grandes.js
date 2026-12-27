// Differential test of big integers: pairs of many digits, read from the input, against BigInt. The digits are
// mostly all zeros or all ones, where carries travel far and the guesses of the long division miss.
// Usage: node azar_grandes.js [programs] [pairs] [seed]
const { execFileSync } = require('child_process'), fs = require('fs'), os = require('os'), path = require('path');
const [programs = 10, pairs = 1000, seed0 = 1] = process.argv.slice(2).map(Number);
let seed = seed0; const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) >>> 0; return Math.floor(seed / 4294967296 * n); };
const B = 2n ** 64n, some = [0n, 0n, 1n, B - 1n, B - 1n, B - 2n, B / 2n, B / 2n - 1n, B / 2n + 1n];
const wide = n => { let v = 0n; for (; n > 0; n--) v = v << 64n | (rnd(3) ? some[rnd(some.length)] : BigInt(rnd(2 ** 32)) << 32n | BigInt(rnd(2 ** 32))); return rnd(2) ? v : -v; };
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')), f = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe');
let s = 'M p\nL '; const v = []; for (let i = 0; i < pairs; i++) v.push(`a${i} INT, b${i} INT`);
s += v.join(', ') + ' A\n';
for (let i = 0; i < pairs; i++) s += `V a${i} BJ b${i}, a${i} JB b${i}, a${i} BO b${i}, a${i} H< b${i}, a${i} H== b${i} A\nS b${i} P 0 T V a${i} JO b${i}, a${i} OJ b${i} A TAA\n`;
fs.writeFileSync(f, s + 'TGA\n');
execFileSync(path.join(__dirname, '../compilador/adn.exe'), [f, exe]); let n = 0;
const yes = b => b ? 'si' : 'no';
for (let p = 0; p < programs; p++) {
  const v = [], want = [];
  for (let i = 0; i < pairs; i++) {
    let a = wide(rnd(9)), b = wide(rnd(6)); const k = rnd(8);
    if (k === 0) b = a + BigInt(rnd(3) - 1); else if (k === 1) a = b * wide(rnd(4)) + BigInt(rnd(3) - 1); // almost equal, almost exact
    v.push(a, b); want.push(`${a + b} ${a - b} ${a * b} ${yes(a < b)} ${yes(a === b)}`); if (b) want.push(`${a / b} ${a % b}`);
  }
  const got = execFileSync(exe, { input: v.join('\n') + '\n', maxBuffer: 1 << 28 }).toString().trimEnd().split('\n');
  want.forEach((w, i) => { if (w !== got[i]) { console.log('MAL semilla', seed0, 'quiero', w, 'dio', got[i]); process.exit(1); } });
  n += pairs;
}
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${n} pares`);
