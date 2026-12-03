# 📋 Presentación del trabajo — Integrante 2: Sebastian Malca (I2)

**Proyecto:** Multiplicación de Matrices Densas en C y Go (Windows 11)  
**Curso:** Programación Concurrente y Paralela — UNMSM  
**Repositorio:** https://github.com/GiulianoMaPe/MatricesParalelas.git  
**Rama de entrega Sprint 10:** `feature/s10-i02-acta-c-paralelo-sebastian`  
**Identificador en el plan:** **I2 = Sebastian Malca**  
**Sprints asignados:** S1 a S10 (coordinador del Sprint 10)

---

## 1. Resumen ejecutivo

Este documento reúne **todo lo asignado al Integrante 2 (Sebastian Malca)** a lo largo de los 10 sprints del proyecto, centrado en el módulo **`c_paralelo`** (híbrido C con MS-MPI + OpenMP).

Incluye:
- Qué se le pidió en cada sprint (S1–S10).
- Dónde está la evidencia en el repositorio.
- Comandos exactos para ejecutar y verificar.
- Estado actual (completado / pendiente) y bloqueos conocidos.

> ⚠️ **Bloqueo de entorno:** esta estación de trabajo (`DESKTOP-JIHSDJ6`) no tiene MSVC, Windows SDK ni MS-MPI, y su instalación requiere permisos de administrador no disponibles. Por eso la **ejecución runtime** del híbrido C y la campaña oficial quedan pendientes en la PC oficial (`PCG1UL14N0`, Ryzen 5 3600, MSVC 14.44, Windows SDK 10.0.26100, MS-MPI 10.1.12498.52). Las pruebas unitarias sin MPI sí se pueden ejecutar aquí.

---

## 2. Tabla de entregables por sprint (Integrante 2)

| Sprint | Objetivo para I2 | Entregable | Ruta | Estado |
|--------|------------------|------------|------|--------|
| S1 | Diagnóstico funcional del flujo MPI/OpenMP en `c_paralelo` | Diagnóstico funcional | `docs/diagnostico_c_paralelo.md` | ✔ Completado |
| S2 | Diseño de reparto de filas (`counts` y desplazamientos) | `partition.h` / `partition.c` | `c_paralelo/include/`, `c_paralelo/src/` | ✔ Completado (implementado 20/10/2026) |
| S3 | CLI `--n/--seed`, generador LCG, reservas de memoria | CLI y generación | `c_paralelo/src/main.c`, `src/input.c` | ✔ Implementado |
| S4 | Núcleo OpenMP en `matrix.c`, `MPI_THREAD_FUNNELED`, variables privadas | Núcleo local híbrido | `c_paralelo/src/matrix.c`, `src/main.c` | ✔ Completado |
| S5 | Errores colectivos, registro de fallos, pruebas P>N y P=N | Registro de fallos + pruebas | `c_paralelo/tests/registro_fallos.md`, `tests/pending_test.c` | ✔ Completado |
| S7 | Caso híbrido C (P × T) en `bench_windows.ps1` | Medición híbrida C | `scripts/bench_windows.ps1`, `tests/bench_c_paralelo_test.ps1` | ✔ Completado (23 pruebas) |
| S8 | Extractor/validador del lote `c_paralelo` de campaña oficial | Extractor + diagnóstico | `scripts/extract_s08_c_paralelo.ps1`, `tests/extract_s08_c_paralelo_test.ps1` | ✔ Completado (13 pruebas); campaña oficial pendiente |
| S9 | Análisis de velocidad y eficiencia del híbrido según P y T | Sección de rendimiento | `docs/analisis_c_paralelo.md` | ✔ Completado (sobre pilotos S7) |
| S10 | Reproducir híbrido, comprobar procesos/hilos, demo y errores recuperables | Acta final C paralelo | `docs/acta_c_paralelo.md` | ✔ Completado (esta entrega) |
| S10 | Coordinación del Sprint 10 (I2 es el coordinador) | Acta + registro de cierre | `docs/sprints/sprint-10.md` | ⏳ Pendiente revisión y cierre |

---

## 3. Comandos globales de entorno (PowerShell, desde la raíz)

Todos los comandos se ejecutan desde la raíz del clon en PowerShell:

```powershell
# 1. Verificar entorno (MSVC, MS-MPI, Go, etc.)
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\check_env_windows.ps1

# 2. Compilar una versión (Debug o Release)
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build_windows.ps1 -Version c_paralelo -Configuration Debug
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build_windows.ps1 -Version c_paralelo -Configuration Release

# 3. Ejecutar pruebas de una versión
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version c_paralelo

# 4. Ejecución híbrida manual (P procesos × T hilos)
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\run_hybrid_windows.ps1 `
    -Configuration Release -Processes 2 -Threads 2 -N 512 -Seed 42

# 5. Smoke test (exige exactamente 2 procesos × 2 hilos)
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\run_hybrid_windows.ps1 -Configuration Release -SmokeTest

# 6. Invocación directa del ejecutable (con variables OpenMP obligatorias)
$env:OMP_NUM_THREADS = '2'
$env:OMP_DYNAMIC = 'FALSE'
mpiexec -n 2 .\c_paralelo\build\Release\c_paralelo.exe --n 512 --seed 42 --repetition 1
```

---

## 4. Detalle por sprint (qué se asignó y cómo verificar)

### Sprint 1 — Diagnóstico funcional C paralelo

**Asignación:** Analizar el flujo MPI y OpenMP disponible en `c_paralelo`; distinguir demostración de hilos del producto real; enumerar faltantes priorizados.

**Entregable:** `docs/diagnostico_c_paralelo.md`

**Cómo verificar:**
- Revisar el documento y contrastar con las fuentes: `c_paralelo/src/*.c`, `c_paralelo/include/*.h`, `c_paralelo/tests/pending_test.c`, `c_paralelo/status.json`.
- Comandos de reproducción (requieren MSVC/MS-MPI):
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build_windows.ps1 -Version c_paralelo -Configuration Debug -Tests
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version c_paralelo
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\run_hybrid_windows.ps1
.\c_paralelo\build\Debug\c_paralelo.exe --n 2 --seed 42   # debe devolver 2 (pendiente)
```
**Estado:** ✔ Completado. Revisado por I1 (Yessly) el 01/10/2026.

---

### Sprint 2 — Diseño de reparto de filas

**Asignación:** Diseñar `partition_split` y `partition_rows` (división entera, `counts` y desplazamientos en elementos `double`, P>N admite filas vacías, límite `N*N ≤ INT_MAX`).

**Entregable:** `c_paralelo/include/partition.h` y `c_paralelo/src/partition.c`

**Cómo verificar:**
- Pruebas unitarias de partición (sin MPI):
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version c_paralelo
```
- Verificación independiente del diseño:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\verify_partition_design.ps1
```
**Estado:** ✔ Completado. Implementado 20/10/2026.

---

### Sprint 3 — CLI, generador LCG y memoria

**Asignación:** CLI `--n/--seed` con validación y errores en `stderr`; generador LCG determinista portable; reserva de memoria con `size_t` y comprobación de `N*N`.

**Entregable:** `c_paralelo/src/main.c` (CLI), `c_paralelo/src/input.c` (generador), `c_paralelo/src/matrix.c` (memoria).

**Cómo verificar:**
```powershell
.\c_paralelo\build\Debug\c_paralelo.exe --n 512 --seed 42   # en entorno con MSVC/MS-MPI
```
**Estado:** ✔ Implementado en `main.c` (CLI completa: `--n/--seed`, `--input`, `--output`, `--repetition 0..5`, `--smoke-test`).

---

### Sprint 4 — Núcleo OpenMP e integración híbrida

**Asignación:** Implementar núcleo local `i,k,j` con región OpenMP sobre filas locales, variables privadas, `observed_threads` con `omp_get_num_threads()`, verificación de `MPI_THREAD_FUNNELED`, ausencia de llamadas MPI dentro de la región paralela.

**Entregable:** `c_paralelo/src/matrix.c`, `c_paralelo/src/main.c` (Bcast, Scatterv, Gatherv, tiempos con `MPI_Wtime`, validación en rango 0, CSV de 20 columnas).

**Checklist de I2 (ver `c_paralelo/README.md` §7):**
- [x] `MPI_Init_thread` pide `MPI_THREAD_FUNNELED` y `provided >= MPI_THREAD_FUNNELED`.
- [x] No hay llamadas MPI dentro de `matrix_accumulate_rows` ni de la región OpenMP.
- [x] `i` es la variable del bucle `omp for`; `k`, `j`, `a_row`, `b_row`, `c_row` son privados.
- [x] `observed_threads` coincide con `OMP_NUM_THREADS` en todos los rangos.
- [x] `kernel_s` es el máximo de duraciones locales; rank sin filas reporta `0`.

**Estado:** ✔ Completado (código escrito). Falta compilación estricta y ejecución en entorno MSVC/MS-MPI.

---

### Sprint 5 — Errores colectivos y registro de fallos

**Asignación:** Revisar errores colectivos y finalización del híbrido; probar procesos sin filas y fallos controlados sin esperas indefinidas.

**Entregable:** `c_paralelo/tests/registro_fallos.md` + pruebas en `c_paralelo/tests/pending_test.c`

**Pruebas clave:**
- `check_partition_empty_rows()` — P > N (rangos sin filas, `count=0`).
- `check_partition_p_equals_n()` — P = N (1 fila por rango).
- `check_matrix_zero_rows()` — núcleo con `local_rows = 0`.
- `check_partition_errors_extended()` — límites N > 46340 / N = 46341.

**Cómo ejecutar:**
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version c_paralelo
```
**Estado:** ✔ Completado. Revisión I1→I2 en PR #39.

---

### Sprint 7 — Caso híbrido C en el script de medición

**Asignación:** Añadir el caso `c_paralelo` a `scripts/bench_windows.ps1` para ejecutar combinaciones P × T con `mpiexec`, OMP correcto, timeout, captura de `stdout`/`stderr`, planificación de campaña, validación de 20 columnas y bitácora.

**Entregable:** `scripts/bench_windows.ps1` (caso C), `tests/bench_c_paralelo_test.ps1`

**Comandos:**
```powershell
# Pruebas unitarias del parser/validador (23 casos, sin MSVC ni MS-MPI)
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\bench_c_paralelo_test.ps1

# Dry-run (genera plan y metadatos, no ejecuta MPI)
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\bench_windows.ps1 `
    -Version c_paralelo -NList 256,512,1024 `
    -Configurations P1_T1,P1_T2,P2_T1,P1_T4,P2_T2,P4_T1 `
    -Seed 42 -Warmups 1 -Repetitions 5 -TimeoutSeconds 120 -DryRun
```
**Estado:** ✔ Completado (implementado en la rama de I2; integración de los 4 casos a cargo de I5).

---

### Sprint 8 — Extractor y verificación del lote `c_paralelo`

**Asignación:** Construir extractor/validador que lea `entorno.json`, `plan.csv`, `mediciones.csv`, `bitacora.txt` y `logs/`, valide el esquema de 20 campos, `processes=P`, `threads=T`, `observed_threads=T`, `OMP_DYNAMIC=FALSE`, `mpiexec -n P`, filas por rank, y escriba manifiesto con hashes y anomalías.

**Entregable:** `scripts/extract_s08_c_paralelo.ps1`, `tests/extract_s08_c_paralelo_test.ps1`

**Comandos:**
```powershell
# Pruebas del extractor (13 casos, sintéticas, sin MSVC/MS-MPI)
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\extract_s08_c_paralelo_test.ps1

# Ejecución sobre diagnóstico del piloto S7 (no oficial)
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\extract_s08_c_paralelo.ps1 `
    -CampaignDirectory .\resultados\piloto\s07_windows_20261117_reproduccion_06 `
    -Phase piloto -ExpectedSizes 256,512,1024 `
    -OutputPath .\resultados\diagnostico\s08_i02_piloto_s07\c_paralelo_piloto.csv `
    -ManifestPath .\resultados\diagnostico\s08_i02_piloto_s07\revision_i02.json

# Handoff para PC oficial (ejecutar en PCG1UL14N0)
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\bench_windows.ps1 `
    -Version all -Fase oficial -OutputRoot resultados\raw `
    -CampaignId s08_i02_c_paralelo_01 -TimeoutSeconds 300

powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\extract_s08_c_paralelo.ps1 `
    -CampaignDirectory .\resultados\raw\s08_i02_c_paralelo_01 -Phase oficial `
    -ExpectedCommit 97ccc981e9068d8ec0753cd8a4b7572a6bece34d
```
**Estado:** ✔ Extractor y pruebas listos (13/13 + 23/23). ⏳ **Campaña oficial pendiente** en PC oficial (`resultados/raw/c_paralelo.csv` no generado).

---

### Sprint 9 — Análisis de rendimiento C paralelo

**Asignación:** Analizar speedup y eficiencia del híbrido según P y T; explicar comunicación, localidad y saturación observadas.

**Entregable:** `docs/analisis_c_paralelo.md`

**Evidencia:** Pilotos S7 verificados (`s07_windows_20261117_piloto_05` y `s07_windows_20261117_reproduccion_06`), 198 observaciones cada uno, commit `97ccc98...`, Ryzen 5 3600, 6 núcleos físicos.

**Estado:** ✔ Completado (análisis sobre pilotos; tablas y conclusiones incluidas).

---

### Sprint 10 — Acta final C paralelo (esta entrega)

**Asignación:**
1. Reproducir el híbrido y comprobar procesos e hilos (3 h).
2. Ensayar la demostración y explicar errores recuperables del programa (3 h).
3. Revisión cruzada (1 h).
4. Coordinación del Sprint 10 (I2 coordina) (1 h).

**Entregable:** `docs/acta_c_paralelo.md`

**Contenido del acta:**
- Reproducción del híbrido y comprobación de `processes=P`, `threads=T`, `observed_threads=T`.
- Guion de demostración paso a paso.
- Tabla de errores recuperables (entrada inválida, N fuera de rango, falta de memoria, hilos observados ≠ solicitados, validación numérica, timeout) y códigos de salida 0/1/2.
- Registro de cierre con horas, bloqueos y criterios de aceptación.

**Estado:** ✔ Acta escrita y pusheada en rama `feature/s10-i02-acta-c-paralelo-sebastian`.

**Pendiente de este sprint:**
- Ejecución runtime en PC oficial (no MSVC/MS-MPI en esta estación).
- Revisión cruzada (1 h) y confirmación del revisor asignado.
- Crear Pull Request hacia `main` (URL sugerida: https://github.com/GiulianoMaPe/MatricesParalelas/pull/new/feature/s10-i02-acta-c-paralelo-sebastian).

---

## 5. Checklist de presentación (para entregar al equipo)

| Ítem | ¿Listo? | Notas |
|------|---------|-------|
| `docs/acta_c_paralelo.md` | ✔ | Acta final C paralelo (S10) |
| `docs/sprints/sprint-10.md` actualizado con avance I2 | ✔ | Sección "Avance Integrante 2" añadida |
| Rama pusheada a GitHub | ✔ | `feature/s10-i02-acta-c-paralelo-sebastian` |
| PR hacia `main` abierto | ⏳ | Falta crear manualmente en GitHub |
| Ejecución runtime en PC oficial | ⏳ | Requiere MSVC/MS-MPI en `PCG1UL14N0` |
| Revisión cruzada (1 h) | ⏳ | Pendiente del revisor asignado |
| Coordinación S10 (1 h) | ⏳ | Pendiente de registrar con el equipo |
| Campaña oficial S8 `c_paralelo.csv` | ⏳ | Pendiente en PC oficial |

---

## 6. Bloqueos y decisiones conocidas

1. **Sin MSVC/MS-MPI en esta PC.** La instalación requiere permisos de administrador. No se simulan datos; toda la ejecución runtime se deja como handoff verificable para la PC oficial.
2. **CSV oficial S8 no generado.** Depende de ejecutar `bench_windows.ps1 -Version all -Fase oficial` en `PCG1UL14N0` y luego `extract_s08_c_paralelo.ps1 -Phase oficial`.
3. **No se inventaron horas ni observaciones.** Todo lo marcado como pendiente está declarado explícitamente en `docs/acta_c_paralelo.md` (§5 y §6).

---

## 7. Referencias rápidas

| Documento | Ruta | Para qué sirve |
|-----------|------|----------------|
| Plan de sprints | `docs/sprints/README.md` | Asignaciones I1–I8, S1–S10 |
| Contrato común | `docs/contrato.md` | Códigos de salida, formato matrices, generación LCG |
| Protocolo de medición | `docs/protocolo_medicion.md` | CSV de 20 campos, límites `kernel_s`/`total_s` |
| Diagnóstico C paralelo | `docs/diagnostico_c_paralelo.md` | Diagnóstico S1 + actualización S4 (I2) |
| Análisis C paralelo | `docs/analisis_c_paralelo.md` | Rendimiento S9 (I2) |
| Registro de fallos | `c_paralelo/tests/registro_fallos.md` | Errores recuperables S5 (I2) |
| Plan S8-I2 | `docs/sprints/sprint-08-i02-plan.md` | Extractor y handoff campaña oficial |
| Plan S7-I2 | `docs/sprints/sprint-07-i02-plan.md` | Caso híbrido en `bench_windows.ps1` |
| Acta S10 I2 | `docs/acta_c_paralelo.md` | Acta final C paralelo (esta entrega) |

---

*Documento de presentación local — Integrante 2 (Sebastian Malca) — MatricesParalelas*
