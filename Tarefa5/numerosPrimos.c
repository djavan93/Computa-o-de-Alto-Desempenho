#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/time.h>

bool ehPrimo(int64_t num) {
    if (num < 2) return false;
    for (int64_t i = 2; i * i <= num; i++) {
        if (num % i == 0) return false;
    }
    return true;
}

double tempoEmSegundos(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
}

int main(int argc, char *argv[]) {
    int64_t n = atoll(argv[1]);
    int64_t contador1 = 0;
    int64_t contador2 = 0;
    struct timeval inicio, fim;
    

    gettimeofday(&inicio, NULL);
    #pragma omp parallel for
    for (int64_t i = 2; i <= n; i++) {
        if (ehPrimo(i)) {
            contador1++;
        }
    }
    gettimeofday(&fim, NULL);
    printf("Resultado: %ld\n", contador1);
    printf("Tempo: %f segundos\n", tempoEmSegundos(inicio, fim));

    // // Medir tempo do segundo for
    // gettimeofday(&inicio2, NULL);
    // //#pragma omp parallel for
    // for (int64_t i = 2; i <= n; i++) {
    //     if (ehPrimo(i)) {
    //         contador2++;
    //     }
    // }
    // gettimeofday(&fim2, NULL);
    // printf("Resultado Paralela: %ld\n", contador2);
    // printf("Tempo Paralela: %f segundos\n", tempoEmSegundos(inicio2, fim2));

    return 0;
}
