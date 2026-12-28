// Works and greetings at random. Each program is written twice, with rowers and calling the functions one after another: both have
// to say the same, whatever the number of rowers. Then, chains of greetings where nothing may be lost, repeated or left asleep.
//   node pruebas/azar_camarotes.js [programs] [seed] [compiler]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe'));
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
let programs = 0, runs = 0, bad = 0;
const functions = `M mezcla
L n INT, t TX A
I r TX A
Z i 0 A
Z r t A
G i H< n OJ 40 Z r r OB (n BO i) A S i OJ 7 H== 3 T Z r t OB i A TAA Z i i BJ 1 A TAA
TAG r A
M potencia
L n INT, k INT A
Z r 1 A
Z i 0 A
G i H< k OJ 90 Z r r BO n BJ i A Z i i BJ 1 A TAA
TAG r A
M parte
L a INT, b INT A
Z d (DEC a) JO (b BO b BJ 1) A
Z i 0 A
G i H< 12 Z d d BO 1.5 BJ (DEC 1) JO (i BJ 1) A Z i i BJ 1 A TAA
TAG d A
M lista
L l FI TX, n INT A
Z s l A
Z i 1 A
G i H<= FH l FZ s i LF l (FH l JB i BJ 1) OB n A Z i i BJ 1 A TAA
FB s n OB "." A
TAG s A
M numeros
L l FI INT, n INT A
Z s l BO n A
FB s n BO 100000000000000000000 A
TAG s A
M datos
L t TX, n INT A
FW m A
FB m ((t) madre hija) A
FZ m ((t) edad) n A
FZ m (hija saldo) n BO 30000000000000000000 A
TAG m A
M familia
L n INT, t TX A
I r TX A
`;
const deep = par => functions + (par
  ? 'FR h TX A\nFB h MI mezcla (n, t) A\nFB h MI mezcla (n BJ 1, t OB "x") A\nFB h MI mezcla (n BJ 2, t) A\nZ r LF h 3 OB LF h 1 OB LF h 2 A\nTAG r A\nM principal\n'
  : 'Z r MI mezcla (n BJ 2, t) OB MI mezcla (n, t) OB MI mezcla (n BJ 1, t OB "x") A\nTAG r A\nM principal\n');
const kinds = { mezcla: 'TX', potencia: 'INT', parte: 'DEC', lista: 'FI TX', numeros: 'FI INT', datos: 'FW', familia: 'TX' };
function run(exe, crew) { runs++; const r = spawnSync(exe, { env: { ...process.env, ADN_REMEROS: String(crew) }, maxBuffer: 1 << 28, timeout: 20000 }); return r.status === 0 ? r.stdout.toString() : `cod ${r.status} ${r.signal} ${r.stderr}`; }
function build(name, text) { const a = path.join(dir, name + '.adn'), e = path.join(dir, name + '.exe'); fs.writeFileSync(a, text); const c = spawnSync(adn, [a, e], { encoding: 'utf8' }); if (c.status) { console.log(c.stdout + c.stderr); fs.copyFileSync(a, path.join(os.tmpdir(), 'azar_camarotes_mal.adn')); process.exit(1); } return e; }
const fail = (why, text) => { bad++; console.log('MAL: ' + why); fs.writeFileSync(path.join(os.tmpdir(), 'azar_camarotes_mal.adn'), text); };

for (; programs < N && !bad; programs++) {
  if (programs % 3 === 2) {                             // a chain: makers -> stages -> the main program
    const makers = 1 + rnd(4), each = 1 + rnd(300), stages = 1 + rnd(4), hands = Array.from({ length: stages }, () => 1 + rnd(3)), text = rnd(2);
    const type = text ? 'TX' : 'INT', plus = text ? 'OB "."' : 'BJ 1000000000000000000000';
    const src = `M hace\nL b FS ${type}, desde INT, n INT A\nZ i 0 A\nG i H< n FB b (desde BJ i) ${text ? 'OB ""' : 'BO 1'} A Z i i BJ 1 A TAA\nTAG A\n`
      + `M pasa\nL de FS ${type}, a FS ${type} A\nI v ${type} A\nG FH de Z v LF de A FB a v ${plus} A TAA\nTAG A\nM principal\n`
      + Array.from({ length: stages + 1 }, (_, i) => `FS b${'abcdef'[i]} ${type} A\n`).join('') + 'FR h A\n'
      + [...Array.from({ length: makers }, (_, i) => `FB h MI hace (ba, ${i * each}, ${each}) A\n`), ...hands.flatMap((c, i) => Array.from({ length: c }, () => `FB h MI pasa (b${'abcdef'[i]}, b${'abcdef'[i + 1]}) A\n`))].sort(() => rnd(3) - 1).join('')
      + `Z n 0 A\nI v ${type} A\nFI todo ${type} A\nG FH b${'abcdef'[stages]} Z v LF b${'abcdef'[stages]} A FB todo v A Z n n BJ 1 A TAA\nV n A\nZ i 1 A\nG i H<= n V LF todo i A Z i i BJ 1 A TAA\nTGA\n`;
    const want = Array.from({ length: makers * each }, (_, i) => text ? i + '.'.repeat(stages) : String(BigInt(i) + 1000000000000000000000n * BigInt(stages))).sort();
    const e = build('c', src);
    for (const crew of [1, 2, 4, 9]) { const l = run(e, crew).trim().split('\n'), n = l.shift(); if (n !== String(want.length) || l.sort().join() !== want.join()) { fail(`cadena de ${makers} y ${hands} con ${crew} remeros: ${n} de ${want.length}`, src); break; } }
    continue;
  }
  const row = [], calls = [], show = [];
  const value = { n: () => String(rnd(3) ? rnd(50) : pick(['4611686018427387904', '-7', '99999999999999999999'])), t: () => rnd(2) ? `"${pick(['', 'a', 'ñandú', 'z'.repeat(rnd(300))])}"` : `t OB ${rnd(9)}`, l: () => pick(['lt', 'lu']), m: () => pick(['ln', 'lm']) };
  const args = { mezcla: ['n', 't'], potencia: ['n', 'n'], parte: ['n', 'n'], lista: ['l', 'n'], numeros: ['m', 'n'], datos: ['t', 'n'], familia: ['n', 't'] };
  const start = 'Z t "hola" OB "" A\nFI lt "uno" "dos" "tres" A\nFI lu "x" A\nFB lu t OB 5 A\nFI ln 1 -2 3 A\nFI lm 5 A\nFB lm 77777777777777777777777 A\n';
  const names = Object.keys(kinds).filter(() => rnd(3)), count = {}, par = [], seq = [];
  if (!names.length) names.push('mezcla');
  for (const n of names) { par.push(`FR h${n} ${kinds[n]} A`); count[n] = 0; }
  let k = 0;
  for (let i = 0; i < 25; i++) {
    const n = pick(names), call = `MI ${n} (${args[n].map(a => value[a]()).join(', ')})`; k++; count[n]++;
    par.push(`FB h${n} ${call} A`); seq.push(`Z r${n}x${'abcdefghijklmnopqrstuvwxyz'[k]} ${call}${kinds[n] === 'TX' ? ' OB ""' : ''} A`);
    calls.push([n, count[n], `r${n}x${'abcdefghijklmnopqrstuvwxyz'[k]}`]);
    if (!rnd(4)) { const c = pick(['Z t t OB "b" A', 'FZ lt 2 t OB "c" A', 'FZ ln 1 LF ln 1 BO 3 A', 'FB lm 4 A', 'FB lt "q" OB 1 A']); par.push(c); seq.push(c); }
    if (!rnd(4)) { const [m, w, v] = pick(calls); par.push(`V LF h${m} ${w} A`); seq.push(`V ${v} A`); }
  }
  for (const [m, w, v] of calls) { par.push(`V LF h${m} ${w} A`); seq.push(`V ${v} A`); }
  const a = deep(true) + start + par.join('\n') + '\nTGA\n', b = deep(false) + start + seq.join('\n') + '\nTGA\n';
  const want = run(build('b', b), 1), e = build('a', a); if (want.startsWith('cod')) { fail('sin remeros: ' + want, b); break; }
  for (const crew of [1, 2, 4, 9]) { const got = run(e, crew); if (got !== want) { let i = 0; while (got[i] === want[i]) i++; fail(`programa ${programs} con ${crew} remeros, en ${i}: ${got.slice(i - 30, i + 60)}\nquería: ${want.slice(i - 30, i + 60)}`, a); break; } }
}
fs.rmSync(dir, { recursive: true, force: true });
console.log(bad ? 'MAL' : `bien: ${programs} programas, ${runs} corridas`); process.exit(bad ? 1 : 0);
