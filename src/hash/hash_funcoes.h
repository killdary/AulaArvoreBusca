/*
 * hash_funcoes.h - Funções de dispersão clássicas (CORMEN et al., seção 11.3).
 *
 *   Divisão:       h(k) = k mod m          (m primo, longe de potências de 2)
 *   Multiplicação: h(k) = floor(m * frac(k * A)),  0 < A < 1
 *                  Knuth sugere A = (sqrt(5) - 1) / 2 ~ 0,6180339887
 *
 * A chave é unsigned long long para comportar um CPF de 11 dígitos.
 */
#ifndef HASH_FUNCOES_H
#define HASH_FUNCOES_H

#include <stddef.h>

typedef unsigned long long Chave;

typedef enum { HASH_DIVISAO, HASH_MULTIPLICACAO } MetodoHash;

size_t hash_divisao(Chave k, size_t m);
size_t hash_multiplicacao(Chave k, size_t m);
size_t hash_calcular(MetodoHash metodo, Chave k, size_t m);

/* Hash polinomial para strings (útil quando a chave é texto). */
size_t hash_string(const char *s, size_t m);

int    eh_primo(size_t n);
size_t proximo_primo(size_t n);

#endif
