//cliente
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>


int main ( )
{
	int sd;
	struct sockaddr_in sockname;
	char buffer[250];
	socklen_t len_sockname;
    fd_set readfds, auxfds;
    int fin = 0;
	
    
  	sd = socket (AF_INET, SOCK_STREAM, 0);
	if (sd == -1)
	{
		perror("No se puede abrir el socket cliente\n");
    		exit (1);	
	}

	sockname.sin_family = AF_INET;
	sockname.sin_port = htons(2026);
	sockname.sin_addr.s_addr =  inet_addr("127.0.0.1");

	len_sockname = sizeof(sockname);
	
	if (connect(sd, (struct sockaddr *)&sockname, len_sockname) == -1)
	{
		perror ("Error de conexión");
		exit(1);
	}
    
    FD_ZERO(&auxfds);
    FD_ZERO(&readfds);
    
    FD_SET(0,&readfds);
    FD_SET(sd,&readfds);

    
	do
	{
        auxfds = readfds;
        select(sd+1, &auxfds, NULL, NULL, NULL);
        
        if(FD_ISSET(sd, &auxfds)){
            
        bzero(buffer,sizeof(buffer));

        int bytes = recv(sd, buffer, sizeof(buffer) - 1, 0);

        if(bytes <= 0)
        {
            printf("\nServidor desconectado.\n");
            fin = 1;
            break;
        }

        buffer[bytes] = '\0';

        printf("\n%s\n> ", buffer);
        fflush(stdout);
            
            if(strcmp(buffer,"Demasiados clientes conectados\n") == 0)
                fin =1;
            
            if(strcmp(buffer,"Desconexión servidor\n") == 0)
                fin =1;
            
        }
        else
        {
            if(FD_ISSET(0,&auxfds)){
                bzero(buffer,sizeof(buffer));
                
                fgets(buffer,sizeof(buffer),stdin);
                
                if(strcmp(buffer,"SALIR\n") == 0){
                        fin = 1;
                
                }
                
                send(sd, buffer, strlen(buffer), 0);
            }
        }
        
        
				
    }while(fin == 0);
		
    close(sd);

    return 0;
		
}

