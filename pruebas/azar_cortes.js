// Loops that a rower may cut, at random. Each program is written twice: given to a rower, and calling the function in a program
// without rowers, where nothing is cut. Both have to say the same, whatever the number of rowers.
//   node pruebas/azar_cortes.js [programs] [seed] [compiler] [compiler that never cuts, to count how many were cut]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const N = +(process.argv[2] ?? 40); let seed = +(process.argv[3] ?? 1);
const adn = path.resolve(process.argv[4] ?? path.join(__dirname, '../compilador/adn.exe')), plain = process.argv[5];
const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >>> 8) % n; }, pick = a => a[rnd(a.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'));
let programs = 0, runs = 0, bad = 0, cut = 0;
const help = `M suma
L k INT, l FI INT A
Z r 0 A
Z q 1 A
G q H<= FH l Z r r BJ LF l q BO k A Z q q BJ 1 A TAA
TAG r A
M raro
L k INT A
S k OJ 3 H== 0 T TAG k BO k A TAA
TAG JB k A
`;
const BIG = '100000000000000000000';
function body(up, step, totals) {
  const c = 'i', v = () => pick([c, 'k', String(rnd(9) + 1), 'd', 'LF l (i OJ 3 BO (i OJ 3) OJ 3 BJ 1)', c]);
  const e = () => pick([() => `${v()} BO ${v()}`, () => `${v()} BJ ${v()} BO 3`, () => `${v()} JB ${v()}`, () => `(${v()} BO 7) OJ 11`, () => v(),
    () => `MI raro (${v()})`, () => `MI suma (${v()}, l)`, () => `${v()} JO 4`, () => `FH l BO k`, () => `${v()} BO ${BIG}`])();
  const s = [`Z d ${pick(['i OJ 5', 'k', '3', 'i BO i'])} A`];
  for (const t of totals) {
    const add = `Z ${t} ${t} ${pick(['BJ', 'JB'])} ${e()} A`;
    s.push(pick([() => add, () => add, () => `S ${v()} H> ${v()} C t H== "hola" T ${add} Y Z ${t} ${t} BJ 1 A TAA`,
      () => `Z j 0 A G j H< ${rnd(4) + 1} ${add} Z d d BJ 1 A Z j j BJ 1 A TAA`, () => `U i OJ 3 X 0, 1 ${add} DE Z ${t} ${t} JB 2 A TAA`])());
  }
  if (rnd(4) === 0) s.push(pick(['Z w i A', `Z ${totals[0]} ${totals[0]} BJ ${totals[totals.length - 1]} OJ 5 A`, 'Z d totala OJ 7 A Z totala totala BJ d A', 'S i H> 99999999 T TAG 5 A TAA', 'Z totala totala BO 1 A']));  // not to be cut
  const move = `Z i i ${up ? 'BJ' : 'JB'} ${step} A`;
  s.splice(rnd(4) ? s.length : 1 + rnd(s.length), 0, move);
  return s.join('\n');
}
function program(crew) {
  const keep = seed, up = rnd(2), step = pick([1, 1, 2, 3, 7]), way = up ? pick(['H<', 'H<=']) : pick(['H>', 'H>=']);
  const turns = pick([0, 1, 2, 5, 63, 64, 65, 200, 3000, 20000]), from = pick([0, 1, -5, 1000, -4000]);
  const to = from + (up ? 1 : -1) * (turns * step + rnd(step)), totals = pick([['totala'], ['totala'], ['totala', 'totalb'], ['totala', 'totalb', 'totalc']]);
  const loops = 1 + rnd(2); let text = '';
  for (let n = 0; n < loops; n++) text += `Z i ${n ? pick(['i', from]) : from} A\nG i ${way} ${rnd(3) ? 'fin' : to}\n${body(up, step, totals)}\nTAA\n`;
  const f = `M obra\nL k INT, fin INT, l FI INT, t TX A\nZ w 0 A\n${totals.map(x => `Z ${x} ${rnd(50)} A\n`).join('')}${text}TAG i BO 1000003 BJ w BO 17 BJ ${totals.map((x, n) => `${x} BO ${n + 1}`).join(' BJ ')} A\n`;
  const ks = [rnd(9) - 4, rnd(1000)], after = seed; seed = crew ? keep : after;
  const list = 'FI l INT A FB l 4 A FB l -7 A FB l 90000000000000000000 A\n';
  return help + f + 'M principal\n' + list + (crew
    ? `FR h INT A\n${ks.map(k => `FB h MI obra (${k}, ${to}, l, "hola") A\n`).join('')}${ks.map((_, n) => `V LF h ${n + 1} A\n`).join('')}TGA\n`
    : `${ks.map(k => `V MI obra (${k}, ${to}, l, "hola") A\n`).join('')}TGA\n`);
}
const run = (exe, args, rowers) => { const r = spawnSync(exe, args, { encoding: 'utf8', timeout: 20000, env: { ...process.env, ADN_REMEROS: String(rowers) } });
  return r.error ? 'se colgó' : (r.stdout + r.stderr).replace(/\r/g, ''); };
for (let n = 0; n < N; n++) {
  const first = seed, one = program(true), two = program(false), a = path.join(dir, 'a.adn'), b = path.join(dir, 'b.adn');
  fs.writeFileSync(a, one); fs.writeFileSync(b, two);
  const ca = run(adn, [a], 1), cb = run(adn, [b], 1);
  if (!ca.startsWith('Listo') || !cb.startsWith('Listo')) {
    if (ca !== cb) { bad++; console.log('compila distinto', first, ca, cb); fs.writeFileSync(path.join(os.tmpdir(), 'corte.adn'), one); }
    else if (process.env.VER) console.log(ca, two);
    continue;
  }
  programs++;
  if (plain) { const x = path.join(dir, 'p.exe'); run(plain, [a, x], 1); if (fs.statSync(x).size !== fs.statSync(path.join(dir, 'a.exe')).size) cut++; }
  const good = run(path.join(dir, 'b.exe'), [], 1);
  for (const rowers of [1, 2, 4, 9]) {
    runs++; const got = run(path.join(dir, 'a.exe'), [], rowers);
    if (got !== good) { bad++; console.log(`mal con ${rowers} remeros, semilla ${first}\n${got}\nesperado\n${good}`); fs.writeFileSync(path.join(os.tmpdir(), 'corte.adn'), one); break; }
  }
}
if (!programs) bad++;
fs.rmSync(dir, { recursive: true, force: true });
console.log(`${bad ? 'MAL ' + bad : 'bien'}: ${programs} programas, ${runs} corridas${plain ? `, ${cut} con cortes` : ''}`);
process.exit(bad ? 1 : 0);
