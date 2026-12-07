CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -pedantic -O2 -Iinclude -MMD -MP

# Código usado pelos dois programas
COMUM_OBJ = build/comum/ean8.o build/comum/pbm.o

all: bin/gerar bin/extrair

# Cada programa tem seu main() linkado separadamente com o código comum
bin/gerar: build/gerar.o $(COMUM_OBJ) | bin
	$(CC) $(CFLAGS) -o $@ $^

bin/extrair: build/extrair.o $(COMUM_OBJ) | bin
	$(CC) $(CFLAGS) -o $@ $^

# Regras genéricas
build/%.o: src/%.c | build/comum
	$(CC) $(CFLAGS) -c $< -o $@

bin build/comum:
	mkdir -p $@

clean:
	rm -rf build bin

.PHONY: all clean

# Dependências de headers geradas automaticamente (-MMD)
-include $(wildcard build/*.d build/comum/*.d)