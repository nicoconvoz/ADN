// Long integers and decimals shown: every length around the powers that cut them, and long runs of zeros and nines.
//   node pruebas/azar_mostrar.js [numbers] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 600); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-')), src = ['M principal', 'Z x 0 A'], want = [];
const length = () => pick([() => 152 * (1 << rnd(5)) + rnd(5) - 2, () => 1 + rnd(400), () => 1 + rnd(5000)])();
const digits = n => { let s = ''; while (s.length < n) s += pick([() => String(rnd(1e6)), () => '0'.repeat(1 + rnd(300)), () => '9'.repeat(1 + rnd(300))])(); return s.slice(0, n).replace(/^0/, '1'); };
for (let i = 0; i < N; i++) {
  const s = digits(length()), minus = rnd(2) ? '-' : '';
  if (rnd(3)) { src.push(`Z x ${s} A`, `V ${minus ? 'JB x' : 'x'} A`); want.push(minus + s); }
  else { const k = 1 + rnd(900), t = digits(k); src.push(`V ${minus ? 'JB ' : ''}${s}.${t} A`); want.push(`${minus}${s}${`.${t}`.replace(/\.?0+$/, '')}`); }
}
src.push('TGA'); const file = path.join(dir, 'p.adn'), exe = path.join(dir, 'p.exe'); fs.writeFileSync(file, src.join('\n') + '\n');
const c = spawnSync(adn, [file, exe], { encoding: 'utf8' }); if (c.status !== 0) { console.log('MAL', file, c.stdout, c.stderr); process.exit(1); }
const r = spawnSync(exe, { encoding: 'utf8', maxBuffer: 1 << 28 }), got = r.stdout.replace(/\r/g, '').split('\n'), bad = want.findIndex((x, i) => x !== got[i]);
if (bad >= 0 || r.status !== 0) { console.log('MAL', file, bad + 1, want[bad]?.length, got[bad]?.length, r.status, r.stderr); process.exit(1); }
fs.rmSync(dir, { recursive: true });
console.log(`bien: ${N} números, ${want.reduce((s, x) => s + x.length, 0)} letras`);
