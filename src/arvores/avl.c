/*
 * avl.c - Implementação da Árvore AVL.
 */
#include "avl.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

EstatAVL avl_estat = {0, 0, 0, 0};

static int max(int a, int b) { return a > b ? a : b; }

int avl_altura(const NoAVL *no) { return no ? no->altura : -1; }

int avl_fator(const NoAVL *no) {
    return no ? avl_altura(no->dir) - avl_altura(no->esq) : 0;
}

static void atualiza(NoAVL *no) {
    no->altura = 1 + max(avl_altura(no->esq), avl_altura(no->dir));
}

static NoAVL *novo_no(int chave) {
    NoAVL *no = malloc(sizeof *no);
    if (!no) { perror("malloc"); exit(EXIT_FAILURE); }
    no->chave = chave;
    no->altura = 0;
    no->esq = no->dir = NULL;
    return no;
}

/*
 * Rotação simples à direita em y (caso Esquerda-Esquerda):
 *
 *        y                x
 *       / \              / \
 *      x   C    ==>     A   y
 *     / \                  / \
 *    A   B                B   C
 */
static NoAVL *rot_direita(NoAVL *y) {
    NoAVL *x = y->esq;
    y->esq = x->dir;
    x->dir = y;
    atualiza(y);
    atualiza(x);
    return x;
}

/* Rotação simples à esquerda em x (caso Direita-Direita): espelho da anterior. */
static NoAVL *rot_esquerda(NoAVL *x) {
    NoAVL *y = x->dir;
    x->dir = y->esq;
    y->esq = x;
    atualiza(x);
    atualiza(y);
    return y;
}

/* Restaura |FB| <= 1 no nó, escolhendo a rotação adequada. */
static NoAVL *balancear(NoAVL *no) {
    atualiza(no);
    int fb = avl_fator(no);
    if (fb < -1) {                                  /* pesado à esquerda */
        if (avl_fator(no->esq) > 0) {               /* caso Esquerda-Direita */
            no->esq = rot_esquerda(no->esq);
            avl_estat.dupla_esq_dir++;
        } else {
            avl_estat.simples_dir++;                /* caso Esquerda-Esquerda */
        }
        return rot_direita(no);
    }
    if (fb > 1) {                                   /* pesado à direita */
        if (avl_fator(no->dir) < 0) {               /* caso Direita-Esquerda */
            no->dir = rot_direita(no->dir);
            avl_estat.dupla_dir_esq++;
        } else {
            avl_estat.simples_esq++;                /* caso Direita-Direita */
        }
        return rot_esquerda(no);
    }
    return no;
}

NoAVL *avl_inserir(NoAVL *raiz, int chave) {
    if (!raiz) return novo_no(chave);
    if (chave < raiz->chave)      raiz->esq = avl_inserir(raiz->esq, chave);
    else if (chave > raiz->chave) raiz->dir = avl_inserir(raiz->dir, chave);
    else return raiz;                               /* duplicata ignorada */
    return balancear(raiz);                         /* volta pelo caminho */
}

NoAVL *avl_remover(NoAVL *raiz, int chave) {
    if (!raiz) return NULL;
    if (chave < raiz->chave) {
        raiz->esq = avl_remover(raiz->esq, chave);
    } else if (chave > raiz->chave) {
        raiz->dir = avl_remover(raiz->dir, chave);
    } else {
        if (!raiz->esq || !raiz->dir) {
            NoAVL *filho = raiz->esq ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }
        NoAVL *suc = raiz->dir;
        while (suc->esq) suc = suc->esq;
        raiz->chave = suc->chave;
        raiz->dir = avl_remover(raiz->dir, suc->chave);
    }
    return balancear(raiz);
}

NoAVL *avl_buscar(NoAVL *raiz, int chave) {
    while (raiz && raiz->chave != chave)
        raiz = chave < raiz->chave ? raiz->esq : raiz->dir;
    return raiz;
}

static bool valida(const NoAVL *no, long min, long max) {
    if (!no) return true;
    if (no->chave <= min || no->chave >= max) return false;
    int fb = avl_fator(no);
    if (fb < -1 || fb > 1) return false;
    if (no->altura != 1 + (avl_altura(no->esq) > avl_altura(no->dir)
                               ? avl_altura(no->esq) : avl_altura(no->dir)))
        return false;
    return valida(no->esq, min, no->chave) && valida(no->dir, no->chave, max);
}

bool avl_valida(const NoAVL *raiz) {
    return valida(raiz, (long)INT_MIN - 1, (long)INT_MAX + 1);
}

static void em_ordem(const NoAVL *r, int *v, int *i) {
    if (!r) return;
    em_ordem(r->esq, v, i);
    v[(*i)++] = r->chave;
    em_ordem(r->dir, v, i);
}

int avl_em_ordem_vetor(const NoAVL *raiz, int *v) {
    int i = 0;
    em_ordem(raiz, v, &i);
    return i;
}

static void imprimir(const NoAVL *r, int nivel) {
    if (!r) return;
    imprimir(r->dir, nivel + 1);
    printf("%*s%d(FB=%+d)\n", 4 * nivel, "", r->chave, avl_fator(r));
    imprimir(r->esq, nivel + 1);
}

void avl_imprimir(const NoAVL *raiz) { imprimir(raiz, 0); }

void avl_liberar(NoAVL *raiz) {
    if (!raiz) return;
    avl_liberar(raiz->esq);
    avl_liberar(raiz->dir);
    free(raiz);
}
