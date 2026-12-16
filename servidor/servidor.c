//server
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include "servidor.h"

#define MSG_SIZE 250


void manejador(int signum);


int main()
{
    // Descriptor del socket y buffer de datos
	int sd, new_sd;
	struct sockaddr_in sockname, from;
	char buffer[MSG_SIZE];
	socklen_t from_len;
    fd_set readfds, auxfds;
   	int salida;
   	Cliente clientes[MAX_CLIENTS];
    int numClientes = 0;

    Usuario usuarios[MAX_USUARIOS];
    int numUsuarios = cargar_usuarios(usuarios);

    Partida partidas[4];
    int jugador_esperando = -1;

    srand((unsigned int)time(NULL));

    // Abro el socket usando protocolo TCP
    sd = socket (AF_INET, SOCK_STREAM, 0);
	if (sd == -1)
	{
		perror("No se puede abrir el socket cliente\n");
    	exit (1);	
	}

    int opcion = 1;

    if(setsockopt(sd, SOL_SOCKET, SO_REUSEADDR,
                &opcion, sizeof(opcion)) == -1)
    {
        perror("Error configurando el socket");
        close(sd);
        exit(1);
    }

	sockname.sin_family = AF_INET;
	sockname.sin_port = htons(2026);
	sockname.sin_addr.s_addr =  INADDR_ANY;

	if (bind (sd, (struct sockaddr *) &sockname, sizeof (sockname)) == -1)
	{
		perror("Error en la operación bind");
		exit(1);
	}

    from_len = sizeof (from);

    if(listen(sd, MAX_CLIENTS) == -1){
        perror("Error en la operación de listen");
        exit(1);
    }

    for(int i = 0; i < MAX_CLIENTS; i++)
    {
        clientes[i].socket = -1;
        clientes[i].usuario[0] = '\0';
        clientes[i].autenticado = 0;
        clientes[i].id_partida = -1;
        clientes[i].buffer_comandos[0] = '\0';
        clientes[i].bytes_pendientes = 0;
    }

    for(int i = 0; i < 4; i++)
    {
        partidas[i].id = i;
        partidas[i].activa = 0;
    }

    FD_ZERO(&readfds);
    FD_SET(sd, &readfds);
    while(1)
    {
        auxfds = readfds;

        salida = select(FD_SETSIZE, &auxfds, NULL, NULL, NULL);
        if(salida == -1)
        {
            perror("Error en select");
            exit(1);
        }

        if(FD_ISSET(sd, &auxfds))
        {
            from_len = sizeof(from);
            if((new_sd = accept(sd, (struct sockaddr *)&from, &from_len)) == -1)
            {
                perror("Error aceptando peticiones");
                exit(1);
            }
            if(numClientes < MAX_CLIENTS)
            {
                int pos = -1;
                for(int i = 0; i < MAX_CLIENTS; i++)
                {
                    if(clientes[i].socket == -1)
                    {
                        pos = i;
                        break;
                    }
                }
                if(pos != -1)
                {
                    clientes[pos].socket = new_sd;
                    clientes[pos].usuario[0] = '\0';
                    clientes[pos].autenticado = 0;
                    clientes[pos].id_partida = -1;
                    clientes[pos].buffer_comandos[0] = '\0';
                    clientes[pos].bytes_pendientes = 0;
                    numClientes++;
                    FD_SET(new_sd, &readfds);
                    printf("Cliente conectado desde %s:%d. Socket: %d\n",
                        inet_ntoa(from.sin_addr), ntohs(from.sin_port), new_sd);

                    send(new_sd, "+Ok. Usuario conectado", strlen("+Ok. Usuario conectado"), 0);
                }
            }
            else
            {
                close(new_sd);
            }
    
        }
        for(int i = 0; i < MAX_CLIENTS; i++)
        {
            // Comprobamos que exista un cliente en esta posicion
            if(clientes[i].socket != -1)
            {
                // Comprobamos si ese cliente ha enviado algo
                if(FD_ISSET(clientes[i].socket, &auxfds))
                {
                    int bytes;

                    bytes = recv(clientes[i].socket,
                                buffer,
                                MSG_SIZE - 1,
                                0);

                    if(bytes > 0)
                    {
                        if(clientes[i].bytes_pendientes + bytes < BUFFER_COMANDOS)
                        {
                            memcpy(
                                clientes[i].buffer_comandos + clientes[i].bytes_pendientes,
                                buffer,
                                bytes
                            );

                            clientes[i].bytes_pendientes += bytes;

                            clientes[i].buffer_comandos[clientes[i].bytes_pendientes] = '\0';
                        }
                        else
                        {
                            const char *error = "-Err. Comando demasiado largo\n";
                            send(clientes[i].socket, error, strlen(error), 0);

                            clientes[i].bytes_pendientes = 0;
                            clientes[i].buffer_comandos[0] = '\0';
                        }
                    }

                    if(bytes > 0)
                    {
                        char *fin_comando;

                        while((fin_comando = strchr(clientes[i].buffer_comandos, '\n')) != NULL)
                        {
                            *fin_comando = '\0';

                            if(strcmp(clientes[i].buffer_comandos, "SALIR") == 0)
                            {
                                bytes = 0;
                                break;
                            }

                            printf("Cliente %d dice: %s\n",
                                clientes[i].socket,
                                clientes[i].buffer_comandos);

                            procesar_comando(
                                &clientes[i],
                                clientes,
                                usuarios,
                                &numUsuarios,
                                partidas,
                                &jugador_esperando,
                                clientes[i].buffer_comandos
                            );

                            int longitud = (int)(fin_comando - clientes[i].buffer_comandos) + 1;

                            clientes[i].bytes_pendientes -= longitud;

                            memmove(
                                clientes[i].buffer_comandos,
                                clientes[i].buffer_comandos + longitud,
                                clientes[i].bytes_pendientes
                            );

                            clientes[i].buffer_comandos[clientes[i].bytes_pendientes] = '\0';
                        }
                    }
                    if(bytes == 0)
                    {
                        printf("Cliente %d desconectado\n",
                            clientes[i].socket);
                            
                        if(jugador_esperando == clientes[i].socket)
                        {
                            jugador_esperando = -1;
                        }

                        if(clientes[i].id_partida != -1)
                        {
                            int id = clientes[i].id_partida;

                            partidas[id].activa = 0;

                            for(int j = 0; j < MAX_CLIENTS; j++)
                            {
                                if(clientes[j].socket != -1 &&
                                j != i &&
                                clientes[j].id_partida == id)
                                {
                                    clientes[j].id_partida = -1;

                                    const char *aviso = "-Err. El otro jugador se ha desconectado";

                                    send(clientes[j].socket, aviso, strlen(aviso), 0);
                                    break;
                                }
                            }
                        }

                        FD_CLR(clientes[i].socket, &readfds);
                        close(clientes[i].socket);

                        clientes[i].socket = -1;
                        clientes[i].usuario[0] = '\0';
                        clientes[i].autenticado = 0;
                        clientes[i].id_partida = -1;
                        clientes[i].buffer_comandos[0] = '\0';
                        clientes[i].bytes_pendientes = 0;

                        numClientes--;
                    }
                }
            }
        }
    }
}



