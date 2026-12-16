// Tablero.h
// Fichero de cabezera para la clase tablero
// Encargado de organizar el tableor de juego mediante una matriz de casillas

#ifndef TABLERO_H
#define TABLERO_H
#include "../casilla/casilla.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>


#define FILAS 5
#define COLUMNAS 5

typedef struct Tablero
{
    Casilla casillas[FILAS][COLUMNAS];
} Tablero;


// Constructor
Tablero crear_tablero(); 
//Es el constructor del tablero


// Getters
void get_tablero(Tablero t, int jugador, char *buffer, int tamano);
//Devuelve la matriz que es el tablero pero debe filtrar la informacion que devuelve segun el jugador que la pida
int get_estado_casilla(Tablero t, int fila, int columna);
//Devuelve el estado de una casilla, util para implementar funciones
int get_unidades_casilla(Tablero t, int fila, int columna);
//devuelve las unidades de una casilla, util para implementar funciones 


// Setters
void set_estado_casilla(Tablero *t, int fila, int columna, int estado);
void set_unidades_casilla(Tablero *t, int fila, int columna, int unidades);


// Operaciones sobre casillas
int conquistar(Tablero *t, int jugador, const char *origen, const char *destino, int unidades);
//Esta funcion debe servir tanto para conquistar como para reforzar, la variable jugador es el jugador que hace uso de ella
int atacar(Tablero *t, int jugador, const char *origen, const char *destino, int unidades);
//Esta es la funcion de atacar, la variable jugador es el jugador que hace uso de ella
int reforzar(Tablero *t, int jugador, const char *origen, const char *destino, int unidades);
//Esta funcion permitirá trasladar unidades entre dos territorios del mismo jugador.
int contar_territorios(Tablero t, int jugador);
//Esta funcion recorrerá las 25 casillas del tablero y contará cuántas pertenecen al jugador indicado.
int contar_unidades(Tablero t, int jugador);
//Esta funcion sumará las unidades de todas las casillas que pertenezcan al jugador indicado.



// Operaciones sobre posiciones
int posicion_valida(int fila, int columna);
//Esta función comprueba si la posición esta dentro del tablero o si nos pasamos, 
// devuelve 1 si es valida y 0 si no
int nombre_a_posicion(const char *nombre, int *fila, int *columna);
//Esta función traduce la cadena de una posición a su posición en entero, 
// devuelve 1 si es valida y 0 si no, la posición se devuelve por referencia
int son_adyacentes(int fila1, int columna1, int fila2, int columna2);
//Esta función comprueba si dos posiciones son adyacentes





#endif 