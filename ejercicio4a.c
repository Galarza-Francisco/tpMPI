#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char **argv) {
    int rank, size, n, i, j;
    int *matriz = NULL, *vector = NULL, *fila = NULL, res_local, *resultado = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        printf("Tamaño de la matriz(tiene q ser igual al nro de procesos (%d)): ", size);
        scanf("%d", &n);
        if (n != size) {
            printf("Error: El tamaño debe ser %d (igual al numero de procesos)\n", size);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        matriz = (int *)malloc(n * n * sizeof(int));
        vector = (int *)malloc(n * sizeof(int));

        printf("\nMatriz:\n");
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

    if (rank != 0) vector = (int *)malloc(n * sizeof(int));
    MPI_Bcast(vector, n, MPI_INT, 0, MPI_COMM_WORLD);

    fila = (int *)malloc(n * sizeof(int));
    MPI_Scatter(matriz, n, MPI_INT, fila, n, MPI_INT, 0, MPI_COMM_WORLD);

    res_local = 0;
    for (i = 0; i < n; i++) res_local += fila[i] * vector[i];
    printf("Proceso %d: %d\n", rank, res_local);

    if (rank == 0) resultado = (int *)malloc(n * sizeof(int));
    MPI_Gather(&res_local, 1, MPI_INT, resultado, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("\nResultado:\n");
        for (i = 0; i < n; i++) printf("%d ", resultado[i]);
        printf("\n");
        free(matriz);
        free(resultado);
    }

    free(vector);
    free(fila);
    MPI_Finalize();
    return 0;
}
