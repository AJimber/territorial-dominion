// Casilla.h
// Fichero de cabezera para la clase casilla
// Unidad basica del tablero, se encarga de ser un objeto sobre el cual se interactuara en la partida

#ifndef CASILLA_H
#define CASILLA_H

typedef struct Casilla{
    int estado;
    int unidades;
} Casilla;

Casilla crear_casilla_vacia(); // Cambiado nombre de constructor
//Un constructor que debe inicializar la casilla a 0, 0 (unidades y estado)
Casilla crear_casilla(int estado, int unidades);
//Un constructor en el que se podra definir el estado y las unidades 
int get_unidades(const Casilla c);
//Metodo para devolver las unidades de una casilla
int get_estado(const Casilla c);
//Metodo para devolver el estado de una casilla
void set_unidades(Casilla *c, int unidades);
//Metodo para definir unidades de una casilla
void set_estado(Casilla *c, int estado);
//Metodo para definir estado de una casilla



#endif 