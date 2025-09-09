#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdint.h>

long double calcular_pi(int64_t iteracoes) {
    long double pi = 0.0;
    int64_t sinal = 1;
    for (int64_t i = 0; i < iteracoes; i++) {
        pi += sinal / (2.0 * i + 1.0);
        sinal = -sinal;
    }
    return pi * 4.0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: %s <numero de iteracoes>\n", argv[0]);
        return 1;
    }
    
    int64_t iteracoes = atoll(argv[1]);
    
    clock_t inicio = clock();
    long double pi_aproximado = calcular_pi(iteracoes);
    clock_t fim = clock();
    
    double tempo_execucao = (double)(fim - inicio) / CLOCKS_PER_SEC;
    
    printf("Aproximação de PI com %ld iterações: %.18Lf\n", iteracoes, pi_aproximado);
    printf("Tempo de execução: %f segundos\n", tempo_execucao);
    
    return 0;
}
