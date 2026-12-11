/*
 * hash_encadeado.c
 */
#include "hash_encadeado.h"

#include <stdio.h>
#include <stdlib.h>

HashEncadeado *he_criar(size_t m, MetodoHash metodo) {
    HashEncadeado *t = malloc(sizeof *t);
    if (!t) { perror("malloc"); exit(EXIT_FAILURE); }
    t->m = proximo_primo(m < 3 ? 3 : m);
    t->baldes = calloc(t->m, sizeof(NoHE *));
    if (!t->baldes) { perror("calloc"); exit(EXIT_FAILURE); }
    t->n = 0;
    t->metodo = metodo;
    t->colisoes = 0;
    t->redimensionamentos = 0;
    return t;
}

double he_fator_carga(const HashEncadeado *t) { return (double)t->n / (double)t->m; }

/*
 * Redimensionamento: cria vetor maior e REDISTRIBUI todos os nós, pois
 * h(k) depende de m. Custa Θ(n + m), mas como m dobra, o custo amortizado
 * por inserção continua O(1).
 */
static void redimensionar(HashEncadeado *t) {
    size_t novo_m = proximo_primo(2 * t->m);
    NoHE **novos = calloc(novo_m, sizeof(NoHE *));
    if (!novos) { perror("calloc"); exit(EXIT_FAILURE); }
    for (size_t i = 0; i < t->m; i++) {
        NoHE *no = t->baldes[i];
        while (no) {
            NoHE *prox = no->prox;
            size_t j = hash_calcular(t->metodo, no->chave, novo_m);
            no->prox = novos[j];
            novos[j] = no;
            no = prox;
        }
    }
    free(t->baldes);
    t->baldes = novos;
    t->m = novo_m;
    t->redimensionamentos++;
}

bool he_inserir(HashEncadeado *t, Chave k, int valor) {
    size_t i = hash_calcular(t->metodo, k, t->m);
    for (NoHE *no = t->baldes[i]; no; no = no->prox)   /* microbusca linear */
        if (no->chave == k) { no->valor = valor; return false; }

    NoHE *novo = malloc(sizeof *novo);
    if (!novo) { perror("malloc"); exit(EXIT_FAILURE); }
    novo->chave = k;
    novo->valor = valor;
    if (t->baldes[i]) t->colisoes++;
    novo->prox = t->baldes[i];                          /* insere no início: O(1) */
    t->baldes[i] = novo;
    t->n++;
    if (he_fator_carga(t) > HE_ALFA_MAX) redimensionar(t);
    return true;
}

bool he_buscar(const HashEncadeado *t, Chave k, int *valor) {
    size_t i = hash_calcular(t->metodo, k, t->m);       /* vai direto ao balde */
    for (NoHE *no = t->baldes[i]; no; no = no->prox)
        if (no->chave == k) { if (valor) *valor = no->valor; return true; }
    return false;
}

bool he_remover(HashEncadeado *t, Chave k) {
    size_t i = hash_calcular(t->metodo, k, t->m);
    NoHE **pp = &t->baldes[i];
    while (*pp) {
        if ((*pp)->chave == k) {
            NoHE *morto = *pp;
            *pp = morto->prox;                          /* remoção física: sem lápides */
            free(morto);
            t->n--;
            return true;
        }
        pp = &(*pp)->prox;
    }
    return false;
}

size_t he_maior_lista(const HashEncadeado *t) {
    size_t maior = 0;
    for (size_t i = 0; i < t->m; i++) {
        size_t c = 0;
        for (NoHE *no = t->baldes[i]; no; no = no->prox) c++;
        if (c > maior) maior = c;
    }
    return maior;
}

void he_imprimir(const HashEncadeado *t) {
    printf("m=%zu n=%zu alfa=%.2f\n", t->m, t->n, he_fator_carga(t));
    for (size_t i = 0; i < t->m; i++) {
        printf("[%3zu]", i);
        for (NoHE *no = t->baldes[i]; no; no = no->prox)
            printf(" -> %llu", no->chave);
        printf("\n");
    }
}

void he_destruir(HashEncadeado *t) {
    for (size_t i = 0; i < t->m; i++) {
        NoHE *no = t->baldes[i];
        while (no) { NoHE *p = no->prox; free(no); no = p; }
    }
    free(t->baldes);
    free(t);
}
