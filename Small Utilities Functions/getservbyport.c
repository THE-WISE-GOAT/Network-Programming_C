#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
int main(){ 
        struct servent *service[5];
        
        service[0] = getservbyport(htons(53), NULL);
        service[1] = getservbyport (htons (53), "udp"); /* DNS using UDP */ 
        service[2] = getservbyport (htons (21), "tcp"); /* FTP using TCP */
        service[3] = getservbyport (htons (21), NULL); /* FTP using TCP */ 
        service[4] = getservbyport (htons (80), NULL);

        if (*service == NULL)
        {
                perror("getservbyport()");
                exit(1);
        }
        printf("service name = %s\n", service[0]->s_name);
        printf("service name = %s\n", service[1]->s_name);
        printf("service name = %s\n", service[2]->s_name);
        printf("service name = %s\n", service[3]->s_name);
        printf("service name = %s\n", service[4]->s_name);

 
        return 0;
}
  
