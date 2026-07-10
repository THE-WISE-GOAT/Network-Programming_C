// conServer_process.c
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>

#define MAXLINE 4096
#define LISTENQ 8

int main (int argc, char **argv)
{
 int listenfd, connfd, n;
 pid_t childpid;
 socklen_t clilen;
 char buf[MAXLINE];
 struct sockaddr_in cliaddr, servaddr;
 int count = 0;
 int port;

 if(argc !=2){
    perror("Usage: ConServer <port no>"); 
   exit(1);
}
 if ((listenfd = socket (AF_INET, SOCK_STREAM, 0)) <0) {
  perror("Problem in creating the socket");
  exit(2);
 }

 port = atoi(argv[1]);
 servaddr.sin_family = AF_INET;
 servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
 servaddr.sin_port = htons(port);

 bind (listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

 listen (listenfd, LISTENQ);

 printf("Server running at Port: %d:\n",port);


 for ( ; ; ) {
  clilen = sizeof(cliaddr);
  connfd = accept (listenfd, (struct sockaddr *) &cliaddr, &clilen);
  printf("%s\n","Received request...");
  count++;
  printf("No of Child: %d\n",count );
  if ( (childpid = fork ()) == 0 ) {
    printf ("%s\n","Child created");
    close (listenfd);
    while ( (n = recv(connfd, buf, MAXLINE,0)) > 0)  {
     printf("%s","Received and resent string to client:\t");
     puts(buf);
     send(connfd, buf, n, 0);
     memset(buf,0,sizeof(buf));
    }
    if (n < 0)
      printf("%s\n", "Read error");
      exit(0);
      
  }
  close(connfd);
 }
}
