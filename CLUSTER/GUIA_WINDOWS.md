# Ejecutar la matriz grande en una o varias PC con Windows

Esta guía usa Windows 11 x64, PowerShell y el programa `c_paralelo` del proyecto. La prueba principal multiplica matrices de **2048 × 2048** con semilla **42**, el mayor tamaño de la campaña oficial. Haz primero la prueba en una PC. Si tienes más equipos Windows, añade la configuración de red y compara ambas modalidades desde la misma PC coordinadora. [Protocolo de medición](../docs/protocolo_medicion.md).

## 1. Instalar y compilar en cada PC Windows

1. Instala **Git for Windows x64**. El script de compilación usa un clon Git para registrar la revisión del ejecutable. [Descarga de Git](https://git-scm.com/install/windows).
2. Instala **Build Tools para Visual Studio**. En Visual Studio Installer selecciona **Desarrollo para el escritorio con C++**, las herramientas **MSVC x64/x86** y un **SDK de Windows**. El script activa OpenMP con `/openmp`. [Descarga de Build Tools](https://visualstudio.microsoft.com/downloads/), [documentación de MSVC](https://learn.microsoft.com/es-es/cpp/build/building-on-the-command-line).
3. Descarga e instala **MS-MPI 10.1.3**. Ejecuta `msmpisetup.exe` (Runtime) y `msmpisdk.msi` (SDK). Usa la misma versión en todas las PC. [Descarga de Microsoft MPI](https://www.microsoft.com/en-us/download/details.aspx?id=105289).
4. Cierra las terminales abiertas y vuelve a abrir **Windows PowerShell**. Para este procedimiento basta la compilación de `c_paralelo`. La [guía general de instalación](../docs/instalacion-windows.md) cubre las versiones en Go.

En todas las PC usa la misma ruta local y la misma revisión del proyecto. Si ya tienes un clon en `C:\MatricesParalelas`, empieza en `Set-Location`. Comparte el valor de `git rev-parse HEAD` con el resto del equipo. Si los valores difieren, trae la revisión acordada con `git fetch` y cámbiate a ella con `git switch --detach SHA_ACORDADO`, sustituyendo `SHA_ACORDADO` por el hash real.

```powershell
git clone https://github.com/GiulianoMaPe/MatricesParalelas.git C:\MatricesParalelas
Set-Location C:\MatricesParalelas
git rev-parse HEAD
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\build_windows.ps1 -Version c_paralelo -Configuration Release
if ($LASTEXITCODE -ne 0) { throw 'Fallo la compilacion de c_paralelo.' }
```

Si el script indica que falta MSVC, abre **x64 Native Tools Command Prompt** desde Inicio, ejecuta `powershell.exe -NoProfile` y repite desde `Set-Location`. El ejecutable quedará en `c_paralelo\build\Release\c_paralelo.exe`. La opción `-ExecutionPolicy Bypass` se aplica a la instancia de PowerShell que ejecuta el script.

## 2. Probar cada PC y contar los hilos lógicos

Desde la raíz del proyecto en cada PC, ejecuta la prueba de instalación con **2 procesos MPI × 2 hilos OpenMP**. Debe mostrar dos rangos, cada uno con `hilos 2`.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\run_hybrid_windows.ps1 -Configuration Release -Processes 2 -Threads 2 -SmokeTest
if ($LASTEXITCODE -ne 0) { throw 'Fallo la prueba local de MPI y OpenMP.' }

hostname.exe
Get-CimInstance Win32_Processor | Format-Table Name, NumberOfCores, NumberOfLogicalProcessors
Get-CimInstance Win32_OperatingSystem | Select-Object @{Name='RAM_libre_GiB'; Expression={[math]::Round($_.FreePhysicalMemory / 1MB, 2)}}
```

Anota el nombre y los procesadores lógicos de cada PC. Si aparecen varios procesadores en la tabla, suma sus valores de `NumberOfLogicalProcessors`. Ese total incluye los hilos de hardware que ve Windows.

## 3. Preparar la corrida con todos los hilos en una PC

En la **PC coordinadora**, que también participa en el cálculo, abre PowerShell en la raíz del proyecto y conserva esa sesión para los pasos siguientes. El reparto de partida es **un rango MPI por procesador lógico y un hilo OpenMP por rango**. Si todos los núcleos físicos de los equipos que vas a usar tienen dos hilos de hardware, puedes repetir la distribución del piloto Linux con **un rango por núcleo físico y dos hilos OpenMP por rango**. En el bloque, cambia `$threads` a `2` y `$affinity` a `'spr:P'` para ese caso. Por ejemplo, con 12 hilos lógicos se lanzan 12 × 1 o 6 × 2. Usa el mismo número de hilos por rango en ambas modalidades. [Opciones de afinidad de MS-MPI](https://github.com/microsoft/Microsoft-MPI/blob/master/src/mpi/mpiexec/mp_parse_command_line.cpp).

```powershell
Set-Location C:\MatricesParalelas
$repo = (Get-Location).Path
$exe = Join-Path $repo 'c_paralelo\build\Release\c_paralelo.exe'
$mpiBin = if ($env:MSMPI_BIN) { $env:MSMPI_BIN } else { Join-Path $env:ProgramFiles 'Microsoft MPI\Bin' }
$mpi = Join-Path $mpiBin 'mpiexec.exe'
if (-not (Test-Path -LiteralPath $mpi)) { throw 'Revisa la instalacion de MS-MPI Runtime.' }

$threads = 1
$affinity = 'spr:L'
$logicalLocal = (Get-CimInstance Win32_Processor | Measure-Object NumberOfLogicalProcessors -Sum).Sum
if ($logicalLocal -lt 1 -or ($logicalLocal % $threads) -ne 0) {
    throw 'Revisa los procesadores logicos y los hilos por rango de la coordinadora.'
}
$localRanks = [int]($logicalLocal / $threads)
$mpiOptions = @('-genv', 'OMP_NUM_THREADS', "$threads", '-genv', 'OMP_DYNAMIC', 'FALSE',
                '-affinity_layout', $affinity, '-wdir', $repo)
$placements = [ordered]@{ local = @('-n', "$localRanks") }
$rankCounts = @{ local = $localRanks }

& $mpi -timeout 60 @mpiOptions -n $localRanks $exe --n 256 --seed 42
if ($LASTEXITCODE -ne 0) { throw 'Fallo la prueba local con todos los hilos.' }
```

La prueba debe imprimir una fila CSV con `processes` igual a `$localRanks`, `observed_threads` igual a `$threads` y `validation_status` igual a `OK`. Si hay una sola PC, pasa al [paso 5](#5-ejecutar-la-matriz-grande-y-guardar-los-resultados).

## 4. Añadir dos o más PC Windows a la corrida

### Red, permisos y servicio

1. Conecta las PC a la misma red de confianza, preferiblemente por Ethernet. En cada PC usa `ipconfig` para anotar su IPv4 y `hostname.exe` para anotar su nombre. Para las reglas de ejemplo, comprueba con `Get-NetConnectionProfile` que el adaptador de esa red figura como `Private`. En una red de dominio administrada, usa el perfil `Domain` según la configuración de la red.
2. Ejecuta `mpiexec` desde una cuenta que pueda iniciar sesión en todos los nodos. En dominio usa una cuenta de dominio con acceso a los equipos. En un grupo de trabajo, prepara en cada PC una cuenta local estándar con el mismo nombre y contraseña e inicia la sesión de la coordinadora con esa cuenta. Si MS-MPI pide credenciales, escribe la contraseña real de la cuenta en el aviso interactivo. La cuenta necesita leer y ejecutar los archivos bajo `C:\MatricesParalelas`. [Autenticación de MS-MPI Launch Service](https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi-release-notes#ms-mpi-v7-november-2015).
3. En **PowerShell como administrador de cada PC**, incluido el coordinador, inicia el servicio distribuido y comprueba que está en `Running`. [Guía de ejecución de MS-MPI](https://github.com/microsoft/Microsoft-MPI/blob/master/docs/RunningMSMPI.md).

   ```powershell
   Start-Service -Name MSMPILaunchSvc
   Get-Service -Name MSMPILaunchSvc
   Get-NetTCPConnection -LocalPort 8677 -State Listen
   ```

4. Si el firewall bloquea MPI, permite las conexiones entrantes de los ejecutables de MPI y del programa desde las IPv4 de las otras PC. Ejecuta este bloque en PowerShell como administrador en cada nodo. Cambia `$peerIPs` por las direcciones de los demás nodos de la corrida. Las reglas cubren el puerto de arranque **TCP 8677** y las conexiones TCP que usan los procesos después del arranque. [Reglas de Windows Firewall](https://learn.microsoft.com/en-us/windows/security/operating-system-security/network-security/windows-firewall/configure-with-command-line), [ejecutables de MS-MPI](https://optics.ansys.com/hc/en-us/articles/7144748040467-Adding-inbound-rules-to-Windows-defender-firewall).

   ```powershell
   $peerIPs = @('192.168.1.21', '192.168.1.22')
   $mpiBin = if ($env:MSMPI_BIN) { $env:MSMPI_BIN } else { Join-Path $env:ProgramFiles 'Microsoft MPI\Bin' }
   $programs = @(
       (Join-Path $mpiBin 'msmpilaunchsvc.exe')
       (Join-Path $mpiBin 'smpd.exe')
       (Join-Path $mpiBin 'mpiexec.exe')
       'C:\MatricesParalelas\c_paralelo\build\Release\c_paralelo.exe'
   )
   foreach ($program in $programs) {
       $name = 'MatricesParalelas-MPI-' + (Split-Path -Leaf $program)
       New-NetFirewallRule -Name $name -DisplayName $name -Direction Inbound -Action Allow `
           -Protocol TCP -Profile Private -RemoteAddress $peerIPs -Program $program
   }
   ```

### Comprobar que MPI llega a las otras PC

Vuelve a la sesión de PowerShell del paso 3 en la coordinadora. Sustituye `PC02` por el nombre real del nodo remoto. `TcpTestSucceeded` debe ser `True` y `RemoteAddress` debe corresponder a su IPv4 de la LAN. Repite desde cada equipo hacia sus pares. Si la prueba pasa por IP pero falla por nombre, corrige la resolución de nombres de la LAN antes de ejecutar MPI.

```powershell
Test-NetConnection -ComputerName PC02 -Port 8677
$hostnameExe = Join-Path $env:SystemRoot 'System32\hostname.exe'
& $mpi -timeout 60 -hosts 2 $env:COMPUTERNAME 1 PC02 1 -wdir $repo -lines $hostnameExe
if ($LASTEXITCODE -ne 0) { throw 'Fallo el arranque distribuido de MS-MPI.' }
```

El comando `mpiexec` debe mostrar los dos nombres de equipo. El ejemplo usa la misma ruta de Windows para `hostname.exe` en los nodos. Con más nodos, cambia el `2` después de `-hosts` al número de equipos e incluye cada nombre seguido de `1` en esta prueba. `-hosts` recibe primero el número de equipos y luego pares de nombre y cantidad de procesos. [Sintaxis de `mpiexec`](https://learn.microsoft.com/en-us/powershell/high-performance-computing/mpiexec?view=hpc19-ps).

### Asignar todos los hilos de cada PC

En la misma sesión, rellena la lista `$nodes` con los nombres reales y las cantidades de **procesadores lógicos** del paso 2. La coordinadora ya se incluye automáticamente. El ejemplo añade `PC02` con 4 hilos. Añade una línea como `$nodes['PC03'] = 8` por cada PC adicional. Con equipos de 12 y 4 hilos, la corrida suma 16 hilos, distribuidos como 12 + 4 rangos con `$threads = 1` o 6 + 2 rangos con `$threads = 2` si ambos tienen dos hilos por núcleo.

```powershell
$nodes = [ordered]@{}
$nodes[$env:COMPUTERNAME] = $logicalLocal
$nodes['PC02'] = 4

$clusterPlacement = @('-hosts', "$($nodes.Count)")
$clusterRanks = 0
foreach ($node in $nodes.GetEnumerator()) {
    if ($node.Value -lt 1 -or ($node.Value % $threads) -ne 0) {
        throw "Revisa los procesadores logicos y los hilos por rango de $($node.Key)."
    }
    $ranks = [int]($node.Value / $threads)
    $clusterPlacement += @($node.Key, "$ranks")
    $clusterRanks += $ranks
}

& $mpi -timeout 60 @clusterPlacement -wdir $repo $hostnameExe | Group-Object | Select-Object Name, Count
if ($LASTEXITCODE -ne 0) { throw 'Fallo la comprobacion de los rangos por equipo.' }

$testN = [math]::Max(256, $clusterRanks * $threads)
& $mpi -timeout 120 @mpiOptions @clusterPlacement $exe --n $testN --seed 42
if ($LASTEXITCODE -ne 0) { throw 'Fallo la prueba distribuida de multiplicacion.' }

$placements['cluster'] = $clusterPlacement
$rankCounts['cluster'] = $clusterRanks
```

Verifica que `Count` coincida con los rangos calculados para cada equipo y que la prueba de multiplicación emita `validation_status=OK`, `processes` igual a `$clusterRanks` y `observed_threads` igual a `$threads`.

## 5. Ejecutar la matriz grande y guardar los resultados

El bloque ejecuta un calentamiento y tres corridas medidas por modalidad. Si configuraste el clúster, intercala las dos modalidades y alterna cuál va primero entre las corridas medidas. Guarda las mediciones validadas en `CLUSTER\build\windows-N2048-<fecha>\mediciones.csv`. Mantén los equipos despiertos, cierra aplicaciones pesadas y deja una sola corrida MPI activa a la vez.

```powershell
$n = 2048
$seed = 42
$timeout = 300
if (($rankCounts.Values | Measure-Object -Maximum).Maximum * $threads -gt $n) {
    throw 'La dimension debe dar al menos una fila por hilo de calculo.'
}
$runDir = Join-Path $repo "CLUSTER\build\windows-N$n-$(Get-Date -Format 'yyyyMMdd-HHmmss')"
New-Item -ItemType Directory -Path $runDir | Out-Null
$csv = Join-Path $runDir 'mediciones.csv'

foreach ($repetition in 0..3) {
    $modes = @($placements.Keys)
    if ($repetition -eq 2) { [array]::Reverse($modes) }
    foreach ($mode in $modes) {
        $placement = $placements[$mode]
        & $mpi -timeout $timeout @mpiOptions @placement $exe --n $n --seed $seed --repetition $repetition |
            Tee-Object -Variable mpiOutput | Out-Host
        if ($LASTEXITCODE -ne 0) { throw "Fallo la corrida $mode $repetition." }

        $rows = @($mpiOutput | Where-Object { $_ -match '^(timestamp,version,commit,|\d{4}-\d{2}-\d{2}T)' } | ConvertFrom-Csv)
        if ($rows.Count -ne 1 -or $rows[0].validation_status -ne 'OK' -or
            [int]$rows[0].processes -ne $rankCounts[$mode] -or
            [int]$rows[0].observed_threads -ne $threads) {
            throw "Medicion invalida en $mode $repetition."
        }
        $rows[0] | Select-Object @{Name='modo'; Expression={$mode}}, * |
            Export-Csv -LiteralPath $csv -NoTypeInformation -Encoding UTF8 -Append
    }
}

Import-Csv -LiteralPath $csv | Format-Table modo, n, processes, observed_threads, repetition, is_warmup, kernel_s, total_s, validation_status
```

Compara la **mediana** de las repeticiones 1, 2 y 3 de cada modalidad. `kernel_s` mide el cálculo OpenMP del rango más lento. `total_s` cubre la fase distribuida, incluida la comunicación y el cálculo. El arranque MPI y el cálculo de la referencia secuencial quedan fuera de ambas columnas, pero cuentan para el tiempo de espera del comando. El `hostname` del CSV corresponde al rango 0. Comparte el CSV junto con el número de rangos y de hilos lógicos de cada PC, la revisión Git y el tipo de conexión de red.

Si también necesitas guardar la matriz resultante, haz una corrida aparte. Usa `'cluster'` en la primera línea para guardar la salida de la corrida distribuida tras configurarla. El rango 0 escribe el archivo de texto en su ruta local.

```powershell
$placement = $placements['local']
$matrixPath = Join-Path $runDir "matriz-N$n.txt"
& $mpi -timeout $timeout @mpiOptions @placement $exe --n $n --seed $seed --output $matrixPath
if ($LASTEXITCODE -ne 0) { throw 'Fallo la escritura de la matriz.' }
```

### Tamaño opcional de 4096 × 4096

Usa `$n = 4096` en el bloque de medición cuando la RAM libre en cada nodo y el tiempo disponible lo permitan. Cada matriz `double` ocupa 32 MiB en 2048 y 128 MiB en 4096. Si ejecutas todos los rangos en una PC, estima `(rangos + 5) × tamaño de una matriz` para almacenamiento matricial. En el clúster, cada rango conserva su copia de B y sus filas locales de A y C, y el rango 0 reserva tres matrices completas adicionales. El protocolo toma como punto de partida que la estimación ocupe como máximo la mitad de la RAM libre en cada PC. Prueba primero una corrida de 4096 y ajusta `$timeout` si hace falta. El coste de cálculo crece aproximadamente ocho veces de 2048 a 4096. [Estimaciones del proyecto](../docs/protocolo_medicion.md#54-selección-según-cpu-memoria-y-tiempo-disponibles).

## Si una PC usa Linux

Para una corrida entre Windows y Linux, usa **Ubuntu en WSL 2** en la PC Windows y **Open MPI** en ambos nodos. Instala WSL desde PowerShell como administrador con `wsl --install -d Ubuntu`, reinicia, abre Ubuntu y verifica con `wsl -l -v` en PowerShell que figura la versión `2`. En Ubuntu instala las herramientas con `sudo apt update` y `sudo apt install build-essential git patch python3 openssh-client openmpi-bin libopenmpi-dev`. Comprueba `mpirun --version` en ambos equipos. El piloto usa Open MPI `5.0.11` en los dos. Si tu paquete trae otra versión, instala la misma versión en ambos nodos siguiendo la documentación de Open MPI. [Instalación de WSL](https://learn.microsoft.com/es-es/windows/wsl/install), [instalación de Open MPI](https://docs.open-mpi.org/en/v5.0.x/installing-open-mpi/quickstart.html).

En Windows 11 22H2 o posterior, el modo de red reflejada de WSL permite comunicar Ubuntu con la LAN. Configura `networkingMode=mirrored` bajo `[wsl2]` en `%USERPROFILE%\.wslconfig` y aplica el cambio con `wsl --shutdown`. Abre Ubuntu otra vez. Si el firewall de Hyper-V bloquea MPI, ejecuta lo siguiente en PowerShell como administrador, sustituyendo `192.168.1.22` por la IPv4 del nodo Linux. [Red en WSL](https://learn.microsoft.com/en-us/windows/wsl/networking#mirrored-mode-networking), [firewall de Hyper-V](https://learn.microsoft.com/en-us/windows/security/operating-system-security/network-security/windows-firewall/hyper-v-firewall).

```powershell
New-NetFirewallHyperVRule -Name MatricesParalelas-WSL-MPI -DisplayName 'Matrices Paralelas WSL MPI' `
    -VMCreatorId '{40E0AC32-46A5-438A-A0B2-2B479E8F2E90}' -Direction Inbound -Action Allow `
    -Protocol TCP -LocalPorts '30000-30031' -RemoteAddresses '192.168.1.22'
```

En el nodo Linux remoto, permite esos mismos puertos TCP desde la PC Windows y habilita SSH para el acceso desde WSL. Para calcular los rangos del piloto, usa `lscpu` en Ubuntu y en Linux. El lanzador del piloto asigna un rango por núcleo físico y admite dos hilos OpenMP por rango cuando todos los núcleos de ambos nodos tienen dos hilos de hardware. Repite con `--size 2048 --threads 2` y pasa el número de núcleos de cada nodo a `--local-processes` y `--remote-processes`. Los pasos de SSH, compilación y ejecución están en el [piloto de WSL y Linux](README.md#cómo-repetir-el-piloto).

## Problemas frecuentes

| Si ves esto | Revisa esto |
| --- | --- |
| `mpi.h` o `msmpi.lib` ausente | Instala el SDK de MS-MPI y reabre PowerShell. `MSMPI_INC` debe apuntar a `Include` y `MSMPI_LIB64` a `Lib\x64`. |
| `mpiexec.exe` o `msmpi.dll` ausente | Instala MS-MPI Runtime en esa PC. Si su ruta es personalizada, comprueba `MSMPI_BIN`. |
| `VCRUNTIME140.dll` o `VCOMP140.dll` ausente | Instala el [Redistribuible de Visual C++ x64](https://learn.microsoft.com/es-es/cpp/windows/latest-supported-vc-redist). |
| Error de RPC o `TcpTestSucceeded=False` | Comprueba el nombre y la IPv4, el estado de `MSMPILaunchSvc` y el acceso TCP 8677 desde los otros nodos. |
| Error de autenticación | Comprueba que la misma cuenta de ejecución y su contraseña sean válidas en todos los nodos. Para una PC administrada, consulta al responsable del equipo por las políticas de inicio remoto. |
| Arranca `hostname.exe` pero falla `c_paralelo.exe` | Comprueba la ruta local, la versión de MS-MPI y las reglas TCP del ejecutable en todos los nodos. Ejecuta primero la prueba de multiplicación pequeña. |
| Carga baja o hilos observados distintos | Revisa los rangos por equipo, `OMP_NUM_THREADS`, la afinidad elegida y que haya suficientes filas por rango. La carga del cálculo se observa durante `kernel_s`. |
