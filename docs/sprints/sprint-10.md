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

## Registro individual · Integrante 5 · Fernando Saire

- **Participantes y horas:** Fernando Saire (I5). Trabajo planificado: auditar tablas/gráficos y revisar tolerancias, exclusiones y conclusiones numéricas (6 h), más revisión cruzada y coordinación (2 h). Horas reales: pendientes de confirmación.
- **Entregable:** [Auditoría final de resultados](../auditoria_resultados.md).
- **Pruebas y evidencias:** el resumen regenerado desde `resultados/raw/s08_oficial_integrada_03/mediciones.csv` coincide byte por byte con el resumen publicado. La campaña tiene 198 corridas registradas: 165 mediciones válidas y 33 calentamientos, sin filas fallidas ni exclusiones de mediciones válidas. SHA-256 de las mediciones: `AFBBBD38C4EE54C3FE8194501538CA542E19A7F5F2F62FC315B3517E960FBD58`.
- **Observaciones:** se documentan cuatro ajustes editoriales requeridos en el borrador del informe: distinguir corridas totales de mediciones válidas, corregir el máximo Go/C de las parejas paralelas, presentar el desbordamiento de caché como hipótesis no medida y matizar P1/T4 frente a P4/T1 en N=512.
- **Pruebas de figuras:** instalé Matplotlib 3.10.7 en un entorno virtual temporal con Python 3.13; regeneré las cuatro figuras y los PNG coincidieron byte por byte con los publicados.
- **Revisión y criterio de aceptación:** datos, resumen y figuras conformes. Quedan pendientes las correcciones editoriales señaladas en la auditoría y la revisión final del equipo.
