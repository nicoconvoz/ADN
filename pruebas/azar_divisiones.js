// JO and OJ with integers of every size, against the ones of Node: at random, and next to where a quotient changes.
//   node pruebas/azar_divisiones.js [pairs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 300000); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; };
const some = bits => { let v = 0n; for (let i = 0; i < bits; i += 16) v = v << 16n | BigInt(rnd(65536)); return v & ((1n << BigInt(bits)) - 1n) | 1n << BigInt(bits - 1); };
const sign = v => rnd(4) ? v : -v, dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')), pairs = [];
while (pairs.length < N) {
  const b = some(1 + rnd(66));
  const a = rnd(2) ? some(1 + rnd(66)) : b * some(1 + rnd(66 - Math.min(65, b.toString(2).length) || 1)) + BigInt(rnd(3) - 1);
  pairs.push([sign(a), sign(b)]);
}
fs.writeFileSync(path.join(dir, 'n.txt'), pairs.map(p => p.join(' ')).join('\n'));
fs.writeFileSync(path.join(dir, 'p.adn'), `M principal\nZ n LF "n.txt" (INT) A\nZ i 1 A\nG i H< FH n Z a LF n i A Z b LF n (i BJ 1) A V a JO b, a OJ b A Z i i BJ 2 A TAA\nTGA\n`);
const c = spawnSync(adn, ['p.adn', 'p.exe'], { cwd: dir, encoding: 'utf8' }); if (c.status) { console.log(c.stdout + c.stderr); process.exit(1); }
const r = spawnSync(path.join(dir, 'p.exe'), { cwd: dir, encoding: 'utf8', maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n');
const bad = pairs.findIndex(([a, b], i) => got[i] !== `${a / b} ${a % b}`);
fs.rmSync(dir, { recursive: true, force: true });
if (bad >= 0 || r.status) { const [a, b] = pairs[bad] ?? []; console.log(`MAL ${r.stderr} ${a} entre ${b}: dio ${got[bad]}, quería ${a / b} ${a % b}`); process.exit(1); }
console.log(`bien: ${pairs.length} pares`);
