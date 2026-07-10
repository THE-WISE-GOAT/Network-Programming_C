// os_log.c
#include <os/log.h>
#include <unistd.h>
#include <stdlib.h>

void run_daemon() {
    while (1) {
        os_log(OS_LOG_DEFAULT, "com.example.daemon.daemon_log: Daemon is running...");
        sleep(5);
    }
}

int main() {
    pid_t pid = fork();

    if (pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        exit(EXIT_SUCCESS);
    }

    if (chdir("/") != 0) {
        perror("Failed to change working directory");
        exit(EXIT_FAILURE);
    }

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    run_daemon();

    return 0;
}
