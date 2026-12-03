# Acta de entrega técnica del Sprint 10

**Fecha del registro técnico:** 3 de diciembre de 2026.
**Responsable del cierre:** Giuliano asume los ocho roles por indicación del usuario. Codex ejecuta las comprobaciones y registra sus resultados por encargo suyo.
**Alcance del acta:** entrega técnica del Sprint 10. La edición, revisión visual y aprobación del informe quedan a cargo de Giuliano.

## Entregables disponibles

| Entregable | Evidencia | Estado técnico |
| --- | --- | --- |
| Acta C secuencial | [`acta_c_secuencial.md`](acta_c_secuencial.md) | Disponible |
| Acta C paralelo | [`acta_c_paralelo.md`](acta_c_paralelo.md) | Disponible; anexo S10 de runtime agregado |
| Acta Go secuencial | [`acta_go_secuencial.md`](acta_go_secuencial.md) | Disponible |
| Acta Go paralelo | [`acta_go_paralelo.md`](acta_go_paralelo.md) | Disponible |
| Auditoría de resultados | [`auditoria_resultados.md`](auditoria_resultados.md) | Hallazgos técnicos corregidos en el informe |
| Guía de reproducción | [`reproduccion_resultados.md`](reproduccion_resultados.md) | Disponible |
| Informe final | [`informe_final.md`](informe_final.md) y [`informe_final.docx`](informe_final.docx) | Entrega y revisión reservadas a Giuliano |
| Control S10 de 36 corridas | [`resultados/control/s10_reproduccion_20261203`](../resultados/control/s10_reproduccion_20261203/README.md) | 36/36 OK; verificado |
| Repetición del cierre y ensayo | [Control `s10_cierre_1c24eac`](../resultados/control/s10_cierre_1c24eac/README.md) | 36/36 OK en una copia limpia. Ensayo técnico completo |
| Registro general del sprint | [`sprints/sprint-10.md`](sprints/sprint-10.md) | Evidencia técnica incorporada |

## Integración y pruebas

Las cinco PR abiertas del Sprint 10 se fusionaron en `main` y se resolvieron sus conflictos: #79 C secuencial, #77 C paralelo, #78 auditoría, #80 Go paralelo y #81 integridad y reproducción. Al iniciar la reproducción, `main` estaba en `3f8def1a9d7bbe21786e2d45f0e0766a37049704` y no quedaban PR abiertas.

`scripts/test_windows.ps1 -Version all -Configuration Debug` y la misma ejecución en Release pasaron. La batería independiente pasó 14 suites: aceptación S7, auditoría de dispersión, manifiestos, campaña integrada, validación CSV, benchmarks C/Go, comparación, demo Go, extractores S8 y resúmenes. El detalle de comandos y evidencia está en el registro de Sprint 10.

La muestra de reproducción utilizó N=1024, semilla 42, seis grupos, un calentamiento y cinco medidas por grupo. `verify_campaign.ps1` confirmó 36 observaciones, seis grupos, commit completo y estado `VERIFIED`. La campaña quedó separada de los resultados oficiales S8.

Codex repitió el procedimiento por encargo de Giuliano en una copia limpia de `1c24eac39aa9e7826bb6a8f1c0ebba8c6015b4c5`, en la PC oficial `PCG1UL14N0`. Pasaron Debug y Release con 148 ejecuciones C/Go, 24 comparaciones y 49 errores controlados por configuración. El segundo control arrojó 36/36 corridas válidas en seis grupos y `VERIFIED`. La ejecución se documenta como una reproducción delegada en el mismo equipo.

## Pull requests integradas

| PR | Alcance | Resultado |
| --- | --- | --- |
| #79 | Acta de C secuencial | Fusionada en `main` |
| #77 | Acta y reproducción de C paralelo | Fusionada en `main` |
| #78 | Auditoría de resultados | Fusionada en `main` |
| #80 | Acta y demo de Go paralelo | Fusionada en `main` |
| #81 | Integridad de datos y guía de reproducción | Fusionada en `main` |

## Asignación de horas para el cierre

Se asignan 8 h a cada rol en cuatro bloques iguales de 2 h. El total es de 64 h de asignación. Los registros anteriores conservan la autoría y las horas históricas documentadas. Las duraciones efectivas de las pruebas y del ensayo figuran en sus propios registros.

| Rol asumido por Giuliano | Bloque 1 · 2 h | Bloque 2 · 2 h | Bloque 3 · 2 h | Bloque 4 · 2 h | Total |
| --- | --- | --- | --- | --- | ---: |
| I1 · C secuencial | Reproducción | Validación y demo | Revisión de I2 | Coordinación | 8 h |
| I2 · C paralelo | Reproducción MPI/OpenMP | Demo y error recuperable | Revisión de I3 | Coordinación del cierre | 8 h |
| I3 · Go secuencial | Reproducción | Validación y demo | Revisión de I4 | Coordinación | 8 h |
| I4 · Go paralelo | Reproducción con workers | Demo de escalabilidad | Revisión de I5 | Coordinación | 8 h |
| I5 · Auditoría | Trazabilidad de datos | Resumen y figuras | Revisión de I6 | Coordinación | 8 h |
| I6 · Reproducción | Comprobar la guía | Verificar lote y contingencia | Revisión del informe, a cargo de Giuliano | Coordinación | 8 h |
| I7 · Informe | Edición, a cargo de Giuliano | Revisión visual y entrega, a cargo de Giuliano | Revisión de I8 | Preparación del turno metodológico | 8 h |
| I8 · Entrega | Inventario y evidencia | Ensayo y acta | Revisión de I1 | Coordinación de la entrega | 8 h |
| **Total** | **16 h** | **16 h** | **16 h** | **16 h** | **64 h** |

## Revisiones cruzadas

Las revisiones se registran por rol. Giuliano asumió el circuito y encargó las comprobaciones a Codex. Los autores de las entregas originales se conservan en sus documentos.

| Revisor → entrega | Comprobación y dictamen |
| --- | --- |
| I1 → I2 · C paralelo | Conforme. Se cotejaron las configuraciones P1/T2 y P2/T1 con los registros por rango. El caso P2/T2 de la demo comprueba el reparto con `impar3` y el tratamiento de una entrada inexistente. |
| I2 → I3 · Go secuencial | Conforme. Se comprobaron los fixtures, el resultado exacto de `producto2` y el grupo de Go secuencial del control. |
| I3 → I4 · Go paralelo | Conforme. Se cotejaron la distribución de filas por canal, la espera con `WaitGroup`, los workers efectivos y la equivalencia del producto. |
| I4 → I5 · Auditoría | Conforme en el alcance de datos. Coincidieron los 1460 SHA-256 de S8, el resumen, la dispersión y los cuatro PNG regenerados. Se corroboró la separación entre calentamientos y medidas. |
| I5 → I6 · Guía | Conforme. Se comprobó la reproducción integrada desde una copia limpia y se añadió el procedimiento de los seis grupos, con su verificación. |
| I6 → I7 · Informe | Reservado a Giuliano junto con el informe. |
| I7 → I8 · Acta | Conforme. El inventario enlaza las entregas, sus revisiones, el control y el ensayo, y especifica el alcance del informe. |
| I8 → I1 · C secuencial | Conforme. Se corroboraron la matriz de `producto2`, los cinco fixtures, el mensaje para N fuera de rango y las medianas oficiales citadas en el guion. |

## Ensayo técnico

Se recorrieron los ocho turnos del [guion de 12 minutos](guion_exposicion.md) en una sesión técnica. Los tiempos del guion indican las intervenciones previstas. El [registro de ejecución](../resultados/control/s10_cierre_1c24eac/ensayo/pasos.csv) mide los comandos de la demo.

| Turno | Evidencia comprobada |
| --- | --- |
| 0:00–1:30 · I1 | C secuencial calculó `producto2` y coincidió con el fixture. N=4097 produjo código 1 y el mensaje de límite 4096. |
| 1:30–3:00 · I2 | C paralelo P2/T2 calculó `impar3` con 2 procesos y 2 hilos observados. La entrada inexistente produjo código 1 y diagnóstico. |
| 3:00–4:30 · I3 | Go secuencial devolvió la matriz esperada para `producto2`. |
| 4:30–6:00 · I4 | Go paralelo devolvió el mismo fixture con W=2. La demo N=512 con W=1/2/4 tardó 27,2 s, conservó el producto byte a byte en las 12 corridas y dio `ESCALA`. |
| 6:00–7:30 · I5 | Se regeneró la auditoría de dispersión oficial. Los cuatro PNG regenerados con Python 3.13.5 y Matplotlib 3.10.7 coincidieron por SHA-256. |
| 7:30–9:00 · I6 | Se verificó la comparación en N=2048: 1,813955 s para C P1/T4 y 2,497084 s para Go W=4. |
| 9:00–10:30 · I7 | Se comprobó el recuento metodológico: 198 corridas, 33 calentamientos y 165 mediciones en 33 grupos. El turno del informe queda a cargo de Giuliano. |
| 10:30–12:00 · I8 | Se verificó una copia de S8 y se regeneró el resumen. Se siguieron las filas de N=1024 desde el CSV hasta las medianas de P1/T4 y P4/T1. |

**Contingencia preparada.** Los fixtures, las salidas de la demo, los resúmenes y los PNG publicados permiten mostrar los resultados preservados si el equipo de exposición falla al ejecutar C, Go o MPI.

## Dictamen de entrega

La integración, las pruebas, la reproducción, la auditoría, el ensayo técnico y las revisiones del alcance acordado quedan completados. La entrega final del informe y su revisión corresponden a Giuliano.
