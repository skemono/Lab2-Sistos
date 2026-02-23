#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

void compute_load() {
    volatile long sum = 0;
    for (long i = 0; i < 1000000; i++) {
        sum += i;
    }
}

int main(void) {
    clock_t begin_time = clock();

    pid_t p1 = fork();
    if (p1 == 0) {
        pid_t p2 = fork();
        if (p2 == 0) {
            pid_t p3 = fork();
            if (p3 == 0) {
                // Bisnieto
                compute_load();
                exit(0);
            }
            // Nieto
            compute_load();
            wait(NULL);
            exit(0);
        }
        // Hijo
        compute_load();
        wait(NULL);
        exit(0);
    }
    
    // Padre
    wait(NULL);
    clock_t end_time = clock();
    
    printf("Ticks de CPU registrados: %.0f\n", (double)(end_time - begin_time));
    return 0;
}
