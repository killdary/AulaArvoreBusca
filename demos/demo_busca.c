/*
 * demo_busca.c - Compara o número de comparações da busca sequencial e binária.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/busca/busca.h"

int main(void) {
    int tamanhos[] = {16, 1024, 1000000, 100000000};
    printf("%12s %22s %22s %14s\n", "n", "sequencial (pior)", "binária (pior)",
           "log2(n)");
    for (int s = 0; s < 4; s++) {
        int n = tamanhos[s];
        int *v = malloc((size_t)n * sizeof(int));
        if (!v) { printf("sem memória para n=%d\n", n); continue; }
        for (int i = 0; i < n; i++) v[i] = 2 * i;       /* vetor ordenado (pares) */
        long cs, cb;
        busca_sequencial(v, n, -1, &cs);                 /* chave ausente: pior caso */
        busca_binaria(v, n, 2 * n + 1, &cb);
        printf("%12d %22ld %22ld %14.1f\n", n, cs, cb, log2(n));
        free(v);
    }
    printf("\nPara n = 1 bilhão: floor(log2(10^9)) + 1 = %d comparações na busca binária.\n",
           (int)floor(log2(1e9)) + 1);

    int v[] = {3, 8, 15, 23, 42, 57, 61, 78, 90};
    int n = 9;
    printf("\nVetor: ");
    for (int i = 0; i < n; i++) printf("%d ", v[i]);
    printf("\nbusca_binaria(57)          -> índice %d\n", busca_binaria(v, n, 57, NULL));
    printf("busca_binaria_recursiva(8) -> índice %d\n", busca_binaria_recursiva(v, 0, n - 1, 8));
    printf("busca_binaria(50)          -> %d (ausente)\n", busca_binaria(v, n, 50, NULL));
    printf("limite_inferior(50)        -> posição de inserção %d\n", limite_inferior(v, n, 50));
    return 0;
}
