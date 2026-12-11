CC      ?= gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -Wpedantic -O2
LDLIBS  = -lm

SRC = src/arvores/bst.c src/arvores/avl.c src/arvores/rubro_negra.c \
      src/arvores/arvore_b.c src/arvores/arvore_bplus.c \
      src/ordenacao/ordenacao.c src/busca/busca.c \
      src/hash/hash_funcoes.c src/hash/hash_encadeado.c src/hash/hash_aberto.c

BIN = bin
PROGS = $(BIN)/demo_arvores $(BIN)/demo_ordenacao $(BIN)/demo_busca \
        $(BIN)/demo_hash $(BIN)/testes

.PHONY: all clean test demos

all: $(PROGS)

$(BIN):
	mkdir -p $(BIN)

$(BIN)/%: demos/%.c $(SRC) | $(BIN)
	$(CC) $(CFLAGS) -o $@ $< $(SRC) $(LDLIBS)

$(BIN)/testes: tests/testes.c $(SRC) | $(BIN)
	$(CC) $(CFLAGS) -o $@ $< $(SRC) $(LDLIBS)

test: $(BIN)/testes
	./$(BIN)/testes

demos: all
	./$(BIN)/demo_busca
	./$(BIN)/demo_arvores
	./$(BIN)/demo_hash
	./$(BIN)/demo_ordenacao

clean:
	rm -rf $(BIN)
