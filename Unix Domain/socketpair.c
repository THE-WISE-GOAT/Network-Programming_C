// socketpair.c

#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

int main() {
    int socket_pair[2];
    char buf[128];

    if (socketpair(AF_UNIX, SOCK_STREAM, 0, socket_pair) == -1) {
        perror("socketpair failed");
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        close(socket_pair[0]);
        const char *msg = "Hello from child!";
        write(socket_pair[1], msg, strlen(msg) + 1);
        close(socket_pair[1]);
    } else {
        close(socket_pair[1]);
        read(socket_pair[0], buf, sizeof(buf));
        printf("Parent received: %s\n", buf);
        close(socket_pair[0]);
    }

    return 0;
}
