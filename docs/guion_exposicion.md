# Guion de exposición del Sprint 9

La exposición explica cómo las cuatro versiones multiplican las mismas matrices
y cómo se verifican sus resultados. La campaña oficial ejecutó 198 corridas
válidas y 33 grupos en la PC PCG1UL14N0. En las comparaciones con igual tamaño
y presupuesto, C obtuvo menores tiempos totales. En cada lenguaje, varias
configuraciones paralelas aceleraron el cálculo frente a su propia referencia.

## Demostración y turnos

Duración propuesta de 12 minutos. Las intervenciones emplean las medianas de
cinco mediciones, con un calentamiento por grupo. Cada persona entrega la
palabra a la siguiente al mostrar la evidencia de su fila.

| Tiempo | Participante | Intervención y evidencia |
| --- | --- | --- |
| 0:00–1:30 | I1 · Yessly | Abrir con el problema y mostrar `producto2`. Explicar el recorrido i,k,j y la referencia C. La mediana de C secuencial fue 23,780 ms con N=512 y 3816,785 ms con N=2048. [C secuencial](analisis_c_secuencial.md) |
| 1:30–3:00 | I2 · Sebastián | Mostrar cómo MPI reparte filas de A, difunde B y reúne C, mientras OpenMP trabaja sobre las filas locales. Comparar P1/T4 con P4/T1 para N=1024, con medianas de 142,718 y 202,205 ms. [C paralelo](analisis_c_paralelo.md) |
| 3:00–4:30 | I3 · Giuliano | Mostrar los buffers y el núcleo Go secuencial. Indicar que las asignaciones proceden del laboratorio S6 con N=17. Las medianas oficiales de tiempo total fueron 0,090451 s y 6,296919 s en los extremos de N. [Go secuencial](analisis_go_secuencial.md) |
| 4:30–6:00 | I4 · Eva | Explicar el canal de tareas, el propietario de cada fila y la espera del grupo. Con W=4, el speedup frente a Go secuencial fue 2,39–2,60. Identificar la firma del kernel como una diferencia de implementación estudiada en laboratorio. [Go paralelo](analisis_go_paralelo.md) |
| 6:00–7:30 | I5 · Fernando | Leer la mediana, Q1–Q3 y el rango en el gráfico de tiempo total. Mostrar la línea de referencia 1× en speedup y recordar que los paneles de tiempo comparten escala logarítmica. [Gráficos y pies](../resultados/graficos/s08_oficial_integrada_03/README.md) |
| 7:30–9:00 | I6 · Gerardo | Comparar tiempos absolutos con igual N y presupuesto. En N=2048, C P1/T4 obtuvo 1814,0 ms y Go W=4 obtuvo 2497,1 ms. Precisar que son binarios y runtimes específicos, con una PC y una semilla. [Comparación y límites](comparacion.md) |
| 9:00–10:30 | I7 · Andrés | Presentar la metodología desde el protocolo y las tablas oficiales. Relacionar la referencia IEEE sobre HSUMMA con la pregunta sobre costes de comunicación en MPI. El Word se revisará mediante la tarea de seguimiento. [Metodología](protocolo_medicion.md) · [Bibliografía](bibliografia.md) · [Revisión final del informe](https://github.com/GiulianoMaPe/MatricesParalelas/issues/73) |
| 10:30–12:00 | I8 · Roberto | Mostrar el recorrido de una cifra desde el CSV hasta una figura y cerrar con los límites de la evidencia y preguntas. [CSV oficial](../resultados/raw/s08_oficial_integrada_03/mediciones.csv) · [Acta del sprint](sprints/sprint-09.md) |

## Preparación

1. Desde PowerShell en Windows, ejecutar el comando de prueba funcional con
   MSVC, MS-MPI y Go disponibles. Mostrar el caso de fixture
   [producto2](../tests/fixtures/producto2.input.txt) y su
   [producto esperado](../tests/fixtures/producto2.expected.txt).
2. Abrir las figuras antes de la exposición. La demostración de rendimiento
   sigue las medianas preservadas, ya que una ejecución de aula sirve para
   mostrar el resultado funcional y su tiempo depende del entorno.
3. Para la demostración de trazabilidad, regenerar el resumen en la salida
   estándar. Elegir N=1024 y comprobar P1/T4 y P4/T1 en el CSV y en el panel
   de tiempo total. Si el equipo no dispone de la cadena de compilación,
   mostrar los fixtures y la [validación preservada](../resultados/raw/s08_oficial_integrada_03/verificacion.json).

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version all -Configuration Release

$id = 's08_oficial_integrada_03'
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\summarize_results.ps1 `
    -InputPath "resultados/raw/$id/mediciones.csv" -CampaignId $id
```

## Trazabilidad de las afirmaciones

| Afirmación | Cómo comprobarla |
| --- | --- |
| Conteo de corridas y grupos | Contar 198 filas OK. Separar 33 calentamientos y agrupar las 165 medidas por configuración y N. [Verificación oficial](../resultados/raw/s08_oficial_integrada_03/verificacion.json) |
| Tiempos e intervalos | Filtrar por versión, N y configuración. Ordenar las cinco medidas válidas de cada métrica y tomar la tercera como mediana, la segunda como Q1 y la cuarta como Q3. [Resumen estadístico](../resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv) |
| Speedup y eficiencia | Dividir la mediana secuencial de `total_s` del mismo lenguaje y N por la mediana paralela. Dividir el speedup por P×T en C o por W en Go. [Protocolo](protocolo_medicion.md) |
| Comparación absoluta C/Go | Cotejar los tres pares secuenciales y las dieciocho parejas paralelas de igual presupuesto en el mismo lote. [Discusión comparativa](comparacion.md) |
| Costes y limitaciones | Consultar las fronteras temporales y la dispersión. El registro de tiempos permite comparar configuraciones. Atribuir cambios concretos a caché, fallos del planificador o temperatura requiere mediciones adicionales. [Auditoría de dispersión](../resultados/resumen/s08_oficial_integrada_03/auditoria_dispersion.md) |
