# Piloto de MPI en dos equipos

Este piloto compara el programa híbrido en Ubuntu WSL con el mismo programa repartido entre Ubuntu WSL y Omarchy. El [inventario de hardware](inventario_hardware.md) describe ambas máquinas.

## Qué se reutiliza

| Ubicación original | Uso en el piloto |
| --- | --- |
| [`c_paralelo/src/main.c`](../c_paralelo/src/main.c) | CLI, colectivas MPI, referencia secuencial, validación y CSV. Durante la compilación se aplica el parche Linux a una copia temporal. |
| [`c_paralelo/src/`](../c_paralelo/src/) y [`c_paralelo/include/`](../c_paralelo/include/) | Generación y lectura de matrices, reparto de filas y multiplicación OpenMP. Se compilan directamente los archivos originales. |
| [`tests/fixtures/producto2.input.txt`](../tests/fixtures/producto2.input.txt) y [su resultado esperado](../tests/fixtures/producto2.expected.txt) | Se coteja la matriz de salida de cada modalidad con el resultado original. |
| [Protocolo de medición](../docs/protocolo_medicion.md) | Se conservan las fronteras de `kernel_s` y `total_s`, la semilla reproducible y el descarte del calentamiento para las medianas. |

El [parche para Linux](c_paralelo-linux.patch) sustituye las llamadas a Windows para archivos, fecha, metadatos y diagnóstico de afinidad. El código que multiplica matrices y el reparto MPI se toman del programa original.

## Resultados del piloto

Se compiló la revisión `a7099a092501665a27d543697079d0ff4c337f7a` con GCC 15.2.0 en WSL y GCC 16.2.1 en Omarchy. Los dos nodos usaron Open MPI 5.0.11. El lanzador confirmó dos procesos en la PC en modo local y un proceso por equipo en modo clúster. En ambas modalidades, `producto2` devolvió exactamente la matriz esperada.

La comparación usa `kernel_s`, el mayor tiempo de multiplicación OpenMP entre los dos procesos de cada corrida. El cronómetro cubre la multiplicación local y su sincronización OpenMP. La difusión de B, el reparto de A, la recolección de C y el vaciado de la matriz quedan fuera de ese intervalo.

| Modalidad | Mediana de cálculo | Rango del tiempo de cálculo |
| --- | ---: | ---: |
| Dos procesos en la PC | 0,108937 s | 0,100640–0,127789 s |
| Un proceso en cada equipo | 0,217616 s | 0,214527–0,224230 s |

El tiempo de cálculo mediano del clúster fue **2,00 veces** el tiempo local para este tamaño. La comparación refleja el rendimiento de los dos equipos y sus compiladores durante el cálculo.

El [CSV de las corridas](resultados_piloto.csv) contiene `kernel_s` y `total_s`. Las doce filas incluyen dos calentamientos, excluidos de la tabla. Los metadatos de equipo del CSV identifican el rango 0, que corrió en WSL en ambos modos. La columna `modo` distingue ambas configuraciones.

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
python3 CLUSTER/piloto_linux.py /tmp/matrices-cluster/bin/c_paralelo CLUSTER/build/piloto.csv
```

El lanzador usa TCP 30000–30007 para el control de MPI y TCP 30008–30031 para los datos. Los firewalls deben permitir esos rangos entre ambos nodos. La laptop también debe aceptar el puerto SSH desde la PC.

El piloto ejecuta `producto2` en ambas modalidades. Luego usa matrices de 1024 × 1024, semilla 42, dos procesos y dos hilos OpenMP por proceso. Se reserva un núcleo físico para cada hilo, se alterna el orden de las modalidades y se hace un calentamiento y cinco repeticiones medidas por modalidad.
