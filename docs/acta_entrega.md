# Acta de entrega técnica del Sprint 10

**Fecha del registro técnico:** 3 de diciembre de 2026.
**Coordinación prevista:** Integrante 2.
**Inventario y aceptación previstos:** Integrante 8.
**Estado:** paquete técnico preparado y verificado; la aceptación del equipo aún no está registrada.

## Entregables disponibles

| Entregable | Evidencia | Estado técnico |
| --- | --- | --- |
| Acta C secuencial | [`acta_c_secuencial.md`](acta_c_secuencial.md) | Disponible |
| Acta C paralelo | [`acta_c_paralelo.md`](acta_c_paralelo.md) | Disponible; anexo S10 de runtime agregado |
| Acta Go secuencial | [`acta_go_secuencial.md`](acta_go_secuencial.md) | Disponible |
| Acta Go paralelo | [`acta_go_paralelo.md`](acta_go_paralelo.md) | Disponible |
| Auditoría de resultados | [`auditoria_resultados.md`](auditoria_resultados.md) | Hallazgos técnicos corregidos en el informe |
| Guía de reproducción | [`reproduccion_resultados.md`](reproduccion_resultados.md) | Disponible |
| Informe final revisado | [`informe_final.md`](informe_final.md) y [`informe_final.docx`](informe_final.docx) | Correcciones técnicas aplicadas; revisión visual del DOCX pendiente |
| Control S10 de 36 corridas | [`resultados/control/s10_reproduccion_20261203`](../resultados/control/s10_reproduccion_20261203/README.md) | 36/36 OK; verificado |
| Registro general del sprint | [`sprints/sprint-10.md`](sprints/sprint-10.md) | Evidencia técnica incorporada |

## Integración y pruebas

Las cinco PR abiertas del Sprint 10 se fusionaron en `main` y se resolvieron sus conflictos: #79 C secuencial, #77 C paralelo, #78 auditoría, #80 Go paralelo y #81 integridad y reproducción. Al iniciar la reproducción, `main` estaba en `3f8def1a9d7bbe21786e2d45f0e0766a37049704` y no quedaban PR abiertas.

`scripts/test_windows.ps1 -Version all -Configuration Debug` y la misma ejecución en Release pasaron. La batería independiente pasó 14 suites: aceptación S7, auditoría de dispersión, manifiestos, campaña integrada, validación CSV, benchmarks C/Go, comparación, demo Go, extractores S8 y resúmenes. El detalle de comandos y evidencia está en el registro de Sprint 10.

La muestra de reproducción utilizó N=1024, semilla 42, seis grupos, un calentamiento y cinco medidas por grupo. `verify_campaign.ps1` confirmó 36 observaciones, seis grupos, commit completo y estado `VERIFIED`. La campaña quedó separada de los resultados oficiales S8.

## Pull requests integradas

| PR | Alcance | Resultado |
| --- | --- | --- |
| #79 | Acta de C secuencial | Fusionada en `main` |
| #77 | Acta y reproducción de C paralelo | Fusionada en `main` |
| #78 | Auditoría de resultados | Fusionada en `main` |
| #80 | Acta y demo de Go paralelo | Fusionada en `main` |
| #81 | Integridad de datos y guía de reproducción | Fusionada en `main` |

## Aceptación del equipo pendiente

Los resultados técnicos no sustituyen la participación de los integrantes. Antes de marcar el Sprint 10 como aceptado, el equipo debe registrar las horas reales, las revisiones cruzadas asignadas y la aceptación de cada acta. También debe realizar el ensayo conjunto de los ocho turnos y registrar el resultado. El operador del control S10 fue Codex; la ejecución no se atribuye a otra persona del equipo.

La revisión visual del DOCX también queda pendiente porque este entorno no dispone de Microsoft Word, LibreOffice ni del runtime de renderizado requerido. El OOXML y el texto actualizado se validaron estructuralmente; falta inspeccionar el documento renderizado antes de aprobar la copia de entrega.
