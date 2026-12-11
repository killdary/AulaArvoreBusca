/*
 * hash_aberto.h - Tabela hash com ENDEREÇAMENTO ABERTO.
 *
 * Todos os elementos ficam no próprio vetor; em caso de colisão, testa-se
 * uma sequência de posições (sondagem) h(k, 0), h(k, 1), h(k, 2), ...
 *   LINEAR:     h(k,i) = (h1(k) + i)        mod m   -> agrupamento primário
 *   QUADRATICA: h(k,i) = (h1(k) + i*i)      mod m   -> agrupamento secundário
 *   DUPLA:      h(k,i) = (h1(k) + i*h2(k))  mod m,  h2(k) = 1 + k mod (m-1)
 *
 * Remoção LÓGICA: a posição recebe o estado REMOVIDO ("lápide"/tombstone).
 * A busca não para numa lápide (a trilha continua); a inserção pode reutilizá-la.
 *
 * Fator de carga alfa = n/m < 1 obrigatoriamente. Aqui, redimensiona quando
 * (ocupados + lápides)/m > HA_ALFA_MAX; o redimensionamento descarta as lápides.
 * Buscas malsucedidas custam ~ 1/(1-alfa) sondagens (hashing uniforme).
 */
#ifndef HASH_ABERTO_H
#define HASH_ABERTO_H

#include <stdbool.h>
#include <stddef.h>

#include "hash_funcoes.h"

#define HA_ALFA_MAX 0.5

typedef enum { VAZIO, OCUPADO, REMOVIDO } EstadoPos;
typedef enum { SONDA_LINEAR, SONDA_QUADRATICA, SONDA_DUPLA } Sondagem;

typedef struct {
    Chave chave;
    int valor;
    EstadoPos estado;
} PosicaoHA;

typedef struct {
    PosicaoHA *v;
    size_t m;
    size_t n;              /* posições OCUPADAS */
    size_t lapides;        /* posições REMOVIDAS */
    Sondagem sondagem;
    MetodoHash metodo;
    long sondagens;        /* total de posições testadas (didático) */
    long redimensionamentos;
} HashAberto;

HashAberto *ha_criar(size_t m, Sondagem s, MetodoHash metodo);
bool   ha_inserir(HashAberto *t, Chave k, int valor);  /* false: atualizou */
bool   ha_buscar(HashAberto *t, Chave k, int *valor);
bool   ha_remover(HashAberto *t, Chave k);
double ha_fator_carga(const HashAberto *t);
void   ha_imprimir(const HashAberto *t);
void   ha_destruir(HashAberto *t);

#endif
