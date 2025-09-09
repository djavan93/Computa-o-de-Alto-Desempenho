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

    // Inicializa semente global (problema: todas as threads compartilham essa semente)
    srand(time(NULL));

    gettimeofday(&inicio, NULL);

    #pragma omp parallel default(none) shared(total_pontos) reduction(+:dentro_circulo)
    {
        // Uma semente aleatória por thread para gerar números independentes
        // Usamos omp_get_thread_num() para diferenciar as sementes
        unsigned int seed = (unsigned int)time(NULL) ^ omp_get_thread_num();

        #pragma omp for
        for (int i = 0; i < total_pontos; i++) {
            // rand_r é thread-safe, usa a semente local de cada thread
            double x = (double)rand_r(&seed) / RAND_MAX;
            double y = (double)rand_r(&seed) / RAND_MAX;

            if (x * x + y * y <= 1.0) {
                dentro_circulo++; // Operação de incremento segura devido à reduction
            }
        }
    }

    double pi_estimado = 4.0 * dentro_circulo / total_pontos;

    gettimeofday(&fim, NULL);

    printf("Estimativa estocástica de pi com %d pontos: %.6f\n", total_pontos, pi_estimado);
    printf("Tempo: %f segundos\n", tempoEmSegundos(inicio, fim));

    return 0;
}
// Compilação: gcc -fopenmp -o estimativaEstocasticaV1 estimativaEstocasticaV1.c