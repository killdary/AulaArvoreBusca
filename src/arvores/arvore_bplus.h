/*
 * arvore_bplus.h - Árvore B+ (Comer, 1979)
 *
 * Diferenças em relação à Árvore B:
 *   - nós internos guardam apenas chaves-guia (índice) para orientar a busca;
 *   - TODAS as chaves (e os dados/referências aos registros) ficam nas folhas;
 *   - as folhas são encadeadas da esquerda para a direita, o que torna
 *     consultas por intervalo e percursos ordenados muito eficientes.
 *
 * Convenção: BP_MAX = número máximo de chaves por nó (ordem = BP_MAX + 1 filhos).
 * Divisão de folha: a primeira chave da nova folha é COPIADA para o pai.
 * Divisão de nó interno: a chave do meio é MOVIDA para o pai.
 *
 * Esta implementação didática cobre criação, inserção, busca, consulta por
 * intervalo e impressão. A remoção (redistribuição/fusão) é proposta como
 * exercício - ver Árvore B para a lógica equivalente.
 */
#ifndef ARVORE_BPLUS_H
#define ARVORE_BPLUS_H

#include <stdbool.h>

#ifndef BP_MAX
#define BP_MAX 3
#endif

typedef struct NoBP {
    bool folha;
    int n;
    int chaves[BP_MAX + 1];            /* +1: espaço temporário para overflow */
    int valores[BP_MAX + 1];           /* dados associados (somente em folhas) */
    struct NoBP *filhos[BP_MAX + 2];
    struct NoBP *prox;                 /* próxima folha (lista encadeada) */
} NoBP;

typedef struct {
    NoBP *raiz;
    long divisoes;
} ArvoreBP;

ArvoreBP *bp_criar(void);
bool      bp_inserir(ArvoreBP *t, int chave, int valor);   /* atualiza se existir */
bool      bp_buscar(const ArvoreBP *t, int chave, int *valor);
/* Copia para v as chaves em [a, b]; retorna quantas copiou (no máximo cap). */
int       bp_intervalo(const ArvoreBP *t, int a, int b, int *v, int cap);
int       bp_altura(const ArvoreBP *t);
bool      bp_valida(const ArvoreBP *t);
void      bp_imprimir(const ArvoreBP *t);
void      bp_destruir(ArvoreBP *t);

#endif
