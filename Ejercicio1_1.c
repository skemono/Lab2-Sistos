#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    pid_t p1 = fork();
    pid_t p2 = fork();
    pid_t p3 = fork();
    pid_t p4 = fork();

    printf("[Proceso] Mi PID es %d y el de mi padre es %d\n", getpid(), getppid());
    return 0;
}
