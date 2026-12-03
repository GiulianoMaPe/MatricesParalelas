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

## Avance Integrante 2 (Sebastian) — híbrido C

**Estado:** acta final redactada y entregada; revisión cruzada y confirmación del revisor asignado pendientes. Plan y handoff en [`docs/acta_c_paralelo.md`](../acta_c_paralelo.md).

### Entregado

- `docs/acta_c_paralelo.md`: acta final de C paralelo con la reproducción del híbrido, comprobación de procesos e hilos, guion de demostración y explicación de errores recuperables del programa.
- Evidencia citada: `c_paralelo/status.json` (`algorithm=implemented`, `validation=passed`), `c_paralelo/README.md`, `docs/diagnostico_c_paralelo.md`, `docs/analisis_c_paralelo.md`, `c_paralelo/tests/registro_fallos.md`, `docs/sprints/sprint-08-i02-plan.md`, `docs/sprints/sprint-07-i02-plan.md`.
- Pilotos S7 verificados como referencia: `s07_windows_20261117_piloto_05` y `s07_windows_20261117_reproduccion_06` (commit `97ccc98...`, 198 observaciones cada uno).

### Pendiente (bloqueo de entorno)

Esta PC (`DESKTOP-JIHSDJ6`) no tiene MSVC, Windows SDK ni MS-MPI, y su instalación requiere permisos de administrador no disponibles. Por tanto:

- La **ejecución runtime** del híbrido y la comprobación empírica de procesos e hilos quedan pendientes en la PC oficial (`PCG1UL14N0`, Ryzen 5 3600, MSVC 14.44, Windows SDK 10.0.26100, MS-MPI 10.1.12498.52). Procedimiento exacto en `docs/sprints/sprint-08-i02-plan.md` §5.3.
- El CSV oficial de campaña S8 (`resultados/raw/c_paralelo.csv`) no se generó; depende de la PC oficial.

### Horas

| Bloque | Horas | Estado |
|--------|-------|--------|
| Reproducir híbrido y comprobar procesos e hilos | 3 h | Documentado en el acta (runtime pendiente) |
| Ensayo de demostración y errores recuperables | 3 h | Documentado en el acta |
| Revisión cruzada | 1 h | Pendiente (revisor asignado) |
| Coordinación Sprint 10 (I2 coordina) | 1 h | Pendiente |


## Registro de cierre


- Participantes y horas reales:
  - Integrante 1 (Yessly): 6 h reales (3 h de reproducción y verificación funcional de C secuencial usando solo su guía funcional + 3 h de verificación de consistencia con el informe final, síntesis técnica del algoritmo para el ensayo de exposición y redacción de `docs/acta_c_secuencial.md`). Revisión cruzada (1 h) y coordinación (1 h) pendientes para completar las 8 h del sprint.
- Issues y pull requests: pendiente (PR de la rama `feature/s10-i01-acta-c-secuencial` a `main`).
- Pruebas y evidencias:
  - Ejecución limpia de `scripts/test_windows.ps1 -Version c_secuencial` en Debug y Release: 11/11 errores controlados, 5/5 fixtures verificados bit a bit con `compare_results.ps1`, contratos de memoria/LCG validados y autocomprobación `--smoke-test` exitosa.
  - Corrida de verificación funcional con `--n 512 --seed 42` generando fila estándar de 20 columnas con `validation_status = OK` en host local `YESSLY-TB14G9`.
  - Auditoría de consistencia al 100 % entre `resumen_estadistico.csv` (campaña congelada `s08_oficial_integrada_03`), `docs/analisis_c_secuencial.md`, `docs/informe_final.md` y `docs/guion_exposicion.md` (medianas de 0.0237804 s en N=512, 0.2029335 s en N=1024 y 3.8167853 s en N=2048).
- Bloqueos y decisiones:
  - Se formalizó que la reproducción local en `YESSLY-TB14G9` valida reproducibilidad de la compilación, paso de tests y determinismo numérico, sin alterar las medianas oficiales congeladas obtenidas en el nodo canónico `PCG1UL14N0`.
  - Se documentó el entregable [docs/acta_c_secuencial.md](../acta_c_secuencial.md) como soporte formal de aceptación de I1.
- Revision y criterio de aceptacion: pendiente (revisión cruzada recíproca con el revisor asignado).
### Registro individual · Integrante 2 (Sebastian)
- Participantes y horas reales: pendiente (I2: 6 h documentadas, 2 h de revisión/coordinación pendientes).
- Issues y pull requests: pendiente (PR de esta rama a `main`).
- Pruebas y evidencias: pendiente (ejecución runtime en PC oficial).
- Bloqueos y decisiones: falta MSVC/MS-MPI en esta PC; no se simulan datos; handoff a PC oficial.
- Revision y criterio de aceptacion: pendiente (revisión cruzada del revisor asignado sobre `docs/acta_c_paralelo.md`).

## Registro individual · Integrante 5 · Fernando Saire

- **Participantes y horas:** Fernando Saire (I5). Trabajo planificado: auditar tablas/gráficos y revisar tolerancias, exclusiones y conclusiones numéricas (6 h), más revisión cruzada y coordinación (2 h). Horas reales: pendientes de confirmación.
- **Entregable:** [Auditoría final de resultados](../auditoria_resultados.md).
- **Pruebas y evidencias:** el resumen regenerado desde `resultados/raw/s08_oficial_integrada_03/mediciones.csv` coincide byte por byte con el resumen publicado. La campaña tiene 198 corridas registradas: 165 mediciones válidas y 33 calentamientos, sin filas fallidas ni exclusiones de mediciones válidas. SHA-256 de las mediciones: `AFBBBD38C4EE54C3FE8194501538CA542E19A7F5F2F62FC315B3517E960FBD58`.
- **Observaciones:** se documentan cuatro ajustes editoriales requeridos en el borrador del informe: distinguir corridas totales de mediciones válidas, corregir el máximo Go/C de las parejas paralelas, presentar el desbordamiento de caché como hipótesis no medida y matizar P1/T4 frente a P4/T1 en N=512.
- **Pruebas de figuras:** instalé Matplotlib 3.10.7 en un entorno virtual temporal con Python 3.13; regeneré las cuatro figuras y los PNG coincidieron byte por byte con los publicados.
- **Revisión y criterio de aceptación:** datos, resumen y figuras conformes. Quedan pendientes las correcciones editoriales señaladas en la auditoría y la revisión final del equipo.
