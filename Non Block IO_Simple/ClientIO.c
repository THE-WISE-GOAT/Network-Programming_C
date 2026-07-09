/* client io */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/time.h>
#define MESSAGE 1024

int main(int argc, char *argv[]){

	printf("main 2");

	struct sockaddr_in clientaddr, serveraddr;
	int sockfd, rc;
	struct hostent *h;
	char buffer[1024];
	int nchars, yes = 1, rec_len, s;
	socklen_t len;
	fd_set master, read_fds;
	
	printf("test %d", atoi(argv[2]));	

	if (argc < 3){
		printf("usage: %s <server> <port> \n", argv[0]);
		exit(1);
	}

	printf("check");
		
	h = gethostbyname(argv[1]);

	if (h == NULL) {
		printf("Unidentified host %s \n", argv[0]);	
		exit(1);
	}

	printf("client started at port number %d", atoi(argv[2]));

	serveraddr.sin_port = htons(atoi(argv[2]));

	sockfd = socket(AF_INET, SOCK_DGRAM, 0);

	if (sockfd < 0){
		printf("%s: cannot open socket \n", argv[0]);
	}

	setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));

	clientaddr.sin_family = AF_INET;

	clientaddr.sin_addr.s_addr = htonl(INADDR_ANY);

	clientaddr.sin_port = atoi(argv[2]);

	printf("type something to send to server");

	printf("type quit to exit from the system");

	len = sizeof(struct sockaddr_in);

	FD_ZERO(&read_fds);

	FD_SET(sockfd, &read_fds);

	FD_SET(0, &read_fds);

	while(1){
		master = read_fds;

		s = select(FD_SETSIZE, &master, NULL, NULL, NULL);

		if (s < 0){
			perror("erro in select call");
			exit(1);
		}
	
		if (FD_ISSET(0, &master)){
			memset(buffer, 0, sizeof(buffer));

			nchars = strlen(buffer);

			buffer[nchars - 1] = '\0';

			if (strncmp(buffer, "quit", 4) == 0){
				close(sockfd);	
				exit(1);				
			}

			rc = sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr*) &serveraddr, len);
			
			if (rc < 0){
				printf("%s: cannot send data\n", argv[0]);
				close(sockfd);
				exit(1);
			}
		}

		if (FD_ISSET(sockfd, &master)){
			memset(buffer, 0, sizeof(buffer));
			if ((rec_len = recvfrom(sockfd, buffer, MESSAGE, 0, (struct sockaddr *) &serveraddr, &len)) < 0){
				printf("Echoed from server\n");
				printf("%s\n", buffer);
				printf("type quit to exit this program");
			}
		}
	}

return 0;


}
