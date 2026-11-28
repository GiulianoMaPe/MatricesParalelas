# Diez sprints, ocho integrantes

Los archivos sprint-01.md a sprint-10.md registran el plan de desarrollo:
dos subtareas de 3 h por integrante, 1 h de revisión y 1 h de coordinación por semana.
Son 8 h/persona/sprint, 64 h/equipo/sprint, 80 h/persona y 640 h/equipo en total.
La preparación técnica previa del responsable queda fuera de estas 640 horas.
Las horas son estimaciones; registrar horas reales y reajustar alcance. Las fechas
se asignarán al acordar la semana de inicio. Las esperas de mediciones consumen
tiempo de máquina y no necesariamente horas activas.

Los identificadores corresponden a los registros existentes de docs/entorno/:

| Identificador | Integrante |
| --- | --- |
| I1 | Yessly |
| I2 | Sebastian |
| I3 | Giuliano |
| I4 | Eva |
| I5 | Fernando |
| I6 | Gerardo |
| I7 | Andres |
| I8 | Roberto |

I1 revisa I2,
I2 revisa I3, hasta I8 que revisa I1. Coordina I1 en S1, I2 en S2, etc.; I1 en S9
e I2 en S10. Cada issue debe tener objetivo, entregable y criterio de aceptación.

| Sprint | Resultado esperado |
| --- | --- |
| 1 | Diagnóstico funcional y requisitos de las cuatro versiones |
| 2 | Interfaces y casos de prueba revisados y completados |
| 3 | Referencias secuenciales correctas |
| 4 | MPI/OpenMP y workers Go correctos |
| 5 | Validación integral y manejo de errores |
| 6 | Optimización con evidencia y estabilidad |
| 7 | Cerrado el 17/11/2026; piloto y reproducción aceptados por el responsable |
| 8 | Campaña oficial con datos completos |
| 9 | Análisis, gráficos e informe |
| 10 | Reproducción y entrega |

Cada sprint depende del anterior; S1 parte de la base recibida. Días 1 y 2:
acuerdos y avance inicial; días 3 y 4: desarrollo y pruebas; día 5: revisión y cierre.
Si una tarea ya está completa, sustituirla por revisión funcional, casos límite o
documentación del mismo módulo. No duplicar trabajo previo para cumplir la lista.

## Entregables y rutas pendientes

Los documentos de cada sprint incluyen las ocho asignaciones y sus ubicaciones
exactas. Los archivos siguientes se completan o crean durante el plan; que aún no
existan los futuros entregables no significa que falte instalar herramientas.

| Sprint | Rutas clave |
| --- | --- |
| S1 | `docs/diagnostico_c_secuencial.md`, `docs/diagnostico_c_paralelo.md`, `docs/diagnostico_go_secuencial.md`, `docs/diagnostico_go_paralelo.md`, `docs/requisitos.md` |
| S1–S2 | `docs/formato_datos.md`, `docs/protocolo_medicion.md`, `tests/fixtures/` |
| S2 | `docs/arquitectura.md`, `docs/bibliografia.md` |
| S3 | Núcleos secuenciales, generadores, `scripts/compare_results.ps1`, `docs/validacion_secuencial.md` |
| S4–S5 | Núcleos paralelos, equivalencia y validación integral |
| S6 | Optimización, memoria y equidad algorítmica |
| S7 | Ampliar `scripts/bench_windows.ps1`, crear `scripts/summarize_results.ps1`, guardar `resultados/piloto/` y documentar `docs/campana.md` |
| S8–S10 | Datos oficiales, análisis, informe y actas de reproducción y entrega |

## Cierre y evidencias

El cierre de cada sprint exige que cada entregable cumpla el contrato, pase sus
pruebas y otra persona lo revise. Conservar evidencias individuales
en `sprint-NN.md`. Una prueba de instalación no valida un algoritmo ni cierra S1;
el nuevo S1 exige diagnósticos funcionales, pendientes priorizados y casos de
referencia comprobados. No aceptar tiempos con salidas matemáticas incorrectas.

Al 28/10/2026, el [Sprint 4](sprint-04.md) tiene su cierre técnico completado
sobre `main` (`2f22e3a`): ocho entregables integrados y equivalencia funcional
comprobada en las cuatro versiones. El acta consolida 8 h por integrante
(24 h declaradas y 40 h estimadas) e identifica las cuatro revisiones personales
que faltan para completar el cierre administrativo. La validación
integral y el manejo de errores se completaron en [Sprint 5](sprint-05.md).

Al 05/11/2026, S5 tiene el cierre técnico completado: siete PR integrados y
batería común ampliada durante el cierre para completar la asignación de I6.
Debug y Release pasan en las cuatro versiones, incluidos 98 errores controlados
y 296 invocaciones de compatibilidad C/Go entre ambas configuraciones. El
responsable confirmó 8 h reales por integrante (64 h); el acta reconstruye el
desglose e identifica cuatro conformidades personales aún pendientes:
I3→I4, I5→I6, I6→I7 e I8→I1. S6 parte de esta base para optimizar con evidencia.

Al 12/11/2026, S6 completa la aceptación Windows y la integración de las
entregas I4/I7/I8, conservando la evidencia Linux por separado. La revisión de
este cierre fue encargada expresamente a Codex por el responsable como excepción
al flujo de revisión humana. El [acta S6](sprint-06.md) enlaza corridas originales,
comparativas, memoria por rank, regresión, decisiones y horas realmente declaradas.
La fijación del algoritmo no sustituye el piloto ni la congelación experimental S7.


Al 17/11/2026, S7 quedó cerrado con aceptación del responsable. Dispone de
integración técnica, cuatro casos, campaña alternada, análisis y verificación.
Los dos lotes finales nativos Windows registraron 198 observaciones OK y 33
grupos completos cada uno, con la misma candidata limpia
`97ccc981e9068d8ec0753cd8a4b7572a6bece34d` y binarios. La reserva de S8 es
provisional para el 18/11/2026, 09:00–12:00 (Lima). Véase [acta S7](sprint-07.md).

El [acta S8](sprint-08.md) registra la campaña oficial integrada: 198 corridas válidas, 33 grupos, auditoría y congelación de los datos crudos. El resumen se calcula con las referencias de la misma campaña.

El [acta S9](sprint-09.md) registra la integración de análisis, gráficos y
guion, junto con 64 h consolidadas. El informe del equipo quedó revisado y
aceptado con la portada institucional, las siete tablas y las cuatro figuras.
