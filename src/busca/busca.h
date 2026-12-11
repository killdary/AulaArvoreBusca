/*
 * busca.h - Busca sequencial e busca binária em vetores de int.
 *
 * Sequencial: melhor Θ(1), pior Θ(n), espaço O(1); funciona sem ordenação.
 * Binária:    melhor Θ(1), pior Θ(log n); exige vetor ORDENADO e acesso
 *             direto às posições. Iterativa O(1) de espaço; recursiva O(log n).
 *
 * Todas retornam o índice encontrado ou -1. O parâmetro "comparacoes"
 * (pode ser NULL) recebe quantas comparações foram feitas.
 */
#ifndef BUSCA_H
#define BUSCA_H

int busca_sequencial(const int *v, int n, int chave, long *comparacoes);
int busca_sequencial_ordenada(const int *v, int n, int chave, long *comparacoes);
int busca_binaria(const int *v, int n, int chave, long *comparacoes);
int busca_binaria_recursiva(const int *v, int ini, int fim, int chave);
/* Primeira posição i tal que v[i] >= chave (posição de inserção). */
int limite_inferior(const int *v, int n, int chave);

#endif
