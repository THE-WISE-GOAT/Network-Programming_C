#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 100

void *handle_client(void *arg) {
    int client_sock = *(int *)arg;
    free(arg);  // Free the allocated memory

    char buffer[1024];
    int bytes_read;

    // Echo loop
    while ((bytes_read = read(client_sock, buffer, sizeof(buffer))) > 0) {
        write(client_sock, buffer, bytes_read);  // Echo back to client
    }

    close(client_sock);
    printf("Client disconnected.\n");
    return NULL;
}

int main() {
    int server_fd, *client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pthread_t tid;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen
    listen(server_fd, MAX_CLIENTS);
    printf("Server listening on port %d...\n", PORT);

    // Accept loop
    while (1) {
        client_sock = malloc(sizeof(int));  // Allocate memory for client socket
        *client_sock = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);

        if (*client_sock < 0) {
            perror("accept failed");
            free(client_sock);
            continue;
        }

        printf("Connected to client: %s\n", inet_ntoa(client_addr.sin_addr));

        // Create a new thread for each client
        if (pthread_create(&tid, NULL, handle_client, client_sock) != 0) {
            perror("pthread_create failed");
            free(client_sock);
        }

        pthread_detach(tid);  // Detach thread to reclaim resources automatically
    }

    close(server_fd);
    return 0;
}
