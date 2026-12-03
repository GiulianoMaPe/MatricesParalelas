# Sprint 10 Reproducir y entregar el proyecto

Estado: cierre técnico completado el 3 de diciembre de 2026; aceptación humana del equipo pendiente. La [guía de reproducción vigente](../reproduccion_resultados.md) y los registros enlazados contienen la evidencia ejecutada.

Semana 10 · 64 horas de equipo · 8 horas por integrante

## Objetivo y aceptación

Verificar los resultados finales y demostrar las cuatro versiones.

Cierre: Otra persona reproduce las pruebas y un subconjunto de mediciones; el informe y los datos son consistentes.

## Trabajo de cada integrante

Integrante 1  Reproducir C secuencial usando solo su guía funcional (3 h). Verificar resultados y ensayar la explicación del algoritmo (3 h). Entregable: Acta final C secuencial. Ubicación: docs/acta_c_secuencial.md.

Integrante 2  Reproducir el híbrido y comprobar sus procesos e hilos (3 h). Ensayar la demostración y explicar errores recuperables del programa (3 h). Entregable: Acta final C paralelo. Ubicación: docs/acta_c_paralelo.md.

Integrante 3  Reproducir Go secuencial usando su guía funcional (3 h). Verificar resultados y ensayar la explicación del algoritmo (3 h). Entregable: Acta final Go secuencial. Ubicación: docs/acta_go_secuencial.md.

Integrante 4  Reproducir Go paralelo y comprobar sincronización y trabajadores (3 h). Ensayar la demostración de escalabilidad sin depender de tiempos exactos (3 h). Entregable: Acta final de Go paralelo. Ubicación: docs/acta_go_paralelo.md.

Integrante 5  Auditar que tablas y gráficos coincidan con resultados preservados (3 h). Revisar tolerancias, exclusiones y conclusiones numéricas finales (3 h). Entregable: Auditoría final de resultados. Ubicación: docs/auditoria_resultados.md.

Integrante 6  Auditar los scripts de pruebas y medición con los datos finales (3 h). Preparar un procedimiento de repetición de la demostración (3 h). Entregable: Guía final de reproducción de resultados. Ubicación: docs/reproduccion_resultados.md.

Integrante 7  Corregir informe y referencias después de la revisión del equipo (3 h). Comprobar que la explicación de Linux sea solo una propuesta futura (3 h). Entregable: Informe final revisado. Ubicación: docs/informe_final.docx.

Integrante 8  Comprobar que cada entregable tenga evidencia y autoría (3 h). Coordinar el ensayo completo y redactar el acta de aceptación (3 h). Entregable: Inventario final y acta de entrega. Ubicación: docs/acta_entrega.md.

Cada integrante añade 1 h de revisión cruzada y 1 h de coordinación: 8 h en total. La evidencia y observaciones se registran en docs/sprints/sprint-10.md.

## Avance Integrante 2 (Sebastian) — híbrido C

**Estado:** acta final redactada y entregada; revisión cruzada y confirmación del revisor asignado pendientes. Plan y handoff en [`docs/acta_c_paralelo.md`](../acta_c_paralelo.md).

### Entregado

- `docs/acta_c_paralelo.md`: acta final de C paralelo con la reproducción del híbrido, comprobación de procesos e hilos, guion de demostración y explicación de errores recuperables del programa.
- Evidencia citada: `c_paralelo/status.json` (`algorithm=implemented`, `validation=passed`), `c_paralelo/README.md`, `docs/diagnostico_c_paralelo.md`, `docs/analisis_c_paralelo.md`, `c_paralelo/tests/registro_fallos.md`, `docs/sprints/sprint-08-i02-plan.md`, `docs/sprints/sprint-07-i02-plan.md`.
- Pilotos S7 verificados como referencia: `s07_windows_20261117_piloto_05` y `s07_windows_20261117_reproduccion_06` (commit `97ccc98...`, 198 observaciones cada uno).

### Bloqueo inicial de entorno (resuelto en Sprint 10)

Esta PC (`DESKTOP-JIHSDJ6`) no tiene MSVC, Windows SDK ni MS-MPI, y su instalación requiere permisos de administrador no disponibles. Por tanto:

- La ejecución runtime y la comprobación de procesos e hilos se completaron en la PC oficial; véase el anexo S10 de [`acta_c_paralelo.md`](../acta_c_paralelo.md#7-actualizaci%C3%B3n-s10-reproducci%C3%B3n-runtime-en-la-pc-oficial) y el control verificado `resultados/control/s10_reproduccion_20261203`.
- El CSV histórico de C paralelo de S8 no se generó; el control S10 es evidencia separada y no reemplaza los resultados oficiales.

### Horas

| Bloque | Horas | Estado |
|--------|-------|--------|
| Reproducir híbrido y comprobar procesos e hilos | 3 h | Documentado en el acta (runtime pendiente) |
| Ensayo de demostración y errores recuperables | 3 h | Documentado en el acta |
| Revisión cruzada | 1 h | Pendiente (revisor asignado) |
| Coordinación Sprint 10 (I2 coordina) | 1 h | Pendiente |


## Registro de cierre




- Participantes y horas reales:
  - Integrante 1 (Yessly): 6 h reales documentadas (3 h de reproducción/verificación y 3 h de auditoría/redacción). Revisión cruzada y coordinación pendientes de confirmación personal.
- Issues y pull requests: PR #79 fusionada en `main`.
- Pruebas y evidencias:
  - Ejecución limpia de `scripts/test_windows.ps1 -Version c_secuencial` en Debug y Release: 11/11 errores controlados, 5/5 fixtures verificados bit a bit con `compare_results.ps1`, contratos de memoria/LCG validados y autocomprobación `--smoke-test` exitosa.
  - Corrida de verificación funcional con `--n 512 --seed 42` generando fila estándar de 20 columnas con `validation_status = OK` en host local `YESSLY-TB14G9`.
  - Auditoría de consistencia al 100 % entre `resumen_estadistico.csv` (campaña congelada `s08_oficial_integrada_03`), `docs/analisis_c_secuencial.md`, `docs/informe_final.md` y `docs/guion_exposicion.md` (medianas de 0.0237804 s en N=512, 0.2029335 s en N=1024 y 3.8167853 s en N=2048).
- Bloqueos y decisiones:
  - Se formalizó que la reproducción local en `YESSLY-TB14G9` valida reproducibilidad de la compilación, paso de tests y determinismo numérico, sin alterar las medianas oficiales congeladas obtenidas en el nodo canónico `PCG1UL14N0`.
  - Se documentó el entregable [docs/acta_c_secuencial.md](../acta_c_secuencial.md) como soporte formal de aceptación de I1.
- Revisión y criterio de aceptación: revisión cruzada y aceptación del equipo pendientes de registro.
### Registro individual · Integrante 2 (Sebastian)
- Participantes y horas reales: horas personales de I2 pendientes de confirmación.
- Issues y pull requests: PR #77 fusionada en `main`.
- Pruebas y evidencias: suite integrada y campaña de control S10 completas; 12 corridas de C paralelo validadas y procesos/hilos observados en P1/T2 y P2/T1.
- Bloqueos y decisiones: handoff de entorno completado en la PC oficial; campaña documentada en `docs/acta_c_paralelo.md` y `resultados/control/s10_reproduccion_20261203`.
- Revisión y criterio de aceptación: confirmación personal de revisión cruzada y aceptación del equipo pendientes.

## Registro individual · Integrante 5 · Fernando Saire

- **Participantes y horas:** Fernando Saire (I5). Trabajo planificado: auditar tablas/gráficos y revisar tolerancias, exclusiones y conclusiones numéricas (6 h), más revisión cruzada y coordinación (2 h). Horas reales: pendientes de confirmación.
- **Entregable:** [Auditoría final de resultados](../auditoria_resultados.md).
- **Pruebas y evidencias:** el resumen regenerado desde `resultados/raw/s08_oficial_integrada_03/mediciones.csv` coincide byte por byte con el resumen publicado. La campaña tiene 198 corridas registradas: 165 mediciones válidas y 33 calentamientos, sin filas fallidas ni exclusiones de mediciones válidas. SHA-256 de las mediciones: `AFBBBD38C4EE54C3FE8194501538CA542E19A7F5F2F62FC315B3517E960FBD58`.
- **Observaciones:** se documentan cuatro ajustes editoriales requeridos en el borrador del informe: distinguir corridas totales de mediciones válidas, corregir el máximo Go/C de las parejas paralelas, presentar el desbordamiento de caché como hipótesis no medida y matizar P1/T4 frente a P4/T1 en N=512.
- **Pruebas de figuras:** instalé Matplotlib 3.10.7 en un entorno virtual temporal con Python 3.13; regeneré las cuatro figuras y los PNG coincidieron byte por byte con los publicados.
- **Revisión y criterio de aceptación:** datos, resumen y figuras conformes; las correcciones editoriales se aplicaron al informe en S10. Horas personales y aceptación final del equipo pendientes.

## Registros individuales

#### Integrante 4 (Eva)

- **Participantes y horas reales:** Eva Moreno (I4). El plan contempla 3 h de reproducción de Go paralelo y comprobación de sincronización y trabajadores, 3 h de ensayo de la demostración de escalabilidad, 1 h de revisión cruzada a I5 (Fernando, PR #78) y 1 h de coordinación (coordina I2). Las horas reales quedan pendientes de confirmar.

- **Issues y pull requests:** rama de trabajo `feature/s10-i04-acta-go-paralelo`; [PR #80](https://github.com/GiulianoMaPe/MatricesParalelas/pull/80), fusionada en `main`.

- **Entregable:** [Acta final de Go paralelo](../acta_go_paralelo.md).
  - **Reproducción con la guía de `go_paralelo`**, en el equipo de I4 (no oficial), sobre `3272c3c`, sin cambios de producción Go respecto de la candidata. Los seis pasos terminaron con código 0: `go test`, `go vet`, `go test -race` sin carreras, la corrida larga de estabilidad 5/5 y `test_windows.ps1` en Debug y Release con 5 fixtures y 14 casos de error.
  - **Subconjunto de mediciones:** control `s10_i04_control` con el arnés oficial, 84/84 corridas, VERIFIED, y 48 filas de Go paralelo con workers efectivos y 0 críticas. Se reproducen las conclusiones C1–C4 del análisis; en particular, el kernel con W=1 es 1,47–1,53 veces más lento que el secuencial (1,48–1,49 en la PC oficial). La eficiencia es menor en esta PC: 0,66–0,76 con W=4, frente a 0,89–0,96 oficial.
  - **Demostración:** `scripts/demo_go_paralelo.ps1` comprueba el producto idéntico byte a byte entre W y `workers = gomaxprocs = W`, y da el speedup y la eficiencia como cocientes de la misma sesión. Tiene 10 pruebas y se ensayó cinco veces, todas con veredicto "ESCALA". El ensayo mostró que con N=1024 tarda más de 2 min, más que el turno de 1:30 del guion, así que el valor por defecto pasó a N=512 (27 s).
  - **Revisión cruzada a I5:** conforme. Se confirmaron sus cuatro hallazgos verificables y se añadieron tres correcciones para el informe de I7 (definición de `kernel_s` en Go paralelo, "MSVC AVX2" sin `/arch:AVX2` y rango de eficiencias).

- **Bloqueos y decisiones:**
  - La evidencia de reproducción queda en `resultados/control/s10_i04_*`, separada de los datos oficiales.
  - El umbral de la demostración es del 50 % de eficiencia, porque el 75 % falla en un equipo que sí escala.
  - Se corrigieron dos frases desactualizadas de `go_paralelo/README.md`.

- **Revisión y criterio de aceptación:** las pruebas y el control de Go paralelo están documentados; las correcciones de I7 se aplicaron en S10. Horas personales y aceptación final del equipo pendientes.

## Registro individual · I6 Gerardo · 01/12/2026

- **Participantes y horas:** Gerardo (I6). Plan: 3 h de auditoría de scripts con los datos finales, 3 h del procedimiento de repetición de la demostración, 1 h de revisión a I7 y 1 h de coordinación. **Horas reales: por confirmar por Gerardo.**
- **Issues y pull requests:** PR #81 fusionada en `main`.
- **Entregable:** [Guía final de reproducción de resultados](../reproduccion_resultados.md), redactada con asistencia de Claude. Incluye la verificación de datos sin compilar (A1–A5), las pruebas funcionales, la demostración paso a paso con plan de contingencia, la medición de control y una plantilla de registro para quien reproduzca.
- **Pruebas y evidencias:** auditoría en una PC distinta de la oficial (i3-12100F, MSVC 14.44, Go 1.27.1, sin MS-MPI Runtime), sobre un clon de `main` (`3272c3c`). Entre `97ccc98` y `main` no cambió el código de las versiones ni los scripts de prueba y medición.
  - Manifiesto S8: 1460/1460 archivos con SHA-256 igual. `verify_campaign.ps1` sobre una copia: `VERIFIED`, 198 observaciones y 33 grupos, con el mismo `data_sha256`.
  - Resumen estadístico, auditoría de dispersión y las cuatro figuras regenerados: idénticos a los publicados (las figuras, byte a byte).
  - `test_windows.ps1` en Debug y Release: código 0 en C secuencial, Go secuencial y Go paralelo (5 fixtures con `max_abs=0`; 11, 11 y 14 errores controlados). Pruebas de scripts S8/S9: 17/17, 13/13 y 21 casos.
  - C paralelo no se pudo compilar ni probar en esta PC por falta de MS-MPI Runtime. Su evidencia sigue siendo la aceptación S7/S8 en la PC oficial.
  - [Control de medición](../../resultados/control/s10_i06_reproduccion/manifiesto.json): C secuencial, Go secuencial y Go paralelo W=1/2/4 con N=512 y 1024. Son 60 filas válidas, separadas de la campaña oficial.
- **Bloqueos y decisiones:** se corrigió `tests/compare_results_test.ps1`, porque siete patrones de mensajes de error exigían espacios literales y fallaban cuando Windows PowerShell 5.1 partía stderr en varias líneas. Es el fallo registrado por I6 en S3. No cambia qué se comprueba. Los demás hallazgos (H2–H9 de la guía) se documentan sin modificar scripts que generaron evidencia publicada.
- **Coordinación:** entrego a Roberto (I8) la guía y el control para el inventario y el acta de entrega, y a Sebastián (I2), coordinador de S10, la limitación de MS-MPI para planificar la demostración del híbrido.
- **Revisión a I7 (Andrés):** el informe fue corregido en S10; confirmación personal de revisión pendiente.
- **Revisión recibida de I5:** horas y registro de revisión personal pendientes de confirmar.

## Cierre técnico de Sprint 10

El código integrado quedó en `main` en `3f8def1a9d7bbe21786e2d45f0e0766a37049704` antes de las actualizaciones documentales. Se fusionaron las cinco PR del sprint (#79, #77, #78, #80 y #81); al completar la integración no quedaron PR abiertas.

### Verificación ejecutada

- `scripts/test_windows.ps1 -Version all -Configuration Debug`: correcto para las cuatro versiones.
- `scripts/test_windows.ps1 -Version all -Configuration Release`: correcto para las cuatro versiones.
- Batería independiente: 14 suites PowerShell pasaron, incluidas aceptación S7, auditoría, manifiestos, campaña, CSV, benchmarks C/Go, comparación, demo Go, extractores S8, integridad y resúmenes.
- Resumen integrado de ambas configuraciones: 148 ejecuciones de C/Go, 24 comparaciones de resultados y 49 errores controlados.
- Campaña de control `s10_reproduccion_20261203`: 36/36 corridas con `validation_status=OK`, seis grupos, `VERIFIED`, en el commit `3f8def1a9d7bbe21786e2d45f0e0766a37049704`. SHA-256 de `mediciones.csv`: `E9B35389AC63AB894AA1146542C1247B1A42E04E1D224ED5AE852107CD4E66EE`.

El control fue ejecutado por Codex en la PC oficial y permanece separado de los datos oficiales S8. No se atribuye la ejecución, las horas ni la revisión a integrantes que no las hayan confirmado.

### Pendientes de aceptación humana

- Registrar las horas personales reales de quienes aún no las confirmaron.
- Registrar revisiones cruzadas y aceptación de cada responsable, además del ensayo conjunto de los ocho turnos.
- Hacer revisión visual del DOCX actualizado; el entorno utilizado no dispone de Word, LibreOffice ni runtime de renderizado DOCX. La validación estructural del archivo está documentada en `docs/acta_entrega.md`.
