# Matrices que nadie guarda: cinco veces más vueltas no pueden pedir más memoria.
#   powershell -File pruebas/memoria.ps1 [compilador] [casos...]
$adn = if ($args[0]) { $args[0] } else { Join-Path $PSScriptRoot '..\compilador\adn.exe' }
$only = @($args | Select-Object -Skip 1)
$dir = Join-Path ([IO.Path]::GetTempPath()) ([IO.Path]::GetRandomFileName()); [void](mkdir $dir)
$start = "M doble`nL m FII INT A`nTAG m BJ m A`nM eco`nL x TX A`nTAG x A`nM principal`nFII a (1 2) (3 4) A`nFII b (5 6) (7 8) A`nFII g (4611686018427387904000 1) (0 1) A`nFII z (1000000000000000000000000000000, 1000000000000000000000000000000) Z 0 A`nFZ z (999999999999999999999999999999, 777777777777777777777777777777) 9 A`nZ y z A`nZ c a A`nF pila RZ 2 0.5 A`nFW m A`nFB m (ana madre luis) A`nFB m (luis vive mendoza) A`nZ w m A`nZ n 0 A`nG n H< VUELTAS`n"
$cases = [ordered]@{
  cuentas  = 'Z c a BJ b BO a JB (a BO 3) BJ MI doble (b) A'
  negada   = 'Z c (JB c) BJ (g JB g) A'
  grandes  = 'Z c g BO g BJ g A'
  sueltas  = 'MI doble (g) A'
  muestra  = 'V a BJ g, MI doble (g) BO b A'
  copia    = "Z y z A`nFZ y (999999999999999999999999999999 JB n, 777777777777777777777777777777) n BJ 1 A"
  inmensa  = 'Z y z BO z BJ z JB z BO 2 A'
  mapa     = 'V LF m (ana madre vive), LF m (vive mendoza), LF m (ana luis), LF m (ana madre luis) A'
  corte    = "FB m (ana conoce eva) A`nFB m (eva conoce ana) A`nFJ m (eva) A"
  copias   = "Z w m A`nFB w (uno une dos) A`nFJ w (ana) A`nFW q A`nFB q (uno dos tres) A"
  ordenada = "Z w m A`nFB w (ana ve uno) A`nFB w (ana ve dos) A`nFB w (ana ve tres) A`nV LF w (ana madre) A`nFB w (ana oye uno) A`nFJ w (ana ve) A`nFJ w (ana) A"
  soltada  = "Z w m A`nFB w (ana ve uno) A`nFB w (ana ve dos) A`nFZ w (ana saldo) n BJ 100000000000000000000 A`nFZ w (ana cinco) 5 A`nV LF w (ana madre), LF w (ana cinco) A"
  datos    = "FZ m (ana edad) n A`nFZ m (ana saldo) n BO 100000000000000000000 A`nFZ m (ana saldo) LF m (ana saldo INT) BJ LF m (ana edad INT) A`nFZ m (ana viva) n H> 5 A`nV LF m (ana saldo INT), LF m (ana viva LOG), LF m (ana vive) A`nZ n LF m (ana edad INT) BO 1 A`nFZ z (1, 1) LF m (ana saldo INT) A"
  uniones  = "Z u n OB `"hola`" OB si OB (n BO 100000000000000000000) A`nZ u u OB (1 OB u) A`nFB u u OB n A`nV u H== (u OB 1), (u OB 1) P u, LF u (1 INT), LF u (2 TX), LF u (4 INT), u OB 2 A"
  textos   = "Z k 5 OB `"b`" A`nZ u n OB `"hola`" A`nV u H== `"hola`", (u OB 1) H== `"hola`", `"hola`" P (u OB `"x`"), MI eco (1 OB `"a`"), MI eco (k) A`nZ k 5 OB `"b`" A"
  decimales = "Z d n JO 7.0 BJ DEC 1 JO 3 BJ 100000000000000000000.5 A`nZ d (d JB 0.25) JO d BO (d OJ 1.5) A`nF l d 0.5 A`nFB l d BO d A`nFZ l 2 d JB 1 A`nZ u d OB `"x`" OB 0.5 A`nFZ m (ana saldo) d A`nV d, l, u, LF u (1 DEC) H== d, LF m (ana saldo DEC) H< d, INT (d BO 1000) A`nFJ m (ana saldo) A"
  raices = "Z r RZ (n OJ 97 BJ 2) BJ RZ 3 BJ 0.5 A`nZ r r BO r JO (r JB 1) A`nF l DEC A`nFB l r A`nFZ l 1 r BJ RZ 5 A`nZ u r OB `"x`" OB RZ 100000000000000000000000000 A`nZ r r BJ RZ (n OJ 7 BJ 2, 3) A`nZ q RZ (12, 5) BO RZ (n OJ 5 BJ 1, 3) JO (1 BJ RZ (2, 3)) A`nFB l q A`nZ v q OB r A`nV q, v, q H< r, DEC (q, 20) A`nFZ m (ana saldo) r A`nV r, l, u, LF u (1 DEC) H== r, LF m (ana saldo DEC) H< r, DEC (r, 25), INT r, r OJ 1 A`nFJ m (ana saldo) A"
  matrices_dec = "FII d (0.5 1.25) (2 DEC 1 JO 3) A`nZ d d BO d BJ a BO 0.1 JB (d JO 7) A`nZ d (JB d) BO b OJ 1.5 A`nFII e (RZ 2 0.5) (1 RZ 3) A`nZ e e BO d BJ e BO a A`nV d BO d, e JO 3 A`nFII h (100, 100) Z DEC 0 A`nFZ h (3, 4) 0.5 A`nZ h h BO h BJ h A"
  calibrada = "FII d (0.5 1.25) (2 DEC 1 JO 3) A`nZ d d BJ d BO 0.1 A`nZ e d A`nFZ d (1, 2) DEC 1 JO 7 A`nZ d d BJ e A`nFZ d (2, 2) 100000000000000000000.5 A`nZ d d BO 0.5 A`nFZ d (1, 1) RZ 2 A`nV d, e, LF e (1, 2) A`nF l 0.5 0.25 A`nZ l l BJ l A`nFB l DEC 1 JO 3 A`nFJ l A`nZ l l BO 0.5 A`nFI h (100) Z 0.1 A`nFZ h 7 DEC 100000000000000000000 JO 3 A`nZ h h BO 0.5 BJ h A`nFZ h 9 RZ 3 A"
  capas = "Z r RZ (n OJ 7 BJ 2) A`nFII d (0.5 r) (2 RZ (5, 3)) A`nZ d d BJ d BO r A`nZ e d BO d JB a A`nFZ d (1, 2) RZ 11 A`nZ d d JO (1 BJ r) A`nFZ d (2, 2) 1 A`nZ d (JB d) BO b A`nZ e e BO 0 BJ d A`nV d, e, LF e (1, 2), e OJ 1 A`nF l r 0.25 A`nZ l l BO r BJ l A`nFB l RZ 3 A`nFJ l A`nZ q l A`nFII h (20, 20) Z r A`nFZ h (3, 4) RZ (2, 3) A`nZ h h BO r BJ h A`nFII p (100, 100) Z DEC 0 A`nFZ p (3, 4) r A`nFZ p (3, 4) RZ 13 BJ 1 A`nZ p p BO p BJ p A"
  pila = "FB pila RZ 3 A`nFJ pila A"
  hondas = "S n OJ 5 H== 0 T`nZ uq 1000003 A`nZ ur RZ (uq BO uq BO 1000033) A`nZ us RZ 1000033 A`nFII ux (ur ur) (ur ur) A`nFII uy (us us) (us us) A`nZ ue ux BJ uy A`nZ ue uy JB ux A`nZ ue ux BO uy BJ uy BO uy A`nTAA"
  totales = "Z t 0.5 A`nZ k 1 A`nG k H<= 12`nZ t t BJ DEC 1 JO (k BO k BJ 1) BJ k A`nS k OJ 5 H== 0 T Z t t BJ RZ 2 A TAA`nS k OJ 6 H== 0 T Z t t BJ DEC 1 JO 18446744073709551617 A TAA`nZ k k BJ 1 A`nTAA`nV t A"
  enlazada = 'Z y z BO y A'
}
$bad = 0
foreach ($name in $cases.Keys | Where-Object { -not $only -or $only -contains $_ }) {
  $peaks = foreach ($turns in 40000, 200000) {
    $src = "$dir\p.adn"; $exe = "$dir\$name$turns.exe"
    [IO.File]::WriteAllText($src, $start.Replace('VUELTAS', "$turns") + $cases[$name] + "`nZ n n BJ 1 A`nTAA`nTGA`n")
    & $adn $src $exe | Out-Null; if ($LASTEXITCODE) { "MAL ${name}: no compila"; exit 1 }
    $i = New-Object Diagnostics.ProcessStartInfo $exe
    $i.UseShellExecute = $false; $i.RedirectStandardOutput = $true
    $p = [Diagnostics.Process]::Start($i); $sink = $p.StandardOutput.BaseStream.CopyToAsync([IO.Stream]::Null); $peak = 0
    while (-not $p.HasExited) { $p.Refresh(); try { $peak = [Math]::Max($peak, $p.PeakPagedMemorySize64) } catch {} }
    if ($p.ExitCode) { "MAL ${name}: terminó con $($p.ExitCode)"; $bad++ }
    [Math]::Round($peak / 1KB)
  }
  # criterio: 256 KB de aire para lo que reparte el sistema; perder 32 bytes por vuelta ya da 5000 KB
  $ok = $peaks[0] -gt 0 -and $peaks[1] - $peaks[0] -lt 256; if (-not $ok) { $bad++ }
  "$(if ($ok) { 'bien' } else { 'MAL ' }) ${name}: $($peaks[0]) KB y $($peaks[1]) KB"
}
Remove-Item -Recurse $dir
exit $bad
