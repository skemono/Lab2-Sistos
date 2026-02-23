#include <stdio.h>

void print_loop(const char* name) {
    for (long k = 0; k < 1000000; k++) {
        printf("%s - iteracion: %ld\n", name, k);
    }
}

int main(void) {
    print_loop("Ciclo A");
    print_loop("Ciclo B");
    print_loop("Ciclo C");
    return 0;
}
