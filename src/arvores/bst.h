/*
 * bst.h - Árvore Binária de Busca (BST)
 *
 * Invariante: para todo nó x, chaves da subárvore esquerda < x->chave <
 * chaves da subárvore direita. Política de duplicatas: inserção de chave
 * repetida é ignorada (a função retorna a árvore inalterada).
 *
 * Complexidade: busca, inserção e remoção custam O(h), h = altura.
 *   - melhor caso / árvore equilibrada: h = O(log n)
 *   - pior caso (inserções em ordem crescente/decrescente): h = n - 1
 *
 * Referência: CORMEN et al. Algoritmos: teoria e prática, cap. 12.
 */
#ifndef BST_H
#define BST_H

#include <stdbool.h>

typedef struct NoBST {
    int chave;
    struct NoBST *esq;   /* subárvore esquerda: chaves menores */
    struct NoBST *dir;   /* subárvore direita: chaves maiores  */
} NoBST;

NoBST *bst_inserir(NoBST *raiz, int chave);
NoBST *bst_buscar(NoBST *raiz, int chave);
NoBST *bst_remover(NoBST *raiz, int chave);
NoBST *bst_minimo(NoBST *raiz);
NoBST *bst_maximo(NoBST *raiz);

/* Altura medida em arestas: árvore vazia = -1, apenas a raiz = 0. */
int  bst_altura(const NoBST *raiz);
int  bst_tamanho(const NoBST *raiz);
bool bst_valida(const NoBST *raiz);

/* Percursos (imprimem em stdout). */
void bst_pre_ordem(const NoBST *raiz);
void bst_em_ordem(const NoBST *raiz);
void bst_pos_ordem(const NoBST *raiz);
void bst_em_largura(const NoBST *raiz);

/* Copia o percurso em ordem para o vetor v; retorna quantos elementos copiou. */
int  bst_em_ordem_vetor(const NoBST *raiz, int *v);

/* Desenha a árvore "deitada" (raiz à esquerda) para depuração. */
void bst_imprimir(const NoBST *raiz);

void bst_liberar(NoBST *raiz);

#endif
