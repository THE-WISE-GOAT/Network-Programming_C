#include <stdio.h>
#include <netdb.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        return 1;
    }
    char *hostname = argv[1];
    struct hostent *host_entry;
    host_entry = gethostbyname(hostname);

    if (host_entry == NULL) {
        herror("gethostbyname");
        return 2;
    }

    printf("Official name: %s\n", host_entry->h_name);

    printf("IP Addresses:\n");
    for (int i = 0; host_entry->h_addr_list[i] != NULL; i++) {
        struct in_addr *address = (struct in_addr *)host_entry->h_addr_list[i];
        printf("%s\n", inet_ntoa(*address));
    }

    return 0;
}
