#ifndef COMANDOS_H
#define COMANDOS_H

#include "cliente.h"
#include "usuario.h"
#include "../partida/partida.h"

void procesar_comando(
    Cliente *cliente,
    Cliente clientes[],
    Usuario usuarios[],
    int *numUsuarios,
    Partida partidas[],
    int *jugador_esperando,
    const char *mensaje
);

#endif