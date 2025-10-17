#include <stdio.h>
#include <mpi.h>

int main(int argc, char **argv) {
    int rank, size, i;
    char msg[50];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        printf("proceso 0 (hay %d procesos) y recibe:\n", size);
        for (i = 1; i < size; i++) {
            MPI_Recv(msg, 50, MPI_CHAR, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            printf("%s\n", msg);
        }
    } else {
        sprintf(msg, "(Hola desde el proceso %d)", rank);
        MPI_Send(msg, 50, MPI_CHAR, 0, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
