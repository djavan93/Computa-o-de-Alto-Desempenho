#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdint.h>
#include <sys/time.h>
#include <omp.h>


int main(int argc, char const *argv[])
{
    int tamanhoVetor = atoi(argv[1]);
    int numThreads = atoi(argv[2]);
    
    double *vetor1 = (double *)malloc(tamanhoVetor * sizeof(double));
    double *vetor2 = (double *)malloc(tamanhoVetor * sizeof(double));
    double *vetor3 = (double *)malloc(tamanhoVetor * sizeof(double));
    double *vetorResultado = (double *)malloc(tamanhoVetor * sizeof(double));

    if (vetor1 == NULL || vetor2 == NULL || vetor3 == NULL || vetorResultado == NULL) {
        fprintf(stderr, "Erro ao alocar memória\n");
        return 1;
    }

    struct timeval start, end;
    long seconds, microseconds;
    double elapsed;

    gettimeofday(&start, NULL);

    #pragma omp parallel for num_threads(numThreads)
    for (int i = 0; i < tamanhoVetor; i++) {
        vetorResultado[i] = vetor1[i] + vetor2[i] + vetor3[i];
    }

    gettimeofday(&end, NULL);

    double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("Tempo de execução: %.6f segundos\n", elapsed_time);

    free(vetor1);
    free(vetor2);
    free(vetor3);
    free(vetorResultado);  
    
    return 0;
}
