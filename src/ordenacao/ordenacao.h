/*
 * ordenacao.h - Algoritmos de ordenação por comparação (vetores de int).
 *
 * | Algoritmo  | Melhor     | Médio      | Pior       | Espaço aux. | Estável |
 * |------------|------------|------------|------------|-------------|---------|
 * | Bubble     | Θ(n)*      | Θ(n²)      | Θ(n²)      | O(1)        | sim     |
 * | Insertion  | Θ(n)       | Θ(n²)      | Θ(n²)      | O(1)        | sim     |
 * | Selection  | Θ(n²)      | Θ(n²)      | Θ(n²)      | O(1)        | não     |
 * | Merge      | Θ(n log n) | Θ(n log n) | Θ(n log n) | O(n)        | sim     |
 * | Quick      | Θ(n log n) | O(n log n)†| Θ(n²)      | O(log n)‡   | não     |
 * | Heap       | O(n log n) | Θ(n log n) | Θ(n log n) | O(1)        | não     |
 *
 *  *  com parada antecipada quando uma passagem não realiza trocas.
 *  †  tempo esperado com pivô aleatório.
 *  ‡  pilha de recursão, recorrendo sempre na menor partição.
 *
 * Referências: CORMEN et al. caps. 2, 6, 7 e 8; TENENBAUM et al. cap. 6.
 */
#ifndef ORDENACAO_H
#define ORDENACAO_H

/* Contadores globais para comparar algoritmos em sala de aula. */
typedef struct {
    long long comparacoes;
    long long trocas;        /* trocas ou movimentações de elementos */
} Contadores;

extern Contadores ord_cont;

void ord_zerar_contadores(void);

void bubble_sort(int *v, int n);
void insertion_sort(int *v, int n);
void selection_sort(int *v, int n);
void merge_sort(int *v, int n);
void quick_sort(int *v, int n);
void heap_sort(int *v, int n);

int  ord_esta_ordenado(const int *v, int n);

#endif
