#include "comandos.h"
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>


int usuario_conectado(Cliente clientes[], const char *nombre)
{
    if(clientes == NULL || nombre == NULL)
        return 0;

    for(int i = 0; i < MAX_CLIENTS; i++)
    {
        if(clientes[i].socket != -1 &&
           clientes[i].autenticado == 1 &&
           strcmp(clientes[i].usuario, nombre) == 0)
        {
            return 1;
        }
    }

    return 0;
}


int buscar_partida_libre(Partida partidas[])
{
    if(partidas == NULL)
        return -1;

    for(int i = 0; i < 4; i++)
    {
        if(partidas[i].activa == 0)
        {
            return i;
        }
    }

    return -1;
}

void finalizar_partida(Partida *partida, Cliente clientes[])
{
    if(partida == NULL || clientes == NULL)
        return;

    int ganador = obtener_ganador(partida);

    for(int i = 0; i < MAX_CLIENTS; i++)
    {
        if(clientes[i].socket == partida->jugador1 ||
           clientes[i].socket == partida->jugador2)
        {
            clientes[i].id_partida = -1;

            char mensaje[200];

            if(ganador == 0)
            {
                snprintf(mensaje, sizeof(mensaje),
                         "+Ok. Partida finalizada. Empate");
            }
            else if(obtener_numero_jugador(partida, clientes[i].socket) == ganador)
            {
                snprintf(mensaje, sizeof(mensaje),
                         "+Ok. Partida finalizada. Has ganado");
            }
            else
            {
                snprintf(mensaje, sizeof(mensaje),
                         "+Ok. Partida finalizada. Has perdido");
            }

            send(clientes[i].socket, mensaje, strlen(mensaje), 0);
        }
    }
}

void procesar_comando(Cliente *cliente, Cliente clientes[], Usuario usuarios[], 
    int *numUsuarios, Partida partidas[], int *jugador_esperando, const char *mensaje)
{
    char comando[50];
    char nombre[50];
    char password[50];
    char extra[10];
    char respuesta[200];
    char tablero_estado[1024];

    if(cliente == NULL || clientes == NULL ||
        usuarios == NULL || numUsuarios == NULL ||
        partidas == NULL || jugador_esperando == NULL ||
        mensaje == NULL)
        return;

    if(sscanf(mensaje, "%49s", comando) != 1)
        return;

    if(strcmp(comando, "REGISTRO") == 0)
    {
        if(sscanf(mensaje, "%49s %49s %49s %9s",
                comando, nombre, password, extra) != 3)
        {
            snprintf(respuesta, sizeof(respuesta),
                     "-Err. Formato: REGISTRO usuario password");
        }
        else if(registrar_usuario(usuarios, numUsuarios,
                                nombre, password) == 0)
        {
            if(guardar_usuario(nombre, password) == 0)
            {
                snprintf(respuesta, sizeof(respuesta),
                        "+Ok. Usuario registrado correctamente");
            }
            else
            {
                snprintf(respuesta, sizeof(respuesta),
                        "-Err. Usuario registrado, pero no guardado en fichero");
            }
        }
        else
        {
            snprintf(respuesta, sizeof(respuesta),
                     "-Err. No se ha podido registrar el usuario");
        }

        send(cliente->socket, respuesta, strlen(respuesta), 0);
    }
    else if(strcmp(comando, "USUARIO") == 0)
    {
        if(cliente->autenticado == 1)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Ya ha iniciado sesion");
        }
        else if(sscanf(mensaje, "%49s %49s %9s",
                    comando, nombre, extra) != 2)  
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Formato: USUARIO nombre");
        }
        else if(buscar_usuario(usuarios, *numUsuarios, nombre) == -1)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. El usuario no existe");
        }
        else
        {
            strcpy(cliente->usuario, nombre);
            cliente->autenticado = 0;

            snprintf(respuesta, sizeof(respuesta),
                    "+Ok. Usuario correcto. Introduzca PASSWORD");
        }

        send(cliente->socket, respuesta, strlen(respuesta), 0);
    }
    else if(strcmp(comando, "PASSWORD") == 0)
    {
        if(cliente->autenticado == 1)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Ya ha iniciado sesion");
        }
        else if(sscanf(mensaje, "%49s %49s %9s",
                    comando, password, extra) != 2)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Formato: PASSWORD contraseña");
        }
        else if(cliente->usuario[0] == '\0')
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Debe introducir USUARIO primero");
        }
        else if(validar_usuario(usuarios, *numUsuarios,
                            cliente->usuario, password) == -1)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Contraseña incorrecta");
        }
        else if(usuario_conectado(clientes, cliente->usuario))
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. El usuario ya tiene una sesion iniciada");
        }
        else
        {
            cliente->autenticado = 1;

            snprintf(respuesta, sizeof(respuesta),
                    "+Ok. Usuario autenticado correctamente");
        }

        send(cliente->socket, respuesta, strlen(respuesta), 0);
    }
    else if(strcmp(comando, "INICIAR-PARTIDA") == 0)
    {
        if(strcmp(mensaje, "INICIAR-PARTIDA") != 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Formato: INICIAR-PARTIDA");
        }
        else if(cliente->autenticado == 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Debe iniciar sesion primero");
        }
        else if(cliente->id_partida != -1)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Ya esta participando en una partida");
        }
        else if(*jugador_esperando == -1)
        {
            *jugador_esperando = cliente->socket;

            snprintf(respuesta, sizeof(respuesta),
                    "+Ok. Esperando a otro jugador");
        }
        else if(*jugador_esperando == cliente->socket)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Ya esta esperando a otro jugador");
        }
        else
        {
            int posicion = buscar_partida_libre(partidas);

            if(posicion == -1)
            {
                snprintf(respuesta, sizeof(respuesta),
                        "-Err. No hay partidas disponibles");
            }
            else
            {
                partidas[posicion] = crear_partida(posicion,
                    *jugador_esperando, cliente->socket);

                cliente->id_partida = posicion;

                for(int i = 0; i < MAX_CLIENTS; i++)
                {
                    if(clientes[i].socket == *jugador_esperando)
                    {
                        clientes[i].id_partida = posicion;

                        char aviso[200];

                        snprintf(aviso, sizeof(aviso),
                                "+Ok. Partida creada correctamente. Eres el jugador 1");

                        send(clientes[i].socket, aviso, strlen(aviso), 0);

                        break;
                    }
                }
                *jugador_esperando = -1;    
                snprintf(respuesta, sizeof(respuesta),
                        "+Ok. Partida creada correctamente");
            }
        }

        send(cliente->socket, respuesta, strlen(respuesta), 0);
    }
    else if(strcmp(comando, "ESTADO") == 0)
    {
        if(strcmp(mensaje, "ESTADO") != 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Formato: ESTADO");
        }
        else if(cliente->autenticado == 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Debe iniciar sesion primero");
        }
        else if(cliente->id_partida == -1)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. No esta participando en ninguna partida");
        }
        else if(partidas[cliente->id_partida].activa == 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. La partida no esta activa");
        }
        else if(estado_partida(&partidas[cliente->id_partida],
                            cliente->socket,
                            tablero_estado,
                            sizeof(tablero_estado)) == 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "+Ok. Estado obtenido correctamente\n");

            send(cliente->socket, respuesta, strlen(respuesta), 0);

            size_t longitud = strlen(tablero_estado);

            for(size_t i = 0; i < longitud; i += 199)
            {
                size_t restantes = longitud - i;
                size_t cantidad = restantes < 199 ? restantes : 199;

                send(cliente->socket, tablero_estado + i, cantidad, 0);
            }

            return;
        }
        else
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. No se pudo obtener el estado");
        }

        send(cliente->socket, respuesta, strlen(respuesta), 0);
    }
    else if(strcmp(comando, "PASAR") == 0)
    {
        if(strcmp(mensaje, "PASAR") != 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Formato: PASAR");
        }
        else if(cliente->autenticado == 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Debe iniciar sesion primero");
        }
        else if(cliente->id_partida == -1)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. No esta participando en ninguna partida");
        }
        else if(pasar_partida(&partidas[cliente->id_partida],
                            cliente->socket) == 0)
        {
            int id = cliente->id_partida;

            snprintf(respuesta, sizeof(respuesta),
                    "+Ok. Turno pasado correctamente");

            send(cliente->socket, respuesta, strlen(respuesta), 0);

            if(partida_terminada(&partidas[id]))
            {
                finalizar_partida(&partidas[id], clientes);
            }

            return;
        }
        else
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. No puede pasar el turno");
        }

        send(cliente->socket, respuesta, strlen(respuesta), 0);
    }
    else if(strcmp(comando, "CONQUISTAR") == 0 ||
            strcmp(comando, "ATACAR") == 0 ||
            strcmp(comando, "REFORZAR") == 0)
    {
        char origen[10];
        char destino[10];
        int unidades;
        int resultado = -1;

        if(cliente->autenticado == 0)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Debe iniciar sesion primero");
        }
        else if(cliente->id_partida == -1)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. No esta participando en ninguna partida");
        }
        else if(sscanf(mensaje, "%49s %9s %9s %d %9s",
                    comando, origen, destino, &unidades, extra) != 4)
        {
            snprintf(respuesta, sizeof(respuesta),
                    "-Err. Formato: COMANDO origen destino unidades");
        }
        else
        {
            Partida *p = &partidas[cliente->id_partida];

            if(strcmp(comando, "CONQUISTAR") == 0)
            {
                resultado = conquistar_partida(
                    p, cliente->socket, origen, destino, unidades
                );
            }
            else if(strcmp(comando, "ATACAR") == 0)
            {
                resultado = atacar_partida(
                    p, cliente->socket, origen, destino, unidades
                );
            }
            else
            {
                resultado = reforzar_partida(
                    p, cliente->socket, origen, destino, unidades
                );
            }

            if(resultado == -1)
            {
                snprintf(respuesta, sizeof(respuesta),
                        "-Err. Accion no permitida");
            }
            else if(strcmp(comando, "ATACAR") == 0)
            {
                if(resultado == 0)
                {
                    snprintf(respuesta, sizeof(respuesta),
                            "+Ok. Has conquistado el territorio %s", destino);
                }
                else
                {
                    snprintf(respuesta, sizeof(respuesta),
                            "+Ok. Has perdido el ataque contra %s", destino);
                }
            }
            else
            {
                snprintf(respuesta, sizeof(respuesta),
                        "+Ok. Accion realizada correctamente");
            }
        }
        
        send(cliente->socket, respuesta, strlen(respuesta), 0);

        if(strcmp(comando, "ATACAR") == 0 && resultado != -1)
        {
            Partida *p = &partidas[cliente->id_partida];

            int socket_rival = (p->jugador1 == cliente->socket)
                            ? p->jugador2 : p->jugador1;

            char aviso[200];

            if(resultado == 0)
            {
                snprintf(aviso, sizeof(aviso),
                        "+Ok. Tu rival ha conquistado el territorio %s", destino);
            }
            else
            {
                snprintf(aviso, sizeof(aviso),
                        "+Ok. Tu rival ha fallado el ataque contra %s", destino);
            }

            send(socket_rival, aviso, strlen(aviso), 0);
        }
        
        if(resultado != -1 && cliente->id_partida != -1)
        {
            int id = cliente->id_partida;

            if(partida_terminada(&partidas[id]))
            {
                finalizar_partida(&partidas[id], clientes);
            }
        }
    }
    else
    {
        snprintf(respuesta, sizeof(respuesta),
                "-Err. Comando desconocido");

        send(cliente->socket, respuesta, strlen(respuesta), 0);
    }
}