/*
 * demo_ordenacao.c - Mede tempo e comparações dos algoritmos de ordenação.
 *
 * Mostra empiricamente que, nos algoritmos O(n²), dobrar n multiplica o
 * tempo por ~4, enquanto nos O(n log n) o fator fica pouco acima de 2.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../src/ordenacao/ordenacao.h"

typedef void (*FuncOrd)(int *, int);

typedef struct {
    const char *nome;
    FuncOrd f;
    int quadratico;
} Algoritmo;

static const Algoritmo ALGS[] = {
    {"Bubble",    bubble_sort,    1},
    {"Insertion", insertion_sort, 1},
    {"Selection", selection_sort, 1},
    {"Merge",     merge_sort,     0},
    {"Quick",     quick_sort,     0},
    {"Heap",      heap_sort,      0},
};
#define N_ALGS (int)(sizeof ALGS / sizeof ALGS[0])

static void gerar(int *v, int n, int tipo) {
    for (int i = 0; i < n; i++) v[i] = i;
    if (tipo == 0)                                     /* aleatório */
        for (int i = n - 1; i > 0; i--) {
            int j = rand() % (i + 1), t = v[i]; v[i] = v[j]; v[j] = t;
        }
    else if (tipo == 1)                                /* quase ordenado */
        for (int i = 0; i < n / 100; i++) {
            int a = rand() % n, b = rand() % n, t = v[a]; v[a] = v[b]; v[b] = t;
        }
    else if (tipo == 2)                                /* decrescente */
        for (int i = 0; i < n; i++) v[i] = n - i;
}

static double medir(const Algoritmo *a, const int *orig, int n, long long *comp) {
    int *v = malloc((size_t)n * sizeof(int));
    memcpy(v, orig, (size_t)n * sizeof(int));
    ord_zerar_contadores();
    clock_t ini = clock();
    a->f(v, n);
    double ms = 1000.0 * (double)(clock() - ini) / CLOCKS_PER_SEC;
    if (!ord_esta_ordenado(v, n)) printf("ERRO: %s não ordenou!\n", a->nome);
    *comp = ord_cont.comparacoes;
    free(v);
    return ms;
}

int main(void) {
    srand(7);
    const char *tipos[] = {"aleatório", "quase ordenado (1%)", "decrescente"};
    int tamanhos[] = {5000, 10000, 20000};

    for (int tipo = 0; tipo < 3; tipo++) {
        printf("\n=== Entrada: %s ===\n", tipos[tipo]);
        printf("%-10s", "algoritmo");
        for (int s = 0; s < 3; s++) printf("  n=%-6d(ms)  comparações", tamanhos[s]);
        printf("\n");
        for (int a = 0; a < N_ALGS; a++) {
            printf("%-10s", ALGS[a].nome);
            for (int s = 0; s < 3; s++) {
                int n = tamanhos[s];
                int *v = malloc((size_t)n * sizeof(int));
                gerar(v, n, tipo);
                long long comp;
                double ms = medir(&ALGS[a], v, n, &comp);
                printf("  %10.2f %14lld", ms, comp);
                free(v);
            }
            printf("\n");
        }
    }
    printf("\nObserve: ao dobrar n, as comparações dos algoritmos quadráticos\n"
           "crescem ~4x; as dos algoritmos n log n crescem pouco mais de 2x.\n");
    return 0;
}
