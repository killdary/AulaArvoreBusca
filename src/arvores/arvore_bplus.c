/*
 * arvore_bplus.c - Implementação didática da Árvore B+.
 */
#include "arvore_bplus.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static NoBP *novo_no(bool folha) {
    NoBP *x = calloc(1, sizeof *x);
    if (!x) { perror("calloc"); exit(EXIT_FAILURE); }
    x->folha = folha;
    return x;
}

ArvoreBP *bp_criar(void) {
    ArvoreBP *t = calloc(1, sizeof *t);
    if (!t) { perror("calloc"); exit(EXIT_FAILURE); }
    return t;
}

/* Índice do filho a seguir: primeira chave-guia estritamente maior que k. */
static int indice_filho(const NoBP *x, int k) {
    int i = 0;
    while (i < x->n && k >= x->chaves[i]) i++;
    return i;
}

static NoBP *achar_folha(const ArvoreBP *t, int k) {
    NoBP *x = t->raiz;
    while (x && !x->folha) x = x->filhos[indice_filho(x, k)];
    return x;
}

bool bp_buscar(const ArvoreBP *t, int k, int *valor) {
    NoBP *f = achar_folha(t, k);
    if (!f) return false;
    for (int i = 0; i < f->n; i++)
        if (f->chaves[i] == k) {
            if (valor) *valor = f->valores[i];
            return true;
        }
    return false;
}

/*
 * Inserção recursiva. Se o nó estourar, ele é dividido e a função devolve
 * (via ponteiros) a chave promovida e o novo nó irmão à direita.
 */
static bool inserir_rec(ArvoreBP *t, NoBP *x, int k, int val,
                        int *promovida, NoBP **novo, bool *inseriu) {
    if (x->folha) {
        int i = 0;
        while (i < x->n && x->chaves[i] < k) i++;
        if (i < x->n && x->chaves[i] == k) {     /* chave existente: atualiza */
            x->valores[i] = val;
            *inseriu = false;
            return false;
        }
        memmove(x->chaves + i + 1, x->chaves + i, (x->n - i) * sizeof(int));
        memmove(x->valores + i + 1, x->valores + i, (x->n - i) * sizeof(int));
        x->chaves[i] = k;
        x->valores[i] = val;
        x->n++;
        *inseriu = true;
        if (x->n <= BP_MAX) return false;

        /* divisão da folha: metade direita vai para nova folha */
        NoBP *dir = novo_no(true);
        int esq_n = (x->n + 1) / 2;
        dir->n = x->n - esq_n;
        memcpy(dir->chaves, x->chaves + esq_n, dir->n * sizeof(int));
        memcpy(dir->valores, x->valores + esq_n, dir->n * sizeof(int));
        x->n = esq_n;
        dir->prox = x->prox;                     /* mantém a lista de folhas */
        x->prox = dir;
        *promovida = dir->chaves[0];             /* COPIA a 1a chave para o pai */
        *novo = dir;
        t->divisoes++;
        return true;
    }

    int i = indice_filho(x, k);
    int chave_sub;
    NoBP *no_sub;
    if (!inserir_rec(t, x->filhos[i], k, val, &chave_sub, &no_sub, inseriu))
        return false;

    /* encaixa a chave promovida e o novo filho neste nó interno */
    memmove(x->chaves + i + 1, x->chaves + i, (x->n - i) * sizeof(int));
    memmove(x->filhos + i + 2, x->filhos + i + 1, (x->n - i) * sizeof(NoBP *));
    x->chaves[i] = chave_sub;
    x->filhos[i + 1] = no_sub;
    x->n++;
    if (x->n <= BP_MAX) return false;

    /* divisão de nó interno: a chave do meio SOBE (não fica em nenhum lado) */
    NoBP *dir = novo_no(false);
    int meio = x->n / 2;
    *promovida = x->chaves[meio];
    dir->n = x->n - meio - 1;
    memcpy(dir->chaves, x->chaves + meio + 1, dir->n * sizeof(int));
    memcpy(dir->filhos, x->filhos + meio + 1, (dir->n + 1) * sizeof(NoBP *));
    x->n = meio;
    *novo = dir;
    t->divisoes++;
    return true;
}

bool bp_inserir(ArvoreBP *t, int k, int val) {
    if (!t->raiz) {
        t->raiz = novo_no(true);
        t->raiz->chaves[0] = k;
        t->raiz->valores[0] = val;
        t->raiz->n = 1;
        return true;
    }
    int promovida;
    NoBP *novo;
    bool inseriu = false;
    if (inserir_rec(t, t->raiz, k, val, &promovida, &novo, &inseriu)) {
        NoBP *r = novo_no(false);                /* nova raiz: árvore cresce */
        r->chaves[0] = promovida;
        r->filhos[0] = t->raiz;
        r->filhos[1] = novo;
        r->n = 1;
        t->raiz = r;
    }
    return inseriu;
}

int bp_intervalo(const ArvoreBP *t, int a, int b, int *v, int cap) {
    int c = 0;
    for (NoBP *f = achar_folha(t, a); f; f = f->prox)   /* desce uma vez... */
        for (int i = 0; i < f->n; i++) {                /* ...e caminha nas folhas */
            if (f->chaves[i] > b) return c;
            if (f->chaves[i] >= a && c < cap) v[c++] = f->chaves[i];
        }
    return c;
}

int bp_altura(const ArvoreBP *t) {
    if (!t->raiz) return -1;
    int h = 0;
    for (NoBP *x = t->raiz; !x->folha; x = x->filhos[0]) h++;
    return h;
}

static bool valida(const NoBP *x, long min, long max, int prof, int *pf) {
    if (x->n < 1 || x->n > BP_MAX) return false;
    for (int i = 0; i < x->n; i++) {
        if (x->chaves[i] < min || x->chaves[i] >= max) return false;
        if (i && x->chaves[i] <= x->chaves[i - 1]) return false;
    }
    if (x->folha) {
        if (*pf < 0) *pf = prof;
        return *pf == prof;
    }
    for (int i = 0; i <= x->n; i++) {
        long lo = i == 0 ? min : x->chaves[i - 1];
        long hi = i == x->n ? max : x->chaves[i];
        if (!valida(x->filhos[i], lo, hi, prof + 1, pf)) return false;
    }
    return true;
}

bool bp_valida(const ArvoreBP *t) {
    if (!t->raiz) return true;
    int pf = -1;
    if (!valida(t->raiz, (long)INT_MIN, (long)INT_MAX + 1, 0, &pf)) return false;
    /* a lista de folhas deve estar em ordem estritamente crescente */
    NoBP *f = t->raiz;
    while (!f->folha) f = f->filhos[0];
    long ant = (long)INT_MIN - 1;
    for (; f; f = f->prox)
        for (int i = 0; i < f->n; i++) {
            if (f->chaves[i] <= ant) return false;
            ant = f->chaves[i];
        }
    return true;
}

static void imprimir_nivel(const NoBP *x, int nivel) {
    if (nivel == 0) {
        printf("[");
        for (int i = 0; i < x->n; i++) printf(i ? " %d" : "%d", x->chaves[i]);
        printf("] ");
        return;
    }
    if (x->folha) return;
    for (int i = 0; i <= x->n; i++) imprimir_nivel(x->filhos[i], nivel - 1);
}

void bp_imprimir(const ArvoreBP *t) {
    if (!t->raiz) { printf("(vazia)\n"); return; }
    int h = bp_altura(t);
    for (int i = 0; i <= h; i++) {
        printf("%s %d: ", i == h ? "folhas" : "nível ", i);
        imprimir_nivel(t->raiz, i);
        printf("\n");
    }
    NoBP *f = t->raiz;
    while (!f->folha) f = f->filhos[0];
    printf("lista de folhas: ");
    for (; f; f = f->prox) {
        printf("[");
        for (int i = 0; i < f->n; i++) printf(i ? " %d" : "%d", f->chaves[i]);
        printf("]%s", f->prox ? " -> " : "\n");
    }
}

static void liberar(NoBP *x) {
    if (!x) return;
    if (!x->folha)
        for (int i = 0; i <= x->n; i++) liberar(x->filhos[i]);
    free(x);
}

void bp_destruir(ArvoreBP *t) {
    liberar(t->raiz);
    free(t);
}
