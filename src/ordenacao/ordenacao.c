/*
 * ordenacao.c - Implementações didáticas dos algoritmos de ordenação.
 */
#include "ordenacao.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Contadores ord_cont = {0, 0};

void ord_zerar_contadores(void) { ord_cont.comparacoes = ord_cont.trocas = 0; }

static inline int menor(int a, int b) { ord_cont.comparacoes++; return a < b; }

static inline void trocar(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
    ord_cont.trocas++;
}

int ord_esta_ordenado(const int *v, int n) {
    for (int i = 1; i < n; i++)
        if (v[i - 1] > v[i]) return 0;
    return 1;
}

/* --------------------------------------------------------------- Bubble
 * Compara pares adjacentes e troca os que estão fora de ordem. Ao fim da
 * passagem i, o i-ésimo maior elemento "borbulhou" para sua posição final.
 * Se uma passagem não troca nada, o vetor já está ordenado (melhor caso Θ(n)).
 */
void bubble_sort(int *v, int n) {
    for (int fim = n - 1; fim > 0; fim--) {
        int trocou = 0;
        for (int j = 0; j < fim; j++)
            if (menor(v[j + 1], v[j])) {     /* só estritamente fora de ordem: estável */
                trocar(&v[j], &v[j + 1]);
                trocou = 1;
            }
        if (!trocou) break;
    }
}

/* ------------------------------------------------------------ Insertion
 * Mantém v[0..i-1] ordenado e insere v[i] deslocando os maiores à direita.
 * O trabalho é proporcional ao número de inversões: ótimo para entradas
 * pequenas ou quase ordenadas.
 */
void insertion_sort(int *v, int n) {
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;
        while (j >= 0 && menor(chave, v[j])) {
            v[j + 1] = v[j];
            ord_cont.trocas++;
            j--;
        }
        v[j + 1] = chave;
    }
}

/* ------------------------------------------------------------ Selection
 * Seleciona o menor da região não ordenada e o coloca na próxima posição.
 * Sempre ~n²/2 comparações, mas no máximo n-1 trocas.
 */
void selection_sort(int *v, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (menor(v[j], v[min])) min = j;
        if (min != i) trocar(&v[i], &v[min]);
    }
}

/* ---------------------------------------------------------------- Merge
 * Divisão e conquista: divide ao meio, ordena cada metade e intercala.
 * T(n) = 2T(n/2) + Θ(n) = Θ(n log n). Usa vetor auxiliar de n posições.
 */
static void intercalar(int *v, int *aux, int ini, int meio, int fim) {
    int i = ini, j = meio, k = ini;
    while (i < meio && j < fim) {
        /* "<=" mantém a estabilidade: em empate, vem primeiro o da esquerda */
        if (!menor(v[j], v[i])) aux[k++] = v[i++];
        else                    aux[k++] = v[j++];
    }
    while (i < meio) aux[k++] = v[i++];
    while (j < fim)  aux[k++] = v[j++];
    memcpy(v + ini, aux + ini, (size_t)(fim - ini) * sizeof(int));
    ord_cont.trocas += fim - ini;
}

static void merge_rec(int *v, int *aux, int ini, int fim) {  /* [ini, fim) */
    if (fim - ini < 2) return;
    int meio = ini + (fim - ini) / 2;
    merge_rec(v, aux, ini, meio);
    merge_rec(v, aux, meio, fim);
    intercalar(v, aux, ini, meio, fim);
}

void merge_sort(int *v, int n) {
    int *aux = malloc((size_t)n * sizeof(int));
    if (!aux && n > 0) { perror("malloc"); exit(EXIT_FAILURE); }
    merge_rec(v, aux, 0, n);
    free(aux);
}

/* ---------------------------------------------------------------- Quick
 * Escolhe um pivô ALEATÓRIO, particiona (Lomuto) em  < pivô | pivô | >= pivô
 * e ordena recursivamente. Para limitar a pilha a O(log n), recorre na
 * menor partição e trata a maior com um laço (eliminação de recursão de cauda).
 */
static int particionar(int *v, int ini, int fim) {          /* [ini, fim] */
    int r = ini + rand() % (fim - ini + 1);
    trocar(&v[r], &v[fim]);                                  /* pivô no final */
    int pivo = v[fim];
    int i = ini - 1;
    for (int j = ini; j < fim; j++)
        if (menor(v[j], pivo)) trocar(&v[++i], &v[j]);
    trocar(&v[i + 1], &v[fim]);                              /* pivô na posição final */
    return i + 1;
}

static void quick_rec(int *v, int ini, int fim) {
    while (ini < fim) {
        int p = particionar(v, ini, fim);
        if (p - ini < fim - p) {
            quick_rec(v, ini, p - 1);
            ini = p + 1;
        } else {
            quick_rec(v, p + 1, fim);
            fim = p - 1;
        }
    }
}

void quick_sort(int *v, int n) { quick_rec(v, 0, n - 1); }

/* ----------------------------------------------------------------- Heap
 * 1) Constrói um heap máximo em O(n) (Floyd);
 * 2) troca a raiz (máximo) com o último elemento ativo;
 * 3) reduz o heap e restaura a propriedade (descer) em O(log n);
 * 4) repete até o fim.  Total Θ(n log n), espaço O(1).
 */
static void descer(int *v, int n, int i) {
    for (;;) {
        int maior = i, e = 2 * i + 1, d = 2 * i + 2;
        if (e < n && menor(v[maior], v[e])) maior = e;
        if (d < n && menor(v[maior], v[d])) maior = d;
        if (maior == i) return;
        trocar(&v[i], &v[maior]);
        i = maior;
    }
}

void heap_sort(int *v, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) descer(v, n, i);   /* build-max-heap */
    for (int fim = n - 1; fim > 0; fim--) {
        trocar(&v[0], &v[fim]);
        descer(v, fim, 0);
    }
}
