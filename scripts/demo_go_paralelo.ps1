<#
.SYNOPSIS
    Demostracion de Go paralelo (Sprint 10, I4): correccion, trabajadores y
    escalabilidad sin depender de tiempos exactos.

.DESCRIPTION
    Ejecuta el binario Release de go_paralelo con la misma matriz para cada W
    (un calentamiento y Repetitions medidas) y comprueba:

      1. Correccion y sincronizacion: cada corrida termina con codigo 0 y
         validation_status=OK, y el archivo de salida es identico byte a byte
         para todos los W y repeticiones. Si un worker escribiera filas ajenas o
         el WaitGroup no esperara a todos, el producto cambiaria.
      2. Trabajadores: el CSV informa workers=W y gomaxprocs=W.
      3. Escalabilidad: speedup S(W) = mediana total_s(W=1) / mediana total_s(W)
         y eficiencia S(W)/W. Son cocientes adimensionales medidos en la misma
         maquina y la misma sesion, de modo que no dependen de su velocidad
         absoluta. El veredicto exige S creciente con W y eficiencia de al menos
         MinEfficiency.

    No produce observaciones de campana: los archivos quedan en una carpeta
    temporal. Los datos oficiales estan en resultados/raw/.

.PARAMETER N
    Dimension de las matrices. En el ensayo de I4 (Ryzen 7 3700X), N=512 tardo
    unos 27 s con W=1,2,4 y N=1024 unos 135 s: cada corrida valida su producto
    contra una referencia secuencial i,j,k, mas lenta que el kernel.

.PARAMETER Workers
    Lista de workers separada por comas. Debe incluir 1. Se acepta texto para que
    funcione con powershell.exe -File, que no convierte listas de enteros.

.PARAMETER Repetitions
    Medidas por W despues del calentamiento (1 a 5, como --repetition).

.PARAMETER MinEfficiency
    Eficiencia minima para el veredicto de escalabilidad. Por defecto 0.5 (al menos
    la mitad del ideal). En la campana oficial fue 0,887-0,990 con W<=4; en el
    control de I4 en otra PC, 0,659-0,909 con W<=4 y 0,577-0,655 con W=8.

.PARAMETER Strict
    Devuelve codigo 2 si el veredicto de escalabilidad no se cumple. Sin -Strict,
    solo los fallos de correccion o de trabajadores devuelven error (1).
#>
param(
    [ValidateRange(1, 4096)][int]$N = 512,
    [string[]]$Workers = @('1', '2', '4'),
    [ValidateRange(1, 5)][int]$Repetitions = 3,
    [uint32]$Seed = 42,
    [double]$MinEfficiency = 0.5,
    [string]$Executable = '',
    [switch]$Strict
)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$culture = [Globalization.CultureInfo]::InvariantCulture
if (-not $Executable) { $Executable = Join-Path $root 'go_paralelo\build\Release\go_paralelo.exe' }

function Fail {
    param([string]$Message)
    [Console]::Error.WriteLine("FALLO: $Message")
    exit 1
}

$series = @($Workers | ForEach-Object { $_ -split ',' } | Where-Object { $_.Trim() } | ForEach-Object { [int]$_.Trim() } | Sort-Object -Unique)
if ($series.Count -lt 2 -or $series[0] -ne 1) { Fail 'Workers debe incluir 1 y al menos otro valor, por ejemplo 1,2,4.' }
if (-not (Test-Path -LiteralPath $Executable)) {
    Fail "No existe $Executable. Compile con scripts\build_windows.ps1 -Version go_paralelo -Configuration Release."
}
$physical = [int](@(Get-CimInstance Win32_Processor) | Measure-Object -Property NumberOfCores -Sum).Sum
$busy = @(Get-Process -Name 'c_secuencial', 'c_paralelo', 'go_secuencial', 'go_paralelo', 'mpiexec' -ErrorAction SilentlyContinue)
if ($busy.Count) { Fail "Hay mediciones en curso: $(($busy | ForEach-Object { "$($_.ProcessName)[$($_.Id)]" }) -join ', ')." }

$work = Join-Path ([IO.Path]::GetTempPath()) ('demo-go-paralelo-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work -Force | Out-Null
Write-Output "Go paralelo · demostracion (N=$N, semilla $Seed, W=$($series -join ','), 1 calentamiento + $Repetitions medidas)"
Write-Output ("Ejecutable: {0} (SHA-256 {1}...)" -f $Executable, (Get-FileHash -LiteralPath $Executable -Algorithm SHA256).Hash.Substring(0, 16))
Write-Output "Nucleos fisicos de esta PC: $physical"

$hashes = @{}
$medians = @{}  # claves de texto: con [ordered] un indice entero seria posicional
try {
    foreach ($w in $series) {
        $totals = @()
        for ($rep = 0; $rep -le $Repetitions; $rep++) {
            $output = Join-Path $work "W${w}_r$rep.txt"
            $arguments = @('--n', "$N", '--seed', "$Seed", '--workers', "$w", '--repetition', "$rep", '--output', $output)
            # En PowerShell 5.1, stderr de un ejecutable con Stop seria una excepcion.
            $ErrorActionPreference = 'Continue'
            $csv = @(& $Executable @arguments 2>&1 | ForEach-Object { "$_" })
            $code = $LASTEXITCODE
            $ErrorActionPreference = 'Stop'
            if ($code -ne 0) { Fail "W=$w rep=${rep}: codigo de salida $code. $($csv -join ' ')" }
            $row = @($csv | ConvertFrom-Csv)
            if ($row.Count -ne 1) { Fail "W=$w rep=${rep}: se esperaba una fila CSV." }
            $row = $row[0]
            if ($row.validation_status -ne 'OK') { Fail "W=$w rep=${rep}: validation_status=$($row.validation_status)." }
            if ($row.workers -ne "$w" -or $row.gomaxprocs -ne "$w") {
                Fail "W=$w rep=${rep}: workers=$($row.workers), gomaxprocs=$($row.gomaxprocs); el paralelismo pedido no es el efectivo."
            }
            if (-not (Test-Path -LiteralPath $output)) { Fail "W=$w rep=${rep}: no se escribio el archivo de salida." }
            $hashes[(Get-FileHash -LiteralPath $output -Algorithm SHA256).Hash] = $true
            if ($rep -gt 0) { $totals += [double]::Parse($row.total_s, $culture) }
        }
        $sorted = @($totals | Sort-Object)
        $middle = [int][math]::Floor($sorted.Count / 2)
        $medians["$w"] = if ($sorted.Count % 2) { $sorted[$middle] } else { ($sorted[$middle - 1] + $sorted[$middle]) / 2 }
        Write-Output ("  W={0}: {1} corridas OK, workers=gomaxprocs={0}" -f $w, ($Repetitions + 1))
    }
} finally {
    Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue
}

if ($hashes.Count -ne 1) { Fail "Los productos difieren entre corridas ($($hashes.Count) resultados distintos)." }
Write-Output "Correccion: el producto es identico byte a byte en las $($series.Count * ($Repetitions + 1)) corridas (un resultado para todos los W)."

Write-Output ''
Write-Output 'Escalabilidad (cocientes de medianas de total_s en esta sesion):'
Write-Output '   W   mediana total_s   speedup vs W=1   eficiencia'
$base = $medians['1']
$previous = 0.0
$monotonic = $true
$efficient = $true
foreach ($w in $series) {
    $speedup = $base / $medians["$w"]
    $efficiency = $speedup / $w
    if ($w -gt 1 -and $speedup -le $previous) { $monotonic = $false }
    if ($w -gt 1 -and $efficiency -lt $MinEfficiency) { $efficient = $false }
    $previous = $speedup
    $note = if ($w -gt $physical) { '  (W supera los nucleos fisicos)' } else { '' }
    Write-Output ('  {0,2}   {1,13} s   {2,14}   {3,10}{4}' -f $w, $medians["$w"].ToString('0.000000', $culture), $speedup.ToString('0.00', $culture), $efficiency.ToString('0.00', $culture), $note)
}
Write-Output ''
Write-Output 'Referencia oficial (PCG1UL14N0, s08_oficial_integrada_03): speedup vs W=1 de 1,94-1,98 con W=2 y 3,55-3,85 con W=4.'
if ($monotonic -and $efficient) {
    Write-Output ("Veredicto: ESCALA. El speedup crece con W y la eficiencia es de al menos {0:P0}." -f $MinEfficiency)
    exit 0
}
$reason = @()
if (-not $monotonic) { $reason += 'el speedup no crece con W' }
if (-not $efficient) { $reason += ('alguna eficiencia es menor que {0:P0}' -f $MinEfficiency) }
Write-Output "Veredicto: NO ESCALA en esta sesion ($($reason -join '; ')). Revisar carga de la PC, alimentacion y W frente a nucleos."
if ($Strict) { exit 2 }
exit 0
