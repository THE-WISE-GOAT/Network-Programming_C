// signal.c

#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

void myhandler(int code, siginfo_t * info, void * uap){
	printf("Caputured SIGINT, exiting now..\n");
	exit(0);
}

void myhandler2(int code) {
	printf("Caputured SIGINT, exiting now..\n");
	exit(0);
}

int main() {
	int status;
	struct sigaction mysigaction;
	int count =0;
	memset(&mysigaction, 0 , sizeof(struct sigaction));
	mysigaction.sa_flags = SA_SIGINFO;
	mysigaction.sa_handler = &myhandler2;

	//mysigaction.__sigaction_u.__sa_sigaction = &myhandler;
	//mysigaction.__sigaction_u.__sa_handler = &myhandler2;
	
	status = sigaction(SIGINT, &mysigaction, NULL);
	while(1) {
		sleep(1);
		printf(".\n");
		count++;
		printf("Count =%d\n",count );
	}
	return 0;
}
