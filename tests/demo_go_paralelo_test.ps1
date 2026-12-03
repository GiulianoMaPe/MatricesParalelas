param([switch]$WithExecutable)

# Pruebas de scripts/demo_go_paralelo.ps1 (S10, I4). Los casos controlados usan
# un ejecutable falso (.cmd) que lee los mismos argumentos que go_paralelo.
# -WithExecutable anade una demostracion corta con el binario Release (N=64).
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$demo = Join-Path $root 'scripts\demo_go_paralelo.ps1'
$testRoot = Join-Path ([IO.Path]::GetTempPath()) ('demo-go-test-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $testRoot -Force | Out-Null
$results = [Collections.Generic.List[object]]::new()
$header = 'timestamp,version,commit,hostname,cpu_model,ram_gb,os_version,configuration,n,seed,processes,threads,observed_threads,workers,gomaxprocs,repetition,is_warmup,kernel_s,total_s,validation_status'

# New-FakeExecutable: el .cmd escribe el archivo --output y una fila CSV.
#   OutputText: contenido del producto (%W% lo hace distinto por W).
#   Gomaxprocs: valor informado (%W% = el pedido).
#   TotalS:     total_s informado (%T% = 1/W segundos, para simular escalado).
function New-FakeExecutable {
    param([string]$Name, [string]$OutputText = 'producto', [string]$Gomaxprocs = '%W%', [string]$TotalS = '%T%', [int]$ExitCode = 0)
    $row = "2026-11-30T00:00:00Z,go_paralelo,0123456789abcdef0123456789abcdef01234567,PC,CPU,15.9,Windows,go_paralelo_W%W%,%N%,42,1,1,1,%W%,$Gomaxprocs,%R%,false,0.100000000,$TotalS,OK"
    $lines = @(
        '@echo off', ':loop', 'if "%~1"=="" goto done',
        'if "%~1"=="--output" set "OUT=%~2"', 'if "%~1"=="--workers" set "W=%~2"',
        'if "%~1"=="--n" set "N=%~2"', 'if "%~1"=="--repetition" set "R=%~2"',
        'shift', 'goto loop', ':done',
        'if "%W%"=="1" set "T=1.000000000"', 'if "%W%"=="2" set "T=0.500000000"', 'if "%W%"=="4" set "T=0.250000000"',
        "echo $OutputText> `"%OUT%`"", "echo $header", "echo $row", "exit /b $ExitCode"
    )
    $path = Join-Path $testRoot "$Name.cmd"
    [IO.File]::WriteAllLines($path, $lines, [Text.Encoding]::ASCII)
    return $path
}

function Test-Case {
    param([string]$Name, [string[]]$Arguments, [int]$ExpectedExit, [string]$ExpectedText)
    # En PowerShell 5.1, stderr de un proceso hijo con Stop seria una excepcion.
    $ErrorActionPreference = 'Continue'
    $text = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $demo @Arguments 2>&1 | Out-String
    $code = $LASTEXITCODE
    $ErrorActionPreference = 'Stop'
    if ($code -ne $ExpectedExit -or $text -notmatch $ExpectedText) {
        throw "FAIL: $Name : codigo $code (se esperaba $ExpectedExit) o falta '$ExpectedText'.`n$text"
    }
    $results.Add([pscustomobject]@{ case = $Name; status = 'OK' })
}

try {
    $scaling = New-FakeExecutable 'escala'
    Test-Case 'escala-y-producto-identico' @('-N', '8', '-Workers', '1,2,4', '-Repetitions', '2', '-Executable', $scaling) 0 'Veredicto: ESCALA'
    Test-Case 'lista-de-workers-como-texto' @('-N', '8', '-Workers', '4,1', '-Repetitions', '1', '-Executable', $scaling) 0 'W=4: 2 corridas OK'
    Test-Case 'producto-distinto-por-W' @('-N', '8', '-Workers', '1,2', '-Repetitions', '1', '-Executable', (New-FakeExecutable 'distinto' -OutputText 'producto-%W%')) 1 'Los productos difieren'
    Test-Case 'gomaxprocs-no-efectivo' @('-N', '8', '-Workers', '1,2', '-Repetitions', '1', '-Executable', (New-FakeExecutable 'gomaxprocs' -Gomaxprocs '1')) 1 'paralelismo pedido no es el efectivo'
    Test-Case 'codigo-de-error' @('-N', '8', '-Workers', '1,2', '-Repetitions', '1', '-Executable', (New-FakeExecutable 'error' -ExitCode 1)) 1 'codigo de salida 1'
    $flat = New-FakeExecutable 'plano' -TotalS '1.000000000'
    Test-Case 'no-escala-informa' @('-N', '8', '-Workers', '1,2', '-Repetitions', '1', '-Executable', $flat) 0 'Veredicto: NO ESCALA'
    Test-Case 'no-escala-strict' @('-N', '8', '-Workers', '1,2', '-Repetitions', '1', '-Executable', $flat, '-Strict') 2 'Veredicto: NO ESCALA'
    Test-Case 'sin-W1' @('-N', '8', '-Workers', '2,4', '-Executable', $scaling) 1 'Workers debe incluir 1'
    Test-Case 'ejecutable-ausente' @('-N', '8', '-Executable', (Join-Path $testRoot 'ausente.exe')) 1 'No existe'
    if ($WithExecutable) {
        Test-Case 'ejecutable-real' @('-N', '64', '-Workers', '1,2', '-Repetitions', '2') 0 'identico byte a byte'
    }
} finally {
    Remove-Item -LiteralPath $testRoot -Recurse -Force -ErrorAction SilentlyContinue
}

$results | Format-Table -AutoSize | Out-String | Write-Output
Write-Output "OK: demo_go_paralelo ($($results.Count) casos)."
exit 0
