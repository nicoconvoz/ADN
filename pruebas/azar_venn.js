// Lists as sets and in order, at random, against a model.
//   node pruebas/azar_venn.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 60); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
// A value: its text in a program, how it is shown, and how it is compared
const gcd = (a, b) => b ? gcd(b, a % b) : a < 0n ? -a : a;
const kinds = {
  INT: { make: () => { const n = rnd(4) ? BigInt(rnd(30) - 15) : BigInt(pick(['99999999999999999999', '-99999999999999999999', '2305843009213693951', '2305843009213693952', '-2305843009213693953', '340282366920938463463374607431768211456'])) + BigInt(rnd(3)); return { src: `${n}`, show: `${n}`, n, d: 1n }; } },
  DEC: { make: () => { const n = BigInt(rnd(40) - 20) * (rnd(9) ? 1n : 10n ** 25n), d = BigInt(pick([1, 2, 4, 5, 8, 10])), g = gcd(n, d) || 1n, t = n * 1000n / d, a = t < 0n ? -t : t;
    const s = (t < 0n ? '-' : '') + a / 1000n + '.' + String(a % 1000n).padStart(3, '0'); return { src: `${s}`, show: s.replace(/\.?0+$/, ''), n: n / g, d: d / g }; } },
  TX: { make: () => { const s = rnd(3) ? pick(['', 'a', 'b', 'ab', 'ñ', 'Z', 'casa', 'casas', 'casa8', 'casa88', '12345678', '123456789', 'ú']) : pick(['x', 'ab']).repeat(rnd(40)); return { src: `"${s}"`, show: s, t: Buffer.from(s) }; } },
};
const cmp = (a, b) => a.t ? Buffer.compare(a.t, b.t) : a.n * b.d < b.n * a.d ? -1 : a.n * b.d > b.n * a.d ? 1 : 0;
const same = (a, b) => cmp(a, b) === 0, has = (l, x) => l.some(y => same(x, y));
const once = l => l.reduce((r, x) => (has(r, x) || r.push(x), r), []);
let programs = 0, checks = 0, bad = 0;
for (; programs < N && !bad; programs++) {
  const type = pick(Object.keys(kinds)), k = kinds[type], names = ['la', 'lb', 'lc', 'ld'], lists = {}, want = [];
  let src = `M igual\nL x FI ${type}, y FI ${type} A\nTAG x C y A\nM principal\n`;
  for (const n of names) {
    src += `FI ${n} ${type} A\n`; lists[n] = [];
    for (let i = rnd(rnd(3) ? 12 : 70); i > 0; i--) { const v = lists[n].length && !rnd(4) ? pick(lists[n]) : k.make(); lists[n].push(v); src += rnd(2) || type !== 'TX' ? `FB ${n} ${v.src} A\n` : `FB ${n} ${v.src} OB "" A\n`; }
  }
  const expr = deep => {                                // -> [source, list]
    const what = deep ? rnd(9) : 0;
    if (what < 1) { const n = pick(names); return [n, lists[n]]; }
    if (what === 1) { const n = pick(names), from = 1 + rnd(lists[n].length + 2), many = rnd(10); return [`LF ${n} (${from}, ${many})`, lists[n].slice(from - 1, from - 1 + many)]; }
    const [a, x] = expr(deep - 1);
    if (what === 2) return [`(H< (${a}))`, [...x].sort(cmp)];
    if (what === 3) return [`(H> (${a}))`, [...x].sort((p, q) => cmp(q, p))];
    const [b, y] = expr(deep - 1);
    if (what === 4) return [`(${a} C ${b})`, once(x.filter(v => has(y, v)))];
    if (what === 5) return [`(${a} C P ${b})`, once(x.filter(v => !has(y, v)))];
    if (what === 6) return [`(P ${a} C ${b})`, once(y.filter(v => !has(x, v)))];
    if (what === 7) return [`(${a} NQ ${b})`, once([...x, ...y])];
    const p = pick(names), q = pick(names);             // a new list is not handed to a function without a name
    return [`MI igual (${p}, ${q})`, once(lists[p].filter(v => has(lists[q], v)))];
  };
  for (let i = 0; i < 25; i++) {
    const [s, l] = expr(1 + rnd(3)), way = rnd(3); checks++;
    if (way === 0) { src += `V ${s} A\n`; want.push(l.map(v => v.show).join(' ')); }
    else { const n = pick(names); src += `Z ${n} ${s} A\nV FH ${n}, ${n} A\n`; lists[n] = l; want.push([l.length, ...l.map(v => v.show)].join(' ')); }
    if (!rnd(3)) { const n = pick(names), v = k.make(); src += `FB ${n} ${v.src} A\n`; lists[n] = [...lists[n], v]; }
  }
  src += 'TGA\n';
  const f = path.join(dir, 'p.adn'), e = path.join(dir, 'p.exe'); fs.writeFileSync(f, src);
  const c = spawnSync(adn, [f, e], { encoding: 'utf8' }), r = c.status ? c : spawnSync(e, { encoding: 'utf8', timeout: 20000 });
  const got = r.stdout.replace(/\r/g, '').split('\n').map(s => s.trimEnd()), i = want.findIndex((w, j) => w.trimEnd() !== got[j]);
  if (r.status || i >= 0) { bad++; fs.writeFileSync(path.join(os.tmpdir(), 'azar_venn_mal.adn'), src); console.log(`MAL: programa ${programs} (${type}), ${r.status} ${r.stderr}\n${src.split('\n').filter(x => /^V|^Z .*FH|^Z l/.test(x)).filter(x => x[0] === 'V')[i]}\nrenglón ${i}\nquería ${want[i]}\ndio    ${got[i]}`); }
}
fs.rmSync(dir, { recursive: true, force: true });
console.log(bad ? 'MAL' : `bien: ${programs} programas, ${checks} listas`); process.exit(bad ? 1 : 0);
