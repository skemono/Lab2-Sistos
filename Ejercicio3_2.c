#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void run_print_job(const char* role) {
    for (long i = 0; i < 1000000; i++) {
        printf("[%s] valor: %ld\n", role, i);
    }
}

int main(void) {
    if (fork() == 0) {
        if (fork() == 0) {
            if (fork() == 0) {
                run_print_job("Bisnieto");
                exit(0);
            }
            run_print_job("Nieto");
            wait(NULL);
            exit(0);
        }
        run_print_job("Hijo");
        wait(NULL);
        exit(0);
    }
    wait(NULL);
    return 0;
}
