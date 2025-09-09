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

        if (N % num_procs != 0) {
            fprintf(stderr, "Erro: O número de colunas (N=%d) deve ser divisível pelo número de processos (%d).\n", N, num_procs);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    printf("Processo %d: M = %d, N = %d\n", rank, M, N);

    MPI_Bcast(&M, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int cols_per_proc = N / num_procs;

    double *A = NULL;     // Matriz A (somente no processo 0)
    double *x = NULL;     // Vetor x completo (somente no processo 0)
    double *y = (double *)calloc(M, sizeof(double));  // Resultado final (apenas no processo 0)
    double *local_A = (double *)malloc(M * cols_per_proc * sizeof(double));
    double *local_x = (double *)malloc(cols_per_proc * sizeof(double));
    double *local_y = (double *)calloc(M, sizeof(double));

    if (rank == 0) {
        A = (double *)malloc(M * N * sizeof(double));
        x = (double *)malloc(N * sizeof(double));
        srand(time(NULL));

        for (int i = 0; i < M * N; i++) A[i] = rand() % 10;
        for (int i = 0; i < N; i++) x[i] = rand() % 10;
    }

    MPI_Datatype column_type, resized_type;
    MPI_Type_vector(M, cols_per_proc, N, MPI_DOUBLE, &column_type);
    MPI_Type_create_resized(column_type, 0, cols_per_proc * sizeof(double), &resized_type);
    MPI_Type_commit(&resized_type);

    double start_time, end_time;
    MPI_Barrier(MPI_COMM_WORLD);
    start_time = MPI_Wtime();

    MPI_Scatter(A, 1, resized_type,
                local_A, M * cols_per_proc, MPI_DOUBLE,
                0, MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < num_procs; i++) {
            if (i == 0) {
                for (int j = 0; j < cols_per_proc; j++)
                    local_x[j] = x[j];
            } else {
                MPI_Send(&x[i * cols_per_proc], cols_per_proc, MPI_DOUBLE, i, 0, MPI_COMM_WORLD);
            }
        }
    } else {
        MPI_Recv(local_x, cols_per_proc, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < cols_per_proc; j++) {
            local_y[i] += local_A[i * cols_per_proc + j] * local_x[j];
        }
    }

    MPI_Reduce(local_y, y, M, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    end_time = MPI_Wtime();
    double elapsed_time = end_time - start_time;

    if (rank == 0) {
        printf("Cálculo y = A*x com M=%d, N=%d e %d processos (distribuição por coluna).\n", M, N, num_procs);
        printf("Tempo de execução: %f segundos\n", elapsed_time);

        
        free(A);
        free(x);
        free(y);
    }

    free(local_A);
    free(local_x);
    free(local_y);

    MPI_Type_free(&column_type);
    MPI_Type_free(&resized_type);

    MPI_Finalize();
    return 0;
}
