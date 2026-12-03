# Acta final de Go paralelo — Sprint 10

**Responsable:** Eva Moreno (Integrante 4)
**Fecha:** 30/11/2026
**Equipo de reproducción:** `FLDSMDFR`, que **no es la PC oficial**: AMD Ryzen 7 3700X (8 núcleos físicos, 16 lógicos), Windows 11 Pro build 26200, plan AMD Ryzen Balanced con AC, Go 1.27.1 windows/amd64 y TDM-GCC 10.3.0 para `-race`
**Código:** `main` en `3272c3cd649381c21e47e9a3bd1b34fe2c1073dc`. Entre la candidata congelada `97ccc98` y este commit no cambió ningún archivo de producción de `go_paralelo` ni de `go_secuencial` (`git diff --stat 97ccc98 3272c3c -- go_*/*.go ':!*_test.go'` está vacío).

## 1. Objetivo y resultado

El Sprint 10 pide reproducir Go paralelo, comprobar su sincronización y sus trabajadores, y ensayar una demostración de escalabilidad que no dependa de tiempos exactos.

| Criterio | Resultado |
| --- | --- |
| Reproducir con la guía funcional ([`go_paralelo/README.md`](../go_paralelo/README.md)) | **Conforme.** Los seis pasos de la guía terminaron con código 0 (§3). |
| Sincronización y trabajadores | **Conforme.** Sin carreras, sin fugas de goroutines y sin bloqueos; producto idéntico bit a bit para cualquier W; `workers = gomaxprocs = GOMAXPROCS` del hijo = W en las 48 corridas del control (§4). |
| Subconjunto de mediciones | **Conforme en forma, no en magnitud.** Las conclusiones C1–C4 del [análisis](analisis_go_paralelo.md) se reproducen; la eficiencia es menor en esta PC (§5). |
| Demostración sin tiempos exactos | **Lista.** [`scripts/demo_go_paralelo.ps1`](../scripts/demo_go_paralelo.ps1), con 10 pruebas, cinco ensayos con veredicto "ESCALA" y 27 s con N=512 (§6). |

Ningún dato de esta acta sustituye ni se combina con los CSV oficiales de `resultados/raw/`. La evidencia está en `resultados/control/s10_i04_*`, separada como control.

## 2. Qué se demuestra del módulo

- **Pool acotado de W goroutines.** Un canal `chan Task` con capacidad W recibe exactamente W bloques contiguos de `ceil(N/W)` filas; el productor los envía y cierra el canal una sola vez.
- **Propiedad de filas.** Cada fila de C la escribe un único worker, en orden `i,k,j`. No hay mutex por celda; A y B son de solo lectura.
- **Espera.** `sync.WaitGroup`: `Add(W)` antes de lanzar, `defer Done()` en cada worker y `Wait()` en el coordinador. Cada worker escribe su tiempo en su propio slot antes de `Done`, y el coordinador lo lee después de `Wait`.
- **Medición.** `kernel_s` es el **máximo** de los tiempos acumulados por worker (protocolo §3.2); `total_s` incluye el vaciado de C, el canal, el pool, el despacho, el cierre y la espera.

## 3. Reproducción con la guía funcional

Se ejecutaron, en el orden de la guía, sus seis órdenes; los logs completos están en [`resultados/control/s10_i04_reproduccion/`](../resultados/control/s10_i04_reproduccion/).

| Paso | Orden | Resultado |
| --- | --- | --- |
| 1 | `go test -count=1 -timeout=60s ./...` | código 0 (5,0 s) |
| 2 | `go vet ./...` | código 0, sin avisos |
| 3 | `go test -race -count=1 -timeout=120s ./...` | código 0 (43,7 s), sin carreras |
| 4 | `go test -run 'LongRepetitions\|NoGoroutineLeak\|Terminates' -count=5 -timeout 20m ./...` | código 0; 5/5 en cada una de las tres pruebas |
| 5 | `test_windows.ps1 -Version go_paralelo -Configuration Debug` | código 0; 5 fixtures, workers>filas, CSV y 14 casos de error |
| 6 | `test_windows.ps1 -Version go_paralelo -Configuration Release` | código 0; ídem |

**Observaciones sobre la guía.** Es suficiente para reproducir, pero tenía dos frases desactualizadas, que se corrigen en este sprint:
- decía que `status.json` "no habilita campañas", y hoy declara `validation=passed` y la campaña S8 está cerrada;
- remitía las revisiones pendientes al Sprint 4.

Para `-race` hay que definir `CGO_ENABLED=1` y `CC` con un compilador C; la guía lo menciona, pero sin un ejemplo.

## 4. Sincronización y trabajadores

| Comprobación | Evidencia | Resultado |
| --- | --- | --- |
| Ausencia de carreras | `go test -race` (paso 3) | Sin advertencias del detector |
| Cada fila, un solo escritor | `TestRowBlockCoverage`, `TestWorkerRowOwnership`, `TestMultiplyBlockWritesOnlyOwnedRows` | Pasan |
| La espera cubre a todos los workers | `TestLongRepetitionsBitwiseStable` (paso 4): unos 20 600 productos por corrida, idénticos bit a bit a W=1 | 5/5 |
| Sin fugas de goroutines | `TestKernelNoGoroutineLeak` | 5/5 |
| Un bloqueo falla, no se cuelga | `TestKernelTerminatesUnderDeadline`, con `GOMAXPROCS` 1 y 2 | 5/5 |
| Más workers que filas | Fixtures con workers>filas (pasos 5 y 6) | Conforme |
| Trabajadores efectivos en mediciones reales | [`extract_s08_go_paralelo.ps1`](../scripts/extract_s08_go_paralelo.ps1) sobre el control: `--workers`, `workers`, `gomaxprocs` y `GOMAXPROCS` del hijo | 48/48 filas, 0 críticas |
| Producto idéntico entre W en el ejecutable | `demo_go_paralelo.ps1`: un solo SHA-256 de salida en las 12–16 corridas de cada ensayo | Conforme |

## 5. Subconjunto de mediciones (control no oficial)

- **Campaña:** [`resultados/control/s10_i04_control/`](../resultados/control/s10_i04_control/README.md), con el arnés oficial en fase piloto y árbol limpio.
- **Comando:** `bench_windows.ps1 -Fase piloto -NList 512,1024 -Configurations P1_T1 -CampaignId s10_i04_control -OutputRoot resultados\control -TimeoutSeconds 600`.
- **Diseño:** N=512 y 1024, semilla 42, y la serie de workers del protocolo para 8 núcleos (W=1/2/4/8), con 1 calentamiento y 5 medidas.
- **Resultado:** 84/84 corridas en 346,9 s, COMPLETE. `verify_campaign.ps1` dio VERIFIED con 84 observaciones y 14 grupos.
- **Análisis:** [`analisis_go_paralelo.ps1`](../scripts/analisis_go_paralelo.ps1), con el mismo método que el análisis del S9, generó [`analisis_go_paralelo_control.csv`](../resultados/control/s10_i04_control/analisis_go_paralelo_control.csv).

| N | W | S(W1) oficial | S(W1) control | S(seq) oficial | S(seq) control | kernel W/seq oficial | kernel W/seq control |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 512 | 1 | 1,00 | 1,00 | 0,68 | 0,68 | 1,48 | 1,47 |
| 512 | 2 | 1,98 | 1,82 | 1,34 | 1,23 | | |
| 512 | 4 | 3,85 | 3,04 | 2,60 | 2,06 | | |
| 512 | 8 | no medido | 5,24 | no medido | 3,55 | | |
| 1024 | 1 | 1,00 | 1,00 | 0,67 | 0,65 | 1,49 | 1,53 |
| 1024 | 2 | 1,96 | 1,68 | 1,32 | 1,09 | | |
| 1024 | 4 | 3,56 | 2,64 | 2,39 | 1,72 | | |
| 1024 | 8 | no medido | 4,62 | no medido | 3,01 | | |

*"Oficial" es `s08_oficial_integrada_03` en `PCG1UL14N0`; "control" es este equipo. W=8 solo existe en el control, porque la PC oficial tiene 6 núcleos físicos. Cada speedup usa referencias de su propia campaña.*

**Qué se reproduce:**
- **C1:** el speedup crece con W en todos los casos.
- **C2:** S(seq) es menor que S(W1), y con W=1 Go paralelo es más lento que el secuencial (0,65–0,68).
- **C3:** el kernel de W=1 es 1,47–1,53 veces más lento que el secuencial (1,48–1,49 en la PC oficial). Es el mismo efecto de la firma con punteros, ahora en una segunda PC con otro modelo de procesador.
- **C4:** `total_s − kernel_s` vuelve a salir en múltiplos de ~0,5 ms (0, 0,0005 y 0,0010 s) y es del mismo orden que en el secuencial.

**Qué no se reproduce:**
- **La eficiencia es menor en esta PC.** Frente a W=1 queda en 0,66–0,76 con W=4 (0,89–0,96 oficial) y la inflación de trabajo, en 1,31–1,52 (1,04–1,12 oficial). Ya en S6 se había visto que el reparto estático rinde menos en esta PC con W=4.
- **No se atribuye la diferencia a una causa.** No se midieron frecuencias, caché ni la ubicación de los hilos.

Por eso la demostración usa un criterio relativo con margen y no compara valores absolutos.

## 6. Ensayo de la demostración

### 6.1 Herramienta

[`scripts/demo_go_paralelo.ps1`](../scripts/demo_go_paralelo.ps1) ejecuta el binario Release con la misma matriz para cada W (1 calentamiento y 3 medidas por defecto) y muestra:
1. que el producto es idéntico byte a byte en todas las corridas, lo que prueba la propiedad de filas y la espera completa;
2. que `workers = gomaxprocs = W`;
3. el speedup frente a W=1 y la eficiencia, que son **cocientes** de la misma sesión y no tiempos absolutos.

**Veredicto "ESCALA":** el speedup crece con W y la eficiencia es de al menos el 50 % (`-MinEfficiency`). El umbral se fijó con el control: en esta PC la eficiencia con W=4 fue de 0,66, así que exigir el 75 % habría hecho fallar la demostración en un equipo que sí escala.

**Códigos de salida:** 1 si falla la corrección o los trabajadores; 2 solo con `-Strict` cuando no escala. [`tests/demo_go_paralelo_test.ps1`](../tests/demo_go_paralelo_test.ps1) cubre 10 casos (9 con ejecutable falso y 1 real), entre ellos producto distinto por W, `gomaxprocs` no efectivo y falta de escalado.

### 6.2 Ensayos (`resultados/control/s10_i04_ensayo/`)

| Ensayo | N | W | Speedup frente a W=1 | Eficiencia mínima | Veredicto | Duración |
| --- | ---: | --- | --- | ---: | --- | ---: |
| 1 | 1024 | 1,2,4 | 1,60 · 2,91 | 0,73 | ESCALA | 137 s |
| 2 | 1024 | 1,2,4 | 1,71 · 2,70 | 0,67 | ESCALA | 135 s |
| 3 | 1024 | 1,2,4,8 | 1,72 · 2,72 · 4,81 | 0,60 | ESCALA | 178 s |
| 4 | 512 | 1,2,4 | 1,36 · 2,47 | 0,62 | ESCALA | 27 s |
| 5 | 512 | 1,2,4 | 1,86 · 2,45 | 0,61 | ESCALA | 27 s |

**Hallazgo del ensayo:** con N=1024 la demostración tarda más de 2 minutos, que no caben en el turno de 1:30 del [guion](guion_exposicion.md). Cada corrida valida su producto contra una referencia secuencial `i,j,k`, más lenta que el kernel. Por eso el valor por defecto pasó a **N=512 (27 s)**. Los ensayos 4 y 5 muestran por qué no conviene depender de tiempos exactos: el speedup con W=2 varió de 1,36 a 1,86 entre sesiones, y el veredicto se mantuvo.

### 6.3 Guion del turno de I4 (4:30–6:00)

1. **0:00** — Lanzar `powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\demo_go_paralelo.ps1` y, mientras corre (unos 27 s), explicar el canal de tareas, la propiedad de cada fila y la espera con `WaitGroup` (§2).
2. **0:30** — Leer la línea "producto idéntico byte a byte" y `workers=gomaxprocs=W`: la sincronización es correcta y el paralelismo pedido es el efectivo.
3. **0:45** — Leer la tabla de cocientes y el veredicto. Aclarar que los números del aula dependen del equipo y que **las cifras oficiales son las de la campaña**: con W=4, speedup de 2,39–2,60 frente a Go secuencial y de 3,55–3,85 frente a W=1 ([análisis](analisis_go_paralelo.md)).
4. **1:10** — Explicar que W=1 es más lento que el secuencial por la firma con punteros del kernel, un detalle de implementación estudiado en laboratorio, y no por el canal.

**Plan B**, si el equipo del aula no tiene Go ni el binario compilado: mostrar la [tabla oficial](../resultados/resumen/s09_i04_go_paralelo/analisis_go_paralelo.csv) y los ensayos preservados de esta acta.

## 7. Revisión cruzada de I4 a I5 (PR #78, auditoría final de resultados)

Se revisó [`docs/auditoria_resultados.md`](https://github.com/GiulianoMaPe/MatricesParalelas/blob/feature/s10-i05-auditoria-resultados/docs/auditoria_resultados.md) de Fernando y se comprobaron de forma independiente sus afirmaciones verificables.

| Afirmación de I5 | Comprobación de I4 | Resultado |
| --- | --- | --- |
| El resumen regenerado coincide byte a byte con el publicado | `summarize_results.ps1` sobre `s08_oficial_integrada_03`, con comparación de SHA-256 | Confirmado |
| Cociente Go/C paralelo de 1,11–2,40, no de 1,11–3,80 | Cálculo de las 18 parejas con igual presupuesto: mínimo 1,11 (P4/T1, N=2048), máximo 2,40 (P1/T1, N=1024); 3,80 es el secuencial con N=512 | Confirmado |
| Tres grupos con IQR/mediana > 10 % | C paralelo P1/T4 con N=512 (12,1 %) y N=1024 (15,4 %), y C secuencial con N=1024 (10,1 %) | Confirmado |
| El informe llama "ejecuciones válidas" a 198 corridas | `docs/informe_final.md`, línea 25 | Confirmado |

La auditoría no revisa la sección de Go paralelo del informe. I4 la cotejó con el [análisis](analisis_go_paralelo.md): la tabla 4.4 y los speedups coinciden. Además encontró **tres correcciones para I7** en `docs/informe_final.md`:
1. **Línea 267:** decía que en Go paralelo `kernel_s` medía el tiempo acumulado de las goroutines. Se corrigió a **máximo** de los acumulados por worker, según el protocolo.
2. **Línea 234:** atribuía las diferencias a "MSVC AVX2", aunque `build_windows.ps1` compila con `/O2` sin `/arch:AVX2` y la vectorización no se midió. Se quitó la atribución a AVX2 y el informe dejó las diferencias de código generado como no aisladas.
3. **Línea 201:** daba "eficiencias relativas entre 88 % y 96 %", pero los valores son 0,887–0,990. Se corrigió a 89–99 %.

**Dictamen:** la auditoría de I5 es **conforme**; sus hallazgos son correctos y reproducibles. Las tres correcciones de I4 (kernel_s, opciones SIMD y eficiencia) y las cuatro de I5 (conteo, Go/C, caché y P1/T4 frente a P4/T1) se aplicaron en la revisión técnica S10 de `docs/informe_final.md` y `docs/informe_final.docx`. La aceptación del equipo queda pendiente.

## 8. Registro de cierre (Sprint 10 · I4)

- **Horas:** el plan contempla 3 h de reproducción, 3 h de ensayo, 1 h de revisión cruzada a I5 y 1 h de coordinación (en S10 coordina I2). Las horas reales quedan pendientes de confirmación personal.
- **Pruebas nuevas:** `tests/demo_go_paralelo_test.ps1` 10/10. El script de análisis acepta `-CampaignRoot` para analizar controles, sin cambiar la tabla oficial del S9: el contenido es idéntico y solo se observaron diferencias de fin de línea por `core.autocrlf`.
- **Cierre actual:** Giuliano asume I4 y encarga la revisión técnica de I3. El dictamen, el ensayo y la asignación de 8 h para I4 quedan en el [acta de entrega](acta_entrega.md). Giuliano se encarga del informe final.
