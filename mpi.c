#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main ( int argc, char *argv[] ) {
    
    int rank, size;
    int N, base, remainder, offset, recvcount;
    int *p_data, *p_sendcounts, *p_displs, *p_recvbuf, *p_result;
    int i;
    
    if ( argc != 2 ) {
        printf("Uso: %s <N>\n", argv[0]);
        exit(1);
    }

    /* Inicialitzar MPI */
    MPI_Init(&argc, &argv);
    /* Obtenir el rank del proces  */
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    /* Obtenir el numero total de processos */
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    N         = atoi(argv[1]);
    base      = N / size;
    remainder = N % size;

    p_data       = NULL;
    p_sendcounts = malloc(size * sizeof(int));
    p_displs     = malloc(size * sizeof(int));

    if ( rank == 0 ) {
        p_data = malloc(N * sizeof(int));
        for ( i = 0; i < N; i++ ) {
             p_data[i] = i;
        }

        offset = 0;
        for ( i = 0; i < size; i++ ) {
            p_sendcounts[i] = base + (i < remainder ? 1 : 0);
            p_displs[i] = offset;
            offset += p_sendcounts[i];
        }
    }

    recvcount = base + ( rank < remainder ? 1 : 0 );
    p_recvbuf = malloc(recvcount * sizeof(int));

    MPI_Scatterv(p_data, p_sendcounts, p_displs, MPI_INT,
        p_recvbuf, recvcount, MPI_INT, 0, MPI_COMM_WORLD);

    // Multiplicar por 2
    for ( i = 0; i < recvcount; i++ ) {
        p_recvbuf[i] *= 2;
    }

    p_result = NULL;
    if ( rank == 0 ) {
        p_result = malloc(N * sizeof(int));
    }

    MPI_Gatherv(p_recvbuf, recvcount, MPI_INT, p_result, 
        p_sendcounts, p_displs, MPI_INT, 0, MPI_COMM_WORLD);

    if ( rank == 0 ) {
        printf("Resultado final: ");
        for ( i = 0; i < N; i++ ) {
            printf("%d ", p_result[i]);
        }
        printf("\n");
    }

    /* Finalitzar MPI */
    MPI_Finalize();

    return 0;
}