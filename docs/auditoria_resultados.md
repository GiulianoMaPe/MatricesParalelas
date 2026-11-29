# Auditoría final de resultados · Sprint 10 · Integrante 5

**Responsable:** Fernando Saire (I5)

**Campaña auditada:** `s08_oficial_integrada_03`

**Alcance:** trazabilidad y consistencia de la campaña oficial, resumen estadístico, figuras, reglas de exclusión y conclusiones numéricas publicadas en el borrador del informe y en la discusión comparativa.
**Dictamen:** datos, resumen y figuras conformes en las comprobaciones reproducibles realizadas; el borrador del informe requiere correcciones puntuales antes de considerarse versión final.

## 1. Fuentes y procedimiento

- Mediciones oficiales: [`mediciones.csv`](../resultados/raw/s08_oficial_integrada_03/mediciones.csv).
- Plan y verificaciones: `plan.csv`, `verificacion.json`, `estado.json`, `source-hashes.json` y logs preservados en `resultados/raw/s08_oficial_integrada_03/`.
- Resumen publicado: [`resumen_estadistico.csv`](../resultados/resumen/s08_oficial_integrada_03/resumen_estadistico.csv).
- Figuras y pies de figura: [`resultados/graficos/s08_oficial_integrada_03/`](../resultados/graficos/s08_oficial_integrada_03/README.md).
- Reglas: [protocolo de medición](protocolo_medicion.md), especialmente §§3.3, 4, 6.3 y 7; [calidad de datos](calidad_datos.md).
- Conclusiones consultadas: [borrador del informe final](informe_final.md) y [discusión comparativa](comparacion.md).

Se regeneró el resumen directamente desde las mediciones crudas con `scripts/summarize_results.ps1`, indicando la campaña `s08_oficial_integrada_03`. El CSV regenerado coincidió **byte por byte** con el resumen publicado. La verificación preservada declara estado `VERIFIED`, 198 filas, 33 grupos, commit `97ccc981e9068d8ec0753cd8a4b7572a6bece34d` y SHA-256 `AFBBBD38C4EE54C3FE8194501538CA542E19A7F5F2F62FC315B3517E960FBD58`.

## 2. Integridad, muestras y exclusiones

- La campaña contiene **198 corridas registradas**: 33 calentamientos (`repetition=0`) y 165 mediciones válidas (`repetition=1..5`; cinco por cada uno de los 33 grupos).
- Las 165 mediciones están marcadas `validation_status=OK`; cumplen duraciones finitas/no negativas y `0 ≤ kernel_s ≤ total_s`, de acuerdo con el estado de calidad y las verificaciones preservadas.
- Se excluye del resumen únicamente el calentamiento de cada grupo, tal como exige el protocolo. No se excluyen fallos ni observaciones válidas lentas; no se sustituyen valores ni se eliminan atípicos.
- Hay **cero exclusiones de mediciones válidas**. Los tres grupos con `IQR/mediana > 10 %` se conservan y se señalan como dispersión alta: C paralelo P1/T4 con N=512 y N=1024, y C secuencial con N=1024.
- Los valores atípicos identificados por vallas de Tukey son indicadores para revisión, no una regla de descarte. La tabla de dispersión de Sprint 8 dictamina conservar los 33 grupos.

**Aclaración de conteo:** algunas frases del informe dicen “198 ejecuciones válidas”. Eso confunde corridas registradas con medidas válidas: son 198 corridas en total, pero solo 165 mediciones válidas; las otras 33 son calentamientos descartados estadísticamente.

## 3. Resumen y definiciones estadísticas

El resumen oficial es coherente con el método implementado: ordena las cinco medidas válidas de cada grupo y usa mediana `x3`, Q1 `x2`, Q3 `x4`, IQR `x4−x2`, mínimo `x1` y máximo `x5`. El speedup compara medianas de `total_s` frente a la versión secuencial del mismo lenguaje, N, campaña y entorno; la eficiencia divide ese speedup por `P×T` en C o por `W` en Go. El resumen regenerado exactamente confirma los valores publicados de tiempos, IQR, speedup, eficiencia y GFLOPS.

El criterio de dispersión consignado en la auditoría previa es: excelente ≤2 %, estable >2–5 %, moderada >5–10 % y alta >10 %. En la campaña oficial, tres de 33 grupos superan el 10 %; ninguno se elimina ni justifica repetición según la auditoría de dispersión ya publicada.

## 4. Gráficos

Existen las cuatro figuras previstas: `tiempo_total.png`, `tiempo_kernel.png`, `speedup.png` y `eficiencia.png`. Sus pies documentan medianas, Q1–Q3 y rango mínimo–máximo para los tiempos, escala logarítmica para los tiempos y ejes lineales desde cero para speedup y eficiencia. La descripción del speedup y la eficiencia es consistente con el resumen y con el protocolo.

El script `scripts/graficar_resultados_s09.py` comprueba los 33 grupos esperados, estado completo, cinco repeticiones y orden de estadísticos. Se instaló Matplotlib 3.10.7 en un entorno virtual temporal con Python 3.13, se regeneraron las cuatro figuras y cada PNG regenerado coincidió **byte por byte (SHA-256)** con su figura publicada.

## 5. Hallazgos en el informe y conclusiones

1. **Conteo de medidas:** el resumen ejecutivo del borrador de `docs/informe_final.md` presenta 198 como ejecuciones válidas. Corregir a 198 corridas registradas, de las cuales 165 son mediciones válidas y 33 calentamientos.
2. **Rango Go/C de comparaciones paralelas:** la conclusión C1 de `docs/comparacion.md` afirma que el cociente Go/C va de 1,11 a 3,80 en las 18 parejas paralelas. El mínimo 1,11 es correcto, pero el máximo paralelo de la tabla de §3 es **2,40** (N=1024, presupuesto 1). El 3,80 corresponde a la comparación secuencial de N=512 en §2. Cambiar el rango paralelo a 1,11–2,40 y mantener 3,80 solo para las referencias secuenciales.
3. **Atribución causal a caché:** el resumen ejecutivo del borrador atribuye la caída de GFLOPS de C al desbordamiento de caché como causa. No se midieron contadores de caché; `docs/comparacion.md` correctamente la deja como explicación compatible, no demostrada. Reformular como hipótesis/posible explicación también en el resumen ejecutivo.
4. **P1/T4 frente a P4/T1 en N=512:** las medianas de P1/T4 (16,6 ms) y P4/T1 (17,2 ms) favorecen P1/T4, pero la diferencia es menor que la dispersión IQR indicada (2,0 ms para P1/T4). No presentar esa comparación concreta como una superioridad concluyente. La tabla de `docs/comparacion.md` y sus cautelas ya explican esta limitación; alinear con ellas la afirmación de “supera sistemáticamente” del resumen ejecutivo.
5. **Eficiencias relativas:** la afirmación de I6 de que Go tiene mayor eficiencia en 16 de las 18 parejas coincide con la comparación de las filas de la tabla paralela; las definiciones mantienen bases secuenciales propias por lenguaje y no implican menor tiempo absoluto.

Los hallazgos 1–4 requieren corrección editorial en el informe integrado antes de su aprobación final. No cambian las mediciones ni el resumen estadístico oficial.

## 6. Dictamen y acciones de cierre

**Conforme:** procedencia de datos y estructura de grupos; resumen estadístico regenerado; reglas de calentamiento, tolerancia temporal y conservación de observaciones; definición de speedup/eficiencia; trazabilidad y pies de las figuras.

**Pendiente antes de aceptación del informe:** corregir los cuatro puntos editoriales de la sección 5 y dejar constancia de la revisión final del equipo. El documento `docs/informe_final.md` se identifica como borrador, por lo que este dictamen no sustituye la revisión de la versión final que el equipo vaya a entregar.

## 7. Evidencia y horas

- Comando de resumen indicado en el README y ejecutado en esta auditoría:

  ```powershell
  ./scripts/summarize_results.ps1 `
      -InputPath resultados/raw/s08_oficial_integrada_03/mediciones.csv `
      -CampaignId s08_oficial_integrada_03 `
      -OutputPath <archivo-temporal>
  ```

- Resultado del cotejo: resumen regenerado idéntico al CSV publicado.
- Reproducción de figuras: las cuatro se regeneraron con Matplotlib 3.10.7 y coincidieron byte por byte con las versiones publicadas.
- Horas reales de I5 y revisión cruzada: pendientes de confirmación personal.
