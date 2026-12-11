/*
 * rubro_negra.c - Implementação baseada em CORMEN et al., cap. 13.
 */
#include "rubro_negra.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

ArvoreRN *rn_criar(void) {
    ArvoreRN *t = malloc(sizeof *t);
    NoRN *nil = malloc(sizeof *nil);
    if (!t || !nil) { perror("malloc"); exit(EXIT_FAILURE); }
    nil->cor = PRETO;
    nil->esq = nil->dir = nil->pai = nil;
    nil->chave = 0;
    t->nil = nil;
    t->raiz = nil;
    t->rotacoes = t->recoloracoes = 0;
    return t;
}

/*
 * Rotação à esquerda em x: y = x->dir sobe; x vira filho esquerdo de y.
 * Preserva a ordem da BST e custa O(1) (só troca ponteiros).
 */
static void rot_esquerda(ArvoreRN *t, NoRN *x) {
    NoRN *y = x->dir;
    x->dir = y->esq;
    if (y->esq != t->nil) y->esq->pai = x;
    y->pai = x->pai;
    if (x->pai == t->nil)        t->raiz = y;
    else if (x == x->pai->esq)   x->pai->esq = y;
    else                         x->pai->dir = y;
    y->esq = x;
    x->pai = y;
    t->rotacoes++;
}

static void rot_direita(ArvoreRN *t, NoRN *y) {
    NoRN *x = y->esq;
    y->esq = x->dir;
    if (x->dir != t->nil) x->dir->pai = y;
    x->pai = y->pai;
    if (y->pai == t->nil)        t->raiz = x;
    else if (y == y->pai->dir)   y->pai->dir = x;
    else                         y->pai->esq = x;
    x->dir = y;
    y->pai = x;
    t->rotacoes++;
}

/*
 * Correção após inserção. O novo nó z é VERMELHO; só a propriedade 4
 * (vermelho com pai vermelho) ou a 2 (raiz vermelha) podem ser violadas.
 *   Caso 1: tio vermelho      -> recolorir pai, tio e avô; subir z para o avô.
 *   Caso 2: tio preto, z "em zigue-zague" -> rotação no pai (vira caso 3).
 *   Caso 3: tio preto, z "em linha"       -> recolorir e rotacionar o avô.
 */
static void inserir_corrige(ArvoreRN *t, NoRN *z) {
    while (z->pai->cor == VERMELHO) {
        NoRN *avo = z->pai->pai;
        if (z->pai == avo->esq) {
            NoRN *tio = avo->dir;
            if (tio->cor == VERMELHO) {                 /* caso 1 */
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                t->recoloracoes += 3;
                z = avo;
            } else {
                if (z == z->pai->dir) {                 /* caso 2 */
                    z = z->pai;
                    rot_esquerda(t, z);
                }
                z->pai->cor = PRETO;                    /* caso 3 */
                z->pai->pai->cor = VERMELHO;
                t->recoloracoes += 2;
                rot_direita(t, z->pai->pai);
            }
        } else {                                        /* simétrico */
            NoRN *tio = avo->esq;
            if (tio->cor == VERMELHO) {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                t->recoloracoes += 3;
                z = avo;
            } else {
                if (z == z->pai->esq) {
                    z = z->pai;
                    rot_direita(t, z);
                }
                z->pai->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                t->recoloracoes += 2;
                rot_esquerda(t, z->pai->pai);
            }
        }
    }
    if (t->raiz->cor == VERMELHO) t->recoloracoes++;
    t->raiz->cor = PRETO;
}

bool rn_inserir(ArvoreRN *t, int chave) {
    NoRN *y = t->nil, *x = t->raiz;
    while (x != t->nil) {                     /* descida igual à BST */
        y = x;
        if (chave == x->chave) return false;
        x = chave < x->chave ? x->esq : x->dir;
    }
    NoRN *z = malloc(sizeof *z);
    if (!z) { perror("malloc"); exit(EXIT_FAILURE); }
    z->chave = chave;
    z->pai = y;
    z->esq = z->dir = t->nil;
    z->cor = VERMELHO;                        /* novo nó sempre vermelho */
    if (y == t->nil)          t->raiz = z;
    else if (chave < y->chave) y->esq = z;
    else                       y->dir = z;
    inserir_corrige(t, z);
    return true;
}

NoRN *rn_buscar(const ArvoreRN *t, int chave) {
    NoRN *x = t->raiz;
    while (x != t->nil && x->chave != chave)
        x = chave < x->chave ? x->esq : x->dir;
    return x == t->nil ? NULL : x;
}

static void transplantar(ArvoreRN *t, NoRN *u, NoRN *v) {
    if (u->pai == t->nil)      t->raiz = v;
    else if (u == u->pai->esq) u->pai->esq = v;
    else                       u->pai->dir = v;
    v->pai = u->pai;
}

static NoRN *minimo(const ArvoreRN *t, NoRN *x) {
    while (x->esq != t->nil) x = x->esq;
    return x;
}

/* Correção após remoção: x carrega um "preto extra" que precisa ser eliminado. */
static void remover_corrige(ArvoreRN *t, NoRN *x) {
    while (x != t->raiz && x->cor == PRETO) {
        if (x == x->pai->esq) {
            NoRN *w = x->pai->dir;                         /* irmão */
            if (w->cor == VERMELHO) {                      /* caso 1 */
                w->cor = PRETO;
                x->pai->cor = VERMELHO;
                t->recoloracoes += 2;
                rot_esquerda(t, x->pai);
                w = x->pai->dir;
            }
            if (w->esq->cor == PRETO && w->dir->cor == PRETO) {   /* caso 2 */
                w->cor = VERMELHO;
                t->recoloracoes++;
                x = x->pai;
            } else {
                if (w->dir->cor == PRETO) {                /* caso 3 */
                    w->esq->cor = PRETO;
                    w->cor = VERMELHO;
                    t->recoloracoes += 2;
                    rot_direita(t, w);
                    w = x->pai->dir;
                }
                w->cor = x->pai->cor;                      /* caso 4 */
                x->pai->cor = PRETO;
                w->dir->cor = PRETO;
                t->recoloracoes += 3;
                rot_esquerda(t, x->pai);
                x = t->raiz;
            }
        } else {                                           /* simétrico */
            NoRN *w = x->pai->esq;
            if (w->cor == VERMELHO) {
                w->cor = PRETO;
                x->pai->cor = VERMELHO;
                t->recoloracoes += 2;
                rot_direita(t, x->pai);
                w = x->pai->esq;
            }
            if (w->dir->cor == PRETO && w->esq->cor == PRETO) {
                w->cor = VERMELHO;
                t->recoloracoes++;
                x = x->pai;
            } else {
                if (w->esq->cor == PRETO) {
                    w->dir->cor = PRETO;
                    w->cor = VERMELHO;
                    t->recoloracoes += 2;
                    rot_esquerda(t, w);
                    w = x->pai->esq;
                }
                w->cor = x->pai->cor;
                x->pai->cor = PRETO;
                w->esq->cor = PRETO;
                t->recoloracoes += 3;
                rot_direita(t, x->pai);
                x = t->raiz;
            }
        }
    }
    x->cor = PRETO;
}

bool rn_remover(ArvoreRN *t, int chave) {
    NoRN *z = rn_buscar(t, chave);
    if (!z) return false;
    NoRN *y = z, *x;
    Cor cor_original = y->cor;
    if (z->esq == t->nil) {
        x = z->dir;
        transplantar(t, z, z->dir);
    } else if (z->dir == t->nil) {
        x = z->esq;
        transplantar(t, z, z->esq);
    } else {
        y = minimo(t, z->dir);                 /* sucessor em ordem */
        cor_original = y->cor;
        x = y->dir;
        if (y->pai == z) {
            x->pai = y;
        } else {
            transplantar(t, y, y->dir);
            y->dir = z->dir;
            y->dir->pai = y;
        }
        transplantar(t, z, y);
        y->esq = z->esq;
        y->esq->pai = y;
        y->cor = z->cor;
    }
    free(z);
    if (cor_original == PRETO) remover_corrige(t, x);
    t->nil->pai = t->nil;                      /* limpa uso temporário da sentinela */
    return true;
}

static int altura(const ArvoreRN *t, const NoRN *x) {
    if (x == t->nil) return -1;
    int he = altura(t, x->esq), hd = altura(t, x->dir);
    return 1 + (he > hd ? he : hd);
}

int rn_altura(const ArvoreRN *t) { return altura(t, t->raiz); }

/* Retorna a altura negra da subárvore, ou -1 se alguma propriedade falhar. */
static int verifica(const ArvoreRN *t, const NoRN *x, long min, long max) {
    if (x == t->nil) return 1;                               /* NIL é preto */
    if (x->chave <= min || x->chave >= max) return -1;       /* ordem da BST */
    if (x->cor == VERMELHO &&
        (x->esq->cor == VERMELHO || x->dir->cor == VERMELHO)) return -1;
    int he = verifica(t, x->esq, min, x->chave);
    int hd = verifica(t, x->dir, x->chave, max);
    if (he < 0 || hd < 0 || he != hd) return -1;             /* propriedade 5 */
    return he + (x->cor == PRETO ? 1 : 0);
}

int rn_altura_negra(const ArvoreRN *t) {
    return verifica(t, t->raiz, (long)INT_MIN - 1, (long)INT_MAX + 1);
}

bool rn_valida(const ArvoreRN *t) {
    return t->raiz->cor == PRETO && t->nil->cor == PRETO && rn_altura_negra(t) > 0;
}

static void em_ordem(const ArvoreRN *t, const NoRN *x, int *v, int *i) {
    if (x == t->nil) return;
    em_ordem(t, x->esq, v, i);
    v[(*i)++] = x->chave;
    em_ordem(t, x->dir, v, i);
}

int rn_em_ordem_vetor(const ArvoreRN *t, int *v) {
    int i = 0;
    em_ordem(t, t->raiz, v, &i);
    return i;
}

static void imprimir(const ArvoreRN *t, const NoRN *x, int nivel) {
    if (x == t->nil) return;
    imprimir(t, x->dir, nivel + 1);
    printf("%*s%d%s\n", 4 * nivel, "", x->chave, x->cor == VERMELHO ? "(V)" : "(P)");
    imprimir(t, x->esq, nivel + 1);
}

void rn_imprimir(const ArvoreRN *t) { imprimir(t, t->raiz, 0); }

static void liberar(ArvoreRN *t, NoRN *x) {
    if (x == t->nil) return;
    liberar(t, x->esq);
    liberar(t, x->dir);
    free(x);
}

void rn_destruir(ArvoreRN *t) {
    liberar(t, t->raiz);
    free(t->nil);
    free(t);
}
