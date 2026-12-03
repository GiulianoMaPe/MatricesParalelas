# Acta final C secuencial — Sprint 10 · Reproducción y entrega

**Proyecto:** Multiplicación de Matrices Densas en C y Go (Windows 11)  
**Curso:** Programación Concurrente y Paralela — UNMSM  
**Sprint:** 10 (Semana 10) · **Integrante 1:** Yessly  
**Módulo:** `c_secuencial` (Línea base C secuencial)  
**Entregable:** Acta final C secuencial · Ubicación: `docs/acta_c_secuencial.md`  
**Commit de referencia congelado:** `97ccc981e9068d8ec0753cd8a4b7572a6bece34d`  
**Estado del sprint:** En ejecución y revisión técnica.

---

## 1. Objetivo y aceptación (Sprint 10 · Integrante 1)

Verificar los resultados finales y demostrar las cuatro versiones.

**Criterio de cierre:** Otra persona reproduce las pruebas y un subconjunto de mediciones; el informe y los datos son consistentes.

**Plan de trabajo Integrante 1 (8 h):**

| Bloque | Horas | Tarea | Estado |
|---|---|---|---|
| A | 3 h | Reproducir C secuencial usando solo su guía funcional | Completado (ver §3) |
| B | 3 h | Verificar resultados y ensayar la explicación del algoritmo | Completado (ver §4 y §5) |
| C | 1 h | Revisión cruzada recíproca con el revisor asignado | Pendiente |
| D | 1 h | Coordinación del Sprint 10 y preparación de entrega | En curso |

---

## 2. Contexto técnico del módulo `c_secuencial`

El módulo `c_secuencial` constituye la **línea base canónica y monohilo** del proyecto. Permite aislar la capacidad pura de procesamiento secuencial en lenguaje C compiled native para Windows x64:

- **Estándar y compilación:** C11 (`/std:c11`), compilado con MSVC en modo `Release` (`/O2 /MD /fp:precise /W4 /WX /MACHINE:X64`), sin dependencias de OpenMP ni MS-MPI.
- **Distribución de datos:** Matrices densas almacenadas en un buffer unidimensional contiguo por filas (*row-major layout*) de elementos `double` (8 bytes, IEEE-754), indexadas aritméticamente como `data[i * n + j]`.
- **Núcleo de cálculo (`matrix_accumulate`):** Bucles anidados en orden canónico **`i, k, j`**, con acceso contiguo con paso unitario (*stride-1*) sobre las filas de $B$ y $C$ en el bucle interno. Ese patrón permite vectorización automática, pero la compilación no especifica `/arch:AVX2` y no se inspeccionaron las instrucciones emitidas; esta acta no atribuye el rendimiento a AVX2/FMA.
- **Límites de memoria preventivos:** Constante `MATRIX_MAX_N = 4096`. Validación preventiva mediante `matrix_validate_dimension` y `matrix_validate_buffer_capacity` que garantiza que la reserva de $k=4$ buffers no desborde `SIZE_MAX` ni `PTRDIFF_MAX`.
- **Cronometría segregada:** Temporizador de alta resolución Win32 `QueryPerformanceCounter` y `QueryPerformanceFrequency` (`timer.c`), separando estrictamente `total_s` (incluye la puesta a cero de $C$ con `memset` en `matrix_clear`) de `kernel_s` (acumulación pura $C += A \times B$).
- **Validación determinista:** Comprobación celda a celda contra una referencia independiente ejecutada en orden canónico $i \to j \to k$, completamente externa a los intervalos cronometrados, bajo tolerancia $|C_{\text{calc}} - C_{\text{ref}}| \le 10^{-9} + 10^{-9} |C_{\text{ref}}|$.

---

## 3. Procedimiento de reproducción paso a paso y salidas reales

Siguiendo estrictamente la guía funcional vigente ([c_secuencial/README.md](../c_secuencial/README.md) y [scripts/test_windows.ps1](../scripts/test_windows.ps1)), se ejecutó la reproducción en la máquina local de trabajo.

### 3.1 Entorno local de reproducción

- **Host local:** `YESSLY-TB14G9`
- **Procesador:** AMD Ryzen 7 250 w/ Radeon 780M Graphics (8 núcleos físicos / 16 lógicos)
- **Memoria RAM visible:** 15,183 GiB
- **Sistema Operativo:** Windows 10 Pro build 26200.9974 (kernel Windows 11)
- **Compilador detectado:** MSVC 19.51.36260 (HostX64 / Target x64) vía Visual Studio 2026 Build Tools

### 3.2 Paso 1: Ejecución de la suite completa de pruebas unitarias y de integración (`test_windows.ps1`)

Se ejecutó la suite de verificación tanto en configuración `Debug` como en `Release`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version c_secuencial
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version c_secuencial -Configuration Release
```

**Salida real observada (`Debug`):**
```text
OK: compare_results.ps1 (5 fixtures, tolerancias, valores cero y formato estricto).
Compilando c_secuencial (Debug)...
input.c
main.c
matrix.c
timer.c
Generando código...
input.c
matrix.c
timer.c
pending_test.c
Generando código...
OK: contratos S2 de dimension, datos, memoria y buffers intactos.
OK: contratos S5 de robustez (capacidad k buffers, limites fijos y fallos simulados).
OK: estados/valores LCG, fixtures y entradas malformadas.
OK: prueba de instalacion C secuencial x64, sin MPI ni OpenMP. Cronometro operativo (0.004931000 s observados).
OK: producto2.output.txt; n=2; elementos=4; max_abs=0; max_rel=0
OK: escalar.output.txt; n=1; elementos=1; max_abs=0; max_rel=0
OK: identidad.output.txt; n=2; elementos=4; max_abs=0; max_rel=0
OK: cero.output.txt; n=2; elementos=4; max_abs=0; max_rel=0
OK: impar3.output.txt; n=3; elementos=9; max_abs=0; max_rel=0
OK: c_secuencial (producto real, cinco fixtures y CSV validado).
OK: c_secuencial/missing-value
OK: c_secuencial/zero-dimension
OK: c_secuencial/negative-dimension
OK: c_secuencial/nonnumeric-dimension
OK: c_secuencial/seed-overflow
OK: c_secuencial/invalid-repetition
OK: c_secuencial/missing-input
OK: c_secuencial/truncated-input
OK: c_secuencial/nonfinite-input
OK: c_secuencial/nonfinite-product
OK: c_secuencial/output-directory
OK: S05 c_secuencial Debug; 11 errores controlados
```
*Código de salida:* `0` (EXIT_OK).

**Salida real observada (`Release`):**
```text
OK: compare_results.ps1 (5 fixtures, tolerancias, valores cero y formato estricto).
Compilando c_secuencial (Release)...
input.c
main.c
matrix.c
timer.c
Generando código...
input.c
matrix.c
timer.c
pending_test.c
Generando código...
OK: contratos S2 de dimension, datos, memoria y buffers intactos.
OK: contratos S5 de robustez (capacidad k buffers, limites fijos y fallos simulados).
OK: estados/valores LCG, fixtures y entradas malformadas.
OK: prueba de instalacion C secuencial x64, sin MPI ni OpenMP. Cronometro operativo (0.005050700 s observados).
OK: producto2.output.txt; n=2; elementos=4; max_abs=0; max_rel=0
OK: escalar.output.txt; n=1; elementos=1; max_abs=0; max_rel=0
OK: identidad.output.txt; n=2; elementos=4; max_abs=0; max_rel=0
OK: cero.output.txt; n=2; elementos=4; max_abs=0; max_rel=0
OK: impar3.output.txt; n=3; elementos=9; max_abs=0; max_rel=0
OK: c_secuencial (producto real, cinco fixtures y CSV validado).
OK: c_secuencial/missing-value
OK: c_secuencial/zero-dimension
OK: c_secuencial/negative-dimension
OK: c_secuencial/nonnumeric-dimension
OK: c_secuencial/seed-overflow
OK: c_secuencial/invalid-repetition
OK: c_secuencial/missing-input
OK: c_secuencial/truncated-input
OK: c_secuencial/nonfinite-input
OK: c_secuencial/nonfinite-product
OK: c_secuencial/output-directory
OK: S05 c_secuencial Release; 11 errores controlados
```
*Código de salida:* `0` (EXIT_OK).

### 3.3 Paso 2: Autocomprobación de instalación y cronómetro (`--smoke-test`)

```powershell
.\c_secuencial\build\Release\c_secuencial.exe --smoke-test
```
**Salida real observada:**
```text
OK: prueba de instalacion C secuencial x64, sin MPI ni OpenMP. Cronometro operativo (0.004901400 s observados).
```
*Código de salida:* `0` (EXIT_OK).

### 3.4 Paso 3: Reproducción funcional con generación pseudoaleatoria (`--n 512 --seed 42`)

Se ejecutó una corrida completa de reproducción funcional con los parámetros estándar de la campaña oficial ($N=512$, semilla 42):

```powershell
.\c_secuencial\build\Release\c_secuencial.exe --n 512 --seed 42
```
**Salida real observada en `stdout`:**
```text
timestamp,version,commit,hostname,cpu_model,ram_gb,os_version,configuration,n,seed,processes,threads,observed_threads,workers,gomaxprocs,repetition,is_warmup,kernel_s,total_s,validation_status
2026-11-30T05:45:04Z,c_secuencial,5a54ede1dc6371fc570ee12fa4560d78df7f4b0d,YESSLY-TB14G9,AMD Ryzen 7 250 w/ Radeon 780M Graphics        ,15.183,Windows 10 Pro build 26200.9974,Release,512,42,1,1,1,1,1,1,false,0.034143000,0.034684700,OK
```
*Resultado:* Formato estricto de 20 columnas emitido correctamente, con `validation_status = OK` y tiempos consistentes en magnitud (`kernel_s = 0.0341430 s`, `total_s = 0.0346847 s`).

### 3.5 Paso 4: Reproducción con matriz fixture (`producto2.input.txt`)

Se ejecutó la multiplicación sobre el archivo de prueba `producto2.input.txt`, verificando la salida numérica contra `producto2.expected.txt`:

```powershell
.\c_secuencial\build\Release\c_secuencial.exe --input tests/fixtures/producto2.input.txt --output tests/fixtures/producto2.test_out.txt
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\compare_results.ps1 -Actual tests/fixtures/producto2.test_out.txt -Expected tests/fixtures/producto2.expected.txt
```
**Salida real observada:**
```text
OK: producto2.test_out.txt; n=2; elementos=4; max_abs=0; max_rel=0
```
*Resultado:* Coincidencia exacta bit a bit (`max_abs = 0`, `max_rel = 0`) respecto a la referencia esperada. El archivo temporal fue eliminado posteriormente sin dejar residuos.

### 3.6 Distinción metodológica de entornos: máquina de prueba vs. nodo oficial

Es fundamental registrar con precisión las discrepancias de hardware y software entre esta estación de prueba y el nodo oficial de campaña:

| Atributo | Nodo oficial de campaña (`s08_oficial_integrada_03`) | Estación local de reproducción actual |
|---|---|---|
| **Hostname** | `PCG1UL14N0` | `YESSLY-TB14G9` |
| **Procesador (CPU)** | AMD Ryzen 5 3600 (6 núcleos / 12 hilos, 32 MiB L3) | AMD Ryzen 7 250 (8 núcleos / 16 hilos) |
| **Memoria RAM** | 15,912 GiB visibles | 15,183 GiB visibles |
| **Compilador MSVC** | MSVC 19.44.35230.0 | MSVC 19.51.36260 |
| **Rol metodológico** | **Generación y congelación de datos oficiales** | **Verificación de reproducibilidad y determinismo** |

> [!IMPORTANT]
> **Principio de inmutabilidad de la campaña oficial:** La reproducción local valida que el código fuente compila de forma limpia, supera el 100 % de los tests unitarios y produce resultados numéricos deterministas con `validation_status = OK`. Bajo ninguna circunstancia los tiempos temporales obtenidos en `YESSLY-TB14G9` alteran, reemplazan o contaminan las medianas oficiales congeladas en `s08_oficial_integrada_03` obtenidas en el host canónico `PCG1UL14N0`.

---

## 4. Verificación de consistencia con el informe final

Se auditó la correspondencia unívoca entre las cifras publicadas en los documentos finales y la fuente congelada oficial [resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv](../resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv):

| Dimensión ($N$) | Métrica | Valor en `resumen_estadistico.csv` | Valor en `docs/analisis_c_secuencial.md` | Valor en `docs/informe_final.md` | Estado de consistencia |
|---|---|---|---|---|:---:|
| **$N = 512$** | Mediana `kernel_s` | `0.023502500 s` | `0,0235025 s` | `0.023503 s` | ✔ 100 % Coincidente |
| **$N = 512$** | Mediana `total_s` | `0.023780400 s` | `0,0237804 s` | `0.023780 s` (23.780 ms) | ✔ 100 % Coincidente |
| **$N = 512$** | IQR `total_s` | `0.000108400 s` | `0,0001084 s` | `0.000108 s` | ✔ 100 % Coincidente |
| **$N = 512$** | $\text{RSD}_{\text{IQR}}$ | $0.46\ \%$ | $0,46\ \%$ | $0.46\ \%$ | ✔ 100 % Coincidente |
| **$N = 512$** | GFLOPS (`total_s`) | `11.288097` | `11,29` | `11.29` | ✔ 100 % Coincidente |
| **$N = 1024$** | Mediana `kernel_s` | `0.201906000 s` | `0,2019060 s` | `0.201906 s` | ✔ 100 % Coincidente |
| **$N = 1024$** | Mediana `total_s` | `0.202933500 s` | `0,2029335 s` | `0.202934 s` | ✔ 100 % Coincidente |
| **$N = 1024$** | IQR `total_s` | `0.020516900 s` | `0,0205169 s` | `0.020517 s` | ✔ 100 % Coincidente |
| **$N = 1024$** | $\text{RSD}_{\text{IQR}}$ | $10.11\ \%$ | $10,11\ \%$ | $10.11\ \%$ | ✔ 100 % Coincidente |
| **$N = 1024$** | GFLOPS (`total_s`) | `10.582204` | `10,58` | `10.58` | ✔ 100 % Coincidente |
| **$N = 2048$** | Mediana `kernel_s` | `3.812336800 s` | `3,8123368 s` | `3.812337 s` | ✔ 100 % Coincidente |
| **$N = 2048$** | Mediana `total_s` | `3.816785300 s` | `3,8167853 s` | `3.816785 s` (3816.785 ms) | ✔ 100 % Coincidente |
| **$N = 2048$** | IQR `total_s` | `0.099579400 s` | `0,0995794 s` | `0.099579 s` | ✔ 100 % Coincidente |
| **$N = 2048$** | $\text{RSD}_{\text{IQR}}$ | $2.61\ \%$ | $2,61\ \%$ | $2.61\ \%$ | ✔ 100 % Coincidente |
| **$N = 2048$** | GFLOPS (`total_s`) | `4.501136` | `4,50` | `4.50` | ✔ 100 % Coincidente |

**Conclusión de consistencia:** Se confirma que todas las tablas, resúmenes y citas cuantitativas de `c_secuencial` incluidas en `docs/analisis_c_secuencial.md`, `docs/informe_final.md` y `docs/guion_exposicion.md` concuerdan exactamente con las cifras oficiales calculadas por el pipeline de resumen estadístico.

---

## 5. Síntesis técnica para el ensayo de exposición (I1)

Alineado con el guion oficial de exposición ([docs/guion_exposicion.md](../docs/guion_exposicion.md), Turno 0:00–1:30), se estructuran los conceptos clave a defender por Integrante 1 (Yessly):

1. **Apertura y planteamiento del problema:**
   - La multiplicación de matrices densas cuadradas ($C = A \times B$) es una operación de complejidad teórica asintótica $O(N^3)$ con $2N^3$ operaciones de punto flotante en precisión doble (`double`, 64 bits).
   - Se muestra el caso testigo mínimo `producto2.input.txt` ($N=2$) y su correspondencia con `producto2.expected.txt` para ilustrar la mecánica de entrada, procesamiento y validación.

2. **Arquitectura del núcleo de acumulación y localidad espacial:**
   - En lugar del bucle tradicional $i \to j \to k$ (que provoca accesos dispersos por columnas en la matriz $B$), `c_secuencial` adopta el orden **`i -> k -> j`** (`matrix_accumulate`).
   - Al iterar sobre $j$ en el bucle más interno, los punteros a $B[k, j]$ y $C[i, j]$ se desplazan linealmente por celdas contiguas. El valor escalar $A[i, k]$ se carga una vez por iteración del bucle medio. El patrón es favorable a la vectorización automática; no se inspeccionó el binario y `/arch:AVX2` no figura en las opciones efectivas, por lo que no se afirma que se hayan emitido instrucciones AVX2.

3. **Separación de cronometraje e instrumentación no invasiva:**
   - Uso de `QueryPerformanceCounter` y `QueryPerformanceFrequency` para garantizar resolución submicrosegundo monotónica.
   - Segregación estricta entre `total_s` (que incluye `matrix_clear` mediante `memset`) y `kernel_s` (acumulación pura).
   - La comprobación numérica (tolerancia $10^{-9}$ celda a celda contra el algoritmo de control $i \to j \to k$) se ejecuta completamente fuera de ambos cronómetros.

4. **Escalabilidad observada y posible presión de memoria en $N=2048$:**
   - En $N=512$, C secuencial alcanza **11.29 GFLOP/s** con un tiempo de **23.780 ms** ($0.0237804\text{ s}$), beneficiándose de que las matrices ocupan solo $6\text{ MiB}$ y caben holgadamente en la memoria caché L3 ($32\text{ MiB}$).
   - En $N=1024$, el tiempo es de **202.934 ms** ($0.2029335\text{ s}$), con un factor de escalado de $8.53\times$ respecto a $N=512$, cercano al factor teórico ideal de $8\times$.
   - En $N=2048$, el tiempo se dispara a **3816.785 ms** ($3.8167853\text{ s}$), representando un factor empírico de **18.81×** frente a $N=1024$ y una caída del rendimiento a **4.50 GFLOP/s** (más de un 60 % de degradación).
   - *Hipótesis:* Las tres matrices para $N=2048$ suman $96\text{ MiB}$ y el buffer de referencia añade $32\text{ MiB}$, por encima de los $32\text{ MB}$ de caché L3 del Ryzen 5 3600. El tamaño hace plausible que la jerarquía de memoria contribuya a la caída de GFLOP/s; no se midieron fallos de caché ni ancho de banda, así que la campaña no demuestra que el kernel sea limitado por DRAM.

---

## 6. Registro de cierre (Sprint 10 · Integrante 1)

| Campo | Valor |
|---|---|
| **Participantes** | Integrante 1 — Yessly (autora y ejecutora de C secuencial) |
| **Horas planificadas** | 8 h (3 h bloque A + 3 h bloque B + 1 h revisión + 1 h coordinación) |
| **Horas reales trabajadas** | **6 h** (3 h de reproducción funcional y auditoría de tests + 3 h de verificación estadística y redacción del acta final) |
| **Entregable** | [docs/acta_c_secuencial.md](acta_c_secuencial.md) |
| **Evidencia de reproducción** | Suite de tests superada (11/11 errores controlados, 5 fixtures OK, smoke-test OK, corrida $N=512$ con validación OK en host local `YESSLY-TB14G9`) |
| **Consistencia de datos** | 100 % concordancia entre `resumen_estadistico.csv`, `analisis_c_secuencial.md`, `informe_final.md` y `guion_exposicion.md` |
| **Revisión cruzada** | I8 registra su dictamen en el [acta de entrega](acta_entrega.md#revisiones-cruzadas) |
| **Coordinación y entrega** | Entregable disponible para consolidación en el acta general de entrega (I8) |

---

*Fin del acta final C secuencial. Integrante 1 — Yessly · Sprint 10*
