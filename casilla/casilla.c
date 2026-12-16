#include "casilla.h"

//Una casilla va a ser un par de datos que reflejaran tanto las unidades, como el estado. El estado solo podra ser 0, 1 o 2, que representan, sin jugador, jugador 1  jugador 2 respectivamente


Casilla crear_casilla_vacia()
{
    Casilla c;
    c.estado = 0;
    c.unidades = 0;
    return c;
}

Casilla crear_casilla(int estado, int unidades)
{
    Casilla c;
    c.estado = estado;
    c.unidades = unidades;
    return c;
}

int get_unidades(const Casilla c)
{
    return c.unidades;
}

int get_estado(const Casilla c)
{
    return c.estado;
}


void set_unidades(Casilla *c, int unidades)
{
    c->unidades = unidades;
    if(unidades == 0){
        set_estado(c, 0);
    }
}

void set_estado(Casilla *c, int estado)
{
    c->estado = estado;
}




