#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>
#include <omp.h>

double tempoEmSegundos(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
}

int main(int argc, char *argv[]) {
    int total_pontos = atoi(argv[1]);
    int dentro_circulo = 0;
    struct timeval inicio, fim;

    gettimeofday(&inicio, NULL);

    int num_threads = omp_get_max_threads(); // Número máximo de threads disponíveis
    int *acertos_por_thread = (int *)calloc(num_threads, sizeof(int)); // vetor de acertos

    // Inicializa o gerador de números aleatórios globalmente
    srand(time(NULL));

    #pragma omp parallel default(none) shared(total_pontos, acertos_por_thread, num_threads)
    {
        int tid = omp_get_thread_num();
        int contador_local = 0;
        unsigned int seed = time(NULL) ^ omp_get_thread_num();

        #pragma omp for
        for (int i = 0; i < total_pontos; i++) {
            // Uso não seguro de rand(), mas conforme solicitado
            double x = (double)rand_r(&seed) / RAND_MAX;
            double y = (double)rand_r(&seed) / RAND_MAX;

            if (x * x + y * y <= 1.0) {
                contador_local++;
            }
        }

        // Cada thread salva seu total de acertos em sua posição do vetor
        acertos_por_thread[tid] = contador_local;
    }

    // Acumulação serial dos acertos
    for (int i = 0; i < num_threads; i++) {
        dentro_circulo += acertos_por_thread[i];
    }

    double pi_estimado = 4.0 * dentro_circulo / total_pontos;

    gettimeofday(&fim, NULL);

    printf("Estimativa estocástica de pi com %d pontos: %.6f\n", total_pontos, pi_estimado);
    printf("Tempo: %f segundos\n", tempoEmSegundos(inicio, fim));

    free(acertos_por_thread);
    return 0;
}
