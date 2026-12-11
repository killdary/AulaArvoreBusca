/*
 * demo_hash.c - Tabelas hash com CPFs: encadeamento separado x endereçamento
 * aberto (linear, quadrático, duplo), lápides e redimensionamento.
 */
#include <stdio.h>
#include <stdlib.h>

#include "../src/hash/hash_aberto.h"
#include "../src/hash/hash_encadeado.h"

static Chave cpf_aleatorio(void) {
    Chave c = 0;
    for (int i = 0; i < 11; i++) c = c * 10 + (Chave)(rand() % 10);
    return c;
}

static void exemplo_colisao(void) {
    printf("=== Princípio da casa dos pombos: m = 11 posições ===\n");
    printf("Chaves 42 e 53 com h(k) = k mod 11 -> %zu e %zu: COLISÃO\n\n",
           hash_divisao(42, 11), hash_divisao(53, 11));

    printf("--- Encadeamento separado ---\n");
    HashEncadeado *he = he_criar(11, HASH_DIVISAO);
    Chave ks[] = {42, 53, 64, 7, 18};
    for (int i = 0; i < 5; i++) he_inserir(he, ks[i], i);
    he_imprimir(he);
    he_destruir(he);

    printf("\n--- Endereçamento aberto, sondagem linear ---\n");
    HashAberto *ha = ha_criar(11, SONDA_LINEAR, HASH_DIVISAO);
    ha_inserir(ha, 42, 0);            /* 42 mod 11 = 9  */
    ha_inserir(ha, 53, 1);            /* 9 ocupado -> 10 */
    ha_inserir(ha, 64, 2);            /* 9, 10 ocupados -> 0 */
    ha_imprimir(ha);

    printf("\nRemovendo 53 (vira lápide) e buscando 64...\n");
    ha_remover(ha, 53);
    ha_imprimir(ha);
    printf("buscar(64) = %s  (a lápide em [10] não interrompe a trilha)\n",
           ha_buscar(ha, 64, NULL) ? "ENCONTRADO" : "não encontrado");
    ha_destruir(ha);
}

static void experimento(int n) {
    printf("\n=== %d CPFs aleatórios ===\n", n);
    Chave *cpfs = malloc((size_t)n * sizeof(Chave));
    for (int i = 0; i < n; i++) cpfs[i] = cpf_aleatorio();

    HashEncadeado *he = he_criar(16, HASH_DIVISAO);
    for (int i = 0; i < n; i++) he_inserir(he, cpfs[i], i);
    printf("Encadeado : m=%zu alfa=%.2f maior lista=%zu redimensionamentos=%ld\n",
           he->m, he_fator_carga(he), he_maior_lista(he), he->redimensionamentos);
    he_destruir(he);

    const char *nomes[] = {"Linear", "Quadrática", "Dupla"};
    for (int s = 0; s < 3; s++) {
        HashAberto *ha = ha_criar(16, (Sondagem)s, HASH_DIVISAO);
        for (int i = 0; i < n; i++) ha_inserir(ha, cpfs[i], i);
        ha->sondagens = 0;
        for (int i = 0; i < n; i++) ha_buscar(ha, cpfs[i], NULL);
        printf("Aberto %-10s: m=%zu alfa=%.2f sondagens médias/busca=%.2f redim.=%ld\n",
               nomes[s], ha->m, ha_fator_carga(ha), (double)ha->sondagens / n,
               ha->redimensionamentos);
        ha_destruir(ha);
    }
    free(cpfs);
}

int main(void) {
    srand(2026);
    exemplo_colisao();
    experimento(100000);
    return 0;
}
