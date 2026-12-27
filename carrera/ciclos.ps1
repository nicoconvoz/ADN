# Processor cycles that each program spends, in all its threads: the median of several runs, taking turns.
#   powershell -File carrera/ciclos.ps1 runs program.exe...
Add-Type -Namespace Adn -Name Cycles -MemberDefinition '[DllImport("kernel32.dll")] public static extern bool QueryProcessCycleTime(IntPtr process, out ulong cycles);'
$runs = [int]$args[0]; $exes = $args[1..($args.Count - 1)]; $spent = @{}
foreach ($e in $exes) { $spent[$e] = @() }
for ($r = 0; $r -lt $runs; $r++) { foreach ($e in $exes) {
  $i = New-Object Diagnostics.ProcessStartInfo $e; $i.UseShellExecute = $false; $i.RedirectStandardOutput = $true
  $p = [Diagnostics.Process]::Start($i); $h = $p.Handle; [void]$p.StandardOutput.ReadToEnd(); $p.WaitForExit()
  [uint64]$c = 0; if (-not [Adn.Cycles]::QueryProcessCycleTime($h, [ref]$c)) { throw "no cycles for $e" }
  $spent[$e] += $c
} }
foreach ($e in $exes) { ($spent[$e] | Sort-Object)[$runs -shr 1] }
