#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
/*struct sockdir{
int familia;
short puerto;
struct addr DireccionIP;
char relleno[8];
};
struct addr{
long addr;
} ;*/

int main(int argc, char *argv[]){

int sock;
struct sockaddr_in direccionsv; //sockdir servidor
struct sockaddr_in direccioncl; //sockdir cliente
int tam=sizeof(struct sockaddr_in);
char buffer[256]="Prueba";
direccionsv.sin_family=PF_INET;
direccioncl.sin_family=PF_INET;
direccionsv.sin_port=htons(4000); //htons es short to network
direccioncl.sin_port=htons(5000); 
direccionsv.sin_addr.s_addr=htonl(INADDR_ANY);
direccioncl.sin_addr.s_addr=htonl(INADDR_ANY); //mirar tambien htonl e in_addr
sock=socket(PF_INET,SOCK_STREAM,0); //CREAMOS EL SOCKET AF_INET=IPv4, SOCK_STREAM TCP(OC) SOCK_DGRAM UDP(NOC)
if (sock < 0){
perror("Socket no creado");
}
int bn=bind(sock,(struct sockaddr *)&direccionsv,tam); 
if (bn <0){
perror("Error en el bind");
}
listen(sock,5); //5=backlog
int nuevosocket = accept(sock,(struct sockaddr *)&direccioncl,&tam); //aceptamos la direccion DEL CLIENTE
int tamLeido = read(nuevosocket,buffer,256);
//printf("%s \n",buffer);
//printf("Introduce lo que quieras escribir\n");
//scanf("%s",buffer);
int tamEscritura = write(nuevosocket,buffer,sizeof(buffer));
if(tamEscritura>=0){
 printf("Escritura correcta\n");
}
close(sock);

}
