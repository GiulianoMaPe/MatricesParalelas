/*
 * menu.c - Ejecutable de menu para probar una unica ejecucion de matriz paralela.
 *
 * El usuario elige:
 *   1. Lenguaje (C o Go)
 *   2. Tamano de la matriz N (N x N)
 *   3. Cantidad de hilos T
 *
 * Luego ejecuta UNA sola prueba y muestra el resultado.
 *
 * Compilacion (C):
 *   gcc -O2 -fopenmp -o menu menu.c
 *
 * El modo Go ejecuta un binario externo llamado ./matmul_go (compilarlo aparte
 * con: go build -o matmul_go matmul_go.go). Si no existe, se avisa al usuario.
 */
#define _POSIX_C_SOURCE 200809L

#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

static double now_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

static double pseudo_random(unsigned *seed) {
    *seed = (*seed * 1664525u + 1013904223u);
    int v = (int)((*seed % 2001u) - 1000u);
    return (double)v / 1000.0;
}

/* Limpia el resto de la linea en stdin despues de un scanf. */
static void clear_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Lee un entero positivo; devuelve 1 si tuvo exito. */
static int read_positive_int(const char *prompt, int *out) {
    int v;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &v) != 1) {
            clear_stdin();
            printf("Entrada invalida. Intente de nuevo.\n");
            continue;
        }
        clear_stdin();
        if (v <= 0) {
            printf("Debe ser un entero positivo. Intente de nuevo.\n");
            continue;
        }
        *out = v;
        return 1;
    }
}

/* Ejecuta la multiplicacion en C (OpenMP) dentro del mismo proceso. */
static int run_c(int n, int t) {
    size_t count = (size_t)n * (size_t)n;
    double *a = (double *)malloc(count * sizeof(double));
    double *b = (double *)malloc(count * sizeof(double));
    double *c = (double *)calloc(count, sizeof(double));
    double *ref = (double *)malloc(count * sizeof(double));
    if (!a || !b || !c || !ref) {
        fprintf(stderr, "ERROR: no se pudo reservar memoria para N=%d.\n", n);
        free(a); free(b); free(c); free(ref);
        return 1;
    }

    unsigned seed = (unsigned)(n * 1664525u + 1013904223u);
    for (size_t i = 0; i < count; ++i) {
        a[i] = pseudo_random(&seed);
        b[i] = pseudo_random(&seed);
    }

    /* Referencia secuencial (fuera del tiempo del kernel). */
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double sum = 0.0;
            for (int k = 0; k < n; ++k) {
                sum += a[(size_t)i * n + k] * b[(size_t)k * n + j];
            }
            ref[(size_t)i * n + j] = sum;
        }
    }

    /* Kernel paralelo con T hilos. */
    omp_set_num_threads(t);
    double k0 = now_seconds();
#pragma omp parallel for schedule(static)
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            double a_ik = a[(size_t)i * n + k];
            const double *b_row = b + (size_t)k * n;
            double *c_row = c + (size_t)i * n;
            for (int j = 0; j < n; ++j) {
                c_row[j] += a_ik * b_row[j];
            }
        }
    }
    double k1 = now_seconds();
    double t1 = now_seconds();

    double kernel_s = k1 - k0;
    double total_s = t1 - k0;

    int ok = 1;
    for (size_t i = 0; i < count && ok; ++i) {
        double expected = ref[i];
        double diff = fabs(c[i] - expected);
        double tol = 1e-9 + 1e-9 * fabs(expected);
        if (!isfinite(c[i]) || diff > tol) {
            ok = 0;
        }
    }

    printf("\n========================================\n");
    printf("           RESULTADO (C / OpenMP)\n");
    printf("========================================\n");
    printf("Lenguaje: C\n");
    printf("Tamano N: %d\n", n);
    printf("Hilos T: %d\n", t);
    printf("Tiempo kernel (s): %.9f\n", kernel_s);
    printf("Tiempo total (s):  %.9f\n", total_s);
    printf("Validacion: %s\n", ok ? "OK" : "ERROR");
    printf("========================================\n");

    free(a);
    free(b);
    free(c);
    free(ref);
    return ok ? 0 : 1;
}

/* Ejecuta la multiplicacion en Go lanzando el binario externo ./matmul_go. */
static int run_go(int n, int t) {
    const char *path = "./matmul_go";
    if (access(path, X_OK) != 0) {
        fprintf(stderr, "\nERROR: no se encontro el binario Go './matmul_go'.\n");
        fprintf(stderr, "Compilalo primero con:\n");
        fprintf(stderr, "    go build -o matmul_go matmul_go.go\n");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        char n_str[32], t_str[32];
        snprintf(n_str, sizeof(n_str), "%d", n);
        snprintf(t_str, sizeof(t_str), "%d", t);
        execl(path, path, n_str, t_str, (char *)NULL);
        perror("execl");
        _exit(127);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return 1;
    }
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    return 1;
}

int main(void) {
    int opcion = 0;

    for (;;) {
        printf("\n========================================\n");
        printf("   MENU DE PRUEBAS DE MATRIZ PARALELA\n");
        printf("========================================\n");
        printf("1. Ejecutar en C (OpenMP)\n");
        printf("2. Ejecutar en Go\n");
        printf("3. Salir\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            clear_stdin();
            printf("Opcion invalida.\n");
            continue;
        }
        clear_stdin();

        if (opcion == 3) {
            printf("Saliendo...\n");
            break;
        }
        if (opcion != 1 && opcion != 2) {
            printf("Opcion invalida. Elija 1, 2 o 3.\n");
            continue;
        }

        int n = 0, t = 0;
        read_positive_int("Ingrese tamano de la matriz N (NxN): ", &n);
        read_positive_int("Ingrese cantidad de hilos T: ", &t);

        printf("\nConfiguracion: lenguaje=%s, N=%d, T=%d\n",
               opcion == 1 ? "C" : "Go", n, t);
        printf("Ejecutando una prueba...\n\n");

        int rc;
        if (opcion == 1) {
            rc = run_c(n, t);
        } else {
            rc = run_go(n, t);
        }

        if (rc != 0) {
            printf("(La prueba finalizo con codigo de salida %d)\n", rc);
        }

        printf("\nPresione Enter para volver al menu...");
        clear_stdin();
    }

    return 0;
}
