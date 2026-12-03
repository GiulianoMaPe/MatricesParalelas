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

## Registros individuales

#### Integrante 4 (Eva)

- **Participantes y horas reales:** Eva Moreno (I4). El plan contempla 3 h de reproducción de Go paralelo y comprobación de sincronización y trabajadores, 3 h de ensayo de la demostración de escalabilidad, 1 h de revisión cruzada a I5 (Fernando, PR #78) y 1 h de coordinación (coordina I2). Las horas reales quedan pendientes de confirmar.

- **Issues y pull requests:** rama de trabajo `feature/s10-i04-acta-go-paralelo`; [PR #80](https://github.com/GiulianoMaPe/MatricesParalelas/pull/80). La revisión corresponde a I3 (Giuliano) según la rotación.

- **Entregable:** [Acta final de Go paralelo](../acta_go_paralelo.md).
  - **Reproducción con la guía de `go_paralelo`**, en el equipo de I4 (no oficial), sobre `3272c3c`, sin cambios de producción Go respecto de la candidata. Los seis pasos terminaron con código 0: `go test`, `go vet`, `go test -race` sin carreras, la corrida larga de estabilidad 5/5 y `test_windows.ps1` en Debug y Release con 5 fixtures y 14 casos de error.
  - **Subconjunto de mediciones:** control `s10_i04_control` con el arnés oficial, 84/84 corridas, VERIFIED, y 48 filas de Go paralelo con workers efectivos y 0 críticas. Se reproducen las conclusiones C1–C4 del análisis; en particular, el kernel con W=1 es 1,47–1,53 veces más lento que el secuencial (1,48–1,49 en la PC oficial). La eficiencia es menor en esta PC: 0,66–0,76 con W=4, frente a 0,89–0,96 oficial.
  - **Demostración:** `scripts/demo_go_paralelo.ps1` comprueba el producto idéntico byte a byte entre W y `workers = gomaxprocs = W`, y da el speedup y la eficiencia como cocientes de la misma sesión. Tiene 10 pruebas y se ensayó cinco veces, todas con veredicto "ESCALA". El ensayo mostró que con N=1024 tarda más de 2 min, más que el turno de 1:30 del guion, así que el valor por defecto pasó a N=512 (27 s).
  - **Revisión cruzada a I5:** conforme. Se confirmaron sus cuatro hallazgos verificables y se añadieron tres correcciones para el informe de I7 (definición de `kernel_s` en Go paralelo, "MSVC AVX2" sin `/arch:AVX2` y rango de eficiencias).

- **Bloqueos y decisiones:**
  - La evidencia de reproducción queda en `resultados/control/s10_i04_*`, separada de los datos oficiales.
  - El umbral de la demostración es del 50 % de eficiencia, porque el 75 % falla en un equipo que sí escala.
  - Se corrigieron dos frases desactualizadas de `go_paralelo/README.md`.

- **Revisión y criterio de aceptación:** el acta cumple el criterio del sprint: otra PC reproduce las pruebas y un subconjunto de mediciones, y las conclusiones del informe sobre Go paralelo son consistentes con ellas. Quedan pendientes la revisión de I3, las correcciones de I7 y la aceptación del equipo (I8).
