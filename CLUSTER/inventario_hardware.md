# Inventario de los equipos del clúster

Levantado el 3 de diciembre de 2026 mediante CIM y NVIDIA SMI en Windows, y mediante consultas de PCI, USB y DMI en Omarchy. Se registran los componentes identificados por el sistema. Las capacidades en GB y TB son decimales y las de RAM en GiB son binarias.

## PC de escritorio

| Componente | Modelo o datos detectados |
| --- | --- |
| Placa base | ASUS PRIME A320M-K, Rev X.0x |
| BIOS | American Megatrends 6042, 28 de abril de 2022 |
| CPU | AMD Ryzen 5 3600, 6 núcleos y 12 hilos, frecuencia base de 3,6 GHz, caché L2 de 3 MiB y L3 de 32 MiB |
| RAM, DIMM A1 | Team Group TEAMGROUP-UD4-2666, 8 GiB DDR4 |
| RAM, DIMM B1 | Micron 8ATF1G64AZ-2G6E1, 8 GiB DDR4 |
| RAM total | 16 GiB instalados, ambos módulos a 2400 MT/s según Windows |
| GPU dedicada | NVIDIA GeForce GTX 1070, 8192 MiB de VRAM, controlador 582.78 |
| SSD | Kingston SA400S37480G, 480 GB, SATA, firmware SAO20104 |
| Disco duro | Seagate ST31000524AS, 1 TB, SATA, firmware JC4B |
| Ethernet | Realtek PCIe GbE Family Controller, enlace activo de 1 Gbit/s |
| Audio | Dispositivo High Definition Audio con controlador genérico de Microsoft, NVIDIA High Definition Audio y dispositivo virtual de audio NVIDIA |
| Controladores | AMD USB 3.x, concentrador raíz USB 3.0 y controladora SATA AHCI |
| Pantallas | HP V201 y TE-2415S, resolución activa de 1920 × 1080 reportada por la GPU |
| Periféricos detectados | Teclado y mouse HID, dispositivo USB compuesto |
| Sistema | Windows 11 Pro x64, compilación 26300.9974 |
| Entorno del clúster | Ubuntu 26.04 en WSL 3.0.5.0, kernel 6.18.58.1, 7896 MiB de RAM visibles en WSL, Open MPI 5.0.11 |

## Laptop Omarchy

| Componente | Modelo o datos detectados |
| --- | --- |
| Equipo | HP 240 G4 Notebook PC, versión CNB1 y producto P5V15LA#ABM |
| Placa base | HP 80BB, KBC 94.10 |
| UEFI | Insyde F.13, 30 de julio de 2015 |
| CPU | Intel Core i5-5200U, 2 núcleos y 4 hilos, frecuencia base de 2,20 GHz y máxima reportada de 2,70 GHz, caché L3 de 3 MiB |
| RAM, ranura inferior izquierda | Samsung M471B5173QH0-YK0, 4 GiB DDR3 a 1600 MT/s, 1,35 V |
| RAM, ranura inferior derecha | Kingston 99U5469-045.A00LF, 4 GiB DDR3 a 1600 MT/s, 1,35 V |
| RAM total | 8 GiB instalados, 7,66 GiB visibles en Linux |
| GPU integrada | Intel HD Graphics 5500, Broadwell-U GT2, controlador i915 |
| Disco duro | Toshiba MQ01ABD100, 1 TB, SATA |
| Unidad óptica | HP DVDRW DU8A6SH, SATA |
| Ethernet | Realtek RTL8111/8168/8211/8411 Gigabit Ethernet, PCI 10ec:8168 |
| Wi-Fi | Broadcom BCM43142 802.11b/g/n, PCI 14e4:4365. Conexión del clúster en 2,4 GHz, 2427 MHz observados |
| Bluetooth | Broadcom BCM43142A0, USB 0a5c:216d |
| Audio | Controladores Intel Broadwell-U y Wildcat Point-LP, códecs Intel Broadwell HDMI y Realtek ALC3227 |
| Controladores | Intel Broadwell-U Host Bridge y gestión térmica. Intel Wildcat Point-LP con USB xHCI y EHCI, MEI, puentes PCIe, SATA AHCI, LPC y SMBus |
| Pantalla | Panel BOE 0x0625, eDP, 1366 × 768, diagonal reportada de 354 mm |
| Cámara | HP Webcam, USB 05c8:022a |
| Batería | Hewlett-Packard Primary, 30,5 Wh de capacidad completa reportada |
| Sistema y MPI | Omarchy 4.5.0 x86_64, kernel 7.2.15-1-omarchy, Open MPI 5.0.11, PRRTE 3.0.14 y PMIx 5.0.11 |

Las referencias de los módulos de la laptop provienen de la detección sin privilegios de Inxi. Datos físicos como el modelo de la fuente, el gabinete, el cargador o el sistema de refrigeración requieren inspección directa cuando el sistema no los identifica.
