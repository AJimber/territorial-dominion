// Partida.h
// Fichero de cabezera para la clase partida
// Encargado de coordinar una partida controlando jugador, turnos y tablero

#ifndef PARTIDA_H
#define PARTIDA_H

#include "../tablero/tablero.h"

typedef struct Partida
{
    int id;
    int jugador1;
    int jugador2;
    int turno;
    int numero_turno;
    Tablero tablero;
    int activa;
} Partida;



Partida crear_partida(int id, int jugador1, int jugador2);
// Constructor de partida

Partida *get_partida(Partida *v, int identificador);
// Devuelve un puntero a la partida, identificandola mediante su id en el vector de partidas
// Utilizamos un vectpr de 4 elementos para alojar partidas

int esta_activa(Partida p);
// Comprueba si la partida esta activa


int get_numero_turno(Partida p);
// Devuelve el número del turno actual

int get_jugador1(Partida p);
int get_jugador2(Partida p);
// Devuelve el identificador del jugador
int partida_terminada(Partida *p);
// Devuelve 1 si la partida ha terminado y 0 si puede continuar.


int obtener_ganador(Partida *p);
//Determinará el ganador según los territorios controlados al finalizar la partida.

int get_turno(Partida p);
// Devuelve el numero de turno

void set_activa(Partida *p, int valor);
// Define el valor de activa

void incrementar_turno(Partida *p);
// Sube el contador del turno

int es_turno(Partida *p, int jugador);
// Comprueba si el jugador que le pasamos como argumento tiene el turno o no
// devuelve 1 si lo tiene, si no 0

void cambiar_turno(Partida *p);
// Le pasa el turno al siguiente jugador

int obtener_numero_jugador(Partida *p, int socket);
//Esto permitirá que las funciones conquistar(), atacar() y reforzar() reciban el número de jugador correcto.

int conquistar_partida(Partida *p, int socket, const char *origen, const char *destino, int unidades);
// gestionar una conquista dentro de una partida, comprobando que el jugador tiene permiso para realizarla.

int atacar_partida(Partida *p, int socket, const char *origen, const char *destino, int unidades);
//Su funcionamiento será similar al de conquistar_partida(), pero utilizará la función atacar() de tablero.c.

int reforzar_partida(Partida *p, int socket, const char *origen, const char *destino, int unidades);
// Permite transferir unidades entre dos territorios propios adyacentes.

int pasar_partida(Partida *p, int socket);
// Permite al jugador finalizar su turno sin realizar ninguna acción.

int estado_partida(Partida *p, int socket, char *buffer, int tamano);




#endif