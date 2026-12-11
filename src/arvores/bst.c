/*
 * bst.c - Implementação da Árvore Binária de Busca.
 */
#include "bst.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static NoBST *novo_no(int chave) {
    NoBST *no = malloc(sizeof *no);
    if (!no) { perror("malloc"); exit(EXIT_FAILURE); }
    no->chave = chave;
    no->esq = no->dir = NULL;
    return no;
}

/* Inserção: percorre um caminho de busca até achar a posição vazia. O(h). */
NoBST *bst_inserir(NoBST *raiz, int chave) {
    if (raiz == NULL) return novo_no(chave);
    if (chave < raiz->chave)      raiz->esq = bst_inserir(raiz->esq, chave);
    else if (chave > raiz->chave) raiz->dir = bst_inserir(raiz->dir, chave);
    /* chave igual: ignorada (política sem duplicatas) */
    return raiz;
}

/* Busca iterativa: a cada comparação descarta uma subárvore inteira. O(h). */
NoBST *bst_buscar(NoBST *raiz, int chave) {
    while (raiz != NULL && raiz->chave != chave)
        raiz = (chave < raiz->chave) ? raiz->esq : raiz->dir;
    return raiz;
}

NoBST *bst_minimo(NoBST *raiz) {
    if (!raiz) return NULL;
    while (raiz->esq) raiz = raiz->esq;
    return raiz;
}

NoBST *bst_maximo(NoBST *raiz) {
    if (!raiz) return NULL;
    while (raiz->dir) raiz = raiz->dir;
    return raiz;
}

/*
 * Remoção - três casos:
 *  1. folha: elimina o nó;
 *  2. um filho: o filho ocupa o lugar do nó;
 *  3. dois filhos: copia o sucessor em ordem (mínimo da subárvore direita)
 *     e remove o sucessor da subárvore direita.
 */
NoBST *bst_remover(NoBST *raiz, int chave) {
    if (raiz == NULL) return NULL;
    if (chave < raiz->chave) {
        raiz->esq = bst_remover(raiz->esq, chave);
    } else if (chave > raiz->chave) {
        raiz->dir = bst_remover(raiz->dir, chave);
    } else {
        if (raiz->esq == NULL || raiz->dir == NULL) {   /* casos 1 e 2 */
            NoBST *filho = raiz->esq ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }
        NoBST *suc = bst_minimo(raiz->dir);            /* caso 3 */
        raiz->chave = suc->chave;
        raiz->dir = bst_remover(raiz->dir, suc->chave);
    }
    return raiz;
}

int bst_altura(const NoBST *raiz) {
    if (raiz == NULL) return -1;
    int he = bst_altura(raiz->esq), hd = bst_altura(raiz->dir);
    return 1 + (he > hd ? he : hd);
}

int bst_tamanho(const NoBST *raiz) {
    return raiz ? 1 + bst_tamanho(raiz->esq) + bst_tamanho(raiz->dir) : 0;
}

static bool valida_intervalo(const NoBST *no, long min, long max) {
    if (!no) return true;
    if (no->chave <= min || no->chave >= max) return false;
    return valida_intervalo(no->esq, min, no->chave) &&
           valida_intervalo(no->dir, no->chave, max);
}

bool bst_valida(const NoBST *raiz) {
    return valida_intervalo(raiz, (long)INT_MIN - 1, (long)INT_MAX + 1);
}

void bst_pre_ordem(const NoBST *r) {          /* raiz, esquerda, direita */
    if (!r) return;
    printf("%d ", r->chave);
    bst_pre_ordem(r->esq);
    bst_pre_ordem(r->dir);
}

void bst_em_ordem(const NoBST *r) {           /* esquerda, raiz, direita */
    if (!r) return;
    bst_em_ordem(r->esq);
    printf("%d ", r->chave);
    bst_em_ordem(r->dir);
}

void bst_pos_ordem(const NoBST *r) {          /* esquerda, direita, raiz */
    if (!r) return;
    bst_pos_ordem(r->esq);
    bst_pos_ordem(r->dir);
    printf("%d ", r->chave);
}

/* Percurso em largura (por níveis) usando uma fila em vetor. */
void bst_em_largura(const NoBST *raiz) {
    if (!raiz) return;
    int n = bst_tamanho(raiz);
    const NoBST **fila = malloc((size_t)n * sizeof *fila);
    int ini = 0, fim = 0;
    fila[fim++] = raiz;
    while (ini < fim) {
        const NoBST *no = fila[ini++];
        printf("%d ", no->chave);
        if (no->esq) fila[fim++] = no->esq;
        if (no->dir) fila[fim++] = no->dir;
    }
    free(fila);
}

static void em_ordem_vetor(const NoBST *r, int *v, int *i) {
    if (!r) return;
    em_ordem_vetor(r->esq, v, i);
    v[(*i)++] = r->chave;
    em_ordem_vetor(r->dir, v, i);
}

int bst_em_ordem_vetor(const NoBST *raiz, int *v) {
    int i = 0;
    em_ordem_vetor(raiz, v, &i);
    return i;
}

static void imprimir(const NoBST *r, int nivel) {
    if (!r) return;
    imprimir(r->dir, nivel + 1);
    printf("%*s%d\n", 4 * nivel, "", r->chave);
    imprimir(r->esq, nivel + 1);
}

void bst_imprimir(const NoBST *raiz) { imprimir(raiz, 0); }

void bst_liberar(NoBST *raiz) {
    if (!raiz) return;
    bst_liberar(raiz->esq);
    bst_liberar(raiz->dir);
    free(raiz);
}
