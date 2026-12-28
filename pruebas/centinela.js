// The sentinel: FL label A sleeps until someone else changes the file, loses no change, and spends nothing while it sleeps.
//   node centinela.js [compiler]
const { execFileSync, spawn } = require('child_process'), fs = require('fs'), os = require('os'), path = require('path')
const adn = path.resolve(process.argv[2] || path.join(__dirname, '../compilador/adn.exe'))
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'adn-'))
const wait = ms => new Promise(r => setTimeout(r, ms))
let bad = 0
const say = (ok, what) => { if (!ok) bad++; console.log((ok ? 'bien  ' : 'MAL   ') + what) }
function build(name, source) {
  fs.writeFileSync(path.join(dir, name + '.adn'), source)
  execFileSync(adn, [path.join(dir, name + '.adn'), path.join(dir, name + '.exe')])
}
function run(name) {
  const p = spawn(path.join(dir, name + '.exe'), { cwd: dir }), r = { lines: [], at: [], err: '' }
  let rest = ''
  p.stdout.on('data', d => { rest += d; const l = rest.split('\n'); rest = l.pop(); for (const x of l) { r.lines.push(x); r.at.push(Date.now()) } })
  p.stderr.on('data', d => r.err += d)
  r.end = new Promise(f => p.on('close', c => f(c))); r.p = p
  return r
}
const file = path.join(dir, 'a.txt')
const until = async (f, ms) => { for (const t = Date.now(); Date.now() - t < ms;) { if (f()) return true; await wait(5) } return f() }

;(async () => {
  build('mira', 'M principal\nZ i 1 A\nV LF "a.txt" A\nG i H<= 3\nFL "a.txt" A\nV LF "a.txt" A\nZ i i BJ 1 A\nTAA\nTGA\n')
  fs.writeFileSync(file, 'cero')
  let r = run('mira')
  say(await until(() => r.lines.length === 1, 3000), 'lee antes de dormir')
  await wait(300); fs.writeFileSync(path.join(dir, 'otro.txt'), 'x'); await wait(300)
  say(r.lines.length === 1, 'otro archivo de la carpeta no lo despierta')
  for (const [i, t] of ['uno', 'dos', 'tres'].entries()) {
    const at = Date.now(); fs.writeFileSync(file, t)
    say(await until(() => r.lines.length === i + 2, 3000) && r.lines[i + 1] === t, `se entera de "${t}" en ${r.at[i + 1] - at} ms`)
  }
  say(await r.end === 0, 'termina solo')

  // a file written in pieces is told once, when it is finished
  fs.writeFileSync(file, 'cero'); r = run('mira'); await until(() => r.lines.length === 1, 3000)
  for (let i = 1; i <= 10; i++) { fs.writeFileSync(file, 'parte' + i); await wait(20) }
  await wait(400)
  say(r.lines.length === 2 && r.lines[1] === 'parte10', 'diez escrituras seguidas son un solo aviso: ' + r.lines.slice(1)); r.p.kill()

  // a change that comes before the wait is not lost; and what the program writes does not wake it
  build('tarde', 'M principal\nFB "a.txt" "mio" A\nZ s 0 A\nZ i 0 A\nV "ya" A\nL2\n'.replace('L2\n', 'G i H< 400000000 Z i i BJ 1 A Z s (s BJ i) OJ 7 A TAA\nV s A\nFL "a.txt" A\nV "listo" A\nTGA\n'))
  fs.writeFileSync(file, 'cero\n'); r = run('tarde'); await wait(250)
  fs.appendFileSync(file, 'suyo\n')
  const busy = r.lines.length === 0               // through a pipe nothing comes out until it sleeps
  say(await until(() => r.lines.length === 3, 8000) && busy, 'un cambio anterior a la espera no se pierde'); r.p.kill()
  r = run('tarde'); await until(() => r.lines.length === 2, 8000); await wait(400)
  say(r.lines.length === 2, 'lo que escribe el programa no lo despierta'); r.p.kill()

  // born and deleted
  build('nace', 'M principal\nG FH "n.txt" H< 0 FL "n.txt" A TAA\nV LF "n.txt" A\nFL "n.txt" A\nV FH "n.txt" A\nTGA\n')
  r = run('nace'); await wait(300); say(r.lines.length === 0, 'espera a uno que no existe')
  fs.writeFileSync(path.join(dir, 'n.txt'), 'hola'); await until(() => r.lines.length === 1, 3000); await wait(100)
  fs.unlinkSync(path.join(dir, 'n.txt'))
  say(await until(() => r.lines.length === 2, 3000) && r.lines.join() === 'hola,-1', 'nace y se borra: ' + r.lines)

  // asleep it spends nothing
  fs.writeFileSync(file, 'cero'); r = run('mira'); await until(() => r.lines.length === 1, 3000)
  const cycles = () => +execFileSync('powershell', ['-NoProfile', '-Command', `Add-Type -Namespace W -Name K -MemberDefinition '[DllImport("kernel32.dll")] public static extern bool QueryProcessCycleTime(IntPtr h, out ulong c);'; $c=0; [void][W.K]::QueryProcessCycleTime((Get-Process -Id ${r.p.pid}).Handle,[ref]$c); $c`]).toString()
  const a = cycles(); await wait(3000); const b = cycles()
  say(b - a === 0, `ciclos en más de 3 segundos dormido: ${b - a}`); r.p.kill()
  build('sin', 'M principal\nFL "no/hay/a.txt" A\nTGA\n'); r = run('sin')
  say(await r.end === 1 && /línea 2: no existe el archivo no\/hay\/a\.txt/.test(r.err), 'carpeta que no existe: ' + r.err.trim())
  await wait(100); fs.rmSync(dir, { recursive: true, force: true })
  console.log(bad ? 'mal: ' + bad : 'todo bien'); process.exit(bad ? 1 : 0)
})()
