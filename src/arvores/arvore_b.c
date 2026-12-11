/*
 * arvore_b.c - Árvore B com grau mínimo t (CORMEN et al., cap. 18).
 *
 * Inserção "proativa": ao descer, todo nó cheio (2t-1 chaves) é dividido
 * antes de entrarmos nele; assim, a inserção ocorre em uma única descida.
 * Remoção: ao descer, garante-se que o filho visitado tenha pelo menos t
 * chaves (empréstimo de um irmão ou fusão), evitando retornos.
 */
#include "arvore_b.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static NoB *novo_no(bool folha) {
    NoB *x = calloc(1, sizeof *x);
    if (!x) { perror("calloc"); exit(EXIT_FAILURE); }
    x->folha = folha;
    return x;
}

ArvoreB *b_criar(void) {
    ArvoreB *t = calloc(1, sizeof *t);
    if (!t) { perror("calloc"); exit(EXIT_FAILURE); }
    return t;
}

/* ---------------------------------------------------------------- busca */
bool b_buscar(ArvoreB *t, int k) {
    NoB *x = t->raiz;
    while (x) {
        t->acessos++;
        int i = 0;
        while (i < x->n && k > x->chaves[i]) i++;   /* poderia ser busca binária */
        if (i < x->n && k == x->chaves[i]) return true;
        if (x->folha) return false;
        x = x->filhos[i];
    }
    return false;
}

/* ------------------------------------------------------------- inserção */

/*
 * Divide o filho cheio y = x->filhos[i] em dois nós de t-1 chaves;
 * a chave mediana sobe para x.
 */
static void dividir_filho(ArvoreB *t, NoB *x, int i) {
    NoB *y = x->filhos[i];
    NoB *z = novo_no(y->folha);
    z->n = B_T - 1;
    memcpy(z->chaves, y->chaves + B_T, (B_T - 1) * sizeof(int));
    if (!y->folha)
        memcpy(z->filhos, y->filhos + B_T, B_T * sizeof(NoB *));
    y->n = B_T - 1;

    memmove(x->filhos + i + 2, x->filhos + i + 1, (x->n - i) * sizeof(NoB *));
    x->filhos[i + 1] = z;
    memmove(x->chaves + i + 1, x->chaves + i, (x->n - i) * sizeof(int));
    x->chaves[i] = y->chaves[B_T - 1];               /* mediana sobe */
    x->n++;
    t->divisoes++;
}

static void inserir_nao_cheio(ArvoreB *t, NoB *x, int k) {
    int i = x->n - 1;
    if (x->folha) {
        while (i >= 0 && k < x->chaves[i]) {
            x->chaves[i + 1] = x->chaves[i];
            i--;
        }
        x->chaves[i + 1] = k;
        x->n++;
        return;
    }
    while (i >= 0 && k < x->chaves[i]) i--;
    i++;
    if (x->filhos[i]->n == B_MAX_CHAVES) {
        dividir_filho(t, x, i);
        if (k > x->chaves[i]) i++;
    }
    inserir_nao_cheio(t, x->filhos[i], k);
}

bool b_inserir(ArvoreB *t, int k) {
    long acessos = t->acessos;
    bool existe = b_buscar(t, k);
    t->acessos = acessos;
    if (existe) return false;

    if (!t->raiz) {
        t->raiz = novo_no(true);
        t->raiz->chaves[0] = k;
        t->raiz->n = 1;
        return true;
    }
    if (t->raiz->n == B_MAX_CHAVES) {       /* raiz cheia: a árvore cresce para cima */
        NoB *s = novo_no(false);
        s->filhos[0] = t->raiz;
        t->raiz = s;
        dividir_filho(t, s, 0);
    }
    inserir_nao_cheio(t, t->raiz, k);
    return true;
}

/* -------------------------------------------------------------- remoção */

static int predecessor(NoB *x, int i) {
    NoB *c = x->filhos[i];
    while (!c->folha) c = c->filhos[c->n];
    return c->chaves[c->n - 1];
}

static int sucessor(NoB *x, int i) {
    NoB *c = x->filhos[i + 1];
    while (!c->folha) c = c->filhos[0];
    return c->chaves[0];
}

/* Funde filhos[i], chaves[i] e filhos[i+1] em um único nó (2t-1 chaves). */
static void fundir(ArvoreB *t, NoB *x, int i) {
    NoB *c = x->filhos[i], *irmao = x->filhos[i + 1];
    c->chaves[B_T - 1] = x->chaves[i];
    memcpy(c->chaves + B_T, irmao->chaves, irmao->n * sizeof(int));
    if (!c->folha)
        memcpy(c->filhos + B_T, irmao->filhos, (irmao->n + 1) * sizeof(NoB *));
    c->n += irmao->n + 1;

    memmove(x->chaves + i, x->chaves + i + 1, (x->n - i - 1) * sizeof(int));
    memmove(x->filhos + i + 1, x->filhos + i + 2, (x->n - i - 1) * sizeof(NoB *));
    x->n--;
    free(irmao);
    t->fusoes++;
}

static void emprestar_anterior(NoB *x, int i) {
    NoB *c = x->filhos[i], *irmao = x->filhos[i - 1];
    memmove(c->chaves + 1, c->chaves, c->n * sizeof(int));
    if (!c->folha) memmove(c->filhos + 1, c->filhos, (c->n + 1) * sizeof(NoB *));
    c->chaves[0] = x->chaves[i - 1];
    if (!c->folha) c->filhos[0] = irmao->filhos[irmao->n];
    x->chaves[i - 1] = irmao->chaves[irmao->n - 1];
    c->n++;
    irmao->n--;
}

static void emprestar_proximo(NoB *x, int i) {
    NoB *c = x->filhos[i], *irmao = x->filhos[i + 1];
    c->chaves[c->n] = x->chaves[i];
    if (!c->folha) c->filhos[c->n + 1] = irmao->filhos[0];
    x->chaves[i] = irmao->chaves[0];
    memmove(irmao->chaves, irmao->chaves + 1, (irmao->n - 1) * sizeof(int));
    if (!irmao->folha)
        memmove(irmao->filhos, irmao->filhos + 1, irmao->n * sizeof(NoB *));
    c->n++;
    irmao->n--;
}

/* Garante que x->filhos[i] tenha ao menos t chaves antes de descer nele. */
static void preencher(ArvoreB *t, NoB *x, int i) {
    if (i != 0 && x->filhos[i - 1]->n >= B_T)         emprestar_anterior(x, i);
    else if (i != x->n && x->filhos[i + 1]->n >= B_T) emprestar_proximo(x, i);
    else if (i != x->n)                               fundir(t, x, i);
    else                                              fundir(t, x, i - 1);
}

static bool remover_rec(ArvoreB *t, NoB *x, int k) {
    int i = 0;
    while (i < x->n && x->chaves[i] < k) i++;

    if (i < x->n && x->chaves[i] == k) {
        if (x->folha) {                                   /* caso 1: folha */
            memmove(x->chaves + i, x->chaves + i + 1, (x->n - i - 1) * sizeof(int));
            x->n--;
            return true;
        }
        if (x->filhos[i]->n >= B_T) {                     /* caso 2a */
            int pred = predecessor(x, i);
            x->chaves[i] = pred;
            return remover_rec(t, x->filhos[i], pred);
        }
        if (x->filhos[i + 1]->n >= B_T) {                 /* caso 2b */
            int suc = sucessor(x, i);
            x->chaves[i] = suc;
            return remover_rec(t, x->filhos[i + 1], suc);
        }
        fundir(t, x, i);                                  /* caso 2c */
        return remover_rec(t, x->filhos[i], k);
    }

    if (x->folha) return false;                           /* chave ausente */
    bool ultimo = (i == x->n);
    if (x->filhos[i]->n < B_T) preencher(t, x, i);        /* caso 3 */
    if (ultimo && i > x->n) return remover_rec(t, x->filhos[i - 1], k);
    return remover_rec(t, x->filhos[i], k);
}

bool b_remover(ArvoreB *t, int k) {
    if (!t->raiz) return false;
    bool ok = remover_rec(t, t->raiz, k);
    if (t->raiz->n == 0) {                    /* a árvore encolhe pela raiz */
        NoB *antiga = t->raiz;
        t->raiz = antiga->folha ? NULL : antiga->filhos[0];
        free(antiga);
    }
    return ok;
}

/* -------------------------------------------------------- utilitários */

int b_altura(const ArvoreB *t) {
    if (!t->raiz) return -1;
    int h = 0;
    for (NoB *x = t->raiz; !x->folha; x = x->filhos[0]) h++;
    return h;
}

static bool valida(const NoB *x, long min, long max, int prof, int *prof_folha, bool raiz) {
    if (!raiz && (x->n < B_T - 1 || x->n > B_MAX_CHAVES)) return false;
    for (int i = 0; i < x->n; i++) {
        if (x->chaves[i] <= min || x->chaves[i] >= max) return false;
        if (i > 0 && x->chaves[i] <= x->chaves[i - 1]) return false;
    }
    if (x->folha) {
        if (*prof_folha < 0) *prof_folha = prof;
        return *prof_folha == prof;               /* folhas no mesmo nível */
    }
    for (int i = 0; i <= x->n; i++) {
        long lo = i == 0 ? min : x->chaves[i - 1];
        long hi = i == x->n ? max : x->chaves[i];
        if (!valida(x->filhos[i], lo, hi, prof + 1, prof_folha, false)) return false;
    }
    return true;
}

bool b_valida(const ArvoreB *t) {
    if (!t->raiz) return true;
    int pf = -1;
    return valida(t->raiz, (long)INT_MIN - 1, (long)INT_MAX + 1, 0, &pf, true);
}

static void em_ordem(const NoB *x, int *v, int *k) {
    for (int i = 0; i < x->n; i++) {
        if (!x->folha) em_ordem(x->filhos[i], v, k);
        v[(*k)++] = x->chaves[i];
    }
    if (!x->folha) em_ordem(x->filhos[x->n], v, k);
}

int b_em_ordem_vetor(const ArvoreB *t, int *v) {
    int k = 0;
    if (t->raiz) em_ordem(t->raiz, v, &k);
    return k;
}

static void imprimir_nivel(const NoB *x, int nivel) {
    if (nivel == 0) {
        printf("[");
        for (int i = 0; i < x->n; i++) printf(i ? " %d" : "%d", x->chaves[i]);
        printf("] ");
        return;
    }
    if (x->folha) return;
    for (int i = 0; i <= x->n; i++) imprimir_nivel(x->filhos[i], nivel - 1);
}

void b_imprimir(const ArvoreB *t) {
    if (!t->raiz) { printf("(vazia)\n"); return; }
    for (int h = 0; h <= b_altura(t); h++) {
        printf("nível %d: ", h);
        imprimir_nivel(t->raiz, h);
        printf("\n");
    }
}

static void liberar(NoB *x) {
    if (!x) return;
    if (!x->folha)
        for (int i = 0; i <= x->n; i++) liberar(x->filhos[i]);
    free(x);
}

void b_destruir(ArvoreB *t) {
    liberar(t->raiz);
    free(t);
}
