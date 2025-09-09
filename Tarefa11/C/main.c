#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <omp.h>
#include "simulation.h"

int main() {
    system("mkdir -p output");
    struct timeval inicio, fim;

    initialize();

    gettimeofday(&inicio, NULL);
    #pragma omp parallel
    {
    for (int step_num = 0; step_num < STEPS; step_num++) {
        step();
        
        save_slice_to_file(step_num);
    } 
    }

    gettimeofday(&fim, NULL);

    printf("Tempo: %f segundos\n", tempoEmSegundos(inicio, fim));

    return 0;
}
