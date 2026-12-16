#include "usuario.h"
#include <string.h>
#include <stdio.h>

int buscar_usuario(Usuario usuarios[], int numUsuarios, const char *nombre)
{
    for(int i = 0; i < numUsuarios; i++)
    {
        if(strcmp(usuarios[i].nombre, nombre) == 0)
        {
            return i;
        }
    }

    return -1;
}

int registrar_usuario(Usuario usuarios[], int *numUsuarios,
                     const char *nombre, const char *password)
{
    if(usuarios == NULL || numUsuarios == NULL ||
       nombre == NULL || password == NULL)
        return -1;

    if(strlen(nombre) == 0 || strlen(password) == 0)
        return -1;

    if(*numUsuarios < 0 || *numUsuarios >= MAX_USUARIOS)
        return -1;

    if(buscar_usuario(usuarios, *numUsuarios, nombre) != -1)
        return -1;

    if(strlen(nombre) >= sizeof(usuarios[0].nombre) ||
       strlen(password) >= sizeof(usuarios[0].password))
        return -1;

    strcpy(usuarios[*numUsuarios].nombre, nombre);
    strcpy(usuarios[*numUsuarios].password, password);

    (*numUsuarios)++;

    return 0;
}



int validar_usuario(Usuario usuarios[], int numUsuarios,
                    const char *nombre, const char *password)
{
    if(usuarios == NULL || nombre == NULL || password == NULL)
        return -1;

    if(numUsuarios < 0 || numUsuarios > MAX_USUARIOS)
        return -1;

    int posicion = buscar_usuario(usuarios, numUsuarios, nombre);

    if(posicion == -1)
        return -1;

    if(strcmp(usuarios[posicion].password, password) != 0)
        return -1;

    return 0;
}


int cargar_usuarios(Usuario usuarios[])
{
    FILE *fichero = fopen("usuarios.txt", "r");

    if(fichero == NULL)
        return 0;

    int numUsuarios = 0;
    char nombre[50];
    char password[50];

    while(fscanf(fichero, "%49s %49s", nombre, password) == 2)
    {
        registrar_usuario(usuarios, &numUsuarios, nombre, password);
    }

    fclose(fichero);

    return numUsuarios;
}


int guardar_usuario(const char *nombre, const char *password)
{
    if(nombre == NULL || password == NULL)
        return -1;

    FILE *fichero = fopen("usuarios.txt", "a");

    if(fichero == NULL)
        return -1;

    if(fprintf(fichero, "%s %s\n", nombre, password) < 0)
    {
        fclose(fichero);
        return -1;
    }

    if(fclose(fichero) != 0)
        return -1;

    return 0;
}

