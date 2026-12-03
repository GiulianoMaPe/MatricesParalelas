# S10 · I4 · Control de Go paralelo · **no oficial**

Subconjunto de mediciones reproducido en el equipo de I4 para el
[acta final de Go paralelo](../../../docs/acta_go_paralelo.md). **No es la PC
oficial** ni forma parte de la campaña: no se combina con `resultados/raw/` ni
interviene en el informe salvo como control de reproducción.

| Campo | Valor |
| --- | --- |
| Campaña | `s10_i04_control`, fase `piloto`, árbol limpio |
| PC | `FLDSMDFR`: AMD Ryzen 7 3700X (8 físicos, 16 lógicos), Windows 11 Pro 26200, AC, plan AMD Ryzen Balanced |
| Código | `3272c3cd649381c21e47e9a3bd1b34fe2c1073dc`, sin cambios de producción Go respecto de la candidata `97ccc98` |
| Herramientas | Go 1.27.1, MSVC 14.43, Windows SDK 10.0.26100.0, MS-MPI 10.1.12498.52 |
| Diseño | N=512/1024, semilla 42, `c_secuencial`, `go_secuencial`, `c_paralelo_P1_T1` y `go_paralelo_W1/W2/W4/W8`, con 1 calentamiento y 5 medidas |
| Resultado | 84/84 corridas, COMPLETE, 346,9 s; `verify_campaign.ps1`: VERIFIED (84 observaciones, 14 grupos) |

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\bench_windows.ps1 -Fase piloto -NList 512,1024 -Configurations P1_T1 -CampaignId s10_i04_control -OutputRoot resultados\control -TimeoutSeconds 600
```

`analisis_go_paralelo_control.csv` y este README son complementos posteriores a
la campaña. El resto de archivos es la salida original del arnés. La tabla se
regenera con:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\analisis_go_paralelo.ps1 -CampaignRoot resultados\control -CampaignIds s10_i04_control -OutputPath resultados\control\s10_i04_control\analisis_go_paralelo_control.csv
```

Las carpetas hermanas `s10_i04_reproduccion/` (los seis pasos de la guía de
`go_paralelo`) y `s10_i04_ensayo/` (cinco ensayos de
`scripts/demo_go_paralelo.ps1`) completan la evidencia del acta.
