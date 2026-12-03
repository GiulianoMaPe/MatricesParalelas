# Control de reproducibilidad del Sprint 10

La campaña de control quedó completa y verificada el 3 de diciembre de 2026. Se ejecutó en la PC oficial `PCG1UL14N0`, desde un worktree limpio del commit `3f8def1a9d7bbe21786e2d45f0e0766a37049704` de `main`.

## Entorno y alcance

- Windows 11 Pro, build 26300; AMD Ryzen 5 3600, 6 núcleos físicos y 12 lógicos, 16 GB de RAM.
- MSVC 14.44.35207, Windows SDK 10.0.26100.0, MS-MPI 10.1.12498.52 y Go 1.27.4.
- N=1024, semilla 42, un calentamiento y cinco mediciones por grupo.
- Seis grupos: C secuencial, Go secuencial, C P1/T2, C P2/T1, Go W1 y Go W2.
- 36 corridas registradas: 6 calentamientos y 30 medidas; las 36 validaron con `validation_status=OK`.
- Estado `VERIFIED`; SHA-256 de `mediciones.csv`: `E9B35389AC63AB894AA1146542C1247B1A42E04E1D224ED5AE852107CD4E66EE`.
- Tiempo de pared de la campaña: 267,4 s. El monitoreo de temperatura no estuvo disponible y se registra en `entorno.json` y `bitacora.txt`.

## Medianas de tiempo total

| Versión | Configuración | Mediana `total_s` |
| --- | --- | ---: |
| C secuencial | C secuencial | 0,1907082 s |
| Go secuencial | Go secuencial | 0,7070213 s |
| C paralelo | P1/T2 | 0,2743971 s |
| C paralelo | P2/T1 | 0,2984989 s |
| Go paralelo | W1 | 1,0597204 s |
| Go paralelo | W2 | 0,6179482 s |

La campaña es un control separado de los datos oficiales S8. El operador fue Codex, por encargo del usuario; estos registros no representan una firma de revisión humana ni sustituyen la aceptación del equipo.

## Archivos de evidencia

`plan.csv`, `mediciones.csv`, `resumen_estadistico.csv`, `entorno.json`, `estado.json`, `source-hashes.json`, `verificacion.json`, `bitacora.txt` y los logs por corrida preservan el plan, los binarios, las ejecuciones y su validación.
