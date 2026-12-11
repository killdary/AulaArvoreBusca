/*
 * testes.c - Testes automáticos (inserções/remoções aleatórias comparadas
 * com um vetor de referência e verificação dos invariantes de cada estrutura).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/arvores/arvore_b.h"
#include "../src/arvores/arvore_bplus.h"
#include "../src/arvores/avl.h"
#include "../src/arvores/bst.h"
#include "../src/arvores/rubro_negra.h"
#include "../src/busca/busca.h"
#include "../src/hash/hash_aberto.h"
#include "../src/hash/hash_encadeado.h"
#include "../src/ordenacao/ordenacao.h"

static int falhas = 0, total = 0;

#define CHECK(cond, msg)                                              \
    do {                                                              \
        total++;                                                      \
        if (!(cond)) { falhas++; printf("FALHOU: %s (%s:%d)\n", msg, __FILE__, __LINE__); } \
    } while (0)

#define UNIVERSO 3000
#define OPERACOES 20000

/* Referência: presente[k] indica se k está no conjunto. */
static int presente[UNIVERSO];

static int referencia_vetor(int *v) {
    int n = 0;
    for (int k = 0; k < UNIVERSO; k++) if (presente[k]) v[n++] = k;
    return n;
}

static void teste_arvores(void) {
    NoBST *bst = NULL;
    NoAVL *avl = NULL;
    ArvoreRN *rn = rn_criar();
    ArvoreB *b = b_criar();
    memset(presente, 0, sizeof presente);
    int ok_bst = 1, ok_avl = 1, ok_rn = 1, ok_b = 1;

    for (int op = 0; op < OPERACOES; op++) {
        int k = rand() % UNIVERSO;
        if (rand() % 3) {                       /* 2/3 inserções */
            bst = bst_inserir(bst, k);
            avl = avl_inserir(avl, k);
            rn_inserir(rn, k);
            b_inserir(b, k);
            presente[k] = 1;
        } else {                                /* 1/3 remoções */
            bst = bst_remover(bst, k);
            avl = avl_remover(avl, k);
            bool r1 = rn_remover(rn, k);
            bool r2 = b_remover(b, k);
            if (r1 != presente[k] || r2 != presente[k]) ok_rn = ok_b = 0;
            presente[k] = 0;
        }
        if (op % 500 == 0) {
            ok_bst &= bst_valida(bst);
            ok_avl &= avl_valida(avl);
            ok_rn  &= rn_valida(rn) || rn->raiz == rn->nil;
            ok_b   &= b_valida(b);
        }
    }
    int ref[UNIVERSO], v[UNIVERSO];
    int n = referencia_vetor(ref);

    CHECK(ok_bst && bst_valida(bst), "BST mantém a propriedade de busca");
    CHECK(bst_em_ordem_vetor(bst, v) == n && !memcmp(v, ref, n * sizeof(int)),
          "BST: em ordem == referência");
    CHECK(ok_avl && avl_valida(avl), "AVL: |FB| <= 1 em todos os nós");
    CHECK(avl_em_ordem_vetor(avl, v) == n && !memcmp(v, ref, n * sizeof(int)),
          "AVL: em ordem == referência");
    CHECK(ok_rn && rn_valida(rn), "Rubro-Negra: 5 propriedades");
    CHECK(rn_em_ordem_vetor(rn, v) == n && !memcmp(v, ref, n * sizeof(int)),
          "Rubro-Negra: em ordem == referência");
    CHECK(ok_b && b_valida(b), "Árvore B: ocupação e folhas no mesmo nível");
    CHECK(b_em_ordem_vetor(b, v) == n && !memcmp(v, ref, n * sizeof(int)),
          "Árvore B: em ordem == referência");
    for (int k = 0; k < UNIVERSO; k++) {
        if ((bst_buscar(bst, k) != NULL) != presente[k]) { CHECK(0, "BST busca"); break; }
        if ((avl_buscar(avl, k) != NULL) != presente[k]) { CHECK(0, "AVL busca"); break; }
        if ((rn_buscar(rn, k) != NULL) != presente[k])   { CHECK(0, "RN busca");  break; }
        if (b_buscar(b, k) != presente[k])               { CHECK(0, "B busca");   break; }
    }

    /* Inserção ordenada: BST degenera, balanceadas não. */
    NoBST *deg = NULL;
    NoAVL *bal = NULL;
    for (int i = 0; i < 1000; i++) { deg = bst_inserir(deg, i); bal = avl_inserir(bal, i); }
    CHECK(bst_altura(deg) == 999, "BST com entrada ordenada vira lista (h = n-1)");
    CHECK(avl_altura(bal) <= 14, "AVL com entrada ordenada tem h <= 1,44 log2 n");
    bst_liberar(deg);
    avl_liberar(bal);

    bst_liberar(bst);
    avl_liberar(avl);
    rn_destruir(rn);
    b_destruir(b);
}

static void teste_bplus(void) {
    ArvoreBP *bp = bp_criar();
    memset(presente, 0, sizeof presente);
    for (int i = 0; i < OPERACOES; i++) {
        int k = rand() % UNIVERSO;
        bp_inserir(bp, k, k * 2);
        presente[k] = 1;
    }
    CHECK(bp_valida(bp), "B+: invariantes e lista de folhas ordenada");
    int ok = 1;
    for (int k = 0; k < UNIVERSO; k++) {
        int val;
        bool achou = bp_buscar(bp, k, &val);
        if (achou != presente[k] || (achou && val != 2 * k)) ok = 0;
    }
    CHECK(ok, "B+: busca devolve o valor correto");
    int r[UNIVERSO], esperado = 0;
    for (int k = 100; k <= 900; k++) esperado += presente[k];
    CHECK(bp_intervalo(bp, 100, 900, r, UNIVERSO) == esperado, "B+: consulta por intervalo");
    bp_destruir(bp);
}

static void teste_ordenacao(void) {
    typedef void (*F)(int *, int);
    F fs[] = {bubble_sort, insertion_sort, selection_sort, merge_sort, quick_sort, heap_sort};
    const char *nomes[] = {"bubble", "insertion", "selection", "merge", "quick", "heap"};
    int tamanhos[] = {0, 1, 2, 7, 100, 2001};
    for (int f = 0; f < 6; f++) {
        int ok = 1;
        for (int s = 0; s < 6; s++)
            for (int tipo = 0; tipo < 4; tipo++) {
                int n = tamanhos[s];
                int *v = malloc((size_t)(n ? n : 1) * sizeof(int));
                long soma = 0, soma2 = 0;
                for (int i = 0; i < n; i++) {
                    v[i] = tipo == 0 ? rand() % 50 : tipo == 1 ? i : tipo == 2 ? n - i : 7;
                    soma += v[i];
                }
                fs[f](v, n);
                for (int i = 0; i < n; i++) soma2 += v[i];
                if (!ord_esta_ordenado(v, n) || soma != soma2) ok = 0;
                free(v);
            }
        char msg[64];
        snprintf(msg, sizeof msg, "%s_sort ordena (aleatório/crescente/decrescente/iguais)", nomes[f]);
        CHECK(ok, msg);
    }
}

static void teste_busca(void) {
    int v[1000];
    for (int i = 0; i < 1000; i++) v[i] = 3 * i;
    int ok = 1;
    for (int k = -5; k < 3005; k++) {
        int esperado = (k >= 0 && k % 3 == 0 && k / 3 < 1000) ? k / 3 : -1;
        if (busca_sequencial(v, 1000, k, NULL) != esperado) ok = 0;
        if (busca_sequencial_ordenada(v, 1000, k, NULL) != esperado) ok = 0;
        if (busca_binaria(v, 1000, k, NULL) != esperado) ok = 0;
        if (busca_binaria_recursiva(v, 0, 999, k) != esperado) ok = 0;
    }
    CHECK(ok, "buscas sequencial e binária concordam");
    CHECK(busca_binaria(v, 0, 5, NULL) == -1, "busca binária em vetor vazio");
    CHECK(limite_inferior(v, 1000, 4) == 2, "limite inferior (posição de inserção)");
    long c;
    busca_binaria(v, 1000, -1, &c);
    CHECK(c <= 10, "busca binária: no máximo floor(log2 1000)+1 = 10 comparações");
}

static void teste_hash(void) {
    HashEncadeado *he = he_criar(7, HASH_MULTIPLICACAO);
    HashAberto *ha[3];
    for (int s = 0; s < 3; s++) ha[s] = ha_criar(7, (Sondagem)s, HASH_DIVISAO);
    memset(presente, 0, sizeof presente);
    int ok = 1;
    for (int op = 0; op < OPERACOES; op++) {
        Chave k = (Chave)(rand() % UNIVERSO);
        if (rand() % 3) {
            he_inserir(he, k, (int)k);
            for (int s = 0; s < 3; s++) ha_inserir(ha[s], k, (int)k);
            presente[k] = 1;
        } else {
            if (he_remover(he, k) != presente[k]) ok = 0;
            for (int s = 0; s < 3; s++) if (ha_remover(ha[s], k) != presente[k]) ok = 0;
            presente[k] = 0;
        }
    }
    for (int k = 0; k < UNIVERSO; k++) {
        int val;
        if (he_buscar(he, (Chave)k, &val) != presente[k]) ok = 0;
        if (presente[k] && val != k) ok = 0;
        for (int s = 0; s < 3; s++)
            if (ha_buscar(ha[s], (Chave)k, NULL) != presente[k]) ok = 0;
    }
    CHECK(ok, "hash encadeado e aberto (linear/quadrático/duplo) com remoções");
    CHECK(ha_fator_carga(ha[0]) <= HA_ALFA_MAX, "endereçamento aberto mantém alfa <= 0,5");
    he_destruir(he);
    for (int s = 0; s < 3; s++) ha_destruir(ha[s]);
}

int main(void) {
    srand(12345);
    teste_arvores();
    teste_bplus();
    teste_ordenacao();
    teste_busca();
    teste_hash();
    printf("%d/%d verificações passaram.\n", total - falhas, total);
    return falhas ? EXIT_FAILURE : EXIT_SUCCESS;
}
