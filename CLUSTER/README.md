# Piloto de MPI en dos equipos

Este piloto compara el programa híbrido en Ubuntu WSL con el mismo programa repartido entre Ubuntu WSL y Omarchy. El [inventario de hardware](inventario_hardware.md) describe ambas máquinas.

La [guía de CUDA](CUDA.md) incluye el ejecutable para dos GPU en WSL y los resultados de las pruebas de 20 248 × 20 248 y 2 048 × 2 048.

## Qué se reutiliza

| Ubicación original | Uso en el piloto |
| --- | --- |
| [`c_paralelo/src/main.c`](../c_paralelo/src/main.c) | CLI, colectivas MPI, referencia secuencial, validación y CSV. Durante la compilación se aplica el parche Linux a una copia temporal. |
| [`c_paralelo/src/`](../c_paralelo/src/) y [`c_paralelo/include/`](../c_paralelo/include/) | Generación y lectura de matrices, reparto de filas y multiplicación OpenMP. Se compilan directamente los archivos originales. |
| [`tests/fixtures/producto2.input.txt`](../tests/fixtures/producto2.input.txt) y [su resultado esperado](../tests/fixtures/producto2.expected.txt) | Se coteja la matriz de salida de cada modalidad con el resultado original. |
| [Protocolo de medición](../docs/protocolo_medicion.md) | Se conservan las fronteras de `kernel_s` y `total_s`, la semilla reproducible y el descarte del calentamiento para las medianas. |

El [parche para Linux](c_paralelo-linux.patch) sustituye las llamadas a Windows para archivos, fecha, metadatos y diagnóstico de afinidad. El código que multiplica matrices y el reparto MPI se toman del programa original.

Para este entorno WSL + Omarchy, la compilación Linux usa `MPI_Allreduce` para las cuatro reducciones escalares finales. Con tres o más rangos, una secuencia de `MPI_Reduce` quedaba bloqueada; la secuencia equivalente de `MPI_Allreduce` pasa. [mpi_diagnostico.c](mpi_diagnostico.c) permite repetir la comprobación de colectivos con varios rangos.

## Resultados del piloto

Se compiló la revisión `a7099a092501665a27d543697079d0ff4c337f7a` con GCC 15.2.0 en WSL y GCC 16.2.1 en Omarchy. Los dos nodos usaron Open MPI 5.0.11. `producto2` devolvió la matriz esperada en las pruebas iniciales y también con la asignación completa de 6 rangos en la PC y 2 en la laptop.

2048 × 2048 es el mayor tamaño de la campaña oficial en el [protocolo del proyecto](../docs/protocolo_medicion.md). El protocolo reserva 4096 × 4096 para una extensión condicionada a memoria y duración.

El **tiempo sin envíos** (`kernel_s`) es el mayor tiempo de multiplicación OpenMP entre los rangos MPI de cada corrida. Cubre el cálculo local y su sincronización OpenMP. El **tiempo con envíos** (`total_s`) incluye la difusión de B, el reparto de A, el vaciado de C, el cálculo y la recolección de C. La diferencia entre ambas columnas incluye varias tareas además de la comunicación. Ninguna de estas columnas cuenta el arranque MPI/SSH ni el cálculo de la referencia secuencial.

| Tamaño | Modalidad | Mediana sin envíos | Mediana con envíos |
| ---: | --- | ---: | ---: |
| 1024 × 1024 | Dos procesos en la PC | 0,108937 s | 0,128471 s |
| 1024 × 1024 | Un proceso en cada equipo | 0,217616 s | 4,244031 s |
| 1536 × 1536 | Dos procesos en la PC | 0,669506 s | 0,724099 s |
| 1536 × 1536 | Un proceso en cada equipo | 0,721960 s | 9,258879 s |
| 2048 × 2048 | Dos procesos en la PC | 1,700805 s | 1,811745 s |
| 2048 × 2048 | Un proceso en cada equipo | 1,730183 s | 17,580506 s |
| 2048 × 2048 | PC: 6 procesos MPI × 2 hilos OpenMP (12 hilos) | 1,847953 s | 2,136475 s |
| 2048 × 2048 | Clúster: (6 + 2) procesos MPI × 2 hilos OpenMP (16 hilos) | 1,234963 s | 18,149105 s |

Las dos primeras filas de 2048 × 2048 son la comparación anterior con cuatro hilos de trabajo en cada modalidad: 2 procesos × 2 hilos en la PC, frente a un proceso por equipo × 2 hilos en el clúster. El cálculo del clúster tardó **1,7 % más** y su tiempo total fue **9,70 veces** el de la PC.

Las dos filas siguientes usan todos los hilos lógicos inventariados: 12 en la PC y 16 en el clúster. Open MPI asignó un rango por núcleo físico (seis en la PC y dos en la laptop), sin sobreasignación; cada rango usó dos hilos OpenMP. El cálculo del clúster bajó a **1,235 s**, **33,2 % menos** que la PC completa (**1,848 s**). El tiempo total del clúster fue **18,149 s**, **8,49 veces** el de la PC (**2,136 s**). Frente al clúster anterior de cuatro hilos, el cálculo mejoró **28,6 %**, pero el total aumentó **3,2 %**. Además, la PC con 12 hilos no mejoró su resultado de cálculo de cuatro hilos: fue alrededor de **8,7 % más lenta**. La PC se conectó por Ethernet y la laptop por Wi-Fi de 2,4 GHz.

Los CSV de [1024 × 1024](resultados_piloto.csv), [1536 × 1536](resultados_piloto_n1536.csv), [2048 × 2048 con cuatro hilos](resultados_piloto_n2048.csv) y [2048 × 2048 con todos los hilos](resultados_piloto_n2048_full_hilos.csv) contienen `kernel_s` y `total_s`. Las medianas usan cinco corridas por modo para 1024 y 1536, y tres por modo para ambos resultados de 2048. Cada CSV incluye un calentamiento por modo, excluido de la mediana. Los metadatos de equipo del CSV identifican el rango 0, que corrió en WSL en ambos modos. La columna `modo` distingue PC local y clúster.

## Cómo repetir el piloto

Se necesita Open MPI 5.0.11, GCC con OpenMP y GNU Patch en ambos nodos, y Python 3 en la PC. La PC ejecuta `mpirun` desde WSL y debe poder iniciar sesión en Omarchy por SSH con una clave autorizada y una huella ya verificada. La instalación remota de Arch se encuentra en `/usr`.

En ambos nodos, desde la raíz de la misma revisión del repositorio, compila el ejecutable en la misma ruta absoluta. En WSL, antepón al `PATH` la instalación de Open MPI 5.0.11 si hay más de una versión.

```bash
bash CLUSTER/build_linux.sh /tmp/matrices-cluster/bin "$(git rev-parse --short HEAD)"
```

Desde WSL, sustituye las tres variables por los datos de tu red y lanza el piloto. Las rutas predeterminadas de SSH son `~/.ssh/id_ed25519_cluster` y `~/.ssh/known_hosts_matrices_cluster`. Se pueden cambiar con `CLUSTER_SSH_KEY` y `CLUSTER_KNOWN_HOSTS`.

```bash
export CLUSTER_REMOTE_HOST=192.168.0.20
export CLUSTER_REMOTE_USER=usuario
export CLUSTER_LAN_CIDR=192.168.0.0/24
mkdir -p CLUSTER/build
python3 CLUSTER/piloto_linux.py --size 1536 /tmp/matrices-cluster/bin/c_paralelo CLUSTER/build/piloto-n1536.csv
python3 CLUSTER/piloto_linux.py --size 2048 --repetitions 3 --timeout 300 /tmp/matrices-cluster/bin/c_paralelo CLUSTER/build/piloto-n2048.csv
python3 CLUSTER/piloto_linux.py --size 2048 --repetitions 3 --timeout 300 --threads 2 --local-processes 6 --remote-processes 2 /tmp/matrices-cluster/bin/c_paralelo CLUSTER/resultados_piloto_n2048_full_hilos.csv
```

El lanzador usa TCP 30000–30007 para el control de MPI y TCP 30008–30031 para los datos. Los firewalls deben permitir esos rangos entre ambos nodos. La laptop también debe aceptar el puerto SSH desde la PC.

Para comprobar los colectivos sin ejecutar la multiplicación completa, compila [mpi_diagnostico.c](mpi_diagnostico.c) en ambos nodos en la misma ruta:

```bash
mpicc -std=c11 -O2 -fopenmp CLUSTER/mpi_diagnostico.c -o /tmp/mpi_diagnostico
```

Desde WSL, `bash CLUSTER/run_linux.sh cluster /tmp/mpi_diagnostico` valida Bcast, Scatterv, Gatherv, Allreduce, barrera y OpenMP. Puedes fijar los rangos con `CLUSTER_LOCAL_PROCESSES` y `CLUSTER_REMOTE_PROCESSES` antes de ejecutarlo.

El piloto ejecuta `producto2` en ambas modalidades y luego usa el tamaño indicado por `--size` (1024 por defecto), semilla 42, dos hilos OpenMP por proceso, afinidad de un rango MPI por núcleo físico, orden alternado y un calentamiento por modalidad. Por defecto, usa dos rangos en la PC y uno por equipo en modo clúster. `--local-processes` y `--remote-processes` cambian esa distribución; en la prueba completa se usaron seis y dos, respectivamente. `--threads` fija los hilos OpenMP por rango. `--repetitions` fija el número de corridas medidas (cinco por defecto) y `--timeout` limita la duración de cada corrida, incluida la validación.
