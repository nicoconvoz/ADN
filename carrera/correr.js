// The same program in ADN and in Go. No time counts unless the results are the same.
//   node carrera/correr.js [runs] [path to go] [first letters of the ones to race]
// "a mano": Go with the relation written by hand, so it does as many products as ADN.
// Then the cycles that the processor spent, in all the threads of each one: that is the computing, and the time is the wait.
const fs = require('fs'), os = require('os'), path = require('path'), { execFileSync: run } = require('child_process');
const runs = +(process.argv[2] ?? 11), go = process.argv[3] ?? 'go', dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const at = f => path.join(__dirname, f);
const raced = [];
console.log('programa | resultado | ADN ms | Go ms | Go a mano ms');
for (const f of fs.readdirSync(__dirname).filter(f => f.endsWith('.adn') && f.startsWith(process.argv[4] ?? ''))) {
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
  raced.push([n, exes]);
  console.log([n, out[0].length > 45 ? `${out[0].slice(0, 28)}... (${out[0].length} letras, iguales)` : out[0], ...ms].join(' | '));
}
const spent = `${run('powershell', ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', at('ciclos.ps1'), `${runs}`, ...raced.flatMap(r => r[1])])}`.trim().split(/\s+/).map(c => c / 1e6);
const total = [0, 0, 0]; let k = 0;
console.log('\nprograma | ADN millones de ciclos | Go | Go a mano | ahorro frente a Go');
for (const [n, exes] of raced) {
  const c = exes.map(() => spent[k++]); [c[0], c[1], c[2] ?? c[1]].forEach((x, i) => total[i] += x);
  console.log([n, ...[c[0], c[1], c[2]].map(x => x?.toFixed(0) ?? '-'), `${(100 * (1 - c[0] / c[1])).toFixed(0)} %`].join(' | '));
}
console.log(['total', ...total.map(x => x.toFixed(0)), `${(100 * (1 - total[0] / total[1])).toFixed(0)} %`].join(' | '));
fs.rmSync(dir, { recursive: true });
