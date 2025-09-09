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
    int num_listas, N;
    printf("Digite o número de listas: ");
    scanf("%d", &num_listas);

    printf("Digite o número de inserções por thread: ");
    scanf("%d", &N);

    Node** listas = (Node**)calloc(num_listas, sizeof(Node*));
    omp_lock_t* locks = (omp_lock_t*)malloc(num_listas * sizeof(omp_lock_t));

    for (int i = 0; i < num_listas; i++) {
        omp_init_lock(&locks[i]);
    }

    srand(time(NULL));

    #pragma omp parallel num_threads(4)
    {
        for (int i = 0; i < N; i++) {
            int valor = rand() % 100;
            int indice = rand() % num_listas;

            omp_set_lock(&locks[indice]);
            inserir(&listas[indice], valor);
            printf("Thread %d inseriu %d na lista %d\n", omp_get_thread_num(), valor, indice);
            omp_unset_lock(&locks[indice]);
        }
    }

    printf("\nListas após inserções:\n");
    for (int i = 0; i < num_listas; i++) {
        char nome[20];
        sprintf(nome, "Lista %d", i);
        imprimir_lista(listas[i], nome);
    }

    for (int i = 0; i < num_listas; i++) {
        omp_destroy_lock(&locks[i]);
    }

    free(listas);
    free(locks);

    return 0;
}
