#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000000 

void initialize_array(double *arr) {
    for (int i = 0; i < N; i++) {
        arr[i] = (double)i * 0.5;  
    }
}

double sum_accumulative(double *arr) {
    double sum = 0.0;
    for (int i = 0; i < N; i++) {
        sum += arr[i];  
    }
    return sum;
}

double sum_accumulative_unrolled(double *arr) {
    double sum1 = 0.0, sum2 = 0.0;
    for (int i = 0; i < N; i += 2) {  
        sum1 += arr[i];
        sum2 += arr[i + 1];
    }
    return sum1 + sum2;
}

int main() {
    double *arr = (double*) malloc(N * sizeof(double));
    if (!arr) {
        printf("Erro ao alocar memória!\n");
        return 1;
    }

    clock_t start, end;
    double total_time;

    start = clock();
    initialize_array(arr);
    end = clock();
    total_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tempo de inicialização: %.6f s\n", total_time);

    start = clock();
    double sum1 = sum_accumulative(arr);
    end = clock();
    total_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Soma acumulativa (com dependência): %.6f s | Resultado: %.2f\n", total_time, sum1);

    start = clock();
    double sum2 = sum_accumulative_unrolled(arr);
    end = clock();
    total_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Soma acumulativa (sem dependência): %.6f s | Resultado: %.2f\n", total_time, sum2);

    free(arr);
    return 0;
}
