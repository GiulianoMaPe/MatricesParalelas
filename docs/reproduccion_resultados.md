# Guía final de reproducción de resultados

Sprint 10 · Integrante 6 (Gerardo) · Auditoría del 01/12/2026.

Esta guía permite que otra persona compruebe, con los datos finales, que las
cuatro versiones calculan bien, que los datos oficiales no cambiaron y que las
tablas y figuras salen de esos datos. También indica cómo repetir la
demostración y cómo medir un subconjunto de control sin mezclarlo con la
campaña oficial.

## 1. Qué se reproduce y qué no

| Se reproduce en cualquier PC con las herramientas | Solo en la PC oficial `PCG1UL14N0` |
| --- | --- |
| Integridad de los 1460 archivos de `resultados/raw/` (SHA-256) | Los tiempos oficiales de S8 |
| Verificación de la campaña `s08_oficial_integrada_03` (198 corridas, 33 grupos) | Una nueva campaña `-Fase oficial` |
| Resumen estadístico, auditoría de dispersión y las cuatro figuras, idénticos | |
| Compilación, pruebas, fixtures y errores controlados | |
| Demostración funcional y un subconjunto de medición **de control** | |

Los tiempos medidos en otra PC solo sirven como control. Se guardan con su
propia etiqueta y no sustituyen ni se promedian con los datos oficiales
([protocolo](protocolo_medicion.md), [comparación §5](comparacion.md)).

Datos finales de referencia:

| Elemento | Valor |
| --- | --- |
| Campaña oficial | [`resultados/raw/s08_oficial_integrada_03/`](../resultados/raw/s08_oficial_integrada_03/mediciones.csv) |
| Candidata medida | `97ccc981e9068d8ec0753cd8a4b7572a6bece34d` |
| Manifiesto | [`resultados/raw/manifiesto_s08.json`](../resultados/raw/manifiesto_s08.json) (1460 archivos) |
| SHA-256 de `mediciones.csv` | `AFBBBD38C4EE54C3FE8194501538CA542E19A7F5F2F62FC315B3517E960FBD58` |
| Resumen y dispersión | [`resultados/resumen/s08_oficial_integrada_03/`](../resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv) |
| Figuras | [`resultados/graficos/s08_oficial_integrada_03/`](../resultados/graficos/s08_oficial_integrada_03/README.md) |

Entre la candidata `97ccc98` y `main` (`3272c3c`, cierre S9) no cambió ninguna
línea del código de las cuatro versiones ni de los scripts de prueba y
medición. Solo se añadieron scripts de análisis, extractores, figuras y la
prueba `go_paralelo/sprint09_kernel_test.go`. Por eso, probar `main` equivale
a probar el código medido.

## 2. Requisitos

1. **Clon Git, no ZIP.** `build_windows.ps1` registra el commit en el
   manifiesto de compilación y se detiene sin `.git`
   («No se pudo registrar HEAD del build»). Una copia descargada como ZIP
   permite verificar los datos (sección 3), pero no compilar.
2. Herramientas de [instalación Windows](instalacion-windows.md): MSVC x64
   (Build Tools 2022, 14.44 en la PC oficial), Windows SDK, **MS-MPI SDK y
   MS-MPI Runtime** (`mpiexec.exe`), Go 1.27 y Git. Sin el runtime MS-MPI,
   `c_paralelo` no compila con los scripts del proyecto, porque el build lo
   exige de antemano.
3. Para regenerar figuras: Python 3.12 o posterior con `matplotlib==3.10.7`.
   Conviene instalarlo en un entorno virtual.
4. Rutas: clonar en una carpeta corta (por ejemplo `C:\MP`) o activar
   `git config --global core.longpaths true`. Los logs de `resultados/`
   tienen rutas profundas y el checkout falla en carpetas largas.

```powershell
git clone https://github.com/GiulianoMaPe/MatricesParalelas.git C:\MP
Set-Location C:\MP
git log -1 --format=%H        # anotar el commit probado
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\check_env_windows.ps1
```

`check_env_windows.ps1` debe terminar sin «Diagnostico incompleto». El aviso
`"vswhere.exe" no se reconoce…` viene de `VsDevCmd.bat` de Visual Studio, no
del proyecto, y no impide compilar.

## 3. Procedimiento A · Verificar los datos finales (sin compilar)

Todos los comandos se ejecutan desde la raíz, en Windows PowerShell 5.1 o 7.
Ninguno modifica `resultados/raw/`.

**A1. Integridad de los datos crudos.** No hay un script del proyecto para
esto; el bloque siguiente compara cada archivo con el manifiesto S8.

```powershell
$m = Get-Content .\resultados\raw\manifiesto_s08.json -Raw | ConvertFrom-Json
$bad = @($m.files | Where-Object {
    $f = Join-Path .\resultados\raw $_.path
    -not (Test-Path -LiteralPath $f) -or (Get-FileHash -LiteralPath $f).Hash -ne $_.sha256.ToUpper() })
"Archivos: $($m.files.Count); con diferencias o faltantes: $($bad.Count)"
```

Esperado: `Archivos: 1460; con diferencias o faltantes: 0`.

**A2. Verificación de la campaña.** `verify_campaign.ps1` reescribe
`verificacion.json` dentro de la carpeta que recibe. Para no alterar la
carpeta congelada, se verifica una copia.

```powershell
$copia = Join-Path $env:TEMP 's08_verificacion'
Remove-Item $copia -Recurse -Force -ErrorAction SilentlyContinue
Copy-Item .\resultados\raw\s08_oficial_integrada_03 $copia -Recurse
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\verify_campaign.ps1 -CampaignDirectory $copia
```

Esperado: `VERIFIED: 198 observaciones, 33 grupos` y, en
`$copia\verificacion.json`, el `data_sha256` de la tabla de la sección 1.

**A3. Resumen estadístico.**

```powershell
$id = 's08_oficial_integrada_03'
$out = Join-Path $env:TEMP 'resumen_regenerado.csv'
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\summarize_results.ps1 `
    -InputPath "resultados/raw/$id/mediciones.csv" -CampaignId $id -OutputPath $out
Compare-Object (Get-Content "resultados/resumen/$id/resumen_estadistico.csv") (Get-Content $out)
```

Esperado: `Compare-Object` sin salida (34 líneas iguales). Los bytes pueden
diferir solo en el salto final de línea. Sin `-CampaignId`, la primera columna
guarda la ruta del CSV en lugar del identificador; así ocurre en la copia
`resultados/raw/s08_oficial_integrada_03/resumen_estadistico.csv`, cuyas
columnas numéricas son iguales.

**A4. Auditoría de dispersión.**

```powershell
$d = Join-Path $env:TEMP 'dispersion'
New-Item -ItemType Directory -Force $d | Out-Null
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\audit_dispersion.ps1 `
    -InputPath "resultados/resumen/$id/resumen_estadistico.csv" -RawCsvPath "resultados/raw/$id/mediciones.csv" `
    -OutputPath "$d\dispersion.csv" -MarkdownPath "$d\auditoria.md"
Compare-Object (Get-Content "resultados/resumen/$id/dispersion.csv") (Get-Content "$d\dispersion.csv")
Compare-Object (Get-Content "resultados/resumen/$id/auditoria_dispersion.md") (Get-Content "$d\auditoria.md")
```

Indicar siempre `-OutputPath` y `-MarkdownPath`. Sus valores por defecto
sobrescriben `resultados/resumen/dispersion_report.csv` y
`docs/auditoria_dispersion_s08.md`. Esperado: ambas comparaciones sin salida.

**A5. Figuras.**

```powershell
python -m venv "$env:TEMP\venv_mp"
& "$env:TEMP\venv_mp\Scripts\python.exe" -m pip install matplotlib==3.10.7
$g = Join-Path $env:TEMP 'graficos'
& "$env:TEMP\venv_mp\Scripts\python.exe" scripts\graficar_resultados_s09.py --salida $g
foreach ($p in 'tiempo_total','tiempo_kernel','speedup','eficiencia') {
    $a = (Get-FileHash "resultados\graficos\$id\$p.png").Hash
    "{0,-14} {1}" -f $p, ($a -eq (Get-FileHash "$g\$p.png").Hash) }
```

Esperado: `True` en las cuatro figuras.

## 4. Procedimiento B · Pruebas funcionales

```powershell
foreach ($cfg in 'Debug','Release') {
    powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version all -Configuration $cfg
    "test_windows $cfg -> codigo $LASTEXITCODE" }
foreach ($t in 'audit_dispersion_test','extract_s08_c_paralelo_test','extract_s08_go_paralelo_test') {
    powershell -NoProfile -ExecutionPolicy Bypass -File ".\tests\$t.ps1" | Select-Object -Last 1 }
```

`test_windows.ps1` compila cada versión y ejecuta: la prueba del comparador,
las pruebas unitarias C y Go (`go fmt`, `go vet`, `go test`), los cinco
fixtures comparados celda a celda, los errores controlados (código 1, stdout
vacío y mensaje en stderr) y, con `-Version all`, la compatibilidad C/Go.
Si una versión falla, sigue con las demás y devuelve error global. Si falta
MS-MPI, se puede probar cada versión con `-Version c_secuencial`, etc.

| Comprobación por configuración | Esperado |
| --- | --- |
| Cada versión | Línea final `OK: S05 <versión> <config>; N errores controlados` |
| Fixtures | `max_abs=0; max_rel=0` en `producto2`, `escalar`, `identidad`, `cero` e `impar3` |
| Errores controlados | 11 en C y Go secuenciales, 14 en Go paralelo y los casos MPI de C paralelo |
| Pruebas de scripts S8/S9 | 17/17, 13/13 y 21 casos correctos |

## 5. Procedimiento C · Repetir la demostración

Duración: 12 minutos, con los turnos del [guion de exposición](guion_exposicion.md).
Preparar los ejecutables Release el día anterior, en la PC de la exposición:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build_windows.ps1 -Version all -Configuration Release
```

El kit [`EXPOSICION_SPRINT_5`](../EXPOSICION_SPRINT_5/GUIA_RAPIDA.md) también sirve
como menú (`00_MENU.bat`), pero sus ejecutables son del commit `9c5caab` (S5).
Antes de usarlo, actualizarlos con `99_ACTUALIZAR_EJECUTABLES.bat`, que compila
las cuatro versiones y registra el commit en `EJECUTABLES.json`.

| Paso | Comando o acción | Qué debe verse |
| --- | --- | --- |
| C1 · Producto correcto | `.\c_secuencial\build\Release\c_secuencial.exe --input tests\fixtures\producto2.input.txt --output $env:TEMP\c.txt` y `Get-Content $env:TEMP\c.txt` | Código 0, CSV con `validation_status=OK` y C = [19 22; 43 50] |
| C2 · Misma salida en Go paralelo | `.\go_paralelo\build\Release\go_paralelo.exe --input tests\fixtures\producto2.input.txt --output $env:TEMP\gp.txt --workers 2` | Código 0, `configuration=go_paralelo_W2` |
| C3 · Comparador | `.\scripts\compare_results.ps1 -Expected tests\fixtures\producto2.expected.txt -Actual $env:TEMP\gp.txt` | `OK: …; max_abs=0; max_rel=0` |
| C4 · Híbrido MPI/OpenMP | `.\scripts\run_hybrid_windows.ps1 -Configuration Release -Processes 2 -Threads 2 -InputPath tests\fixtures\impar3.input.txt -OutputPath $env:TEMP\h.txt` | Código 0, `processes=2`, `threads=2`, `validation_status=OK` |
| C5 · Errores recuperables | `c_secuencial.exe --n 4097 --seed 42` y `go_paralelo.exe --n 4 --seed 42 --workers 1025` | Código 1, mensaje de límite (4096 / 1024) y sin salida de datos |
| C6 · Trazabilidad | Resumen de A3 filtrado en N=1024 | `c_paralelo_P1_T4` total 0,142718 s; `c_paralelo_P4_T1` total 0,202205 s |
| C7 · Comparación C/Go | Resumen oficial en N=2048 | `c_paralelo_P1_T4` 1,813955 s y `go_paralelo_W4` 2,497084 s de total |
| C8 · Figuras | Abrir los PNG de `resultados/graficos/s08_oficial_integrada_03/` | Mismos archivos verificados en A5 |

Los tiempos de C1–C5 dependen de la PC y no se comparan con los oficiales.
Si en la PC del aula falta la cadena de compilación, se muestran los fixtures,
el [informe S9](informe_final.md) y la [verificación preservada](../resultados/raw/s08_oficial_integrada_03/verificacion.json),
y se ejecutan A1–A3, que no compilan.

**Plan de contingencia.** Si C4 falla por MS-MPI, mostrar el registro del
híbrido en [análisis C paralelo](analisis_c_paralelo.md) y seguir con C5. Si
falla una compilación, usar los ejecutables del kit S5 y decir su commit.

## 6. Procedimiento D · Subconjunto de medición de control

Sirve para comprobar que los scripts de medición funcionan en otra PC. Ejecutar
en Release, con la PC en reposo, conectada a la corriente y sin otras
mediciones.

### Control integrado de las cuatro versiones

En una copia limpia del commit que se desea comprobar, usar un identificador
nuevo y ejecutar desde una sesión PowerShell del proyecto:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version all -Configuration Release
if ($LASTEXITCODE -ne 0) { throw 'Fallaron las pruebas Release.' }
$id = 's10_control_' + (Get-Date -Format 'yyyyMMdd_HHmmss')
$muestra = @{
    Version = 'all'
    N = 1024
    Seed = 42
    Configurations = @('P1_T2', 'P2_T1')
    GoWorkers = @(1, 2)
    OutputRoot = '.cache/s10-reproduccion'
}
& .\scripts\bench_windows.ps1 @muestra -CampaignId "${id}_plan" -DryRun
if ($LASTEXITCODE -ne 0) { throw 'No se pudo generar el plan.' }
$plan = @(Import-Csv "$($muestra.OutputRoot)/${id}_plan/plan.csv")
if ($plan.Count -ne 36) { throw 'Se esperaban 36 corridas en el plan.' }
& .\scripts\bench_windows.ps1 @muestra -CampaignId $id
if ($LASTEXITCODE -ne 0) { throw 'Falló la medición de control.' }
& .\scripts\verify_campaign.ps1 -CampaignDirectory "$($muestra.OutputRoot)/$id"
if ($LASTEXITCODE -ne 0) { throw 'No se pudo verificar el control.' }
```

Esperado: 36 filas `OK` en seis grupos, con seis calentamientos y 30 mediciones.
Confirmar que `verificacion.json` indique `VERIFIED`, guardar el SHA-256 de
`mediciones.csv` y conservar el plan, entorno, resumen y logs de la corrida.

### Controles por versión

```powershell
$M = Join-Path $env:TEMP 'control_s10'
New-Item -ItemType Directory -Force $M | Out-Null
foreach ($n in 512,1024) {
    powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\bench_windows.ps1 -Version c_secuencial -N $n > "$M\c_secuencial_$n.csv"
    powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\bench_windows.ps1 -Version go_secuencial -N $n -OutputDirectory "$M\go_secuencial_$n"
    # Con -File, "1,2,4" llega como texto y se convierte en 124; usar -Command para listas.
    powershell -NoProfile -ExecutionPolicy Bypass -Command "& .\scripts\bench_windows.ps1 -Version go_paralelo -N $n -GoWorkers 1,2,4; exit `$LASTEXITCODE" > "$M\go_paralelo_$n.csv" }
```

Cada caso hace un calentamiento y cinco medidas, y comprueba que todas tengan
`validation_status=OK` y `0 ≤ kernel_s ≤ total_s`. Sin `-OutputDirectory`,
Go secuencial guarda en `resultados/diagnostico/s07-i03/`. Para conservar un
control en el repositorio, copiarlo a `resultados/control/<id>/` con el
hostname y el commit; nunca a `resultados/raw/`. C paralelo se mide con
`bench_windows.ps1 -Version c_paralelo` y requiere MS-MPI Runtime.

### Control ejecutado en esta auditoría

Guardado en [`resultados/control/s10_i06_reproduccion/`](../resultados/control/s10_i06_reproduccion/manifiesto.json),
con SHA-256 de cada archivo. PC `DESKTOP-LEOFOU4` (i3-12100F), commit `3272c3c`.
Son 60 filas (10 calentamientos y 50 medidas), todas con `validation_status=OK`
y `0 ≤ kernel_s ≤ total_s`. Mediana de `total_s`:

| Configuración | N=512 control | N=512 oficial | N=1024 control | N=1024 oficial |
| --- | ---: | ---: | ---: | ---: |
| C secuencial | 27,326 ms | 23,780 ms | 199,136 ms | 202,934 ms |
| Go secuencial | 121,772 ms | 90,451 ms | 926,527 ms | 726,238 ms |
| Go paralelo W=1 | 127,900 ms | 134,006 ms | 1117,267 ms | 1081,840 ms |
| Go paralelo W=2 | 82,076 ms | 67,705 ms | 549,267 ms | 552,446 ms |
| Go paralelo W=4 | 59,659 ms | 34,783 ms | 323,307 ms | 303,688 ms |

La columna oficial es solo una referencia de orden de magnitud. Son PCs
distintas (4 frente a 6 núcleos físicos) y el control no entra en ninguna
conclusión. Se conserva el patrón de la campaña: C secuencial es más rápido
que Go secuencial y Go paralelo baja con W hasta 4. En N=512 los grupos Go
duran menos de 100 ms y, como en S9, no sostienen conclusiones.

## 7. Auditoría de scripts con los datos finales

Ejecutada el 01/12/2026 en una PC distinta de la oficial (Intel Core i3-12100F,
4 núcleos físicos/8 lógicos, 16 GB, Windows build 26300, MSVC 14.44, Go 1.27.1,
PowerShell 5.1 y 7.7, Python 3.13.5 con Matplotlib 3.10.7). MS-MPI SDK
presente; **MS-MPI Runtime ausente**. Pruebas en un clon de `main` (`3272c3c`).

| Script | Resultado con los datos finales |
| --- | --- |
| Verificación del manifiesto (A1) | 1460/1460 archivos con SHA-256 igual; sin faltantes ni extras |
| `verify_campaign.ps1` | `VERIFIED`, 198 observaciones, 33 grupos; `data_sha256` igual al publicado |
| `summarize_results.ps1` | Resumen idéntico al publicado (34 líneas) |
| `audit_dispersion.ps1` | CSV y Markdown idénticos a los publicados |
| `graficar_resultados_s09.py` | Cuatro PNG idénticos byte a byte, incluso con Python 3.13 |
| `test_windows.ps1` C secuencial | Debug y Release: código 0; 5 fixtures exactos, 11 errores controlados |
| `test_windows.ps1` Go secuencial | Debug y Release: código 0; 5 fixtures exactos, 11 errores controlados |
| `test_windows.ps1` Go paralelo | Debug y Release: código 0; 5 fixtures exactos, 14 errores controlados |
| `test_windows.ps1` C paralelo | No ejecutable en esta PC: falta MS-MPI Runtime. Queda validado por la aceptación S7/S8 en la PC oficial |
| Pruebas de scripts S8/S9 | `audit_dispersion` 17/17, extractor C paralelo 13/13, extractor Go paralelo 21 casos |
| `bench_windows.ps1` (modos individuales) | C secuencial, Go secuencial y Go paralelo (W=1, 2, 4), N=512 y 1024: código 0 y 60 filas válidas (sección 6) |

### Hallazgos y correcciones

| # | Hallazgo | Efecto | Acción |
| --- | --- | --- | --- |
| H1 | `tests/compare_results_test.ps1` buscaba mensajes con espacios literales (`'Fila vacia'`). Windows PowerShell 5.1 parte stderr según el ancho de consola y, con rutas temporales largas, el salto caía dentro del texto | `test_windows.ps1` se detenía al inicio en esta PC; es el fallo que I6 registró en S3 | **Corregido:** los siete patrones aceptan `\s+`, como ya hacían `esta\s+vacio` o `No\s+existe`. No cambia qué se comprueba |
| H2 | `build_windows.ps1` exige un repositorio Git | Una copia ZIP no compila | Documentado en la sección 2 |
| H3 | Sin MS-MPI Runtime, `c_paralelo` no compila | No se puede probar el híbrido fuera de la PC oficial sin instalarlo | Documentado; se mantiene la evidencia oficial |
| H4 | `verify_campaign.ps1` escribe `verificacion.json` en la carpeta verificada | Verificar la carpeta congelada cambiaría un archivo del manifiesto S8 | Verificar una copia (A2) |
| H5 | `audit_dispersion.ps1` tiene salidas por defecto sobre archivos publicados | Ejecutarlo sin parámetros sobrescribe `docs/auditoria_dispersion_s08.md` | Indicar siempre las salidas (A4) |
| H6 | `os_version` dice «Windows 10» en C y «Windows 11» en Go en la misma PC | Solo afecta a metadatos | Ya documentado en [comparación](comparacion.md); no afecta a tiempos ni resultados |
| H7 | `verificacion.json` mantiene el texto «antes de cerrar S7» | Mensaje desactualizado | Sin cambios: alterar el script cambiaría la evidencia publicada |
| H8 | `bench_windows.ps1 -GoWorkers 1,2,4` invocado con `powershell -File` recibe el texto `"1,2,4"`, que se convierte en 124 | El arnés lo rechaza («workers=124 supera los 8 procesadores lógicos») sin generar datos; la validación funciona | Usar `-Command` para pasar listas (sección 6) |
| H9 | El script `scripts/control go i06.ps1` tiene espacios en el nombre | Hay que entrecomillar la ruta al invocarlo | Se conserva el nombre por trazabilidad con S8/S9 |

## 8. Registro de una reproducción

Quien reproduzca copia esta tabla en `docs/sprints/sprint-10.md`:

| Campo | Valor |
| --- | --- |
| Persona y fecha | |
| PC (hostname, CPU, RAM) y si es la oficial | |
| Commit probado (`git log -1 --format=%H`) | |
| A1–A5 (datos, verificación, resumen, dispersión, figuras) | |
| B (Debug/Release por versión) | |
| C (pasos de la demostración realizados) | |
| D (carpeta de control, si se midió) | |
| Incidencias | |
