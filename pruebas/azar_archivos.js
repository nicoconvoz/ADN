// Files at random, against a model that keeps their bytes: what is written, added, read whole, by pieces, by lines and as numbers.
//   node pruebas/azar_archivos.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 60); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
const letters = ['a', 'b', ' ', '0', 'ñ', '€', '|', 'Z', '😀'], names = ['a.txt', 'ñandú €.txt', 'sub/x', 'larga' + 'z'.repeat(150) + '.d'];
const bytes = t => Buffer.from(t, 'utf8'), NL = bytes('\n'), BOM = Buffer.from([0xEF, 0xBB, 0xBF]);
const whole = b => { b = b.subarray(0, 3).equals(BOM) ? b.subarray(3) : b; if (b.at(-1) === 10) { b = b.subarray(0, -1); if (b.at(-1) === 13) b = b.subarray(0, -1); } return b; };
const lines = b => { b = b.subarray(0, 3).equals(BOM) ? b.subarray(3) : b; const r = []; while (b.length) { let i = b.indexOf(10), l = i < 0 ? b : b.subarray(0, i); b = i < 0 ? b.subarray(b.length) : b.subarray(i + 1); r.push(l.at(-1) === 13 ? l.subarray(0, -1) : l); } return r; };
let bad = 0, checks = 0;
for (let p = 0; p < N && !bad; p++) {
  fs.rmSync(path.join(dir, 'w'), { recursive: true, force: true }); fs.mkdirSync(path.join(dir, 'w/sub'), { recursive: true });
  const files = {}, src = ['M principal'], out = [], show = (code, b) => { src.push(`V "[" OB ${code} OB "]" A`); out.push(bytes('['), b, bytes(']\n')); checks++; };
  for (const n of names) if (rnd(2)) {                  // some come from another program
    const parts = Array.from({ length: rnd(6) }, () => bytes(pick(['uno', '', 'dos ñ', '-7 8', '\t9'])));
    files[n] = Buffer.concat([rnd(3) ? bytes('') : BOM, ...parts.flatMap(x => [x, pick([NL, bytes('\r\n')])]), rnd(2) ? bytes('fin') : bytes('')]);
    fs.writeFileSync(path.join(dir, 'w', n), files[n]);
  }
  const text = () => Array.from({ length: rnd(5) ? rnd(9) : rnd(3000) }, () => pick(letters)).join('');
  const integer = () => { const d = rnd(4) ? rnd(6) : 15 + rnd(40); return (rnd(2) ? '-' : '') + (1 + rnd(9)) + Array.from({ length: d }, () => rnd(10)).join(''); };
  for (let i = 0; i < 40; i++) {
    const n = pick(names), label = rnd(2) ? `"${n}"` : `("${n.slice(0, 3)}" OB "${n.slice(3)}")`, b = files[n], id = `v${i}`;
    const put = (x, more) => { files[n] = Buffer.concat([more && b ? (b.length && b.at(-1) !== 10 ? Buffer.concat([b, NL]) : b) : bytes(''), x]); };
    const verb = rnd(2) ? 'FZ' : 'FB', more = verb === 'FB';
    switch (rnd(9)) {
      case 0: case 1: { const t = text(); src.push(`${verb} ${label} "${t}" A`); put(bytes(t + '\n'), more); break; }
      case 2: { const x = Array.from({ length: rnd(30) }, integer); src.push(`FI ${id} ${x.length ? x.join(' ') : 'INT'} A`, `${verb} ${label} ${id} A`); put(bytes(x.join(' ') + '\n'), more);
        if (!more) { src.push(`Z s${id} 0 A`, `Z l${id} LF ${label} (${rnd(2) ? 'INT' : 'DEC'}) A`, `V l${id} A`); out.push(bytes(x.join(' ') + '\n')); checks++; } break; }
      case 3: { const x = Array.from({ length: rnd(20) }, text); src.push(`FI ${id} TX A`, ...x.map(t => `FB ${id} "${t}" A`), `${verb} ${label} ${id} A`); put(bytes(x.map(t => t + '\n').join('')), more); break; }
      case 4: if (b) show(`LF ${label}`, whole(b)); break;
      case 5: case 6: if (b) { const f = 1 + rnd(b.length + 5), c = rnd(b.length + 5); show(`LF ${label} (${f}, ${c})`, b.subarray(f - 1, f - 1 + c)); } break;
      case 7: if (b) { const l = lines(b); src.push(`Z ${id} LF ${label} (TX) A`, `V FH ${id} A`); out.push(bytes(l.length + '\n')); l.forEach((x, k) => show(`LF ${id} ${k + 1}`, x)); if (!rnd(3) && l.length) { src.push(`FB ${label} ${id} A`); put(Buffer.concat(l.flatMap(x => [x, NL])), true); } } break;
      case 8: src.push(`V FH ${label} A`); out.push(bytes((b ? b.length : -1) + '\n')); checks++; if (b && !rnd(3)) { src.push(`FJ ${label} A`); delete files[n]; } break;
    }
  }
  src.push('TGA', '');
  const a = path.join(dir, 'p.adn'), e = path.join(dir, 'p.exe'); fs.writeFileSync(a, src.join('\n'));
  const c = spawnSync(adn, [a, e], { encoding: 'utf8' }); if (c.status) { bad = 1; console.log(c.stdout + c.stderr); break; }
  const r = spawnSync(e, { cwd: path.join(dir, 'w'), maxBuffer: 1 << 28 }), want = Buffer.concat(out);
  if (r.status || !r.stdout.equals(want)) { bad = 1; let i = 0; while (r.stdout[i] === want[i]) i++; console.log(`MAL, programa ${p}: ${r.stderr}\nbyte ${i}: ${r.stdout.subarray(i - 40, i + 60)}\nquería: ${want.subarray(i - 40, i + 60)}`); }
  for (const n of names) { const f = path.join(dir, 'w', n), is = fs.existsSync(f) ? fs.readFileSync(f) : null; if (!!is !== !!files[n] || is && !is.equals(files[n])) { bad = 1; console.log(`MAL, programa ${p}: el archivo ${n} quedó distinto`); } }
  if (bad) fs.copyFileSync(a, path.join(os.tmpdir(), 'azar_archivos_mal.adn'));
}
fs.rmSync(dir, { recursive: true, force: true });
console.log(bad ? 'MAL' : `bien: ${N} programas, ${checks} lecturas`); process.exit(bad);
