#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
int main(int argc,char *argv[]){
int sock;
//char buffer[256]="Prueba";
char buffer[256];
clock_t start,stop;

scanf("%s",buffer);
printf("%s \n",buffer);
struct sockaddr_in direccionsv;
struct sockaddr_in direccioncl;
int tam=sizeof(struct sockaddr_in);
direccionsv.sin_family=PF_INET;
direccioncl.sin_family=PF_INET;
direccionsv.sin_port=htons(4000); //htons es short to network
direccioncl.sin_port=htons(5000); 
direccionsv.sin_addr.s_addr=htonl(INADDR_ANY);
direccioncl.sin_addr.s_addr=htonl(INADDR_ANY); //mirar tambien htonl e inet_addr
sock=socket(PF_INET,SOCK_STREAM,0); //AF_INET=IPv4, SOCK_STREAM TCP(OC) SOCK_DGRAM UDP(NOC)
if (sock < 0){
perror("Socket no creado");
}
connect(sock,(struct sockaddr *)&direccionsv,tam); //NOS CONECTAMOS AL SERVIDOR!
int tamEscritura = write(sock,buffer,sizeof(buffer));
start = clock();
//printf("%d",tamEscritura);
if(tamEscritura>=0){
printf("Escritura correcta\n");

}
int tamLeido = read(sock,buffer,256);
printf("%s \n",buffer);

if(tamLeido>=0){
printf("Lectura correcta\n");
}
sleep(5);
printf("TIEMPO");
stop =clock();
printf("%ld\n",start);
printf("%ld\n",stop);
double total=(double)(stop - start); //ESTO IMPRIME EN SEGUNDOS
double total2=(double)(stop - start)/CLOCKS_PER_SEC;  //ESTO EN MS
printf("%f\n",total);
printf("%f\n",total2);
close(sock);
}

