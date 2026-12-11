/*
 * demo_arvores.c - Mostra o efeito da ORDEM DE INSERÇÃO na altura das árvores.
 *
 * Para cada cenário (desordenado, semiordenado, ordenado) insere n chaves
 * na BST, AVL, Rubro-Negra, B e B+ e compara as alturas obtidas.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/arvores/arvore_b.h"
#include "../src/arvores/arvore_bplus.h"
#include "../src/arvores/avl.h"
#include "../src/arvores/bst.h"
#include "../src/arvores/rubro_negra.h"

static void embaralhar(int *v, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = v[i]; v[i] = v[j]; v[j] = t;
    }
}

/* Semiordenado: vetor crescente com ~10% de pares trocados ao acaso. */
static void semiordenar(int *v, int n) {
    for (int i = 0; i < n / 10; i++) {
        int a = rand() % n, b = rand() % n;
        int t = v[a]; v[a] = v[b]; v[b] = t;
    }
}

static void exemplo_pequeno(void) {
    int chaves[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};
    int n = (int)(sizeof chaves / sizeof chaves[0]);

    printf("=== BST com as chaves dos slides ===\n");
    NoBST *bst = NULL;
    for (int i = 0; i < n; i++) bst = bst_inserir(bst, chaves[i]);
    bst_imprimir(bst);
    printf("pré-ordem : "); bst_pre_ordem(bst);  printf("\n");
    printf("em ordem  : "); bst_em_ordem(bst);   printf("  <- ordenado!\n");
    printf("pós-ordem : "); bst_pos_ordem(bst);  printf("\n");
    printf("em largura: "); bst_em_largura(bst); printf("\n");
    printf("altura = %d\n\n", bst_altura(bst));
    bst = bst_remover(bst, 30);                  /* nó com dois filhos */
    printf("após remover 30 (sucessor 35 sobe):\n");
    bst_imprimir(bst);
    bst_liberar(bst);

    printf("\n=== AVL: inserindo 10, 20, 30 (caso Direita-Direita) ===\n");
    NoAVL *avl = NULL;
    avl = avl_inserir(avl, 10);
    avl = avl_inserir(avl, 20);
    avl = avl_inserir(avl, 30);
    avl_imprimir(avl);
    avl_liberar(avl);

    printf("\n=== Rubro-Negra: inserindo 10, 20, 30, 15, 25, 5 ===\n");
    ArvoreRN *rn = rn_criar();
    int crn[] = {10, 20, 30, 15, 25, 5};
    for (int i = 0; i < 6; i++) rn_inserir(rn, crn[i]);
    rn_imprimir(rn);
    rn_destruir(rn);

    printf("\n=== Árvore B (t=%d): inserindo 1..20 ===\n", B_T);
    ArvoreB *b = b_criar();
    for (int i = 1; i <= 20; i++) b_inserir(b, i);
    b_imprimir(b);
    b_remover(b, 9);
    printf("após remover 9:\n");
    b_imprimir(b);
    b_destruir(b);

    printf("\n=== Árvore B+ (até %d chaves/nó): inserindo 1..15 ===\n", BP_MAX);
    ArvoreBP *bp = bp_criar();
    for (int i = 1; i <= 15; i++) bp_inserir(bp, i * 10, i);
    bp_imprimir(bp);
    int r[32];
    int c = bp_intervalo(bp, 35, 95, r, 32);
    printf("consulta por intervalo [35, 95]: ");
    for (int i = 0; i < c; i++) printf("%d ", r[i]);
    printf("\n");
    bp_destruir(bp);
}

static void comparar_alturas(int n) {
    const char *nomes[] = {"desordenado", "semiordenado", "ordenado"};
    int *v = malloc((size_t)n * sizeof(int));

    printf("\n=== Alturas com n = %d  (log2 n = %.1f) ===\n", n, log2(n));
    printf("%-13s %8s %8s %8s %8s %8s\n", "entrada", "BST", "AVL", "RN", "B", "B+");
    for (int cen = 0; cen < 3; cen++) {
        for (int i = 0; i < n; i++) v[i] = i + 1;
        if (cen == 0) embaralhar(v, n);
        if (cen == 1) semiordenar(v, n);

        NoBST *bst = NULL;
        NoAVL *avl = NULL;
        ArvoreRN *rn = rn_criar();
        ArvoreB *b = b_criar();
        ArvoreBP *bp = bp_criar();
        avl_estat = (EstatAVL){0, 0, 0, 0};
        for (int i = 0; i < n; i++) {
            bst = bst_inserir(bst, v[i]);       /* recursiva: n moderado no cenário ordenado */
            avl = avl_inserir(avl, v[i]);
            rn_inserir(rn, v[i]);
            b_inserir(b, v[i]);
            bp_inserir(bp, v[i], i);
        }
        printf("%-13s %8d %8d %8d %8d %8d\n", nomes[cen], bst_altura(bst),
               avl_altura(avl), rn_altura(rn), b_altura(b), bp_altura(bp));
        printf("%-13s rotações AVL=%ld | rotações RN=%ld | recolorações RN=%ld | splits B=%ld\n",
               "", avl_estat.simples_esq + avl_estat.simples_dir +
               avl_estat.dupla_esq_dir + avl_estat.dupla_dir_esq,
               rn->rotacoes, rn->recoloracoes, b->divisoes);

        bst_liberar(bst);
        avl_liberar(avl);
        rn_destruir(rn);
        b_destruir(b);
        bp_destruir(bp);
    }
    free(v);
}

int main(void) {
    srand(42);
    exemplo_pequeno();
    comparar_alturas(5000);
    return 0;
}
