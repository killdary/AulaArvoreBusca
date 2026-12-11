/*
 * hash_encadeado.h - Tabela hash com ENCADEAMENTO SEPARADO.
 *
 * Cada posição (bucket) do vetor guarda uma lista encadeada com todos os
 * elementos cujo hash caiu ali. Colisões apenas aumentam a lista.
 *   - admite n > m (fator de carga alfa = n/m pode passar de 1);
 *   - custo esperado O(1 + alfa) sob hashing uniforme simples;
 *   - pior caso Θ(n) (todas as chaves no mesmo bucket);
 *   - custo extra: um ponteiro por elemento.
 * Redimensiona (dobra m, para o próximo primo) quando alfa > ALFA_MAX.
 */
#ifndef HASH_ENCADEADO_H
#define HASH_ENCADEADO_H

#include <stdbool.h>
#include <stddef.h>

#include "hash_funcoes.h"

#define HE_ALFA_MAX 1.0

typedef struct NoHE {
    Chave chave;
    int valor;
    struct NoHE *prox;
} NoHE;

typedef struct {
    NoHE **baldes;
    size_t m;              /* número de posições */
    size_t n;              /* número de elementos */
    MetodoHash metodo;
    long colisoes;         /* inserções em balde não vazio */
    long redimensionamentos;
} HashEncadeado;

HashEncadeado *he_criar(size_t m, MetodoHash metodo);
bool   he_inserir(HashEncadeado *t, Chave k, int valor);   /* false: atualizou */
bool   he_buscar(const HashEncadeado *t, Chave k, int *valor);
bool   he_remover(HashEncadeado *t, Chave k);
double he_fator_carga(const HashEncadeado *t);
size_t he_maior_lista(const HashEncadeado *t);
void   he_imprimir(const HashEncadeado *t);
void   he_destruir(HashEncadeado *t);

#endif
