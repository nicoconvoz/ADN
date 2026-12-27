// The same program in ADN and in Go. No time counts unless the results are the same.
//   node carrera/correr.js [runs] [path to go]
// "a mano": Go with the relation written by hand, so it does as many products as ADN.
const fs = require('fs'), os = require('os'), path = require('path'), { execFileSync: run } = require('child_process');
const runs = +(process.argv[2] ?? 11), go = process.argv[3] ?? 'go', dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const at = f => path.join(__dirname, f);
console.log('programa | resultado | ADN ms | Go ms | Go a mano ms');
for (const f of fs.readdirSync(__dirname).filter(f => f.endsWith('.adn'))) {
  const n = f.slice(0, -4), exes = [path.join(dir, `${n}_adn.exe`)];
  run(at('../compilador/adn.exe'), [at(f), exes[0]]);
  for (const g of [`${n}.go`, `a_mano/${n}.go`]) if (fs.existsSync(at(g))) {
    exes.push(path.join(dir, g.replace('/', '_') + '.exe')); run(go, ['build', '-o', exes.at(-1), at(g)]);
  }
  const out = exes.map(e => `${run(e)}`.trim().replace(/\r/g, '')), times = exes.map(() => []);
  if (new Set(out).size > 1) { console.log(`${n} | DISTINTO: ${out.map(o => o.slice(0, 40)).join(' / ')}`); process.exitCode = 1; continue; }
  for (let r = 0; r < runs; r++) for (let k = 0; k < exes.length; k++) { // each one goes first as often as the others
    const e = (k + r) % exes.length, s = process.hrtime.bigint(); run(exes[e]); times[e].push(Number(process.hrtime.bigint() - s) / 1e6);
  }
  const ms = times.map(t => t.sort((a, b) => a - b)[runs >> 1].toFixed(0));
  console.log([n, out[0].length > 45 ? `${out[0].slice(0, 28)}... (${out[0].length} letras, iguales)` : out[0], ...ms].join(' | '));
}
fs.rmSync(dir, { recursive: true });
