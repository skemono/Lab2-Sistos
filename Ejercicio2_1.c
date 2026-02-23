#include <stdio.h>
#include <time.h>

void do_work() {
    volatile long long accumulator = 0;
    for(int j = 0; j < 1000000; j++) {
        accumulator += j;
    }
}

int main(void) {
    clock_t t_start = clock();

    do_work();
    do_work();
    do_work();

    clock_t t_end = clock();
    double elapsed_ticks = (double)(t_end - t_start);
    
    printf("Total de ticks consumidos: %.2f\n", elapsed_ticks);
    return 0;
}
