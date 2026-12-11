/*
 * busca.c - Implementações de busca sequencial e binária.
 */
#include "busca.h"

int busca_sequencial(const int *v, int n, int chave, long *comparacoes) {
    long c = 0;
    for (int i = 0; i < n; i++) {
        c++;
        if (v[i] == chave) { if (comparacoes) *comparacoes = c; return i; }
    }
    if (comparacoes) *comparacoes = c;
    return -1;
}

/* Em vetor ordenado, para assim que passar da posição possível da chave. */
int busca_sequencial_ordenada(const int *v, int n, int chave, long *comparacoes) {
    long c = 0;
    for (int i = 0; i < n; i++) {
        c++;
        if (v[i] >= chave) {
            if (comparacoes) *comparacoes = c;
            return v[i] == chave ? i : -1;
        }
    }
    if (comparacoes) *comparacoes = c;
    return -1;
}

/*
 * Busca binária iterativa sobre o intervalo fechado [ini, fim].
 * meio = ini + (fim - ini) / 2 evita overflow de (ini + fim).
 * Cada iteração descarta metade do intervalo: no máximo floor(log2 n) + 1
 * comparações. Para n = 10^9, isso dá 30 comparações.
 */
int busca_binaria(const int *v, int n, int chave, long *comparacoes) {
    int ini = 0, fim = n - 1;
    long c = 0;
    while (ini <= fim) {
        int meio = ini + (fim - ini) / 2;
        c++;
        if (v[meio] == chave) { if (comparacoes) *comparacoes = c; return meio; }
        if (chave < v[meio]) fim = meio - 1;   /* descarta a metade direita  */
        else                 ini = meio + 1;   /* descarta a metade esquerda */
    }
    if (comparacoes) *comparacoes = c;
    return -1;
}

int busca_binaria_recursiva(const int *v, int ini, int fim, int chave) {
    if (ini > fim) return -1;
    int meio = ini + (fim - ini) / 2;
    if (v[meio] == chave) return meio;
    if (chave < v[meio]) return busca_binaria_recursiva(v, ini, meio - 1, chave);
    return busca_binaria_recursiva(v, meio + 1, fim, chave);
}

int limite_inferior(const int *v, int n, int chave) {
    int ini = 0, fim = n;                      /* intervalo semiaberto [ini, fim) */
    while (ini < fim) {
        int meio = ini + (fim - ini) / 2;
        if (v[meio] < chave) ini = meio + 1;
        else                 fim = meio;
    }
    return ini;
}
