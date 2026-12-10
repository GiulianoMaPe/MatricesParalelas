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

/* Tamaños de matriz predefinidos para elegir en el menú */
static const int MATRIX_SIZES[] = {64, 128, 256, 512, 1024, 1536, 2048, 20248};
static const int NUM_MATRIX_SIZES = sizeof(MATRIX_SIZES) / sizeof(MATRIX_SIZES[0]);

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

/* Muestra el menú de tamaños de matriz y devuelve el tamaño seleccionado */
static int select_matrix_size(void) {
    int opcion = 0;
    for (;;) {
        printf("\n========================================\n");
        printf("   SELECCIONE TAMANO DE MATRIZ (N x N)\n");
        printf("========================================\n");
        for (int i = 0; i < NUM_MATRIX_SIZES; ++i) {
            printf("%d. N = %d\n", i + 1, MATRIX_SIZES[i]);
        }
        printf("%d. Otro (ingresar manualmente)\n", NUM_MATRIX_SIZES + 1);
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            clear_stdin();
            printf("Opcion invalida.\n");
            continue;
        }
        clear_stdin();

        if (opcion >= 1 && opcion <= NUM_MATRIX_SIZES) {
            return MATRIX_SIZES[opcion - 1];
        } else if (opcion == NUM_MATRIX_SIZES + 1) {
            int n = 0;
            read_positive_int("Ingrese tamano de la matriz N (NxN): ", &n);
            return n;
        } else {
            printf("Opcion invalida. Elija entre 1 y %d.\n", NUM_MATRIX_SIZES + 1);
        }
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

/* Ejecuta la multiplicacion en Go lanzando el binario externo. */
static int run_go(int n, int t) {
    const char *path = "./matmul_go.exe";
    if (access(path, X_OK) != 0) {
        fprintf(stderr, "\nERROR: no se encontro el binario Go './matmul_go.exe'.\n");
        fprintf(stderr, "Compilalo primero con:\n");
        fprintf(stderr, "    go build -o matmul_go.exe matmul_go.go\n");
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

/* Obtiene el número máximo de hilos disponibles (núcleos lógicos) */
static int get_max_threads(void) {
    int max_threads = omp_get_max_threads();
    return max_threads > 0 ? max_threads : 1;
}

/* Prueba conectividad SSH a los nodos remotos */
static int test_ssh_connectivity(void) {
    printf("\n========================================\n");
    printf("       PRUEBA DE CONECTIVIDAD SSH\n");
    printf("========================================\n");
    
    const char *hosts[] = {
        "giuli@26.156.102.200 -p 2222",
        "sistema@26.107.24.235 -p 2222"
    };
    const int num_hosts = 2;
    const char *wsl_distro = "Ubuntu-24.04";
    
    for (int i = 0; i < num_hosts; i++) {
        printf("\nProbando: ssh %s ...\n", hosts[i]);
        
        char cmd[512];
        snprintf(cmd, sizeof(cmd),
                 "wsl.exe -d %s -- bash -c "
                 "\"ssh -o BatchMode=yes -o ConnectTimeout=10 -o StrictHostKeyChecking=no %s 'echo OK'\" 2>&1",
                 wsl_distro, hosts[i]);
        
        int rc = system(cmd);
        if (rc == 0) {
            printf("✓ Conexión exitosa a %s\n", hosts[i]);
        } else {
            printf("✗ FALLO conexión a %s (codigo: %d)\n", hosts[i], rc);
            printf("  Verifica:\n");
            printf("  - Clave SSH en ~/.ssh/id_ed25519_cluster\n");
            printf("  - known_hosts en ~/.ssh/known_hosts_matrices_cluster\n");
            printf("  - Puerto 2222 abierto en firewall/router\n");
            printf("  - Usuario correcto (giuli/sistema)\n");
        }
    }
    
    // También verifica claves locales
    printf("\nVerificando claves SSH en WSL (%s)...\n", wsl_distro);
    char check_keys[512];
    snprintf(check_keys, sizeof(check_keys),
             "wsl.exe -d %s -- bash -c "
             "\"ls -la /home/giuli/.ssh/id_ed25519_cluster /home/giuli/.ssh/known_hosts_matrices_cluster 2>&1\"",
             wsl_distro);
    system(check_keys);
    
    printf("========================================\n");
    printf("Presione Enter para continuar...");
    clear_stdin();
    return 0;
}

/* Ejecuta la prueba en Cluster (MPI distribuido via WSL) */
static int run_cluster(int n) {
    int max_threads = get_max_threads();
    printf("\n========================================\n");
    printf("       EJECUTANDO PRUEBA CLUSTER (MPI)\n");
    printf("========================================\n");
    printf("Tamano N: %d\n", n);
    printf("Hilos OpenMP por proceso: 2\n");
    printf("Procesos locales: 6\n");
    printf("Procesos remotos: 2\n");
    printf("----------------------------------------\n");

    /* Variables de entorno para el cluster SSH */
    setenv("CLUSTER_REMOTE_HOST", "26.156.102.200", 1);
    setenv("CLUSTER_REMOTE_USER", "giuli", 1);
    setenv("CLUSTER_LAN_CIDR", "26.156.102.0/24", 1);
    setenv("CLUSTER_SSH_KEY", "/home/giuli/.ssh/id_ed25519_cluster", 1);
    setenv("CLUSTER_KNOWN_HOSTS", "/home/giuli/.ssh/known_hosts_matrices_cluster", 1);
    setenv("OMP_NUM_THREADS", "2", 1);
    setenv("CLUSTER_LOCAL_PROCESSES", "6", 1);
    setenv("CLUSTER_REMOTE_PROCESSES", "2", 1);

    /* Llamada al piloto via WSL */
    char cmd[1024];
    snprintf(cmd, sizeof(cmd),
             "wsl.exe -d Ubuntu-24.04 -- bash -c "
             "\"cd /mnt/d/Escritorio/Proyectos/MatricesParalelas && "
             "export CLUSTER_REMOTE_HOST=26.156.102.200 "
             "CLUSTER_REMOTE_USER=giuli "
             "CLUSTER_LAN_CIDR=26.156.102.0/24 "
             "CLUSTER_SSH_KEY=/home/giuli/.ssh/id_ed25519_cluster "
             "CLUSTER_KNOWN_HOSTS=/home/giuli/.ssh/known_hosts_matrices_cluster "
             "OMP_NUM_THREADS=2 "
             "CLUSTER_LOCAL_PROCESSES=6 "
             "CLUSTER_REMOTE_PROCESSES=2 && "
             "python3 CLUSTER/piloto_linux.py --size %d --repetitions 3 --timeout 300 "
             "--threads 2 --local-processes 6 --remote-processes 2 "
             "/tmp/matrices-cluster/bin/c_paralelo CLUSTER/resultados_piloto_n%d.csv\" 2>&1",
             n, n);

    printf("Ejecutando cluster MPI distribuido...\n");
    printf("(Esto puede tardar varios minutos)\n");
    int rc = system(cmd);

    printf("========================================\n");
    printf("Cluster finalizado (codigo: %d)\n", rc);
    printf("========================================\n");
    return rc;
}

/* Ejecuta la prueba en CUDA (distribuido via WSL) */
static int run_cuda(int n) {
    printf("\n========================================\n");
    printf("        EJECUTANDO PRUEBA CUDA (Cluster GPU)\n");
    printf("========================================\n");
    printf("Tamano N: %d\n", n);
    printf("----------------------------------------\n");

    /* Llamada al script CUDA cluster via WSL */
    char cmd[1024];
    snprintf(cmd, sizeof(cmd),
             "wsl.exe -d Ubuntu-24.04 -- bash -c "
             "\"cd /mnt/d/Escritorio/Proyectos/MatricesParalelas && "
             "python3 CLUSTER/cuda_cluster.py %d --seed 42 --output-dir CLUSTER/salidas_cuda\" 2>&1",
             n);

    printf("Ejecutando multiplicación CUDA distribuida...\n");
    printf("(Esto puede tardar varios minutos, requiere 2 GPUs remotas)\n");
    int rc = system(cmd);

    printf("========================================\n");
    printf("CUDA finalizado (codigo: %d)\n", rc);
    printf("========================================\n");
    return rc;
}

int main(void) {
    int opcion = 0;

    for (;;) {
        printf("\n========================================\n");
        printf("   MENU DE PRUEBAS DE MATRIZ PARALELA\n");
        printf("========================================\n");
        printf("1. Ejecutar en C (OpenMP)\n");
        printf("2. Ejecutar en Go\n");
        printf("3. Ejecutar en Cluster (hilos: max)\n");
        printf("4. Ejecutar en CUDA (hilos: max)\n");
        printf("5. Probar conectividad SSH (cluster/CUDA)\n");
        printf("6. Salir\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            clear_stdin();
            printf("Opcion invalida.\n");
            continue;
        }
        clear_stdin();

        if (opcion == 6) {
            printf("Saliendo...\n");
            break;
        }
        if (opcion < 1 || opcion > 5) {
            printf("Opcion invalida. Elija entre 1 y 6.\n");
            continue;
        }

        int n = 0, t = 0;
        int rc = 0;

        if (opcion == 5) {
            rc = test_ssh_connectivity();
        } else {
            n = select_matrix_size();

            if (opcion == 1 || opcion == 2) {
                read_positive_int("Ingrese cantidad de hilos T: ", &t);
                printf("\nConfiguracion: lenguaje=%s, N=%d, T=%d\n",
                       opcion == 1 ? "C" : "Go", n, t);
            } else if (opcion == 3) {
                t = get_max_threads();
                printf("\nConfiguracion: Cluster, N=%d, T=%d (max)\n", n, t);
            } else if (opcion == 4) {
                t = get_max_threads();
                printf("\nConfiguracion: CUDA, N=%d\n", n);
            }

            printf("Ejecutando una prueba...\n\n");

            if (opcion == 1) {
                rc = run_c(n, t);
            } else if (opcion == 2) {
                rc = run_go(n, t);
            } else if (opcion == 3) {
                rc = run_cluster(n);
            } else if (opcion == 4) {
                rc = run_cuda(n);
            }
        }

        if (rc != 0) {
            printf("(La prueba finalizo con codigo de salida %d)\n", rc);
        }

        printf("\nPresione Enter para volver al menu...");
        clear_stdin();
    }

    return 0;
}
