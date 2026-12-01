# Sprint 10 Reproducir y entregar el proyecto

Estado: pendiente de ejecución y revisión por el equipo. Plan de desarrollo de la [guía vigente](../guia-extraida.txt); no es evidencia de tareas realizadas.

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

## Registro de cierre

- Participantes y horas reales: pendiente.
- Issues y pull requests: pendiente.
- Pruebas y evidencias: pendiente.
- Bloqueos y decisiones: pendiente.
- Revision y criterio de aceptacion: pendiente.

## Registro individual · I6 Gerardo · 01/12/2026

- **Participantes y horas:** Gerardo (I6). Plan: 3 h de auditoría de scripts con los datos finales, 3 h del procedimiento de repetición de la demostración, 1 h de revisión a I7 y 1 h de coordinación. **Horas reales: por confirmar por Gerardo.**
- **Issues y pull requests:** pendiente de abrir el PR del entregable.
- **Entregable:** [Guía final de reproducción de resultados](../reproduccion_resultados.md), redactada con asistencia de Claude. Incluye la verificación de datos sin compilar (A1–A5), las pruebas funcionales, la demostración paso a paso con plan de contingencia, la medición de control y una plantilla de registro para quien reproduzca.
- **Pruebas y evidencias:** auditoría en una PC distinta de la oficial (i3-12100F, MSVC 14.44, Go 1.27.1, sin MS-MPI Runtime), sobre un clon de `main` (`3272c3c`). Entre `97ccc98` y `main` no cambió el código de las versiones ni los scripts de prueba y medición.
  - Manifiesto S8: 1460/1460 archivos con SHA-256 igual. `verify_campaign.ps1` sobre una copia: `VERIFIED`, 198 observaciones y 33 grupos, con el mismo `data_sha256`.
  - Resumen estadístico, auditoría de dispersión y las cuatro figuras regenerados: idénticos a los publicados (las figuras, byte a byte).
  - `test_windows.ps1` en Debug y Release: código 0 en C secuencial, Go secuencial y Go paralelo (5 fixtures con `max_abs=0`; 11, 11 y 14 errores controlados). Pruebas de scripts S8/S9: 17/17, 13/13 y 21 casos.
  - C paralelo no se pudo compilar ni probar en esta PC por falta de MS-MPI Runtime. Su evidencia sigue siendo la aceptación S7/S8 en la PC oficial.
  - [Control de medición](../../resultados/control/s10_i06_reproduccion/manifiesto.json): C secuencial, Go secuencial y Go paralelo W=1/2/4 con N=512 y 1024. Son 60 filas válidas, separadas de la campaña oficial.
- **Bloqueos y decisiones:** se corrigió `tests/compare_results_test.ps1`, porque siete patrones de mensajes de error exigían espacios literales y fallaban cuando Windows PowerShell 5.1 partía stderr en varias líneas. Es el fallo registrado por I6 en S3. No cambia qué se comprueba. Los demás hallazgos (H2–H9 de la guía) se documentan sin modificar scripts que generaron evidencia publicada.
- **Coordinación:** entrego a Roberto (I8) la guía y el control para el inventario y el acta de entrega, y a Sebastián (I2), coordinador de S10, la limitación de MS-MPI para planificar la demostración del híbrido.
- **Revisión a I7 (Andrés):** pendiente hasta que publique `docs/informe_final.docx` revisado en S10.
- **Revisión recibida de I5:** pendiente de Fernando (I5).
