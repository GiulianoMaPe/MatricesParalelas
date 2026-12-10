# Multiplicación distribuida con CUDA

## Lanzadores para repetir cada prueba

Desde la raíz del repositorio en PowerShell, ejecuta el lanzador del tamaño que quieras probar. Ambos usan la semilla 42 y reparten la mitad de las filas a cada PC.

```powershell
.\CLUSTER\cuda_20248.cmd
.\CLUSTER\cuda_2048.cmd
```

Los dos lanzadores llaman a `cuda_cluster.cmd`, que inicia Ubuntu 24.04 en WSL, compila el ejecutable local `CLUSTER/build/multiplicar_cuda` y compila el mismo código en el equipo remoto por SSH. Usan el entorno CUDA de cada PC y la conexión a `giuli@26.156.102.200:2222` con la clave y la huella SSH ya configuradas. [Lanzador de 20 248](cuda_20248.cmd) · [Lanzador de 2 048](cuda_2048.cmd) · [Coordinador en WSL](cuda_cluster.py)

Cada equipo prepara sus datos y avisa cuando está listo. El coordinador da la señal de salida a ambos, espera sus bloques y los une en orden de filas. Cada corrida guarda la matriz, el SHA-256, las métricas y los registros de ambos procesos en una carpeta nueva dentro de `CLUSTER/salidas_cuda/`.

## Corrida de 20 248 × 20 248

La corrida del 10 de diciembre de 2026 usó CUDA 12.9 y cuBLAS en dos PC con WSL 2. Se generaron A y B con la semilla 42 y el generador determinista del proyecto. Cada equipo generó B y las filas de A asignadas localmente. La multiplicación en doble precisión mantuvo B en la GPU y procesó bloques de hasta 256 filas para limitar el consumo de VRAM.

| Equipo | Filas de C, base 0 | Tiempo de GPU | Tiempo del proceso |
| --- | ---: | ---: | ---: |
| `sistema`, GTX 1660 Ti | 0–10123 | 50,661 s | 223,320 s |
| `giuli`, GTX 1070 | 10124–20247 | 62,084 s | 70,687 s |

El tiempo de GPU suma los intervalos de las llamadas a `cublasDgemm`. El tiempo del proceso incluye generación, transferencias entre CPU y GPU, validación y escritura local. Ambos equipos pasaron una prueba de 17 × 17 contra una referencia independiente en CPU. En la corrida grande comprobaron `Cx ≈ A(Bx)` en cada fila con dos vectores de signos.

La sesión SSH de `giuli` se interrumpió durante la primera copia. Tras restablecerla, se recuperó el bloque original y se verificó su SHA-256. El archivo `C_20248x20248_distribuida.f64` reúne las 10 124 filas originales de cada PC y su SHA-256 es `d9e2f7a9c339933412513b90beea9be944e6b8b31d2a2e9057c0c7864949dd6d`. En la matriz final, 12 muestras comparadas con la referencia en CPU dieron un error absoluto máximo de `3,49942 × 10⁻¹³`. [Hashes de 20248](evidencia_cuda/20248/resultado.txt) · [Registro de sistema](evidencia_cuda/20248/sistema.txt) · [Registro de Giuli](evidencia_cuda/20248/giuli.txt)

## Corrida de 2 048 × 2 048

La corrida del 10 de diciembre de 2026 usó las mismas GPU, CUDA 12.9, cuBLAS en doble precisión y semilla 42. Se ejecutó con `cuda_cluster.cmd 2048`.

| Equipo | Filas de C, base 0 | Tiempo de GPU | Tiempo del proceso |
| --- | ---: | ---: | ---: |
| `sistema`, GTX 1660 Ti | 0–1023 | 0,090184 s | 4,239330 s |
| `giuli`, GTX 1070 | 1024–2047 | 0,092299 s | 0,443636 s |

Desde la señal de salida hasta que terminaron ambos procesos transcurrieron **0,965420 s**. Esa fase abarca cálculo, validación y escritura de los bloques locales. El coordinador midió **12,437094 s** desde el lanzamiento hasta el cierre de ambos procesos, incluida la preparación y la espera en la barrera. Luego tardó **12,493424 s** en consultar el hash de Giuli y recibir su bloque. Los tiempos de GPU son los acumulados de `cublasDgemm` y los tiempos del proceso por equipo excluyen su espera en la barrera.

El producto `C_2048x2048_distribuida.f64` contiene 4 194 304 valores y ocupa 33 554 432 bytes. El bloque copiado de Giuli coincidió con su SHA-256 de origen. La comparación de 12 elementos con una referencia en CPU arrojó un error absoluto máximo de `2,665 × 10⁻¹⁴`. El SHA-256 de la matriz ensamblada es `b12e5a6194bfd935c4e77ad9aae77b6a2c36b6576df6d30f1d3cfa9f5d55fd26`. [Métricas y hashes de 2048](evidencia_cuda/2048/resultado.json) · [Registro de sistema](evidencia_cuda/2048/sistema.txt) · [Registro de Giuli](evidencia_cuda/2048/giuli.txt)

## Compilar y ejecutar un bloque manualmente

En cada entorno WSL, carga la configuración de CUDA y compila desde la raíz del repositorio. La instalación de `sistema` se encuentra en `/usr/local/cuda-12.9`. La de `giuli` está en su directorio de usuario. El entorno de `giuli` selecciona GCC 14 y las cabeceras y bibliotecas de Ubuntu 24.04 cuando se compila código `.cu` con `nvcc`. [Guía de NVIDIA para CUDA en WSL](https://docs.nvidia.com/cuda/archive/12.9.2/wsl-user-guide/index.html)

```bash
source ~/.config/matrices-cuda/entorno.sh
nvidia-smi
nvcc --version
g++ -O3 -std=c++17 -I"$CUDA_HOME/include" CLUSTER/multiplicar_cuda.cpp \
    -L"$CUDA_HOME/lib64" -Wl,-rpath,"$CUDA_HOME/lib64" -lcublas -lcudart \
    -o multiplicar_cuda
```

Ejecuta la primera orden en `sistema` y la segunda en `giuli`, en dos sesiones. Desde WSL en `sistema`, se accede a `giuli` con `ssh -p 2222 giuli@26.156.102.200`. Carga el entorno de CUDA en cada sesión que ejecuta el programa.

```bash
./multiplicar_cuda 20248 42 0 10124 C_0_10123.f64
./multiplicar_cuda 20248 42 10124 10124 C_10124_20247.f64
```

Cada archivo contiene `10124 × 20248` valores y ocupa 1 639 926 016 bytes. Copia el segundo bloque a `sistema` y concatena los dos en orden de filas.

```bash
cat C_0_10123.f64 C_10124_20247.f64 > C_20248x20248.f64
wc -c C_20248x20248.f64
sha256sum C_20248x20248.f64
```

El producto completo contiene 409 981 504 elementos y ocupa 3 279 852 032 bytes. El formato es binario `float64` little-endian, por filas, sin encabezado. En NumPy se puede abrir mediante `numpy.memmap("C_20248x20248.f64", dtype="<f8", mode="r", shape=(20248, 20248))`.
