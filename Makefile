CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -O2
SANITIZADORES = -g -fsanitize=address,undefined

all: arbol_b multiprocesos

%: %.c
	$(CC) $(CFLAGS) $< -o $@

prueba:
	$(CC) $(CFLAGS) $(SANITIZADORES) pruebas/prueba_arbol_b.c -o prueba_arbol_b
	$(CC) $(CFLAGS) $(SANITIZADORES) pruebas/prueba_multiprocesos.c -o prueba_multiprocesos
	./prueba_arbol_b
	./prueba_multiprocesos > /dev/null && echo "OK  simulador de multiprocesos"

clean:
	rm -f arbol_b multiprocesos prueba_arbol_b prueba_multiprocesos

.PHONY: all prueba clean
