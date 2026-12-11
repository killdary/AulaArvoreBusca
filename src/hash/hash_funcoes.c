/*
 * hash_funcoes.c
 */
#include "hash_funcoes.h"

#include <math.h>

size_t hash_divisao(Chave k, size_t m) { return (size_t)(k % m); }

size_t hash_multiplicacao(Chave k, size_t m) {
    const long double A = 0.6180339887498948482L;     /* (sqrt(5)-1)/2 */
    long double prod = (long double)k * A;
    long double frac = prod - floorl(prod);
    return (size_t)(m * frac);
}

size_t hash_calcular(MetodoHash metodo, Chave k, size_t m) {
    return metodo == HASH_DIVISAO ? hash_divisao(k, m) : hash_multiplicacao(k, m);
}

/* Método de Horner com base 31: h = s[0]*31^(L-1) + ... + s[L-1]  (mod m). */
size_t hash_string(const char *s, size_t m) {
    size_t h = 0;
    for (; *s; s++) h = (h * 31 + (unsigned char)*s) % m;
    return h;
}

int eh_primo(size_t n) {
    if (n < 2) return 0;
    if (n % 2 == 0) return n == 2;
    for (size_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return 0;
    return 1;
}

size_t proximo_primo(size_t n) {
    while (!eh_primo(n)) n++;
    return n;
}
