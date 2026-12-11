/*
 * rubro_negra.h - Árvore Rubro-Negra (Bayer, 1972; Guibas e Sedgewick, 1978)
 *
 * Propriedades (CORMEN et al., cap. 13):
 *   1. todo nó é VERMELHO ou PRETO;
 *   2. a raiz é PRETA;
 *   3. toda folha nula (NIL) é PRETA;
 *   4. um nó VERMELHO não tem filho VERMELHO;
 *   5. de cada nó até as folhas NIL descendentes, todos os caminhos têm
 *      a mesma quantidade de nós PRETOS (altura negra).
 * Consequência: h <= 2 log2(n + 1)  =>  operações O(log n) no pior caso.
 *
 * Implementação com sentinela NIL única, como em CORMEN et al.
 */
#ifndef RUBRO_NEGRA_H
#define RUBRO_NEGRA_H

#include <stdbool.h>

typedef enum { VERMELHO, PRETO } Cor;

typedef struct NoRN {
    int chave;
    Cor cor;
    struct NoRN *esq, *dir, *pai;
} NoRN;

typedef struct {
    NoRN *raiz;
    NoRN *nil;            /* sentinela: representa todas as folhas nulas */
    long rotacoes;        /* contador didático */
    long recoloracoes;    /* contador didático */
} ArvoreRN;

ArvoreRN *rn_criar(void);
bool      rn_inserir(ArvoreRN *t, int chave);   /* false se já existir */
bool      rn_remover(ArvoreRN *t, int chave);   /* false se não existir */
NoRN     *rn_buscar(const ArvoreRN *t, int chave);

int  rn_altura(const ArvoreRN *t);                  /* em arestas, -1 se vazia */
int  rn_altura_negra(const ArvoreRN *t);            /* -1 se inválida */
bool rn_valida(const ArvoreRN *t);                  /* verifica as 5 propriedades */
int  rn_em_ordem_vetor(const ArvoreRN *t, int *v);
void rn_imprimir(const ArvoreRN *t);
void rn_destruir(ArvoreRN *t);

#endif
