#ifndef CLIENTE_H
#define CLIENTE_H

#define MAX_CLIENTS 10
#define BUFFER_COMANDOS 1024

typedef struct
{
    int socket;
    char usuario[50];
    int autenticado;
    int id_partida;
    char buffer_comandos[BUFFER_COMANDOS];
    int bytes_pendientes;
} Cliente;

#endif