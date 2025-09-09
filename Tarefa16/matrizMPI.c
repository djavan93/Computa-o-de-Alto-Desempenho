#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

#define M_ARG 1 
#define N_ARG 2 

int main(int argc, char* argv[]) {
    int rank, num_procs;
    int M, N; 

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if (rank == 0) {
        if (argc != 3) {
            fprintf(stderr, "Uso: mpirun -np <num_procs> %s <M> <N>\n", argv[0]);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        M = atoi(argv[M_ARG]);
        N = atoi(argv[N_ARG]);

        if (M % num_procs != 0) {
            fprintf(stderr, "Erro: O número de linhas (M=%d) deve ser divisível pelo número de processos (%d).\n", M, num_procs);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }
    
    MPI_Bcast(&M, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    double *A = NULL;
    double *x = (double *)malloc(N * sizeof(double)); 
    double *y = NULL; 

    int rows_per_proc = M / num_procs;
    double *local_A = (double *)malloc(rows_per_proc * N * sizeof(double));
    double *local_y = (double *)malloc(rows_per_proc * sizeof(double));

    if (rank == 0) {
        A = (double *)malloc(M * N * sizeof(double));
        y = (double *)malloc(M * sizeof(double));
        srand(time(NULL));
        
        for (int i = 0; i < M * N; i++) A[i] = rand() % 10;
        for (int i = 0; i < N; i++) x[i] = rand() % 10;
    }

    double start_time, end_time, elapsed_time;
    MPI_Barrier(MPI_COMM_WORLD); 
    start_time = MPI_Wtime();


    MPI_Scatter(A, rows_per_proc * N, MPI_DOUBLE,
                local_A, rows_per_proc * N, MPI_DOUBLE,
                0, MPI_COMM_WORLD);

    MPI_Bcast(x, N, MPI_DOUBLE, 0, MPI_COMM_WORLD);


    for (int i = 0; i < rows_per_proc; i++) {
        local_y[i] = 0.0;
        for (int j = 0; j < N; j++) {
            local_y[i] += local_A[i * N + j] * x[j];
        }
    }

    MPI_Gather(local_y, rows_per_proc, MPI_DOUBLE,
               y, rows_per_proc, MPI_DOUBLE,
               0, MPI_COMM_WORLD);

    end_time = MPI_Wtime();
    elapsed_time = end_time - start_time;

    if (rank == 0) {
        printf("Cálculo y = A*x com M=%d, N=%d e %d processos.\n", M, N, num_procs);
        printf("Tempo de execução: %f segundos\n", elapsed_time);

       
        free(A);
        free(y);
    }

    free(x);
    free(local_A);
    free(local_y);

    MPI_Finalize();
    return 0;
}