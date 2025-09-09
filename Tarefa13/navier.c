#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <omp.h>
#include <math.h>


#define NX 128
#define NY 128
#define NZ 128
#define STEPS 10000
#define DT 0.01f
#define DX 1.0f
#define NU 0.1f  

static float u[NX][NY][NZ], u_next[NX][NY][NZ];

double tempoEmSegundos(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
}

void initialize() {
    float cx = NX / 2.0f;
    float cy = NY / 2.0f;
    float cz = NZ / 2.0f;
    float radius = 5.0f;

    for (int i = 0; i < NX; i++)
        for (int j = 0; j < NY; j++)
            for (int k = 0; k < NZ; k++) {
                float dx = i - cx;
                float dy = j - cy;
                float dz = k - cz;
                float dist2 = dx*dx + dy*dy + dz*dz;
                u[i][j][k] = expf(-dist2 / (2 * radius * radius));
            }
}

void step() {

    #pragma omp for collapse(3) schedule(guided)
    for (int i = 1; i < NX - 1; i++) {
        for (int j = 1; j < NY - 1; j++) {
            for (int k = 1; k < NZ - 1; k++) {
                float laplacian = (
                    u[i+1][j][k] + u[i-1][j][k] +
                    u[i][j+1][k] + u[i][j-1][k] +
                    u[i][j][k+1] + u[i][j][k-1] -
                    6.0f * u[i][j][k]
                ) / (DX * DX);
                u_next[i][j][k] = u[i][j][k] + NU * DT * laplacian;
            }
        }
    } 


    #pragma omp for collapse(3) schedule(guided)
    for (int i = 0; i < NX; i++)
        for (int j = 0; j < NY; j++)
            for (int k = 0; k < NZ; k++)
                u[i][j][k] = u_next[i][j][k];
}

void save_slice_to_file(int step_num) {
    char filename[64];
    snprintf(filename, sizeof(filename), "output/step_%03d.csv", step_num);
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("Erro ao abrir arquivo");
        return;
    }
    for (int i = 0; i < NX; i++) {
        for (int j = 0; j < NY; j++) {
            fprintf(f, "%.5f", u[i][j][NZ/2]);
            if (j < NY - 1) fprintf(f, ",");
        }
        fprintf(f, "\n");
    }
    fclose(f);
}

int main() {
    system("mkdir -p output");
    struct timeval inicio, fim;

    initialize();

    gettimeofday(&inicio, NULL);
    #pragma omp parallel
    {
    for (int step_num = 0; step_num < STEPS; step_num++) {
        step();
        
    } 
    }

    gettimeofday(&fim, NULL);

    printf("Tempo: %f segundos\n", tempoEmSegundos(inicio, fim));

    return 0;
}
