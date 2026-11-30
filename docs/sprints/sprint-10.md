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
