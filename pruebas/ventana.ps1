# La ventana de verdad: clics, teclas, colores, el reloj y el cierre. Se abre detrás de las demás y no toma el teclado.
#   powershell -ExecutionPolicy Bypass -File pruebas/ventana.ps1 [compilador] [1 o 2: sólo esa parte; 2 = los destellos]
$adn = if ($args[0]) { $args[0] } else { Join-Path $PSScriptRoot '..\compilador\adn.exe' }
$part = $args[1]
$dir = Join-Path ([IO.Path]::GetTempPath()) ([IO.Path]::GetRandomFileName()); [void](mkdir $dir)
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System; using System.Drawing; using System.Runtime.InteropServices; using System.Text;
public static class Win {
  public struct Rect { public int L, T, R, B; }
  delegate bool Each(IntPtr w, IntPtr p);
  [DllImport("user32.dll")] static extern bool EnumWindows(Each e, IntPtr p);
  [DllImport("user32.dll")] static extern int GetWindowThreadProcessId(IntPtr w, out int pid);
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetClassNameW(IntPtr w, StringBuilder s, int n);
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowTextW(IntPtr w, StringBuilder s, int n);
  [DllImport("user32.dll")] public static extern bool PostMessageW(IntPtr w, int m, IntPtr a, IntPtr b);
  [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr w, out Rect r);
  [DllImport("user32.dll")] static extern bool PrintWindow(IntPtr w, IntPtr dc, int flags);
  [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
  [DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr w, IntPtr after, int x, int y, int cx, int cy, int f);
  [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr w);
  public static IntPtr Of(int pid) { IntPtr found = IntPtr.Zero; EnumWindows((w, p) => { int q; GetWindowThreadProcessId(w, out q); var s = new StringBuilder(99);
    GetClassNameW(w, s, 99); if (q == pid && s.ToString() == "ADN" && IsWindowVisible(w)) found = w; return found == IntPtr.Zero; }, IntPtr.Zero); return found; }
  public static string Title(IntPtr w) { var s = new StringBuilder(999); GetWindowTextW(w, s, 999); return s.ToString(); }
  public static Bitmap Shot(IntPtr w) { Rect r; GetClientRect(w, out r); var b = new Bitmap(r.R, r.B); using (var g = Graphics.FromImage(b)) { var dc = g.GetHdc(); PrintWindow(w, dc, 3); g.ReleaseHdc(dc); } return b; }
  // How many flashes the worst place has in its worst second, by its brightness and by its pure red (WCAG 2.3.1), with its own count
  static double Lin(int v) { double x = v / 255.0; return x <= .04045 ? x / 12.92 : Math.Pow((x + .055) / 1.055, 2.4); }
  public static string Flashes(IntPtr w, int ms, int across, int down) {
    int n = across * down; var last = new double[2 * n]; var way = new int[2 * n]; var when = new System.Collections.Generic.List<long>[2 * n]; int shots = 0, seen = 0; double high = 0;
    var clock = System.Diagnostics.Stopwatch.StartNew();
    while (clock.ElapsedMilliseconds < ms) { using (var b = Shot(w)) { long t = clock.ElapsedMilliseconds;
      for (int i = 0; i < n; i++) { var c = b.GetPixel((2 * (i % across) + 1) * b.Width / (2 * across), (2 * (i / across) + 1) * b.Height / (2 * down));
        double r = Lin(c.R), g = Lin(c.G), u = Lin(c.B);
        for (int k = 0; k < 2; k++) { int j = i + k * n; double v = k == 0 ? .2126 * r + .7152 * g + .0722 * u : Math.Max(0, r - g - u), least = k == 0 ? .1 : 1 / 16.0;
          high = Math.Max(high, v); if (when[j] == null) { when[j] = new System.Collections.Generic.List<long>(); last[j] = v; }
          if (v - last[j] >= least && way[j] != 1) { way[j] = 1; when[j].Add(t); last[j] = v; } else if (last[j] - v >= least && way[j] != -1) { way[j] = -1; when[j].Add(t); last[j] = v; }
          else if (way[j] * (v - last[j]) > 0) last[j] = v; } } } shots++; System.Threading.Thread.Sleep(5); }
    foreach (var l in when) for (int a = 0, z = 0; z < l.Count; z++) { while (l[z] - l[a] >= 1000) a++; seen = Math.Max(seen, z - a + 1); }
    return seen / 2 + " " + (shots > ms / 40) + " " + (high > .1); }
  public static void Send(IntPtr w, int m, int a, int x, int y) { PostMessageW(w, m, (IntPtr)a, (IntPtr)((y << 16) | (x & 0xffff))); }
}
'@
$env:ADN_VENTANA_FONDO = '1'; $env:ADN_SIN_VENTANA = $null; $script:bad = 0
function Check($what, $is, $want) { if ("$is" -ceq "$want") { "bien $what" } else { $script:bad++; "MAL  $what`n  quiero $want`n  dio    $is" } }
function Launch($name, $source) {
  [IO.File]::WriteAllText("$dir\$name.adn", $source); & $adn "$dir\$name.adn" "$dir\$name.exe" | Out-Null; if ($LASTEXITCODE) { "MAL ${name}: no compila"; exit 1 }
  $i = New-Object Diagnostics.ProcessStartInfo "$dir\$name.exe"; $i.UseShellExecute = $false; $i.RedirectStandardOutput = $true; $i.CreateNoWindow = $true
  $script:p = [Diagnostics.Process]::Start($i); $script:w = [IntPtr]::Zero
  foreach ($t in 1..200) { $script:w = [Win]::Of($p.Id); if ($w -ne [IntPtr]::Zero -or $p.HasExited) { break }; Start-Sleep -Milliseconds 10 }
}
function Finish($limit = 3000) { if ($p.WaitForExit($limit)) { $p.ExitCode } else { $p.Kill(); 'colgado' } }
function Close-It { [void][Win]::PostMessageW($w, 0x10, 0, 0) }
$front = [Win]::GetForegroundWindow()

if ($part -ne 2) {
# Tells everything it hears, but the size and whether it is in use, and paints where the button goes down
$echo = "M principal`nFII p (30, 40) Z 255 A`nFZ p (1, 1) 16711680 A`nFZ p (30, 40) 65280 BJ 16777216 A`nFI s INT A`nZ sigue si A`nG sigue`nFV p A`nFL s A`n" +
        "S LF s 1 P 6 C LF s 1 P 8 T V LF s 1, LF s 2, LF s 3, LF s 4 A TAA`nS LF s 1 H== 2 C LF s 2 H> 0 T FZ p (LF s 2, LF s 3) 16777215 A TAA`nS LF s 1 H== 5 T Z sigue no A TAA`nTAA`nV `"chau`" A`nTGA`n"
Launch 'eco con espacio' $echo
Check 'el título es el nombre del programa' ([Win]::Title($w)) 'eco con espacio'
Check 'no toma el teclado' ([Win]::GetForegroundWindow()) $front
$r = New-Object Win+Rect; [void][Win]::GetClientRect($w, [ref]$r); $k = [int]($r.R / 40)
Check 'casillas enteras y cuadradas' "$($r.R % 40) $($r.B % 30) $($r.B / 30)" "0 0 $k"
Start-Sleep -Milliseconds 1200           # the trail arrives
$b = [Win]::Shot($w); $at = { param($row, $col) '{0:x6}' -f ($b.GetPixel(($col - 1) * $k + $k / 2, ($row - 1) * $k + $k / 2).ToArgb() -band 0xffffff) }
Check 'los colores, y la capa que no se ve' "$(& $at 1 1) $(& $at 2 2) $(& $at 30 40)" 'ff0000 0000ff 00ff00'
[Win]::Send($w, 0x201, 1, 4 * $k + 1, 2 * $k + 1); [Win]::Send($w, 0x202, 0, 5 * $k - 1, 3 * $k - 1)
[Win]::Send($w, 0x204, 2, 0, 0); [Win]::Send($w, 0x205, 0, -3, 5)
[Win]::Send($w, 0x100, 37, 0, 0); [Win]::Send($w, 0x102, 0xe1, 0, 0); [Win]::Send($w, 0x102, 0xd83e, 0, 0); [Win]::Send($w, 0x102, 0xdd8e, 0, 0)
Start-Sleep -Milliseconds 1200; $b.Dispose(); $b = [Win]::Shot($w)
Check 'el clic pinta su casilla' "$(& $at 3 5) $(& $at 1 1) $(& $at 3 6)" 'ffffff ffffff 0000ff'
[void][Win]::SetWindowPos($w, [IntPtr]::Zero, 0, 0, 500, 200, 0x16); Start-Sleep -Milliseconds 200; [void][Win]::GetClientRect($w, [ref]$r)
[Win]::Send($w, 0x201, 1, 2, 2); [Win]::Send($w, 0x201, 1, [int]($r.R / 2) + 6, [int]($r.B * 0.55)); Start-Sleep -Milliseconds 1200; $b.Dispose(); $b = [Win]::Shot($w)
Check 'angosta: el dibujo al medio y lo demás negro' ('{0:x6} {1:x6}' -f ($b.GetPixel(2, 2).ToArgb() -band 0xffffff), ($b.GetPixel($r.R / 2 - 40, $r.B / 2).ToArgb() -band 0xffffff)) '000000 0000ff'
$b.Dispose(); $before = $p.TotalProcessorTime.TotalMilliseconds; Start-Sleep -Milliseconds 1500; $p.Refresh()
Check 'esperando no gasta' ($p.TotalProcessorTime.TotalMilliseconds - $before) 0
Close-It; $code = Finish
Check 'lo que oyó' "$($p.StandardOutput.ReadToEnd() -replace '\r?\n', '|')$code" '2 3 5 1|3 3 5 1|2 1 1 2|3 0 0 2|4 0 0 37|7 0 0 225|7 0 0 129422|2 0 0 1|2 17 22 1|5 0 0 0|chau|0'

# The clock: 60 beats of 20 ms, drawing something in each one, with moves in between
Launch 'reloj' "M principal`nFII p (300, 400) Z 0 A`nFI s INT A`nZ n 0 A`nZ m 0 A`nG n H< 60`nFZ p (n BJ 1, 1) n A`nFV p A`nFL s 20 A`nU LF s 1`nX 0`nZ n n BJ 1 A`nX 1`nZ m m BJ 1 A`nTAA`nTAA`nV n, m H> 20 A`nTGA`n"
$clock = [Diagnostics.Stopwatch]::StartNew(); while (-not $p.HasExited -and $clock.ElapsedMilliseconds -lt 5000) { [Win]::Send($w, 0x200, 0, $clock.ElapsedMilliseconds % 90, 9); Start-Sleep -Milliseconds 5 }
$ms = ($p.ExitTime - $p.StartTime).TotalMilliseconds; $code = Finish
Check 'el reloj y los sucesos, los dos' "$($p.StandardOutput.ReadToEnd().Trim()) $code" '60 si 0'
Check "60 tiempos de 20 ms duran 1200 (duró $([int]$ms) con el arranque)" ($ms -gt 1150 -and $ms -lt 1500) 'True'

}
if ($part -ne 1) {
# Nothing flashes more than three times in a second, however the program tries: the whole picture turning on and off
$try = "M principal`nFII p (12, 16) Z 0 A`nFII q (24, 16) Z 0 A`nFI s INT A`nZ n 0 A`nZ sigue si A`nG sigue`n{0}`nFL s {1} A`nZ n n BJ 1 A`nS LF s 1 H== 5 T Z sigue no A TAA`nTAA`nTGA`n"
$all = "Z i 1 A`nZ j 1 A`nG i H<= 12, j H<= 16`nFZ p (i, j) {0} A`nTAA`n"
foreach ($c in @('blanco a 15 ms', (($all -f '(n OJ 2) BO 16777215') + 'FV p A'), 15), @('blanco a 70 ms', (($all -f '(n OJ 2) BO 16777215') + 'FV p A'), 70), @('blanco a 160 ms', (($all -f '(n OJ 2) BO 16777215') + 'FV p A'), 160), @('rojo a 90 ms', (($all -f '(n OJ 2) BO 16711680') + 'FV p A'), 90),
               @('verde y rojo a 90 ms', (($all -f '(65280 BJ (n OJ 2) BO 16646400)') + 'FV p A'), 90), @('dos tamaños', (($all -f '16777215') + 'S n OJ 2 H== 0 T FV p A Y FV q A TAA'), 160)) {
  Launch 'destello' ($try -f $c[1], $c[2]); $f = [Win]::Flashes($w, 4000, 8, 6)
  if ($f -match "^\d+ False") { "     pocas fotos, con la máquina ocupada: se mide otra vez"; $f = [Win]::Flashes($w, 4000, 8, 6) }
  Check "a lo sumo 3 destellos por segundo: $($c[0]) ($f)" ($f -match '^[0-3] True True$') 'True'; Close-It; [void](Finish)
}

}
if ($part -ne 2) {
# Whoever does not listen keeps its window until it is closed, and one that never ends does end with it
Launch 'quieta' "M principal`nFII p (3, 4) Z 255 A`nFV p A`nV 1 A`nTGA`n"
Start-Sleep -Milliseconds 300; Check 'el dibujo queda' $p.HasExited 'False'; Close-It; Check 'y termina al cerrarlo' (Finish) 0
Launch 'sinfin' "M principal`nFII p (3, 4) Z 255 A`nZ n 1 A`nG n H> 0`nZ n n BJ 1 A`nFZ p (1, 1) n A`nFV p A`nTAA`nTGA`n"
Close-It; Check 'mostrar sin nadie que mire termina' (Finish) 0
Launch 'sordo' "M principal`nFII p (3, 4) Z 255 A`nFI s INT A`nZ n 1 A`nG n H> 0`nZ n n BJ 1 A`nFV p A`nFL s A`nTAA`nTGA`n"
Close-It; Check 'y no hacer caso al cierre, también' (Finish) 0
$peaks = foreach ($turns in 200000, 1000000) {
  Launch "memoria$turns" "M principal`nFII p (3, 4) Z 255 A`nFI s INT A`nZ n 0 A`nG n H< $turns`nFZ p (1, 1) n A`nFV p A`nFL s 0 A`nZ n n BJ 1 A`nTAA`nTGA`n"
  $peak = 0; while (-not $p.HasExited) { $p.Refresh(); try { $peak = [Math]::Max($peak, $p.PeakPagedMemorySize64 / 1KB) } catch {} }; $peak
}
# criterio: el sistema reparte la memoria de una ventana con más desorden que la de la consola
Check "la memoria no crece ($([int]$peaks[0]) y $([int]$peaks[1]) KB)" ($peaks[0] -gt 0 -and $peaks[1] - $peaks[0] -lt 512) 'True'
}
Remove-Item -Recurse $dir
exit $script:bad
