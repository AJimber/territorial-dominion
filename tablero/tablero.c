#include "tablero.h"

//El tablero va a ser una matriz de la clase Casillas que hemos creado, esta clase es la que se va a encargar de hacer las operaciones de la partida para que se puedan abstraer otras clases
/*
struct Tabelero{
    Casilla **tablero;
};*/


Tablero crear_tablero()
{
    Tablero t;
    for(size_t i = 0; i < FILAS; i++)
    {
        for(size_t j = 0; j < COLUMNAS; j++)
        {
            *(*(t.casillas + i) + j) = crear_casilla_vacia();
        }
    }

    int num1 = rand() % 5;
    int num2 = rand() % 5;
    int num3 = rand() % 5;
    int num4 = rand() % 5;

    while(num1 == num3 && num2 == num4)
    {
        num3 = rand() % 5;
        num4 = rand() % 5;
    }

    set_estado_casilla(&t, num1, num2, 1);
    set_estado_casilla(&t, num3, num4, 2);
    set_unidades_casilla(&t, num1, num2, 30);
    set_unidades_casilla(&t, num3, num4, 30);
    return t;
}

void get_tablero(Tablero t, int jugador, char *buffer, int tamano)
{
    if(buffer == NULL || tamano <= 0)
        return;

    buffer[0] = '\0';

    int usados = 0;

    for(int i = 0; i < FILAS; i++)
    {
        for(int j = 0; j < COLUMNAS; j++)
        {
            int estado = get_estado_casilla(t, i, j);
            int unidades = get_unidades_casilla(t, i, j);

            char texto[32];

            if(estado == 0)
                snprintf(texto, sizeof(texto), "%c%d:-- ", 'A' + i, j + 1);
            else if(estado == jugador)
                snprintf(texto, sizeof(texto), "%c%d:J%d(%d) ",
                         'A' + i, j + 1, estado, unidades);
            else
                snprintf(texto, sizeof(texto), "%c%d:J%d ",
                         'A' + i, j + 1, estado);

            int escritos = snprintf(buffer + usados, tamano - usados,
                                    "%s", texto);

            if(escritos < 0 || escritos >= tamano - usados)
                return;

            usados += escritos;
        }

        if(usados + 1 >= tamano)
            return;

        buffer[usados++] = '\n';
        buffer[usados] = '\0';
    }
}


int get_estado_casilla(Tablero t, int fila, int columna)
{
    return get_estado(t.casillas[fila][columna]);
}


int get_unidades_casilla(Tablero t, int fila, int columna)
{
    return get_unidades(t.casillas[fila][columna]);
}


void set_estado_casilla(Tablero *t, int fila, int columna, int estado)
{
    set_estado(&t->casillas[fila][columna], estado);
}


void set_unidades_casilla(Tablero *t, int fila, int columna, int unidades)
{
    set_unidades(&t->casillas[fila][columna], unidades);
}


// Devuelve 1 si es validad y 0 si no
int posicion_valida(int fila, int columna)
{
    return fila >= 0 && fila < FILAS && 
        columna >= 0 && columna < COLUMNAS;
}

// Devuelve 1 si es validad y 0 si no
int nombre_a_posicion(const char *nombre, int *fila, int *columna)
{
    if(nombre == NULL || fila == NULL || columna == NULL) // Comprueba si alguna posición no es valida
        return 0;

    if(strlen(nombre) != 2) // Comprueba que la cadena tenga dos digitos como A1
        return 0;
    
    *fila = nombre[0] - 'A';
    *columna = nombre[1] - '1';
    return posicion_valida(*fila, *columna);
}


int son_adyacentes(int fila1, int columna1, int fila2, int columna2)
{
    if (!posicion_valida(fila1, columna1) ||
     !posicion_valida(fila2, columna2))
        return 0;
    
    if(abs(columna1 - columna2) + abs(fila1 - fila2) == 1)
        return 1;

    return 0;
}




int conquistar(Tablero *t, int jugador, const char *origen, const char *destino, int unidades)
{
    int filaOrigen, columnaOrigen;
    int filaDestino, columnaDestino;

    // Comprobar que el tablero y el jugador son válidos
    if(t == NULL || (jugador != 1 && jugador != 2))
        return -1;

    // Comprobar que las unidades son positivas
    if(unidades <= 0)
        return -1;

    // Convertir las posiciones
    if(!nombre_a_posicion(origen, &filaOrigen, &columnaOrigen) ||
       !nombre_a_posicion(destino, &filaDestino, &columnaDestino))
        return -1;

    // Comprobar adyacencia
    if(!son_adyacentes(filaOrigen, columnaOrigen, filaDestino, columnaDestino))
        return -1;

    // El origen debe pertenecer al jugador
    if(get_estado_casilla(*t, filaOrigen, columnaOrigen) != jugador)
        return -1;

    // El destino debe ser neutral
    if(get_estado_casilla(*t, filaDestino, columnaDestino) != 0)
        return -1;

    // Comprobar que existen suficientes unidades
    int disponibles = get_unidades_casilla(*t, filaOrigen, columnaOrigen);

    if(disponibles < unidades)
        return -1;

    // Realizar la conquista
    set_unidades_casilla(t, filaOrigen, columnaOrigen, disponibles - unidades);

    set_estado_casilla(t, filaDestino, columnaDestino, jugador);
    set_unidades_casilla(t, filaDestino, columnaDestino, unidades);

    return 0;
}



int atacar(Tablero *t, int jugador, const char *origen, const char *destino, int unidades)
{
    int filaOrigen, columnaOrigen;
    int filaDestino, columnaDestino;

    // Comprobar tablero, jugador y unidades
    if(t == NULL || (jugador != 1 && jugador != 2) || unidades <= 0)
        return -1;

    // Convertir las posiciones
    if(!nombre_a_posicion(origen, &filaOrigen, &columnaOrigen) ||
       !nombre_a_posicion(destino, &filaDestino, &columnaDestino))
        return -1;

    // Comprobar adyacencia
    if(!son_adyacentes(filaOrigen, columnaOrigen, filaDestino, columnaDestino))
        return -1;

    // El origen debe pertenecer al atacante
    if(get_estado_casilla(*t, filaOrigen, columnaOrigen) != jugador)
        return -1;

    // El destino debe pertenecer al adversario
    int propietario = get_estado_casilla(*t, filaDestino, columnaDestino);

    if(propietario == 0 || propietario == jugador)
        return -1;

    // Comprobar unidades disponibles
    int disponibles = get_unidades_casilla(*t, filaOrigen, columnaOrigen);

    if(disponibles < unidades)
        return -1;

    int defensores = get_unidades_casilla(*t, filaDestino, columnaDestino);

    // Las unidades utilizadas se descuentan del origen
    set_unidades_casilla(t, filaOrigen, columnaOrigen, disponibles - unidades);

    // Ataque exitoso
    if(unidades > defensores)
    {
        set_estado_casilla(t, filaDestino, columnaDestino, jugador);
        set_unidades_casilla(t, filaDestino, columnaDestino, unidades);

        return 0;
    }

    // Ataque fallido: el defensor conserva su territorio y unidades
    return 1;
}


int reforzar(Tablero *t, int jugador, const char *origen, const char *destino, int unidades)
{
    int filaOrigen, columnaOrigen;
    int filaDestino, columnaDestino;

    // Comprobar tablero, jugador y unidades
    if(t == NULL || (jugador != 1 && jugador != 2) || unidades <= 0)
        return -1;

    // Convertir las posiciones
    if(!nombre_a_posicion(origen, &filaOrigen, &columnaOrigen) ||
       !nombre_a_posicion(destino, &filaDestino, &columnaDestino))
        return -1;

    // Comprobar adyacencia
    if(!son_adyacentes(filaOrigen, columnaOrigen, filaDestino, columnaDestino))
        return -1;

    // Ambos territorios deben pertenecer al jugador
    if(get_estado_casilla(*t, filaOrigen, columnaOrigen) != jugador ||
       get_estado_casilla(*t, filaDestino, columnaDestino) != jugador)
        return -1;

    // Comprobar unidades disponibles
    int disponibles = get_unidades_casilla(*t, filaOrigen, columnaOrigen);

    if(disponibles < unidades)
        return -1;

    // Obtener las unidades actuales del destino
    int unidadesDestino = get_unidades_casilla(*t, filaDestino, columnaDestino);

    // Trasladar las unidades
    set_unidades_casilla(t, filaOrigen, columnaOrigen, disponibles - unidades);
    set_unidades_casilla(t, filaDestino, columnaDestino, unidadesDestino + unidades);

    return 0;
}




int contar_territorios(Tablero t, int jugador)
{
    int contador = 0;

    for(int i = 0; i < FILAS; i++)
    {
        for(int j = 0; j < COLUMNAS; j++)
        {
            if(get_estado_casilla(t, i, j) == jugador)
                contador++;
        }
    }

    return contador;
}


int contar_unidades(Tablero t, int jugador)
{
    int total = 0;

    for(int i = 0; i < FILAS; i++)
    {
        for(int j = 0; j < COLUMNAS; j++)
        {
            if(get_estado_casilla(t, i, j) == jugador)
            {
                total += get_unidades_casilla(t, i, j);
            }
        }
    }

    return total;
}




