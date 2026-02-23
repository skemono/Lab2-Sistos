#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    int count = 4;
    while (count > 0) {
        fork();
        count--;
    }
    printf("-> PID actual: %d | PID padre: %d\n", getpid(), getppid());
    return 0;
}
