#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <string.h>

#define TAM_NOME 50

typedef struct No {
    char nomeArquivo[TAM_NOME];
    struct No* prox;
} No;

No* criarNo(const char* nome) {
    No* novo = (No*)malloc(sizeof(No));
    strcpy(novo->nomeArquivo, nome);
    novo->prox = NULL;
    return novo;
}

void adicionarNo(No** inicio, const char* nome) {
    No* novo = criarNo(nome);
    if (*inicio == NULL) {
        *inicio = novo;
    } else {
        No* temp = *inicio;
        while (temp->prox != NULL)
            temp = temp->prox;
        temp->prox = novo;
    }
}

int main(int argc, char *argv[]) {
    No* lista = NULL;
    int numArquivos = atoi(argv[1]);

    for (int i = 0; i < numArquivos; i++) {
        char nome[TAM_NOME];
        sprintf(nome, "arquivo_%02d.txt", i);
        adicionarNo(&lista, nome);
    }

    #pragma omp parallel
    {
        // #pragma omp single
        // {
        No* atual = lista;
        while (atual != NULL) {
            No* noProcessado = atual;
            #pragma omp task
            {
                int tid = omp_get_thread_num();
                printf("Thread %d processando %s\n", tid, noProcessado->nomeArquivo);
            }
            atual = atual->prox;
        }
    } // fim do single
    //} // fim da região paralela

    No* atual = lista;
    while (atual != NULL) {
        No* temp = atual;
        atual = atual->prox;
        free(temp);
    }

    return 0;
}
