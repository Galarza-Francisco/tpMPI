#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char **argv) {
    int rank, size, n, i, j, filas_x_proc, filas_extra, mis_filas, offset;
    int *matriz = NULL, *vector = NULL, *mis_datos = NULL, *mi_res = NULL, *resultado = NULL;
    int *scounts = NULL, *displs = NULL, *rcounts = NULL, *rdispls = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        printf("Tamaño NxN: ");
        scanf("%d", &n);

        matriz = (int *)malloc(n * n * sizeof(int));
        vector = (int *)malloc(n * sizeof(int));

        printf("\nMatriz %dx%d:\n", n, n);
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                matriz[i*n + j] = i + j + 1;
                printf("%3d ", matriz[i*n + j]);
            }
            printf("\n");
        }

        printf("\nVector:\n");
        for (i = 0; i < n; i++) {
            vector[i] = i + 1;
            printf("%d ", vector[i]);
        }
        printf("\n\n");
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    filas_x_proc = n / size;
    filas_extra = n % size;
    mis_filas = (rank < filas_extra) ? filas_x_proc + 1 : filas_x_proc;

    if (rank != 0) vector = (int *)malloc(n * sizeof(int));
    MPI_Bcast(vector, n, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        scounts = (int *)malloc(size * sizeof(int));
        displs = (int *)malloc(size * sizeof(int));
        offset = 0;
        for (i = 0; i < size; i++) {
            int f = (i < filas_extra) ? filas_x_proc + 1 : filas_x_proc;
            scounts[i] = f * n;
            displs[i] = offset;
            offset += scounts[i];
        }
    }

    mis_datos = (int *)malloc(mis_filas * n * sizeof(int));
    MPI_Scatterv(matriz, scounts, displs, MPI_INT, mis_datos, mis_filas*n, MPI_INT, 0, MPI_COMM_WORLD);

    mi_res = (int *)malloc(mis_filas * sizeof(int));
    for (i = 0; i < mis_filas; i++) {
        mi_res[i] = 0;
        for (j = 0; j < n; j++) mi_res[i] += mis_datos[i*n + j] * vector[j];
    }

    printf("Proceso %d: %d fila(s)\n", rank, mis_filas);

    if (rank == 0) {
        rcounts = (int *)malloc(size * sizeof(int));
        rdispls = (int *)malloc(size * sizeof(int));
        offset = 0;
        for (i = 0; i < size; i++) {
            rcounts[i] = (i < filas_extra) ? filas_x_proc + 1 : filas_x_proc;
            rdispls[i] = offset;
            offset += rcounts[i];
        }
        resultado = (int *)malloc(n * sizeof(int));
    }

    MPI_Gatherv(mi_res, mis_filas, MPI_INT, resultado, rcounts, rdispls, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("\nResultado:\n");
        for (i = 0; i < n; i++) printf("%d ", resultado[i]);
        printf("\n");
        free(matriz); free(resultado); free(scounts); free(displs); free(rcounts); free(rdispls);
    }

    free(vector); free(mis_datos); free(mi_res);
    MPI_Finalize();
    return 0;
}
