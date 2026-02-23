#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    pid_t process_id = fork();

    if (process_id == 0) {
        // Proceso hijo
        long counter = 1;
        while (counter <= 4000000) {
            printf("Conteo: %ld\n", counter);
            counter++;
        }
        exit(0);
    } else if (process_id > 0) {
        // Proceso padre
        for (;;) {
            // Bucle infinito
        }
    } else {
        perror("Error en fork");
        return 1;
    }
    return 0;
}
