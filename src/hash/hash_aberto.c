/*
 * hash_aberto.c
 */
#include "hash_aberto.h"

#include <stdio.h>
#include <stdlib.h>

HashAberto *ha_criar(size_t m, Sondagem s, MetodoHash metodo) {
    HashAberto *t = malloc(sizeof *t);
    if (!t) { perror("malloc"); exit(EXIT_FAILURE); }
    t->m = proximo_primo(m < 5 ? 5 : m);     /* m primo: sondagem dupla/quadrática */
    t->v = calloc(t->m, sizeof(PosicaoHA));  /* calloc => todos VAZIO (0) */
    if (!t->v) { perror("calloc"); exit(EXIT_FAILURE); }
    t->n = t->lapides = 0;
    t->sondagem = s;
    t->metodo = metodo;
    t->sondagens = 0;
    t->redimensionamentos = 0;
    return t;
}

double ha_fator_carga(const HashAberto *t) { return (double)t->n / (double)t->m; }

/* i-ésima posição da sequência de sondagem da chave k. */
static size_t sonda(const HashAberto *t, Chave k, size_t i) {
    size_t h1 = hash_calcular(t->metodo, k, t->m);
    switch (t->sondagem) {
    case SONDA_LINEAR:     return (h1 + i) % t->m;
    case SONDA_QUADRATICA: return (h1 + i * i) % t->m;
    case SONDA_DUPLA: {
        size_t h2 = 1 + (size_t)(k % (t->m - 1));      /* nunca zero */
        return (h1 + i * h2) % t->m;
    }
    }
    return h1;
}

/*
 * Procura k. Retorna a posição onde k está, ou -1.
 * Em *livre devolve a primeira posição reutilizável (lápide ou vazia).
 */
static long localizar(HashAberto *t, Chave k, long *livre) {
    long primeira_livre = -1;
    for (size_t i = 0; i < t->m; i++) {
        size_t p = sonda(t, k, i);
        t->sondagens++;
        if (t->v[p].estado == VAZIO) {                  /* fim da trilha */
            if (primeira_livre < 0) primeira_livre = (long)p;
            break;
        }
        if (t->v[p].estado == REMOVIDO) {               /* lápide: segue em frente */
            if (primeira_livre < 0) primeira_livre = (long)p;
            continue;
        }
        if (t->v[p].chave == k) {                       /* OCUPADO com a chave */
            if (livre) *livre = primeira_livre;
            return (long)p;
        }
    }
    if (livre) *livre = primeira_livre;
    return -1;
}

static void redimensionar(HashAberto *t, size_t novo_m) {
    PosicaoHA *antigo = t->v;
    size_t m_antigo = t->m;
    t->m = proximo_primo(novo_m);
    t->v = calloc(t->m, sizeof(PosicaoHA));
    if (!t->v) { perror("calloc"); exit(EXIT_FAILURE); }
    t->n = t->lapides = 0;                    /* lápides são descartadas aqui */
    for (size_t i = 0; i < m_antigo; i++)     /* REHASH de todos: Θ(n + m) */
        if (antigo[i].estado == OCUPADO) {
            long livre;
            localizar(t, antigo[i].chave, &livre);
            t->v[livre] = antigo[i];
            t->n++;
        }
    free(antigo);
    t->redimensionamentos++;
}

bool ha_inserir(HashAberto *t, Chave k, int valor) {
    long livre;
    long pos = localizar(t, k, &livre);
    if (pos >= 0) { t->v[pos].valor = valor; return false; }
    if (livre < 0) {                          /* não deveria ocorrer com alfa <= 0,5 */
        redimensionar(t, 2 * t->m);
        return ha_inserir(t, k, valor);
    }
    if (t->v[livre].estado == REMOVIDO) t->lapides--;
    t->v[livre].chave = k;
    t->v[livre].valor = valor;
    t->v[livre].estado = OCUPADO;
    t->n++;
    if ((double)(t->n + t->lapides) / (double)t->m > HA_ALFA_MAX)
        redimensionar(t, 2 * t->m);
    return true;
}

bool ha_buscar(HashAberto *t, Chave k, int *valor) {
    long pos = localizar(t, k, NULL);
    if (pos < 0) return false;
    if (valor) *valor = t->v[pos].valor;
    return true;
}

/* Remoção LÓGICA: marca a lápide em vez de esvaziar (não quebra a trilha). */
bool ha_remover(HashAberto *t, Chave k) {
    long pos = localizar(t, k, NULL);
    if (pos < 0) return false;
    t->v[pos].estado = REMOVIDO;
    t->n--;
    t->lapides++;
    return true;
}

void ha_imprimir(const HashAberto *t) {
    printf("m=%zu n=%zu lapides=%zu alfa=%.2f\n", t->m, t->n, t->lapides, ha_fator_carga(t));
    for (size_t i = 0; i < t->m; i++) {
        printf("[%3zu] ", i);
        if (t->v[i].estado == VAZIO)         printf("-\n");
        else if (t->v[i].estado == REMOVIDO) printf("<lápide>\n");
        else                                 printf("%llu\n", t->v[i].chave);
    }
}

void ha_destruir(HashAberto *t) {
    free(t->v);
    free(t);
}
