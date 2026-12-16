CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

SERVIDOR_SRC = servidor/servidor.c \
               servidor/comandos.c \
               servidor/usuario.c \
               partida/partida.c \
               tablero/tablero.c \
               casilla/casilla.c

CLIENTE_SRC = servidor/cliente.c

.PHONY: all clean

all: servidor_app cliente_app

servidor_app: $(SERVIDOR_SRC)
	$(CC) $(CFLAGS) $(SERVIDOR_SRC) -o servidor_app -lm

cliente_app: $(CLIENTE_SRC)
	$(CC) $(CFLAGS) $(CLIENTE_SRC) -o cliente_app

clean:
	rm -f servidor_app cliente_app