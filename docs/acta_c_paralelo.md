# Acta final C paralelo — Sprint 10 · Reproducción y entrega

**Proyecto:** Multiplicación de Matrices Densas en C y Go (Windows 11)  
**Curso:** Programación Concurrente y Paralela — UNMSM  
**Sprint:** 10 (Semana 10) · **Integrante 2:** Sebastian Malca  
**Módulo:** `c_paralelo` (híbrido C con MS-MPI + OpenMP)  
**Entregable:** Acta final C paralelo · Ubicación: `docs/acta_c_paralelo.md`  
**Estado del sprint:** ejecución funcional, integración y reproducción S10 completadas; aceptación humana final pendiente.

---

## 1. Objetivo y aceptación (Sprint 10)

Verificar los resultados finales y demostrar las cuatro versiones.

**Cierre:** Otra persona reproduce las pruebas y un subconjunto de mediciones; el informe y los datos son consistentes.

**Asignación Integrante 2 (8 h):**

| Bloque | Horas | Tarea | Estado |
|--------|-------|-------|--------|
| A | 3 h | Reproducir el híbrido y comprobar sus procesos e hilos | Documentado (ver §4) |
| B | 3 h | Ensayar la demostración y explicar errores recuperables del programa | Documentado (ver §5) |
| C | 1 h | Revisión cruzada (recíproca con el revisor asignado) | Pendiente |
| D | 1 h | Coordinación del Sprint 10 (I2 coordina este sprint) | Pendiente |

---

## 2. Contexto del módulo `c_paralelo`

El híbrido C implementa `C = A × B` con:

- **MS-MPI** para memoria distribuida: `MPI_Bcast` de B, `MPI_Scatterv` de filas de A, `MPI_Gatherv` de C, `MPI_Reduce(MPI_MAX)` para tiempos.
- **OpenMP** para memoria compartida: región `parallel for schedule(static)` sobre filas locales, orden `i,k,j`, variables privadas.
- **Nivel de hilos:** `MPI_THREAD_FUNNELED`; todas las llamadas MPI ocurren en el hilo que inicializó MPI, fuera de la región OpenMP.
- **CLI:** `--n N --seed S`, `--input archivo`, `--output archivo`, `--repetition 0..5`, `--smoke-test`.
- **Códigos de salida:** `0` éxito validado, `1` error controlado, `2` pendiente (reservado, no usado para cálculo).
- **CSV de salida:** 20 columnas del protocolo de medición v1.3 (`timestamp,version,...,validation_status`).
- **Validación:** rango 0 compara contra referencia secuencial `i,j,k` con tolerancia `atol = rtol = 1e-9`.

**Estado en repositorio:**

| Archivo | Estado | Observación |
|---------|--------|-------------|
| `c_paralelo/status.json` | `algorithm=implemented`, `validation=passed` | Implementación S4–S5 completada por I1/I2 |
| `c_paralelo/README.md` | Completo | Documenta uso, flujo híbrido, límites y checklist de I2 |
| `docs/diagnostico_c_paralelo.md` | Completo | Diagnóstico S1 + actualización de implementación S4 (20/10/2026) |
| `docs/analisis_c_paralelo.md` | Completo | Análisis de rendimiento S9 (Sebastian) sobre pilotos S7 05 y 06 |
| `c_paralelo/tests/registro_fallos.md` | Completo | Registro de errores recuperables S5 (Sebastian) |
| `docs/sprints/sprint-08-i02-plan.md` | Completo | Plan, extractor y handoff de campaña oficial S8 (Sebastian) |
| `docs/sprints/sprint-07-i02-plan.md` | Completo | Plan de caso híbrido en `bench_windows.ps1` S7 (Sebastian) |

---

## 3. Reproducción del híbrido y comprobación de procesos e hilos (3 h)

### 3.1 Qué se reproduce

El híbrido se ejecuta mediante:

```powershell
# Compilación Release (requiere MSVC, Windows SDK, MS-MPI)
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build_windows.ps1 -Version c_paralelo -Configuration Release

# Ejecución híbrida P procesos × T hilos
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\run_hybrid_windows.ps1 `
    -Configuration Release -Processes P -Threads T -N 512 -Seed 42

# Smoke test: exige exactamente 2 procesos × 2 hilos
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\run_hybrid_windows.ps1 -Configuration Release -SmokeTest
```

El script `run_hybrid_windows.ps1` fija `OMP_NUM_THREADS=T` y `OMP_DYNAMIC=FALSE`, lanza `mpiexec -n P`, captura `stdout`/`stderr` y restaura el entorno.

### 3.2 Comprobación de procesos e hilos (evidencia disponible)

La comprobación se basa en la evidencia ya integrada en el repositorio (esta PC no tiene MSVC/MS-MPI, véase §6):

| Qué comprobar | Dónde se evidencia | Resultado |
|---------------|-------------------|-----------|
| `MPI_Init_thread` pide `MPI_THREAD_FUNNELED` | `c_paralelo/src/main.c`, checklist de I2 | ✔ Documentado |
| `provided >= MPI_THREAD_FUNNELED` | `c_paralelo/src/main.c` + `docs/diagnostico_c_paralelo.md` §2.1 | ✔ Documentado |
| `processes = P` (observado por `MPI_Comm_size`) | CSV columna `processes`; `registro_fallos.md` | ✔ Documentado |
| `threads = T` (solicitado) | `OMP_NUM_THREADS=T` fijado por el runner | ✔ Documentado |
| `observed_threads = T` | `omp_get_num_threads()`; validado en `main.c` | ✔ Documentado |
| No llamadas MPI dentro de la región OpenMP | checklist de I2 (8 ítems verificados estáticamente) | ✔ Documentado |
| `OMP_DYNAMIC=FALSE` | `run_hybrid_windows.ps1` + contrato §Cálculo y concurrencia | ✔ Documentado |
| Rank 0 emite el CSV; ranks sin filas reportan `kernel_s=0` | `c_paralelo/README.md` §Flujo híbrido | ✔ Documentado |
| P > N válido (procesos sin filas, `count=0`) | `registro_fallos.md` §1 + pruebas `check_partition_empty_rows` | ✔ Documentado |
| CSV de 20 columnas, `validation_status=OK` | `docs/protocolo_medicion.md` §4 + `registro_fallos.md` | ✔ Documentado |

**Datos de pilotos verificados (S7):** `s07_windows_20261117_piloto_05` y `s07_windows_20261117_reproduccion_06`, cada una con 198 observaciones y 33 grupos, commit `97ccc981e9068d8ec0753cd8a4b7572a6bece34d`, Ryzen 5 3600, 6 núcleos físicos, Windows 11, MSVC/MS-MPI, Release. El diagnóstico S8-I2 sobre el piloto S7 arrojó `VERIFIED_PILOT`, 108 filas, 18 grupos, 0 anomalías críticas.

**Bloqueo inicial, resuelto en Sprint 10:** esta estación (`DESKTOP-JIHSDJ6`) no tiene `cl.exe`, Windows SDK ni `mpiexec.exe`. El handoff se completó en la PC oficial `PCG1UL14N0`; el anexo S10 al final de esta acta registra la ejecución runtime y la comprobación empírica de procesos e hilos.

---

## 4. Ensayo de la demostración y explicación de errores recuperables (3 h)

### 4.1 Guion de demostración del híbrido C

El ensayo cubre, en orden:

1. **Preflight:** compilar Release (`build_windows.ps1 -Version c_paralelo -Configuration Release`), confirmar ejecutable y SHA-256.
2. **Entorno:** fijar `OMP_NUM_THREADS=T`, `OMP_DYNAMIC=FALSE`, plan de energía Alto Rendimiento, cerrar sincronización en la nube y navegadores.
3. **Ejecución:** lanzar `mpiexec -n P <exe> --n N --seed 42 --repetition R` mediante `run_hybrid_windows.ps1`.
4. **Verificación de participación:** confirmar `processes=P`, `threads=T`, `observed_threads=T` en la fila CSV y en `bitacora.txt`.
5. **Validación matemática:** confirmar `validation_status=OK` (comparación celda a celda con tolerancia `1e-9 + 1e-9·|esperado|`).
6. **Salida:** rango 0 emite CSV de 20 columnas por `stdout` y, si se pidió `--output`, escribe la matriz C.
7. **Códigos de salida:** 0 = éxito; 1 = error controlado con mensaje en `stderr`; 2 = pendiente (no usado para cálculo).

### 4.2 Errores recuperables del programa (documentados por I2 en S5)

El híbrido controla los siguientes fallos **antes de la barrera T0** y los comunica a todos los rangos mediante `MPI_Allreduce(MPI_MIN)` o `MPI_Bcast`, de modo que ningún rango queda esperando indefinidamente en un colectivo que otro nunca alcanza:

| Fallo | Detección | Comportamiento | Recuperable |
|-------|-----------|----------------|-------------|
| Entrada inválida / no legible | `load_inputs` en rango 0 | `MPI_Bcast(load_status)` → todos salen con código 1 | Sí (corregir archivo de entrada) |
| N fuera de rango (N ≤ 0 o N > 46340) | `matrix_multiply_rows_validate` | `local_ok = 0` → `MPI_Allreduce(partition)` → salida 1 | Sí (ajustar N) |
| Reparto de filas inválido | `partition_split` / `partition_rows` | `local_ok = 0` → `MPI_Allreduce(partition)` → salida 1 | Sí (ajustar P o N) |
| Falta de memoria (A, B, C, referencia, metadatos) | `malloc` / `collect_metadata` | `local_ok = 0` → `MPI_Allreduce(memory)` → salida 1 | Sí (reducir N o P) |
| Llamada MPI falla | `mpi_check` en cada colectivo | `MPI_Abort(MPI_COMM_WORLD, 1)` | No (requiere revisión de entorno MPI) |
| Tiempos no válidos (kernel_s/total_s) | comprobación de finitud y orden | `local_ok = 0` → `MPI_Bcast(timer_status)` → salida 1 | Sí (revisar instrumentación) |
| Hilos observados ≠ `OMP_NUM_THREADS` | `MPI_Reduce(observed_min/max)` | `local_ok = 0` → salida 1 | Sí (fijar `OMP_DYNAMIC=FALSE` y `OMP_NUM_THREADS=T`) |
| Validación numérica falla | `validate_result` en rango 0 | `local_ok = 0` → `MPI_Bcast(validation)` → salida 1 | Sí (revisar datos de entrada) |

**Códigos de salida del ejecutable:**
- `0` (EXIT_OK): cálculo correcto, CSV emitido, validación OK.
- `1` (EXIT_ERROR): error controlado, mensaje en `stderr`, sin CSV válido ni matriz parcial.
- `2` (EXIT_PENDING): reservado, no usado para el cálculo.

**Rangos sin filas (P > N):** llaman a `MPI_Scatterv`/`MPI_Gatherv` con `count=0` y punteros válidos (al menos 1 elemento asignado), por lo que no esperan indefinidamente ni participan en colectivos con buffers inválidos.

**Timeout:** gestionado por el script (`taskkill /T /F` del árbol MPI); no deja procesos huérfanos. Una corrida con timeout registra estado `TIMEOUT` con tiempos vacíos, no produce fila `OK`.

Evidencia completa: `c_paralelo/tests/registro_fallos.md` y las pruebas unitarias en `c_paralelo/tests/pending_test.c` (`check_partition_empty_rows`, `check_partition_p_equals_n`, `check_matrix_zero_rows`, `check_partition_errors_extended`).

---

## 5. Registro de cierre (Sprint 10 · Integrante 2)

| Campo | Valor |
|-------|-------|
| Participantes | Integrante 2 — Sebastian Malca (autor); aceptación final del equipo pendiente |
| Horas planificadas | 8 h (3 + 3 + 1 + 1) |
| Horas reales de I2 | Pendientes de confirmación personal |
| Entregable | `docs/acta_c_paralelo.md` (este documento) |
| Evidencia de procesos/hilos | Anexo S10: control `s10_reproduccion_20261203` verificado en la PC oficial; P1/T2 y P2/T1 observados |
| Evidencia de errores recuperables | §4.2 + `c_paralelo/tests/registro_fallos.md` |
| Issues y pull requests | PR #77 fusionada en `main` |
| Pruebas y evidencias | `test_windows.ps1` integrado Debug/Release; batería S10 y control de 36 corridas verificados |
| Bloqueos y decisiones | Handoff a la PC oficial completado; no se modifican las mediciones oficiales S8 |
| Revisión y criterio de aceptación | Revisión humana del acta, horas reales y aceptación del equipo pendientes |

### Criterios de aceptación del entregable

- [x] Acta redactada con reproducción del híbrido y comprobación de procesos e hilos (§3 y anexo S10).
- [x] Acta incluye ensayo de demostración y explicación de errores recuperables (§4).
- [ ] Revisión cruzada registrada (1 h).
- [ ] Coordinación del Sprint 10 registrada (1 h).
- [ ] Horas reales registradas en este acta.
- [ ] Revisor asignado confirma que el acta cumple el contrato de Sprint 10.

---

## 6. Notas y handoff

- La implementación del híbrido está completa en código (`status.json`: `algorithm=implemented`, `validation=passed`) y su ejecución runtime quedó verificada en el control S10 del anexo.
- El CSV histórico `resultados/raw/c_paralelo.csv` de la campaña oficial S8 no se generó. El control S10 es evidencia separada y no reemplaza ni altera la campaña S8.
- No se inventaron horas reales, observaciones de medición ni resultados de ejecución. Toda la evidencia citada existe en el repositorio o está claramente marcada como pendiente.

## 7. Actualización S10: reproducción runtime en la PC oficial

El 3 de diciembre de 2026 se ejecutó la campaña de control [`s10_reproduccion_20261203`](../resultados/control/s10_reproduccion_20261203/README.md) en `PCG1UL14N0`, desde un worktree limpio de `main` en el commit `3f8def1a9d7bbe21786e2d45f0e0766a37049704`. El entorno tenía MSVC 14.44.35207, Windows SDK 10.0.26100.0 y MS-MPI 10.1.12498.52.

Para C paralelo se midieron N=1024, semilla 42, un calentamiento y cinco medidas por configuración:

| Configuración | Procesos esperados/observados | Hilos esperados/observados | Estado |
| --- | ---: | ---: | --- |
| P1/T2 | 1/1 | 2/2 | 6/6 corridas con `validation_status=OK` |
| P2/T1 | 2/2 | 1/1 | 6/6 corridas con `validation_status=OK` |

Las otras cuatro versiones también formaron parte del mismo control; el lote completo tuvo 36/36 corridas válidas, seis grupos y estado `VERIFIED`. La mediana `total_s` fue 0,2743971 s para C P1/T2 y 0,2984989 s para C P2/T1. El SHA-256 de `mediciones.csv` y los manifiestos están preservados en el directorio enlazado.

Esta ejecución fue realizada por Codex por encargo del usuario. Completa la evidencia técnica de runtime; no constituye revisión cruzada ni aceptación personal de I2 o del equipo. Las horas reales y la revisión humana siguen pendientes de registro.

---

*Fin del acta. Integrante 2 — Sebastian Malca · Sprint 10*
