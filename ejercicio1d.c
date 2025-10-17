#include <stdio.h>
#include <mpi.h>

#define RECEPTOR 2

int main(int argc, char **argv) {
    int rank, size, i;
    char msg[50];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == RECEPTOR) {
        printf("proceso %d (hay %d procesos) y recibe:\n", RECEPTOR, size);
        for (i = 0; i < size; i++) {
            if (i != RECEPTOR) {
                MPI_Recv(msg, 50, MPI_CHAR, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                printf("%s\n", msg);
            }
        }
    } else {
        sprintf(msg, "(Hola desde el proceso %d)", rank);
        MPI_Send(msg, 50, MPI_CHAR, RECEPTOR, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
