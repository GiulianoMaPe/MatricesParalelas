# Sprint 9 Analizar y redactar los resultados

Estado: pendiente de ejecución y revisión por el equipo. Plan de desarrollo de la [guía vigente](../guia-extraida.txt); no es evidencia de tareas realizadas.

Semana 9 · 64 horas de equipo · 8 horas por integrante

## Objetivo y aceptación

Transformar datos en conclusiones verificables y preparar el informe técnico.

Cierre: Los gráficos derivan de los CSV preservados y cada conclusión identifica los datos y las condiciones que la sostienen.

## Trabajo de cada integrante

Integrante 1  Analizar tiempos y escalabilidad de la referencia C (3 h). Redactar el apartado de implementación y límites de la base C (3 h). Entregable: Sección C secuencial del informe. Ubicación: docs/analisis_c_secuencial.md.

Integrante 2  Analizar speedup y eficiencia del híbrido según P y T (3 h). Explicar comunicación, localidad y saturación observadas (3 h). Entregable: Sección de rendimiento C paralelo. Ubicación: docs/analisis_c_paralelo.md.

Integrante 3  Analizar tiempos y asignaciones relevantes de Go secuencial (3 h). Redactar decisiones de implementación y límites del runtime (3 h). Entregable: Sección Go secuencial del informe. Ubicación: docs/analisis_go_secuencial.md.

Integrante 4  Analizar speedup de Go según workers y dimensión (3 h). Explicar granularidad, sincronización y posibles sobrecostes (3 h). Entregable: Sección de rendimiento Go paralelo. Ubicación: docs/analisis_go_paralelo.md.

Integrante 5  Generar gráficos finales con unidades y dispersión (3 h). Comprobar que etiquetas y ejes no exageren diferencias (3 h). Entregable: Gráficos reproducibles y pies explicativos. Ubicación: resultados/graficos/.

Integrante 6  Comparar C y Go en tiempos absolutos con condiciones equivalentes (3 h). Redactar amenazas a la validez y separar PCs o configuraciones distintas (3 h). Entregable: Discusión comparativa y limitaciones. Ubicación: docs/comparacion.md.

Integrante 7  Integrar metodología, tablas y anexos en el informe (3 h). Comprobar referencias y vínculo con al menos un artículo IEEE (3 h). Entregable: Informe técnico integrado. Ubicación: docs/informe_final.docx.

Integrante 8  Preparar demostración y guion repartido entre ocho personas (3 h). Revisar trazabilidad de afirmaciones del informe a los datos originales (3 h). Entregable: Guion de exposición y lista de correcciones. Ubicación: docs/guion_exposicion.md.

Cada integrante añade 1 h de revisión cruzada y 1 h de coordinación: 8 h en total. La evidencia y observaciones se registran en docs/sprints/sprint-09.md.

## Registro de cierre

- Participantes y horas reales:
  - I1 (Yessly): 3 h — análisis de tiempos, escalabilidad, implementación y límites de c_secuencial en docs/analisis_c_secuencial.md a partir de s08_oficial_integrada_03. Resto de integrantes pendiente.
- Issues y pull requests: pendiente.
- Pruebas y evidencias:
  - Verificación de 18 filas oficiales de `c_secuencial` (1 calentamiento + 5 repeticiones en N=512, 1024, 2048) en `resultados/raw/s08_oficial_integrada_03/mediciones.csv` con estado `OK`.
  - Validación del resumen estadístico (`resumen_estadistico.csv`) y de la auditoría de dispersión (`auditoria_dispersion.md`), confirmando dispersión EXCELENTE en N=512 (0,46 %), ALTA (Alerta) en N=1024 (10,11 %, conservada conforme a protocolo §6.3) y ESTABLE en N=2048 (2,61 %).
  - Comprobación en código congelado (`97ccc981...`) del orden de bucles `i,k,j`, compilación MSVC Release (`/std:c11 /O2 /MD /fp:precise /W4 /WX /MACHINE:X64`) sin OpenMP ni MPI, buffers contiguos row-major en `double`, cronometraje con `QueryPerformanceCounter` y validación de capacidad preventiva para 4 buffers con techo `MATRIX_MAX_N = 4096`.
- Bloqueos y decisiones:
  - Se declaró `s08_oficial_integrada_03` como la única fuente oficial de cómputo para el informe, preservando el lote previo `resultados/raw/c_secuencial.csv` de 2026-11-19 como corrida independiente sin mezclar datos.
  - Se separaron estrictamente los hechos medidos (tiempos, escalabilidad de 8,53× y 18,81×, caída de 11,42 a 4,51 GFLOP/s) de las hipótesis explicativas (saturación de caché L3/ancho de banda DRAM y desplanificación en N=1024), haciendo constar explícitamente que la campaña careció de contadores de hardware (cache misses).
- Revision y criterio de aceptacion: pendiente.

### Entrega de I3 · Giuliano

- **Entregable** · Sección Go secuencial para el informe, con tiempos y dispersión, crecimiento al aumentar N, asignaciones y límites del runtime. [Análisis de Go secuencial](../analisis_go_secuencial.md).
- **Evidencia** · Se verificó el SHA-256 del CSV oficial contra el manifiesto S8 y se recalcularon los estadísticos de sus 15 mediciones Go secuencial. El resumidor del repositorio reprodujo los 33 grupos del CSV publicado. Las asignaciones citadas provienen del diagnóstico de laboratorio S6 en N=17. [Campaña integrada](../../resultados/raw/s08_oficial_integrada_03/mediciones.csv) · [Resumen integrado](../../resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv).
- **Rama** · `feature/s09-i03-analisis-go-secuencial`. Issue y PR pendientes.
- **Revisión cruzada** · Pendiente la revisión de I2 (Sebastián) a esta entrega. I3 revisará la sección de Go paralelo de I4 (Eva) cuando esté disponible. La revisión comprobará referencias secuenciales de la misma campaña, el cálculo de speedup y eficiencia por workers, y los límites de la interpretación.
- **Coordinación y horas** · Entregable listo para integración por I7. Las horas reales, la coordinación con I1 y la aceptación quedan pendientes de registro.
## Registros individuales

#### Integrante 4 (Eva)

- **Participantes y horas reales:** Eva Moreno (I4). El plan contempla 3 h de análisis del speedup de Go según workers y dimensión, 3 h para explicar granularidad, sincronización y sobrecostes, 1 h de revisión cruzada a I5 (Fernando, `resultados/graficos/`) y 1 h de coordinación (coordina I1 en S9). Las horas reales quedan pendientes de confirmar.

- **Issues y pull requests:** rama de trabajo `feature/s09-i04-analisis-go-paralelo`; [PR #66](https://github.com/GiulianoMaPe/MatricesParalelas/pull/66). La revisión corresponde a I3 (Giuliano) según la rotación.

- **Entregable:** [Sección de rendimiento Go paralelo](../analisis_go_paralelo.md).
  - **Datos.** Usa la campaña integrada `s08_oficial_integrada_03` como fuente principal, igual que el resumen de I7 y el análisis de Go secuencial de I3, y el lote `s08_i04_go_paralelo_01` como reproducción. Las dos son de la PC oficial y de la candidata `97ccc98`. Los speedups se calculan siempre dentro de una misma campaña.
  - **Conclusiones**, cada una con sus datos y condiciones:
    - C1: S(W1) de 1,94–1,98 con W=2 y de 3,55–3,85 con W=4.
    - C2: S(seq) de 1,32–1,38 con W=2 y de 2,39–2,60 con W=4; con W=1, 0,67–0,71.
    - C3: el kernel paralelo con W=1 es 1,41–1,49 veces más lento que el secuencial, por la firma con punteros.
    - C4: la coordinación queda bajo la resolución del reloj de ~0,5 ms.
    - C5: inflación de trabajo del 4–17 % con W=4, sin causa atribuida.
    - C6: reproducibilidad entre campañas de ±1,7 % en un hilo y hasta 9,1 % con varios workers.

- **Pruebas y evidencias:**
  - [`scripts/analisis_go_paralelo.ps1`](../../scripts/analisis_go_paralelo.ps1) regenera [`analisis_go_paralelo.csv`](../../resultados/resumen/s09_i04_go_paralelo/analisis_go_paralelo.csv) desde los `mediciones.csv` preservados y registra el SHA-256 de cada fuente. Sus medianas, Q1, Q3, `kernel_s` y speedups coinciden exactamente con [`resumen_estadistico.csv`](../../resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv) de I7 en los 12 grupos Go.
  - Cada cifra de las tablas del documento se cotejó con ese CSV. La comprobación detectó tres máximos de `go_secuencial` mal transcritos y una magnitud exagerada; ambos se corrigieron antes de publicar.
  - Diagnóstico C3 (**no oficial**, en el equipo de I4) en [`resultados/diagnostico/s09_i04_go_paralelo/`](../../resultados/diagnostico/s09_i04_go_paralelo/README.md):
    - el ensamblador muestra 4 recargas de cabecera por iteración en la versión por puntero y ninguna en la copia por valor;
    - las comprobaciones de límites son iguales en ambas;
    - el benchmark de una goroutine da un cociente de 1,51 con N=1024 (1,49 en la campaña oficial) y 1,63 con N=512;
    - las dos firmas producen el mismo resultado bit a bit.
  - [`go_paralelo/sprint09_kernel_test.go`](../../go_paralelo/sprint09_kernel_test.go) solo añade pruebas; el código de producción no cambia.

- **Bloqueos y decisiones:**
  - No se modificó el kernel. Pasar las matrices por valor eliminaría las recargas, pero el algoritmo está congelado y el cambio exigiría una modificación justificada y una campaña nueva. Se documenta como trabajo futuro.
  - No se atribuye la inflación con W=4 a caché, frecuencia ni temperatura, porque no se midieron.
  - Para la discusión C/Go de I6: el factor de ~1,45 del kernel Go paralelo es una amenaza a la validez, porque se debe a un detalle de implementación y no al lenguaje ni a CSP.
  - Para los gráficos de I5: la tabla reproducible ya contiene medianas, cuartiles y speedups por campaña.

- **Revisión y criterio de aceptación:** la sección cumple el criterio del sprint. Las conclusiones derivan de los CSV preservados, identifican campaña y condiciones, y se pueden regenerar con un comando. Quedan pendientes la revisión de I3, mi revisión cruzada de los gráficos de I5 cuando se publiquen, las horas reales y la integración en el informe (I7).
### Integrante 5 · Fernando Saire

- Se generaron [cuatro gráficos reproducibles y sus pies](../../resultados/graficos/s08_oficial_integrada_03/README.md) con el resumen oficial de los 33 grupos. Los gráficos de tiempos muestran mediana, cuartiles y rango en segundos con la misma escala logarítmica. Aceleración y eficiencia usan ejes lineales desde cero y una referencia en 1.
- El resumen regenerado desde las mediciones preservadas coincidió con el CSV publicado. El [script](../../scripts/graficar_resultados_s09.py) reproduce las cuatro figuras.
- Queda pendiente la revisión de Eva (I4) y la revisión de la comparación de Gerardo (I6) cuando esté disponible. Las horas reales están pendientes de confirmación.
## Registro individual · I6 Gerardo · 26/11/2026

- **Participantes y horas:** Gerardo (I6). Plan: 3 h de comparación C/Go en tiempos absolutos, 3 h de amenazas a la validez y separación de fuentes, 1 h de revisión a I7 y 1 h de coordinación. **Horas reales: por confirmar por Gerardo.**
- **Issues y pull requests:** pendiente de abrir el PR del entregable.
- **Entregable:** [Discusión comparativa y limitaciones](../comparacion.md), redactada con asistencia de Claude. Cada tabla se generó por script a partir del [resumen oficial](../../resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv). Antes de usar ese resumen, lo recalculé de forma independiente desde el [CSV crudo](../../resultados/raw/s08_oficial_integrada_03/mediciones.csv): los 33 grupos coinciden en mediana de `kernel_s`, mediana de `total_s`, speedup y GFLOPS, con una diferencia relativa máxima de 7×10⁻⁷.
- **Pruebas y evidencias:** las 198 filas oficiales tienen `validation_status=OK` y cumplen `0 ≤ kernel_s ≤ total_s`. Las conclusiones C1–C6 citan la sección, los datos y las condiciones que las sostienen. Las fuentes de otras PCs y configuraciones están en la tabla de separación (§5) y no intervienen en las conclusiones. El control Go de I6 (§6) solo se usa para comprobar consistencia.
- **Bloqueos y decisiones:** no hay contadores de caché, temperatura de CPU ni perfiles de instrucciones. Las causas de la caída de GFLOPS de C en N=2048 y del coste de P1/T1 frente a C secuencial quedan como hipótesis explícitas, no como resultados. Los grupos Go por debajo de 100 ms (N=512) se muestran, pero no sostienen conclusiones.
- **Coordinación:** dejo a Andrés (I7) las tablas y las conclusiones C1–C6 para integrarlas en el informe, y a Fernando (I5) la indicación de que los gráficos usen `total_s` con IQR y no mezclen PCs. Para Roberto (I8), cada afirmación remite a un archivo de datos trazable.
- **Revisión a I7 (Andrés):** su entregable de S9, `docs/informe_final.docx`, todavía no existe en el repositorio. La revisión queda **pendiente hasta que lo entregue**. Comprobaré que la metodología cite el protocolo v1.3, que las tablas coincidan con el resumen oficial, que no se mezclen PCs y que haya al menos un artículo IEEE vinculado.
- **Revisión recibida de I5:** pendiente de Fernando (I5).
## Registros individuales

### Integrante 7 (Andrés) · 26/11/2026

- **Participantes y horas:** Andrés (I7). Plan: 3 h de integración de metodología, tablas y anexos en el informe, 3 h de comprobación de referencias y vínculo con artículo IEEE, 1 h de revisión cruzada (recibe revisión de I6 Gerardo y revisa el guion de I8 Roberto) y 1 h de coordinación (coordina I1). Total: 8 h.
- **Issues y pull requests:** rama de trabajo `feature/s09-i07-informe-final`.
- **Entregable:** [Informe técnico integrado (Markdown)](../informe_final.md) y [Informe técnico integrado (Word)](../informe_final.docx), generados con el script reproducible [`scripts/generate_informe_final.py`](../../scripts/generate_informe_final.py).
  - **Metodología y datos:** Cita y aplica rigurosamente el protocolo v1.3. Se sustenta al 100% en la campaña oficial congelada `s08_oficial_integrada_03` (198 mediciones válidas, 33 grupos, máquina `PCG1UL14N0`, commit `97ccc98`), sin mezclar fuentes de otras PCs ni ensayos piloto anteriores.
  - **Vínculo formal con artículos IEEE:** Vinculación directa con Quintin et al. (IEEE ICPP 2013, DOI: 10.1109/ICPP.2013.89) sobre modelos jerárquicos de comunicación de dos niveles y sobrecoste de procesos vs hilos en un solo nodo, y con Hérault et al. (IEEE ScalA 2019, DOI: 10.1109/ScalA49573.2019.00010) sobre contigüidad espacial, recorrido i,k,j y principio de único escritor en C.
  - **Síntesis integral:** Consolida los análisis de C secuencial (I1), C paralelo híbrido (I2), Go secuencial (I3), Go paralelo con workers (I4), los 4 gráficos reproducibles (I5) y la discusión comparativa y conclusiones verificables C1–C6 (I6).
- **Pruebas y evidencias:**
  - Script [`scripts/generate_informe_final.py`](../../scripts/generate_informe_final.py) genera tanto el Markdown como el documento Word `.docx` con tablas estilizadas, formato IEEE y trazabilidad completa.
  - Todas las cifras de las tablas del informe coinciden bit a bit con [`resumen_estadistico.csv`](../../resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv).
- **Bloqueos y decisiones:** Se optó por mantener la redacción en Markdown y compilar a DOCX usando `python-docx` para permitir tanto control de versiones en Git como entrega académica en formato Word/Office.
- **Revisión y criterio de aceptación:** El entregable cumple plenamente con los criterios de aceptación del sprint: integra metodología, tablas oficiales, anexos y doble vínculo IEEE. Queda disponible para la revisión cruzada de I6 (Gerardo).

