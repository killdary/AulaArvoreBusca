/*
 * arvore_b.h - Árvore B (Bayer e McCreight, 1972)
 *
 * Convenção de "ordem" usada aqui: GRAU MÍNIMO t (CORMEN et al., cap. 18).
 *   - todo nó, exceto a raiz, tem entre t-1 e 2t-1 chaves;
 *   - todo nó interno com k chaves tem k+1 filhos;
 *   - todas as folhas estão na mesma profundidade;
 *   - altura h <= log_t((n+1)/2)  =>  busca, inserção e remoção O(t log_t n)
 *     operações de CPU e O(log_t n) acessos a disco (páginas).
 *
 * ATENÇÃO: outras referências definem "ordem m" como o número MÁXIMO de
 * filhos (Knuth). Com grau mínimo t, m = 2t.
 *
 * O valor de t pode ser alterado na compilação: -DB_T=50
 */
#ifndef ARVORE_B_H
#define ARVORE_B_H

#include <stdbool.h>

#ifndef B_T
#define B_T 3                       /* grau mínimo: nós com 2..5 chaves */
#endif
#define B_MAX_CHAVES (2 * B_T - 1)
#define B_MAX_FILHOS (2 * B_T)

typedef struct NoB {
    int n;                          /* número de chaves armazenadas */
    bool folha;
    int chaves[B_MAX_CHAVES];
    struct NoB *filhos[B_MAX_FILHOS];
} NoB;

typedef struct {
    NoB *raiz;
    long divisoes;                  /* contador didático de splits */
    long fusoes;                    /* contador didático de merges */
    long acessos;                   /* nós visitados (simula leituras de disco) */
} ArvoreB;

ArvoreB *b_criar(void);
bool     b_buscar(ArvoreB *t, int chave);
bool     b_inserir(ArvoreB *t, int chave);    /* false se já existir */
bool     b_remover(ArvoreB *t, int chave);    /* false se não existir */
int      b_altura(const ArvoreB *t);          /* em níveis de arestas; -1 vazia */
bool     b_valida(const ArvoreB *t);
int      b_em_ordem_vetor(const ArvoreB *t, int *v);
void     b_imprimir(const ArvoreB *t);        /* por níveis: [10 20] [5] ... */
void     b_destruir(ArvoreB *t);

#endif
