#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

typedef struct Node {
    int valor;
    struct Node* proximo;
} Node;

void inserir(Node** lista, int valor) {
    Node* novo = (Node*)malloc(sizeof(Node));
    novo->valor = valor;
    novo->proximo = *lista;
    *lista = novo;
}

void imprimir_lista(Node* lista, const char* nome) {
    printf("%s: ", nome);
    while (lista != NULL) {
        printf("%d -> ", lista->valor);
        lista = lista->proximo;
    }
    printf("NULL\n");
}

int main() {
    const int N = 10; 
    Node* lista1 = NULL;
    Node* lista2 = NULL;

    srand(time(NULL)); 

    #pragma omp parallel num_threads(2)
    {
        int i;
        for (i = 0; i < N; i++) {
            int valor = rand() % 100;
            int escolha = rand() % 2;

            if (escolha == 0) {
                #pragma omp critical(lista1)
                {
                    inserir(&lista1, valor);
                    printf("Thread %d inseriu %d na lista1\n", omp_get_thread_num(), valor);
                }
            } else {
                #pragma omp critical(lista2)
                {
                    inserir(&lista2, valor);
                    printf("Thread %d inseriu %d na lista2\n", omp_get_thread_num(), valor);
                }
            }
        }
    }

    printf("\nListas após inserções:\n");
    imprimir_lista(lista1, "Lista 1");
    imprimir_lista(lista2, "Lista 2");

    return 0;
}
