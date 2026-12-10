# PRUEBAS — Menú de una sola ejecución de matriz

Ejecutable por terminal que muestra un menú para probar **una sola matriz** a la vez (no las 198 pruebas). El usuario elige:

1. Lenguaje (**C** o **Go**)
2. Tamaño de la matriz **N** (N × N)
3. Cantidad de hilos **T**

Luego ejecuta una única prueba y muestra tiempos (kernel y total) más la validación contra una referencia secuencial.

## Archivos

| Archivo | Descripción |
|---------|-------------|
| `menu.c` | Menú interactivo en C. Incluye la multiplicación en C con OpenMP. |
| `matmul_go.go` | Código fuente de la multiplicación en Go (autónomo). |
| `Makefile` | Reglas de compilación. |
| `README.md` | Esta ayuda. |

## Compilar

### Menú en C (requiere gcc)
```bash
make
# o
make menu
```
Esto genera `./menu`.

### Binario Go (requiere `go` instalado)
```bash
make matmul_go
```
Esto genera `./matmul_go`. Se necesita para que la opción "Ejecutar en Go" del menú funcione.

> Nota: en este entorno no hay `go` instalado, por lo que `make matmul_go` fallará hasta que instales Go. El menú en C sí compila y funciona.

## Ejecutar

```bash
./menu
```

El menú te pedirá:
1. Opción: `1` para C, `2` para Go, `3` para salir.
2. `N`: tamaño de la matriz (ej. 100, 500, 1000).
3. `T`: cantidad de hilos (ej. 1, 2, 4, 8).

Al terminar la prueba verás algo como:

```
========================================
           RESULTADO (C / OpenMP)
========================================
Lenguaje: C
Tamano N: 500
Hilos T: 4
Tiempo kernel (s): 0.123456789
Tiempo total (s):  0.123456789
Validacion: OK
========================================
```

Presiona Enter para volver al menú y probar otra configuración, o elige `3` para salir.

## Sin CUDA ni cluster

Esta versión deliberadamente **no incluye CUDA ni cluster**, tal como se pidió. Es solo CPU con OpenMP (C) y goroutines (Go).
