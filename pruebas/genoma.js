// The genome of a seed, read again by another program: each protein, how many of each amino acid, and that no luck is involved.
//     node pruebas/genoma.js [how many random ones] [seed]
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const root = path.join(__dirname, '..'), adn = path.join(root, 'compilador', 'adn.exe');
const mother = fs.readFileSync(path.join(root, 'compilador', 'madre.adn'), 'utf8').replace(/\r/g, '');
const genes = [...mother.matchAll(/^@(\S+) +\S (\S+)$/gm)].map(m => ({ letter: m[1], name: m[2] }));
const NAMES = { F: 'fenilalanina', L: 'leucina', S: 'serina', Y: 'tirosina', C: 'cisteína', W: 'triptófano', P: 'prolina', H: 'histidina',
  Q: 'glutamina', R: 'arginina', I: 'isoleucina', M: 'metionina', T: 'treonina', N: 'asparagina', K: 'lisina', V: 'valina', A: 'alanina',
  D: 'aspartato', E: 'glutamato', G: 'glicina' }, ORDER = Object.keys(NAMES);
// written the other way round than in the compiler: from each amino acid to its codons
const COMMON = { F: 'TTT TTC', L: 'TTA TTG CTT CTC CTA CTG', S: 'TCT TCC TCA TCG AGT AGC', Y: 'TAT TAC', C: 'TGT TGC', W: 'TGG', P: 'CCT CCC CCA CCG',
  H: 'CAT CAC', Q: 'CAA CAG', R: 'CGT CGC CGA CGG AGA AGG', I: 'ATT ATC ATA', M: 'ATG', T: 'ACT ACC ACA ACG', N: 'AAT AAC', K: 'AAA AAG',
  V: 'GTT GTC GTA GTG', A: 'GCT GCC GCA GCG', D: 'GAT GAC', E: 'GAA GAG', G: 'GGT GGC GGA GGG' };
const RING = { ...COMMON, S: COMMON.S + ' AGA AGG', R: 'CGT CGC CGA CGG', W: 'TGA TGG', M: 'ATA ATG', I: 'ATT ATC' };
let state = +(process.argv[3] || 1);
const roll = n => { state = (state * 1103515245 + 12345) % 2147483648; return Math.floor(state / 65536) % n; };
const pick = list => list[roll(list.length)];
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'genoma-'));
let births = 0, codons = 0;
const fail = (why, seed) => { console.log('MAL: ' + why); fs.writeFileSync(path.join(dir, 'mal.adn'), seed); console.log(path.join(dir, 'mal.adn')); process.exit(1); };

function check(seed, name) {
  const file = path.join(dir, name + '.adn'), exe = path.join(dir, name + '.exe'); fs.writeFileSync(file, seed);
  const build = () => spawnSync(adn, [file, exe], { input: '', encoding: 'utf8', timeout: 20000 });
  const first = build(); if (first.status) fail(first.stdout + first.stderr, seed);
  const born = /Nació (\S+): (\d+) células, de un genoma/.exec(first.stdout); if (!born) fail('no nació: ' + first.stdout, seed);
  if (/Suerte/.test(first.stdout)) fail('dice que hubo suerte', seed);
  const second = build(); if (!second.stdout.includes('Vuelve ' + born[1])) fail('la segunda vez no volvió el mismo: ' + second.stdout, seed);
  const child = fs.readFileSync(path.join(dir, born[1]), 'utf8').replace(/\r/g, '');
  const lines = seed.replace(/#.*/g, '').trim().split('\n'), shape = lines[0].trim().split(/\s+/).slice(0, -1);
  const lists = [...lines.slice(1).join(' ').matchAll(/([a-z]\S*)\s+([ACGT\s]*?)\sA(?=\s+[a-z]|\s*$)/g)].map(m => ({ name: m[1], text: m[2].replace(/\s/g, '') }));
  const cut = text => text.match(/.../g) || [];
  const code = lists.some(l => cut(l.text).slice(0, -1).includes('TGA')) ? RING : COMMON;
  const said = {}; for (const a of ORDER) code[a].split(' ').forEach((c, i) => { said[c] = a; });
  const place = c => [...c].reduce((n, x) => n * 4 + 'TCAG'.indexOf(x), 0);
  const pool = genes.filter(g => shape.includes(g.letter)).map(g => g.name), n = pool.length;
  const asks = c => { const a = said[c], k = ORDER.indexOf(a), from = Math.floor(k * n / 20), many = Math.floor((k + 1) * n / 20) - from;
    const twins = code[a].split(' ').sort((p, q) => place(p) - place(q)); return pool[from + (many > 1 ? twins.indexOf(c) % many : 0)]; };
  const all = [];
  lists.forEach((l, i) => {
    const read = cut(l.text); let end = read.findIndex(c => !said[c]); if (end < 0) end = read.length;
    const protein = read.slice(0, end); if (protein.length) protein[0] = 'ATG'; codons += protein.length;
    const count = ORDER.map(a => protein.filter(c => said[c] === a).length);
    if (!child.replace(/\(DEC (\d+)\)/g, "$1").includes(`\nFI celula${i} ${count.join(' ')} A\n`)) fail(`${l.name}: se esperaba ${count.join(' ')}`, seed);
    l.dna = protein.map(asks); all.push(...l.dna);
  });
  const written = /^# Secuencia: (.*)$/m.exec(child)[1]; if (written !== all.join(' ')) fail('la secuencia es otra', seed);
  if (!child.includes('\nFI filas0 ' + ORDER.map(a => `"${NAMES[a]}"`).join(' ') + ' A\n')) fail('las filas no son los aminoácidos', seed);
  // each cell reads only the protein of the gene it comes from
  const from = lists.map((l, i) => i); let cells = lists.length;
  for (const m of child.matchAll(/^Z celula(\d+) MI (\S+) \((.*)\) A$/gm)) {
    const mother = +/celula(\d+)/.exec(m[3])[1]; from[+m[1]] = from[mother]; cells++;
    if (!lists[from[mother]].dna.includes(m[2])) fail(`celula${m[1]} hace ${m[2]}, y ${lists[from[mother]].name} no lo dice`, seed); }
  if (cells !== +born[2]) fail(`dice ${born[2]} células y hay ${cells}`, seed);
  births++; return { exe, child: path.join(dir, born[1]), cells };
}

const worm = check(fs.readFileSync(path.join(root, 'ejemplos', 'gusano.adn'), 'utf8').replace(/\r/g, ''), 'gusano');
const ran = spawnSync(worm.exe, [], { input: '', encoding: 'utf8', timeout: 60000, env: { ...process.env, ADN_SIN_VENTANA: '1' } });
if (ran.status) fail('el gusano no corre: ' + ran.stdout.slice(-300), '');
console.log(`el gusano: ${worm.cells} células, corre bien`);
const total = +(process.argv[2] || 60);
for (let t = 0; t < total; t++) {
  const shape = pick(['FV V', 'FV', 'V FV', 'FV FV V', 'BJ JB', 'BJ JB BO JO OJ FV V', 'V', 'BJ FV V']), ring = roll(2);
  let seed = `${shape} A\n`;
  for (let g = 0, many = 1 + roll(5); g < many; g++) {
    let text = pick(['ATG', 'ATT', 'TTG', 'CCC']);
    for (let i = roll(90); i > 0; i--) { let c; do c = pick('ACGT') + pick('ACGT') + pick('ACGT'); while (/TAA|TAG/.test(c) || (!ring && c === 'TGA')); text += c; }
    text += pick(['', 'TAA', 'TAG', 'TAAGGG', 'TA', 'A', ring ? 'TAG' : 'TGA']);
    seed += `gen${g} ` + text.match(/.{1,17}/g).map(x => x === 'A' ? 'AC' : x).join(pick([' ', '\n  '])) + ' A\n';
  }
  check(seed, 'g' + t);
}
console.log(`${births} genomas, ${codons} aminoácidos: cada proteína, cada cuenta y cada célula coinciden, y ninguno depende de la suerte`);
