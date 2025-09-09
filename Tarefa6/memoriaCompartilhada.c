#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>
#include <omp.h>

double tempoEmSegundos(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
}

int main() {
    int total_pontos = 1000000;
    int dentro_circulo = 0;
    struct timeval inicio, fim;

    srand(time(NULL));

    gettimeofday(&inicio, NULL);
    #pragma omp parallel default(none) shared(total_pontos, dentro_circulo) 
    {
        int contador_local = 0;
        #pragma omp for
        for (int i = 0; i < total_pontos; i++) {
            double x = (double)rand() / RAND_MAX;
            double y = (double)rand() / RAND_MAX;

            // Verifica se o ponto está dentro do círculo
            if (x * x + y * y <= 1.0) {
                //#pragma omp critical
                contador_local++;
            }
        }
        #pragma omp critical 
        {
            dentro_circulo += contador_local;
        }
    }

    double pi_estimado = 4.0 * dentro_circulo / total_pontos;

    gettimeofday(&fim, NULL);

    printf("estimativa estocástica de pi com %d pontos: %.6f\n", total_pontos, pi_estimado);
    printf("Tempo: %f segundos\n", tempoEmSegundos(inicio, fim));

    return 0;
}
