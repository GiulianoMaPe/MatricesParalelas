# Acta de reproducción de Go secuencial en Sprint 10

**Entregable:** reproducción de `go_secuencial` en el commit de integración S10.
**Responsable del módulo según el plan:** Integrante 3, Giuliano.
**Operador de estas pruebas:** Codex, por encargo del usuario.
**Estado:** evidencia técnica registrada; horas personales, revisión cruzada y aceptación humana pendientes.

## Entorno y commit

La reproducción se ejecutó el 3 de diciembre de 2026 en `PCG1UL14N0`, la PC oficial del proyecto: Windows 11 Pro, build 26300, AMD Ryzen 5 3600, 6 núcleos físicos, 12 lógicos y 16 GB de RAM. La versión instalada de Go fue 1.27.4. El código probado corresponde a `3f8def1a9d7bbe21786e2d45f0e0766a37049704`, commit de `main` antes de esta actualización documental.

## Pruebas funcionales

`scripts/check_env_windows.ps1` encontró MSVC 14.44.35207, Windows SDK 10.0.26100.0, MS-MPI 10.1.12498.52 y Go 1.27.4. La comprobación de integración pasó en Debug y Release:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version all -Configuration Debug
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\test_windows.ps1 -Version all -Configuration Release
```

Ambas configuraciones validaron las cuatro versiones, los fixtures numéricos y los errores controlados. El harness ejecutó `go fmt`, `go vet` y `go test` en los dos módulos Go.

La batería independiente `tests/bench_go_secuencial_test.ps1` pasó sus 75 casos. También pasaron `tests/summarize_results_test.ps1` (43 comprobaciones) y `tests/summarize_integrity_test.ps1` (11 comprobaciones), que verifican los contratos usados para interpretar resultados.

## Subconjunto de medición

El control S10 en [`resultados/control/s10_reproduccion_20261203`](../resultados/control/s10_reproduccion_20261203/README.md) contiene un grupo de Go secuencial con N=1024, semilla 42, un calentamiento y cinco medidas válidas. La mediana de `total_s` fue 0,7070213 s. En la campaña completa hubo 36 corridas validadas, seis grupos y cero filas inválidas. El lote tiene estado `VERIFIED` y SHA-256 de datos `E9B35389AC63AB894AA1146542C1247B1A42E04E1D224ED5AE852107CD4E66EE`.

Esta medición es un control S10 en la máquina oficial. No cambia ni sustituye las medianas congeladas de la campaña S8.

## Registro de aceptación

| Campo | Estado |
| --- | --- |
| Pruebas de Go secuencial en Debug y Release | Completadas dentro del harness integrado |
| Subconjunto medido y verificado | Completado; cinco medidas válidas en el grupo Go secuencial |
| Horas reales del Integrante 3 | Pendientes de confirmación personal |
| Revisión cruzada asignada a Integrante 2 | Pendiente de revisión y registro por la persona asignada |
| Ensayo y aceptación del equipo | Pendientes de confirmación humana |
