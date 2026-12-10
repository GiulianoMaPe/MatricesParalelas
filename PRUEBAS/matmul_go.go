/*
 * matmul_go.go - Multiplicacion de matrices paralela en Go (autonoma).
 *
 * Recibe N y T como argumentos posicionales:
 *   ./matmul_go <N> <T>
 *
 * Compilacion:
 *   go build -o matmul_go matmul_go.go
 */
package main

import (
	"fmt"
	"math"
	"os"
	"runtime"
	"strconv"
	"sync"
	"time"
)

func nowSeconds() float64 {
	return float64(time.Now().UnixNano()) / 1e9
}

func pseudoRandom(seed *uint32) float64 {
	*seed = (*seed * 1664525 + 1013904223)
	v := int64(*seed%2001) - 1000
	return float64(v) / 1000.0
}

func main() {
	if len(os.Args) != 3 {
		fmt.Fprintf(os.Stderr, "Uso: %s <N> <T>\n", os.Args[0])
		os.Exit(1)
	}

	n, err := strconv.Atoi(os.Args[1])
	if err != nil || n <= 0 {
		fmt.Fprintf(os.Stderr, "ERROR: N debe ser un entero positivo\n")
		os.Exit(1)
	}
	t, err := strconv.Atoi(os.Args[2])
	if err != nil || t <= 0 {
		fmt.Fprintf(os.Stderr, "ERROR: T debe ser un entero positivo\n")
		os.Exit(1)
	}

	count := n * n
	a := make([]float64, count)
	b := make([]float64, count)
	c := make([]float64, count)
	ref := make([]float64, count)

	seed := uint32(n*1664525 + 1013904223)
	for i := 0; i < count; i++ {
		a[i] = pseudoRandom(&seed)
		b[i] = pseudoRandom(&seed)
	}

	/* Referencia secuencial (fuera del tiempo del kernel). */
	for i := 0; i < n; i++ {
		for j := 0; j < n; j++ {
			var sum float64
			for k := 0; k < n; k++ {
				sum += a[i*n+k] * b[k*n+j]
			}
			ref[i*n+j] = sum
		}
	}

	runtime.GOMAXPROCS(t)

	/* Particion de filas en bloques contiguos, uno por hilo. */
	blockSize := n / t
	if blockSize < 1 {
		blockSize = 1
	}

	k0 := nowSeconds()
	var wg sync.WaitGroup
	for w := 0; w < t; w++ {
		start := w * blockSize
		end := start + blockSize
		if w == t-1 {
			end = n
		}
		if start >= n {
			break
		}
		wg.Add(1)
		go func(s, e int) {
			defer wg.Done()
			for i := s; i < e; i++ {
				row := i * n
				for k := 0; k < n; k++ {
					v := a[row+k]
					brow := k * n
					for j := 0; j < n; j++ {
						c[row+j] += v * b[brow+j]
					}
				}
		 }
		}(start, end)
	}
	wg.Wait()
	k1 := nowSeconds()
	t1 := nowSeconds()

	kernelS := k1 - k0
	totalS := t1 - k0

	/* Validar contra la referencia. */
	ok := true
	for i := 0; i < count && ok; i++ {
		expected := ref[i]
		diff := math.Abs(c[i] - expected)
		tol := 1e-9 + 1e-9*math.Abs(expected)
		if math.IsNaN(c[i]) || math.IsInf(c[i], 0) || diff > tol {
			ok = false
		}
	}

	fmt.Println("========================================")
	fmt.Println("           RESULTADO (Go)")
	fmt.Println("========================================")
	fmt.Printf("Lenguaje: Go\n")
	fmt.Printf("Tamano N: %d\n", n)
	fmt.Printf("Hilos T: %d\n", t)
	fmt.Printf("Tiempo kernel (s): %.9f\n", kernelS)
	fmt.Printf("Tiempo total (s):  %.9f\n", totalS)
	if ok {
		fmt.Println("Validacion: OK")
	} else {
		fmt.Println("Validacion: ERROR")
	}
	fmt.Println("========================================")
}
