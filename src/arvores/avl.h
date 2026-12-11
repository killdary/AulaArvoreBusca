/*
 * avl.h - Árvore AVL (Adelson-Velsky e Landis, 1962)
 *
 * BST autobalanceada: em todo nó, o fator de balanceamento
 *     FB = altura(direita) - altura(esquerda)  pertence a {-1, 0, +1}.
 * Após inserções/remoções, rotações simples ou duplas restauram a condição.
 * Garante altura O(log n) e, portanto, busca/inserção/remoção O(log n)
 * no pior caso.
 */
#ifndef AVL_H
#define AVL_H

#include <stdbool.h>

typedef struct NoAVL {
    int chave;
    int altura;              /* altura do nó em arestas (folha = 0) */
    struct NoAVL *esq, *dir;
} NoAVL;

/* Contadores de rotações (úteis em sala para comparar entradas). */
typedef struct {
    long simples_esq, simples_dir, dupla_esq_dir, dupla_dir_esq;
} EstatAVL;

extern EstatAVL avl_estat;

NoAVL *avl_inserir(NoAVL *raiz, int chave);
NoAVL *avl_remover(NoAVL *raiz, int chave);
NoAVL *avl_buscar(NoAVL *raiz, int chave);

int  avl_altura(const NoAVL *no);          /* -1 para árvore vazia */
int  avl_fator(const NoAVL *no);           /* h(dir) - h(esq) */
bool avl_valida(const NoAVL *raiz);        /* ordem + |FB| <= 1 + alturas corretas */
int  avl_em_ordem_vetor(const NoAVL *raiz, int *v);
void avl_imprimir(const NoAVL *raiz);
void avl_liberar(NoAVL *raiz);

#endif
