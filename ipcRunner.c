#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    char *interval = "5";
    if (argc > 1) {
        interval = argv[1];
    }

    pid_t child_proc = fork();
    if (child_proc == 0) {
        execlp("./ipc", "ipc", interval, "A", NULL);
        perror("Error executing ipc A");
        exit(1);
    } else if (child_proc > 0) {
        execlp("./ipc", "ipc", interval, "B", NULL);
        perror("Error executing ipc B");
        exit(1);
    } else {
        perror("Fork failed");
        return 1;
    }
    return 0;
}
