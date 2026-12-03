# Repetición del cierre del Sprint 10

Codex ejecutó esta reproducción por encargo de Giuliano en `PCG1UL14N0` el 3 de diciembre de 2026. La copia de trabajo estaba limpia en `1c24eac39aa9e7826bb6a8f1c0ebba8c6015b4c5`.

- Debug y Release pasaron para las cuatro versiones. Cada configuración registró 148 ejecuciones C/Go, 24 comparaciones y 49 errores controlados. [Logs de pruebas](pruebas/)
- Se usó N=1024, semilla 42, seis grupos, un calentamiento y cinco mediciones por grupo. Las 36 corridas tuvieron `validation_status=OK` en 266,7 s de pared. [Estado](estado.json)
- El SHA-256 de `mediciones.csv` es `2F0CAF2CEBD0ED7F09E19C5EC6452C8CBB7589F317166699EACF11EBEDBF2189`. [Verificación](verificacion.json)
- En C paralelo se comprobaron un proceso y dos hilos en P1/T2, y dos procesos con un hilo cada uno en P2/T1. Los registros por rango están incluidos en `logs/`.

| Configuración | Mediana de `total_s` |
| --- | ---: |
| C secuencial | 0,1950429 s |
| C paralelo P1/T2 | 0,2790875 s |
| C paralelo P2/T1 | 0,3064171 s |
| Go secuencial | 0,7224856 s |
| Go paralelo W=1 | 1,0591502 s |
| Go paralelo W=2 | 0,5435403 s |

Estas medianas corresponden al control S10. La campaña congelada S8 conserva sus propios archivos y resultados.

Los registros del ensayo contienen los productos de los fixtures, los mensajes de los errores provocados y la demo de escalabilidad. Los CSV de trazabilidad y la verificación de S8 acompañan al acta de entrega. [Ensayo](ensayo/) · [Acta de entrega](../../../docs/acta_entrega.md)

Los 1460 archivos del manifiesto S8 coincidieron por SHA-256. El resumen y la auditoría de dispersión regenerados coincidieron con los publicados. Los cuatro PNG coincidieron byte a byte tras regenerarlos con Python 3.13.5 y Matplotlib 3.10.7. [Manifiesto comprobado](ensayo/manifiesto_s08.txt) · [Cotejo de figuras](ensayo/figuras_regeneradas.csv)
