#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_EXCHANGES 1000

int main(int argc, char *argv[]) {
    int rank, size;
    double start_time, end_time;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 2) {
        if (rank == 0) {
            fprintf(stderr, "Este programa requer exatamente dois processos. Encontrado: %d\n", size);
        }
        MPI_Finalize();
        return 1;
    }

    int message_sizes[] = {8, 64, 256, 1024, 4 * 1024, 16 * 1024, 64 * 1024, 256 * 1024, 1 * 1024 * 1024, 4 * 1024 * 1024, 8 * 1024 * 1024};
    int num_sizes = sizeof(message_sizes) / sizeof(message_sizes[0]);

    if (rank == 0) {
        printf("Medindo o tempo de troca de mensagens em MPI (Processo 0 <-> Processo 1)\n");
        printf("----------------------------------------------------------------------\n");
        printf("%-15s %-15s\n", "Tamanho (bytes)", "Tempo (s)");
        printf("----------------------------------------------------------------------\n");
    }

    for (int i = 0; i < num_sizes; ++i) {
        int current_size = message_sizes[i];
        char *send_buffer = (char *)malloc(current_size);
        char *recv_buffer = (char *)malloc(current_size);

        if (send_buffer == NULL || recv_buffer == NULL) {
            fprintf(stderr, "Erro de alocação de memória para mensagem de tamanho %d\n", current_size);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        memset(send_buffer, 'A', current_size);

        if (rank == 0) {
            start_time = MPI_Wtime();

            for (int k = 0; k < NUM_EXCHANGES; ++k) {
                MPI_Send(send_buffer, current_size, MPI_CHAR, 1, 0, MPI_COMM_WORLD);
                MPI_Recv(recv_buffer, current_size, MPI_CHAR, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }

            end_time = MPI_Wtime();
            printf("%-15d %-15f\n", current_size, (end_time - start_time) / NUM_EXCHANGES); 
        } else { 
            for (int k = 0; k < NUM_EXCHANGES; ++k) {
                MPI_Recv(recv_buffer, current_size, MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                MPI_Send(send_buffer, current_size, MPI_CHAR, 0, 0, MPI_COMM_WORLD);
            }
        }

        free(send_buffer);
        free(recv_buffer);
    }

    MPI_Finalize();
    return 0;
}