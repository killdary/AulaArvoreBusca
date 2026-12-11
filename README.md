# Árvores, Busca, Ordenação e Tabelas de Dispersão em C

Código de apoio à aula **“Árvores, Busca, Ordenação e Tabelas de Dispersão: árvores, árvores binárias de busca, algoritmos de busca e ordenação, hashing e análise de desempenho”**.

Todas as estruturas são implementadas em C11 puro, sem dependências, com comentários didáticos em português e contadores (rotações, divisões, comparações, sondagens) para experimentos em sala.

## Conteúdo

| Pasta | Arquivo | O que implementa |
|---|---|---|
| `src/arvores` | `bst.c` | Árvore Binária de Busca: inserção, busca, remoção (3 casos), percursos pré/em/pós-ordem e em largura, altura, validação |
| | `avl.c` | Árvore AVL: fator de balanceamento, rotações simples (E, D) e duplas (ED, DE), inserção e remoção |
| | `rubro_negra.c` | Árvore Rubro-Negra (Cormen, cap. 13): sentinela NIL, inserção e remoção com recoloração e rotações, verificação das 5 propriedades |
| | `arvore_b.c` | Árvore B com grau mínimo `t` (Cormen, cap. 18): busca, inserção com divisão proativa, remoção com empréstimo e fusão |
| | `arvore_bplus.c` | Árvore B+: chaves-guia nos nós internos, dados nas folhas encadeadas, consulta por intervalo |
| `src/ordenacao` | `ordenacao.c` | Bubble, Insertion, Selection, Merge, Quick (pivô aleatório, pilha O(log n)) e Heap Sort |
| `src/busca` | `busca.c` | Busca sequencial, sequencial em vetor ordenado, binária iterativa e recursiva, limite inferior |
| `src/hash` | `hash_funcoes.c` | Métodos da divisão e da multiplicação (Knuth), hash de strings, primos |
| | `hash_encadeado.c` | Encadeamento separado com redimensionamento quando α > 1 |
| | `hash_aberto.c` | Endereçamento aberto com sondagem linear, quadrática e hashing duplo, remoção lógica (lápides) e rehash |
| `demos` | `demo_*.c` | Programas que reproduzem os exemplos dos slides |
| `tests` | `testes.c` | 25 verificações automáticas: operações aleatórias comparadas com um conjunto de referência |

## Como compilar e executar

```bash
make            # compila tudo em ./bin
make test       # executa os testes automáticos
make demos      # executa todas as demonstrações
./bin/demo_arvores
```

Requer `gcc` ou `clang` e `make`. No Windows, use MSYS2/MinGW ou WSL.

Parâmetros ajustáveis na compilação:

```bash
make clean && make CFLAGS="-std=c11 -O2 -DB_T=50 -DBP_MAX=99"
```

## O que cada demonstração mostra

- **`demo_busca`**: busca sequencial × binária. Para n = 10⁹, a busca binária precisa de no máximo 30 comparações.
- **`demo_arvores`**: os exemplos dos slides e a altura de BST, AVL, Rubro-Negra, B e B+ para entradas **desordenadas, semiordenadas e ordenadas**. A BST degenera (altura n−1 com entrada ordenada), e as demais continuam logarítmicas.
- **`demo_hash`**: o princípio da casa dos pombos (colisão de 42 e 53 em m = 11), a lápide que mantém a trilha de sondagem e um experimento com 100 000 CPFs.
- **`demo_ordenacao`**: tempo e comparações para n = 5 000, 10 000 e 20 000 com três tipos de entrada. Nos algoritmos O(n²), dobrar n multiplica as comparações por cerca de 4.

## Convenções

- Altura medida em **arestas** (árvore vazia = −1; só a raiz = 0).
- AVL: `FB = h(direita) − h(esquerda) ∈ {−1, 0, +1}`.
- Árvore B: “ordem” dada pelo **grau mínimo t** (Cormen). Na convenção de Knuth, ordem m = número máximo de filhos = 2t.
- Duplicatas são ignoradas nas árvores; nas tabelas hash, inserir uma chave existente atualiza o valor.

## Referências

- CORMEN, T. H.; LEISERSON, C. E.; RIVEST, R. L.; STEIN, C. *Algoritmos: teoria e prática*. 2. ed. Rio de Janeiro: Elsevier, 2002.
- TENENBAUM, A. M.; LANGSAM, Y.; AUGENSTEIN, M. J. *Estruturas de dados usando C*. São Paulo: Makron Books, 1995.
- KNUTH, D. E. *The Art of Computer Programming, vol. 3: Sorting and Searching*. 2. ed. Addison-Wesley, 1998.
- ADELSON-VELSKY, G. M.; LANDIS, E. M. An algorithm for the organization of information. *Soviet Mathematics Doklady*, v. 3, p. 1259–1263, 1962.
- BAYER, R.; McCREIGHT, E. Organization and maintenance of large ordered indexes. *Acta Informatica*, v. 1, p. 173–189, 1972.
- GUIBAS, L. J.; SEDGEWICK, R. A dichromatic framework for balanced trees. *FOCS*, 1978.
- COMER, D. The ubiquitous B-tree. *ACM Computing Surveys*, v. 11, n. 2, p. 121–137, 1979.
- HOARE, C. A. R. Quicksort. *The Computer Journal*, v. 5, n. 1, p. 10–16, 1962.
- WILLIAMS, J. W. J. Algorithm 232: Heapsort. *Communications of the ACM*, v. 7, n. 6, p. 347–348, 1964.

## Licença

MIT. Veja `LICENSE`.
