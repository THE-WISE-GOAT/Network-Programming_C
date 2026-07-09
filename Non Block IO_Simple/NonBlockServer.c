// NonBlockServer.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <time.h>
#include <errno.h>

#define MAXBUFFER 1024

void *get_in_addr(struct sockaddr *sa)
{
    if (sa->sa_family == AF_INET) {
        return &(((struct sockaddr_in*)sa)->sin_addr);
    }

    return &(((struct sockaddr_in6*)sa)->sin6_addr);
}

void check_argument(int argc,char *argv[])
{
	if(argc < 2)
	{
		printf("Incomplete arguments\n Usage : < %s> <port no>\n",argv[0]);
		exit(1);
	}
}

int main(int argc,char *argv[]) {
	struct sockaddr_in servaddr,cliaddr;
	int sockfd,length,recv_bytes,send_bytes,flag;
	char buffer[MAXBUFFER],str[INET6_ADDRSTRLEN];
	socklen_t len;
	int yes = 1;
	check_argument(argc,argv);

  	if ((sockfd = socket( PF_INET, SOCK_DGRAM, IPPROTO_UDP )) < 0) {
  		  printf("Problem creating socket\n");
   		 exit(1);
 	 }

	if(flag = fcntl(sockfd,F_GETFL,0) < 0)
		perror("fcntl F_GETFL error");
	if(fcntl(sockfd,F_SETFL,flag | O_NONBLOCK )<0)
		perror("fcntl F_SETFL error");
	setsockopt(sockfd,SOL_SOCKET,SO_REUSEADDR, &yes, sizeof(int));

  	servaddr.sin_family = AF_INET;
 	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  	servaddr.sin_port = htons(atoi(argv[1]));
  	if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr))<0) {
   		 printf("Problem in binding\n");
 	         exit(1);
 	 }
  	length = sizeof( servaddr );
  	if (getsockname(sockfd, (struct sockaddr *) &servaddr, &length)<0) {
  		  printf("Error in getsockname\n");
   		  exit(1);
  	}
 	len = sizeof(struct sockaddr_in);
   	while (1) {
      		memset(buffer,0,sizeof(buffer));
      		recv_bytes = recvfrom(sockfd,buffer,MAXBUFFER,0,(struct sockaddr *)&cliaddr,&len);
    		if(recv_bytes < 0){
			if(errno == EWOULDBLOCK)
				perror("Recvfrom,EWOULDBLOCK error");
			printf("******* Datagram is not ready at socket *******\n");
      	  	}
	  	else{
			printf("===== Message \t( '%s')\twas Received from %s ====\n",buffer,inet_ntop(cliaddr.sin_family,
				get_in_addr((struct sockaddr *)&cliaddr),str,sizeof(str)));
			printf("===== Sending reply same message to %s ====\n",inet_ntop(cliaddr.sin_family,
				get_in_addr((struct sockaddr *)&cliaddr),str,sizeof(str)));
			send_bytes = sendto(sockfd,buffer,recv_bytes,0,(struct sockaddr *)&cliaddr,len);
			if(send_bytes == recv_bytes){
				printf("===== Sending successed to the same client ====\n");
			}
        }
      }

      close(sockfd);
      return 0;
}
