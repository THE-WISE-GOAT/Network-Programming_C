#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888
#define MAX_CLIENTS  FD_SETSIZE

int main() {
    int listen_fd, new_fd, client_fd;
    int client_sockets[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    fd_set read_fds, master_fds;
    int max_fd, i;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(listen_fd, 10);
    printf("Server listening on port %d...\n", PORT);

    FD_ZERO(&master_fds);
    FD_SET(listen_fd, &master_fds);
    max_fd = listen_fd;

    for (i = 0; i < MAX_CLIENTS; i++)
        client_sockets[i] = -1;

    while (1) {
        read_fds = master_fds;

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            perror("select error");
            exit(EXIT_FAILURE);
        }

        if (FD_ISSET(listen_fd, &read_fds)) {
            new_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_len);
            if (new_fd < 0) {
                perror("accept error");
                continue;
            }
            printf("New connection from %s:%d\n",
                   inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

            for (i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] < 0) {
                    client_sockets[i] = new_fd;
                    break;
                }
            }

            FD_SET(new_fd, &master_fds);
            if (new_fd > max_fd)
                max_fd = new_fd;
        }

        for (i = 0; i < MAX_CLIENTS; i++) {
            client_fd = client_sockets[i];

            if (client_fd > 0 && FD_ISSET(client_fd, &read_fds)) {
                char buffer[1024];
                int bytes_read = read(client_fd, buffer, sizeof(buffer));

                if (bytes_read <= 0) {
                    close(client_fd);
                    FD_CLR(client_fd, &master_fds);
                    client_sockets[i] = -1;
                    printf("Client disconnected.\n");
                } else {
                    write(client_fd, buffer, bytes_read);
                }
            }
        }
    }

    close(listen_fd);
    return 0;
}
