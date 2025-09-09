#ifndef SIMULATION_H
#define SIMULATION_H

#define NX 128
#define NY 128
#define NZ 128
#define STEPS 1000
#define DT 0.01f
#define DX 1.0f
#define NU 0.1f 

void initialize();
void step();
void save_slice_to_file(int step_num);
double tempoEmSegundos(struct timeval start, struct timeval end);

#endif
