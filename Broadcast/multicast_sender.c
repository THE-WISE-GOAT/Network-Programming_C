#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000
#define GROUP "239.255.0.1"
#define MESSAGE "Hello multicast group!"

int main() {
    int sockfd;
    struct sockaddr_in addr;
    int ttl = 1; // Limit scope to local subnet

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    if (setsockopt(sockfd, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, sizeof(ttl)) < 0) {
        perror("setsockopt - IP_MULTICAST_TTL");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr(GROUP);

    if (sendto(sockfd, MESSAGE, strlen(MESSAGE), 0,
               (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("sendto");
        exit(1);
    }

    printf("Sent multicast message: %s\n", MESSAGE);
    close(sockfd);
    return 0;
}
