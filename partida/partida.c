#include "partida.h"


Partida crear_partida(int id, int jugador1, int jugador2)
{
    Partida p;
    p.id = id;
    p.jugador1 = jugador1;
    p.jugador2 = jugador2;
    p.turno = jugador1; //le da el turno al jugador1
    p.numero_turno = 1; //asigna que es el primer turno de la partida
    p.tablero = crear_tablero(); //crea un tablero nuevo
    p.activa = 1; //asigna que la partida esta activa

    return p;
}


Partida *get_partida(Partida *v, int identificador)
{
    if(v == NULL)
        return NULL;
    // Recorre el vector de MAX 4 partidas (0, 1, 2, 3)
    for(size_t i = 0; i < 4; i++)
    {
        if(v[i].id == identificador && v[i].activa)
        {
            return &v[i];
        }
    }

    return NULL;
}

int esta_activa(Partida p)
{
    return p.activa;
}

int get_numero_turno(Partida p)
{
    return p.numero_turno;
}

int get_jugador1(Partida p)
{
    return p.jugador1;
}

int get_jugador2(Partida p)
{
    return p.jugador2;
}

int get_turno(Partida p)
{
    return p.turno;
}

void set_activa(Partida *p, int valor)
{
    p->activa = valor;
}


void incrementar_turno(Partida *p)
{
    p->numero_turno++;
}


int es_turno(Partida *p, int jugador)
{
    if(p == NULL || !p->activa)
        return 0;

    return p->turno == jugador;
}


void cambiar_turno(Partida *p)
{
    if(p == NULL || !p->activa)
        return;

    // Cada acción válida consume un turno
    incrementar_turno(p);

    // Comprobar si la partida ha terminado
    if(partida_terminada(p))
        return;

    // Alternar entre los jugadores
    if(p->turno == p->jugador1)
        p->turno = p->jugador2;
    else
        p->turno = p->jugador1;
}




int partida_terminada(Partida *p)
{
    if(p == NULL)
        return 1;

    // Comprobar si la partida ya está finalizada
    if(p->activa == 0)
        return 1;

    // Comprobar si algún jugador se ha quedado sin territorios
    if(contar_territorios(p->tablero, 1) == 0 ||
       contar_territorios(p->tablero, 2) == 0)
    {
        p->activa = 0;
        return 1;
    }

    // Comprobar el límite de turnos
    if(p->numero_turno > 10)
    {
        p->activa = 0;
        return 1;
    }

    return 0;
}


int obtener_ganador(Partida *p)
{
    // Comprobar que la partida existe y ha terminado
    if(p == NULL || !partida_terminada(p))
        return -1;

    // Contar los territorios de cada jugador
    int territoriosJ1 = contar_territorios(p->tablero, 1);
    int territoriosJ2 = contar_territorios(p->tablero, 2);

    // Gana quien tenga más territorios
    if(territoriosJ1 > territoriosJ2)
        return 1;

    if(territoriosJ2 > territoriosJ1)
        return 2;

    // En caso de empate, comparar las unidades
    int unidadesJ1 = contar_unidades(p->tablero, 1);
    int unidadesJ2 = contar_unidades(p->tablero, 2);

    if(unidadesJ1 > unidadesJ2)
        return 1;

    if(unidadesJ2 > unidadesJ1)
        return 2;

    // Empate total
    return 0;
}



int obtener_numero_jugador(Partida *p, int socket)
{
    if(p == NULL)
        return -1;

    if(p->jugador1 == socket)
        return 1;

    if(p->jugador2 == socket)
        return 2;

    return -1;
}



int conquistar_partida(Partida *p, int socket, const char *origen, const char *destino, int unidades)
{
    // Comprobar que la partida existe y está activa
    if(p == NULL || partida_terminada(p))
        return -1;

    // Comprobar que el socket pertenece a la partida
    int jugador = obtener_numero_jugador(p, socket);

    if(jugador == -1)
        return -1;

    // Comprobar que es el turno del jugador
    if(!es_turno(p, socket))
        return -1;

    // Intentar conquistar el territorio
    int resultado = conquistar(&p->tablero, jugador, origen, destino, unidades);

    if(resultado != 0)
        return -1;

    // Cambiar el turno tras una conquista válida
    cambiar_turno(p);

    return 0;
}



int atacar_partida(Partida *p, int socket, const char *origen, const char *destino, int unidades)
{
    // Comprobar que la partida existe y está activa
    if(p == NULL || partida_terminada(p))
        return -1;

    // Identificar al jugador mediante su socket
    int jugador = obtener_numero_jugador(p, socket);

    if(jugador == -1)
        return -1;

    // Comprobar que es su turno
    if(!es_turno(p, socket))
        return -1;

    // Ejecutar el ataque en el tablero
    int resultado = atacar(&p->tablero, jugador, origen, destino, unidades);

    // Si el ataque es inválido, no se consume el turno
    if(resultado == -1)
        return -1;

    // Tanto una victoria como una derrota consumen el turno
    cambiar_turno(p);

    return resultado;
}



int reforzar_partida(Partida *p, int socket, const char *origen, const char *destino, int unidades)
{
    // Comprobar que la partida existe y está activa
    if(p == NULL || partida_terminada(p))
        return -1;

    // Identificar al jugador mediante su socket
    int jugador = obtener_numero_jugador(p, socket);

    if(jugador == -1)
        return -1;

    // Comprobar que es su turno
    if(!es_turno(p, socket))
        return -1;

    // Intentar reforzar el territorio
    int resultado = reforzar(&p->tablero, jugador, origen, destino, unidades);

    // Si el refuerzo es inválido, no se consume el turno
    if(resultado != 0)
        return -1;

    // Cambiar el turno después de un refuerzo válido
    cambiar_turno(p);

    return 0;
}



int pasar_partida(Partida *p, int socket)
{
    // Comprobar que la partida existe y está activa
    if(p == NULL || partida_terminada(p))
        return -1;

    // Comprobar que el socket pertenece a la partida
    if(obtener_numero_jugador(p, socket) == -1)
        return -1;

    // Comprobar que es el turno del jugador
    if(!es_turno(p, socket))
        return -1;

    // Pasar el turno al siguiente jugador
    cambiar_turno(p);

    return 0;
}



int estado_partida(Partida *p, int socket, char *buffer, int tamano)
{
    // Comprobar que la partida existe y está activa
    if(p == NULL || partida_terminada(p))
        return -1;

    // Comprobar que el buffer es válido
    if(buffer == NULL || tamano < 512)
        return -1;

    // Identificar al jugador mediante su socket
    int jugador = obtener_numero_jugador(p, socket);

    if(jugador == -1)
        return -1;

    // Obtener el estado del tablero para ese jugador
    get_tablero(p->tablero, jugador, buffer, tamano);

    return 0;
}