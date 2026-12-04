#include <mpi.h>

#include <stdio.h>
#include <stdlib.h>

enum { DIMENSION = 8 };

static void stage(int rank, const char *name) {
    fprintf(stderr, "rank %d: %s\n", rank, name);
    fflush(stderr);
}

int main(int argc, char **argv) {
    int rank, processes, provided, ok = 1, all_ok = 0;
    int observed_threads = 0, min_threads = 0, max_threads = 0;
    double local_time, max_time = 0.0, min_time = 0.0;
    int *counts = NULL, *displacements = NULL;
    double *a = NULL, b[DIMENSION * DIMENSION], *local = NULL, *gathered = NULL;
    int base_rows, extra_rows, local_rows, total = DIMENSION * DIMENSION;
    int status;

    status = MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    if (status != MPI_SUCCESS) return 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &processes);
    stage(rank, "MPI_Init_thread");

    counts = (int *)calloc((size_t)processes, sizeof(*counts));
    displacements = (int *)calloc((size_t)processes, sizeof(*displacements));
    if (counts == NULL || displacements == NULL) {
        fputs("No se pudieron reservar los metadatos de reparto.\n", stderr);
        MPI_Abort(MPI_COMM_WORLD, 2);
    }
    base_rows = DIMENSION / processes;
    extra_rows = DIMENSION % processes;
    for (int p = 0; p < processes; ++p) {
        int rows = base_rows + (p < extra_rows ? 1 : 0);
        counts[p] = rows * DIMENSION;
        displacements[p] = p == 0 ? 0 : displacements[p - 1] + counts[p - 1];
    }
    local_rows = base_rows + (rank < extra_rows ? 1 : 0);
    local = (double *)calloc((size_t)(local_rows > 0 ? local_rows : 1) * DIMENSION,
                             sizeof(*local));
    if (rank == 0) {
        a = (double *)calloc((size_t)total, sizeof(*a));
        gathered = (double *)calloc((size_t)total, sizeof(*gathered));
        for (int i = 0; i < total; ++i) {
            a[i] = (double)(i + 1);
            b[i] = (double)(total - i);
        }
    }
    if (local == NULL || (rank == 0 && (a == NULL || gathered == NULL))) {
        fputs("No se pudo reservar memoria.\n", stderr);
        MPI_Abort(MPI_COMM_WORLD, 2);
    }

    stage(rank, "antes de MPI_Bcast");
    status = MPI_Bcast(b, total, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) ok = 0;
    stage(rank, "despues de MPI_Bcast");

    stage(rank, "antes de MPI_Scatterv");
    status = MPI_Scatterv(a, counts, displacements, MPI_DOUBLE, local,
                          counts[rank], MPI_DOUBLE, 0, MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) ok = 0;
    stage(rank, "despues de MPI_Scatterv");

    for (int i = 0; i < counts[rank]; ++i) local[i] += b[0];
    stage(rank, "antes de MPI_Gatherv");
    status = MPI_Gatherv(local, counts[rank], MPI_DOUBLE, gathered, counts,
                         displacements, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) ok = 0;
    stage(rank, "despues de MPI_Gatherv");

    status = MPI_Allreduce(&ok, &all_ok, 1, MPI_INT, MPI_MIN, MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) all_ok = 0;

    stage(rank, "antes de MPI_Barrier");
    status = MPI_Barrier(MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) all_ok = 0;
    stage(rank, "despues de MPI_Barrier");

    local_time = (double)rank + 0.5;
    status = MPI_Allreduce(&local_time, &max_time, 1, MPI_DOUBLE, MPI_MAX,
                           MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) all_ok = 0;
    stage(rank, "despues de MPI_Allreduce(double max)");

    local_time = (double)rank + 1.25;
    stage(rank, "antes de segundo MPI_Allreduce(double)");
    status = MPI_Allreduce(&local_time, &min_time, 1, MPI_DOUBLE, MPI_MIN,
                           MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) all_ok = 0;
    stage(rank, "despues de segundo MPI_Allreduce(double)");

#pragma omp parallel reduction(+:observed_threads)
    observed_threads += 1;
    stage(rank, "despues de OpenMP");
    status = MPI_Allreduce(&observed_threads, &min_threads, 1, MPI_INT, MPI_MIN,
                           MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) all_ok = 0;
    stage(rank, "despues de MPI_Allreduce(min)");
    status = MPI_Allreduce(&observed_threads, &max_threads, 1, MPI_INT, MPI_MAX,
                           MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) all_ok = 0;
    stage(rank, "despues de MPI_Allreduce(max)");
    status = MPI_Bcast(&all_ok, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (status != MPI_SUCCESS) all_ok = 0;
    stage(rank, "despues de MPI_Bcast(final)");
    if (rank == 0) {
        printf("MPI collectives: %s (%d rangos, hilos %d..%d, Bcast/Scatterv/Gatherv/Barrier/Allreduce).\n",
               all_ok ? "OK" : "ERROR", processes, min_threads, max_threads);
        fflush(stdout);
    }

    free(counts);
    free(displacements);
    free(local);
    free(a);
    free(gathered);
    MPI_Finalize();
    return all_ok ? 0 : 1;
}
