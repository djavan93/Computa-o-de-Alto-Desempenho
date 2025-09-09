#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double** aloca_matriz(int N) {
    double **matriz = (double**) malloc(N * sizeof(double*));
    for (int i = 0; i < N; i++) {
        matriz[i] = (double*) malloc(N * sizeof(double));
    }
    return matriz;
}

void libera_matriz(double **matriz, int N) {
    for (int i = 0; i < N; i++) {
        free(matriz[i]);
    }
    free(matriz);
}

void multiplica_linhas(double **matriz, double *vetor, double *resultado, int N) {
    for (int i = 0; i < N; i++) {
        resultado[i] = 0.0;
        for (int j = 0; j < N; j++) {
            resultado[i] += matriz[i][j] * vetor[j];
        }
    }
}

void multiplica_colunas(double **matriz, double *vetor, double *resultado, int N) {
    for (int i = 0; i < N; i++) {
        resultado[i] = 0.0;
    }
    for (int j = 0; j < N; j++) {
        for (int i = 0; i < N; i++) {
            resultado[i] += matriz[i][j] * vetor[j];
        }
    }
}

double mede_tempo(void (*func)(double**, double*, double*, int), double **matriz, double *vetor, double *resultado, int N) {
    clock_t inicio = clock();
    func(matriz, vetor, resultado, N);
    clock_t fim = clock();
    return (double)(fim - inicio) / CLOCKS_PER_SEC;
}

int main(int argc, char *argv[]) {
    // int tamanhos[] = {6000, 7000, 8000, 10000, 12000, 14000, 16000, 18000, 20000, 22000, 24000};
    //int tamanhos[] = {250, 300, 350, 400, 450, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000, 1100, 1200, 1300, 1400, 1500, 1600, 1700, 1800, 1900, 2000, 2100, 2200, 2300, 2400, 2500, 2600, 2700, 2800, 2900, 3000, 3500, 4000, 4500, 5000, 6000, 7000, 8000, 9000, 10000, 11000, 12000, 13000, 14000, 15000, 16000, 17000, 18000, 19000, 20000, 21000, 22000, 23000, 24000, 25000, 26000};
    int tamanhos[] = {atoi(argv[1])};
    int num_tamanhos = sizeof(tamanhos) / sizeof(tamanhos[0]);

    for (int t = 0; t < num_tamanhos; t++) {
        int N = tamanhos[t];
        double **matriz = aloca_matriz(N);
        double *vetor = (double*) malloc(N * sizeof(double));
        double *resultado = (double*) malloc(N * sizeof(double));

        for (int i = 0; i < N; i++) {
            vetor[i] = (double)(rand() % 100) / 10.0;
            for (int j = 0; j < N; j++) {
                // matriz[i][j] = (double)(rand() % 100) / 10.0;
                matriz[i][j] = 2.0;
            }
        }

        //double tempo_linhas = mede_tempo(multiplica_linhas, matriz, vetor, resultado, N);
        double tempo_colunas = mede_tempo(multiplica_colunas, matriz, vetor, resultado, N);

        //printf("Tamanho %d: Linhas = %.6f s, Colunas = %.6f s, Diferença = %.6f\n", N, tempo_linhas, tempo_colunas, ((tempo_colunas - tempo_linhas) * 100) / tempo_linhas);
        printf("Tamanho %d: colunas = %.6f s\n", N, tempo_colunas);
        
        libera_matriz(matriz, N);
        free(vetor);
        free(resultado);
    }
    return 0;
}
