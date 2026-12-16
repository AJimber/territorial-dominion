#ifndef USUARIO_H
#define USUARIO_H

#define MAX_USUARIOS 50

typedef struct
{
    char nombre[50];
    char password[50];
} Usuario;

int buscar_usuario(Usuario usuarios[], int numUsuarios, const char *nombre);

int registrar_usuario(Usuario usuarios[], int *numUsuarios,
                     const char *nombre, const char *password);

int validar_usuario(Usuario usuarios[], int numUsuarios,
                    const char *nombre, const char *password);
  
int cargar_usuarios(Usuario usuarios[]);

int guardar_usuario(const char *nombre, const char *password);


#endif