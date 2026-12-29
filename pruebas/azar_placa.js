// Matrices en la placa al azar: funciones con cuentas enteras, lugares, copias y bucles, con la placa y sin ella. Tienen que decir lo
// mismo, también cuando fallan.
//   node azar_placa.js [cuántos] [semilla]
const { execFileSync, spawnSync } = require('child_process');
const fs = require('fs'), os = require('os'), path = require('path');
const cuantos = +process.argv[2] || 12, semilla = +process.argv[3] || Date.now() % 1000003;
let s = semilla;
const azar = (n) => { s = (s * 1103515245 + 12345) % 2147483648; return Math.floor(s / 65536) % n; };
const uno = (l) => l[azar(l.length)];
const adn = path.join(__dirname, '..', 'compilador', 'adn.exe');
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn_placa_'));
const num = () => uno([1, 2, 3, 5, 7, 10, 1000, 1000003, 99999999977, 2147483647, '(JB 2147483648)', '(JB 1)', '(JB 4)', 'i', '(i BJ 1)', '(i OJ 5 JB 2)']);
const lado = () => 1 + azar(5);

// una expresión de matriz con esa forma, con las variables que hay: {nombre: [filas, columnas]}
function entera(vars, f, c, hondo) {
  const iguales = Object.keys(vars).filter((n) => vars[n][0] === f && vars[n][1] === c);
  const hoja = () => iguales.length ? uno(iguales) : null;
  if (hondo <= 0) return hoja();
  switch (azar(8)) {
    case 0: case 1: { const a = entera(vars, f, c, hondo - 1), b = entera(vars, f, c, hondo - 1);
      return a && b && `(${a} ${uno(['BJ', 'JB'])} ${b})`; }
    case 2: { const a = entera(vars, f, c, hondo - 1); return a && `${a} BO ${num()}`; }
    case 3: { const a = entera(vars, f, c, hondo - 1); return a && `${num()} BO ${a}`; }
    case 4: { const a = entera(vars, f, c, hondo - 1); return a && `${a} ${uno(['JO', 'OJ'])} ${uno([2, 3, 7, 1000, '(JB 3)', 'i', azar(60) ? '(i BJ 1)' : '(i JB 5)'])}`; }
    case 5: { const a = entera(vars, f, c, hondo - 1); return a && `(JB ${a})`; }
    default: { const m = lado(), a = entera(vars, f, m, hondo - 1), b = entera(vars, m, c, hondo - 1);
      return a && b ? `(${a} BO ${b})` : hoja(); }
  }
}
function funcion(n) {
  const vars = {}, pide = [], r = [];
  for (let k = 0; k < 3; k++) { vars['p' + k] = [lado(), lado()]; pide.push(vars['p' + k]); }
  const nuevas = 1 + azar(4);
  for (let k = 0; k < nuevas; k++) {
    let f = lado(), c = lado(), e = null;
    for (let v = 0; v < 6 && !e; v++) { f = lado(); c = lado(); e = entera(vars, f, c, 1 + azar(3)); }
    if (!e || !azar(5)) { r.push(`FII m${k} (${f}, ${c}) Z ${num()} A`); }
    else r.push(`Z m${k} ${e} A`);
    vars['m' + k] = [f, c];
    if (azar(2)) r.push(`FZ m${k} (${1 + azar(f)}, ${azar(80) ? 1 + azar(c) : 'i'}) LF p0 (1, 1) BO ${num()} A`);
  }
  // en un bucle, sobre una misma: la forma no cambia
  const q = 'm' + azar(nuevas), [f, c] = vars[q], sola = { ...vars };
  const otra = entera(sola, f, c, 2) || q;
  r.push(`Z v 0 A`, `G v H< ${1 + azar(3)}`, `    Z ${q} (${otra} BJ ${q}) OJ 1000003 A`, `    Z v v BJ 1 A`, 'TAA');
  r.push('Z s 0 A');
  for (const m of Object.keys(vars)) r.push('Z x 1 A', `G x H<= FH ${m}`, '    Z y 1 A', `    G y H<= FH (${m}, 2)`,
    `        Z s (s BO 31 BJ LF ${m} (x, y)) OJ 1000000007 A`, '        Z y y BJ 1 A', '    TAA', '    Z x x BJ 1 A', 'TAA');
  return { texto: `M f${n}\nL p0 FII INT, p1 FII INT, p2 FII INT, i INT A\n${r.join('\n')}\nTAG s A\n\n`, pide };
}
const literal = ([f, c]) => Array.from({ length: f }, () => '(' + Array.from({ length: c }, () =>
  uno([0, 1, 2, 9, 47, 100000, 2147483647, 1518500250, `(JB ${1 + azar(50)})`, azar(8) ? 6 : '123456789012345678901234567890'])).join(' ') + ')').join(' ');
let mal = 0, fallan = 0, placa = 0, remeros = 0;
for (let k = 0; k < cuantos; k++) {
  const fs_ = [0, 1, 2, 3].map(funcion);
  let t = fs_.map((f) => f.texto).join('') + 'M principal\n';
  fs_.forEach((f, n) => { f.pide.forEach((p, j) => { t += `FII a${n}${j} ${literal(p)} A\n`; }); });
  fs_.forEach((f, n) => { t += `FP r${n} INT A\nZ i 1 A\nG i H<= 9\n    FB r${n} MI f${n} (a${n}0, a${n}1, a${n}2, i) A\n    Z i i BJ 1 A\nTAA\nZ i 1 A\nG i H<= 9\n    V LF r${n} i A\n    Z i i BJ 1 A\nTAA\n`; });
  t += 'TGA\n';
  const a = path.join(dir, 'z.adn'), exe = path.join(dir, 'z.exe');
  fs.writeFileSync(a, t);
  try { execFileSync(adn, [a], { stdio: ['ignore', 'pipe', 'pipe'] }); } catch (e) { console.log(`MAL ${k}: no compila: ${e.stdout}${e.stderr}`); fs.writeFileSync(path.join(__dirname, 'z_placa.adn'), t); mal++; break; }
  const corre = (env) => spawnSync(exe, [], { input: '', env: { ...process.env, ...env }, timeout: 60000 });
  const sin = corre({ ADN_PLACA: '0' }), con = corre({ ADN_PLACA_DICE: '1' });
  const dice = String(con.stderr).split('\n'), dicho = dice.filter((l) => l.startsWith('placa:')).pop();
  const error = dice.filter((l) => l && !l.startsWith('placa:')).join('\n');
  if (dicho) { const [h, r] = dicho.match(/\d+/g).map(Number); placa += h; remeros += r; }
  if (sin.status) fallan++;
  // si fallan varios trabajos a la vez, cuál se dice primero depende de los remeros
  const igual = sin.status === con.status && (sin.status ? /^Error en la línea/.test(error) && /^Error en la línea/.test(sin.stderr)
    : String(sin.stdout) === String(con.stdout) && !error.trim());
  if (!igual) {
    mal++; fs.writeFileSync(path.join(__dirname, 'z_placa.adn'), t);
    console.log(`MAL ${k}: ${sin.status} ${con.status}\n${sin.stderr}\n${error.slice(0, 600)}\nqueda en z_placa.adn`); break;
  }
}
fs.rmSync(dir, { recursive: true });
console.log(`semilla ${semilla}: ${cuantos} programas, ${mal} mal, ${fallan} fallan igual, ${placa} trabajos en la placa y ${remeros} para los remeros`);
process.exit(mal ? 1 : 0);
