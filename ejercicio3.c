#include <stdio.h>
#include <mpi.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    int rank, size, vueltas, i, sig;
    char msg[50];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc < 2) {
        if (rank == 0) printf("Uso: %s <vueltas>\n", argv[0]);
        MPI_Finalize();
        return 1;
    }

    vueltas = atoi(argv[1]);

    for (i = 0; i < vueltas; i++) {
        if (rank == 0) {
            sprintf(msg, "M%d - A", rank);
            MPI_Send(msg, 50, MPI_CHAR, 1, 0, MPI_COMM_WORLD);
            printf("Vuelta %d: Proceso %d envia '%s' al proceso 1\n", i+1, rank, msg);

            MPI_Recv(msg, 50, MPI_CHAR, size-1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            printf("Vuelta %d: Proceso %d recibe '%s' del proceso %d\n", i+1, rank, msg, size-1);
        } else {
            MPI_Recv(msg, 50, MPI_CHAR, rank-1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            printf("Vuelta %d: Proceso %d recibe '%s' del proceso %d\n", i+1, rank, msg, rank-1);

            sig = (rank + 1) % size;
            sprintf(msg, "M%d - A", rank);
            MPI_Send(msg, 50, MPI_CHAR, sig, 0, MPI_COMM_WORLD);
            printf("Vuelta %d: Proceso %d envia '%s' al proceso %d\n", i+1, rank, msg, sig);
        }
    }

    MPI_Finalize();
    return 0;
}
