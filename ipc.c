#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>

#define MEM_NAME "/shm_lab2_custom"
#define MEM_SIZE 4096
#define PIPE_1 "/tmp/fifo_1_lab2"
#define PIPE_2 "/tmp/fifo_2_lab2"

typedef struct {
    size_t offset;
    char buffer[MEM_SIZE - sizeof(size_t)];
} shared_data_t;

void create_named_pipe(const char *p) {
    if (mkfifo(p, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo failed");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <interval> <char>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int interval = atoi(argv[1]);
    char symbol = argv[2][0];

    create_named_pipe(PIPE_1);
    create_named_pipe(PIPE_2);

    int is_creator = 0;
    int fd_shm = shm_open(MEM_NAME, O_RDWR | O_CREAT | O_EXCL, 0666);
    if (fd_shm >= 0) {
        is_creator = 1;
        ftruncate(fd_shm, MEM_SIZE);
        printf("[%c] Memoria compartida inicializada.\n", symbol);
    } else {
        fd_shm = shm_open(MEM_NAME, O_RDWR, 0666);
        if (fd_shm < 0) {
            perror("shm_open");
            exit(EXIT_FAILURE);
        }
        printf("[%c] Conectado a memoria compartida existente.\n", symbol);
    }

    const char *my_tx = is_creator ? PIPE_1 : PIPE_2;
    const char *my_rx = is_creator ? PIPE_2 : PIPE_1;

    int rx_fd = open(my_rx, O_RDONLY | O_NONBLOCK);
    int tx_fd = -1;
    while ((tx_fd = open(my_tx, O_WRONLY | O_NONBLOCK)) < 0) {
        usleep(50000);
    }

    int my_pid = getpid();
    char msg[64];
    sprintf(msg, "%d %d\n", my_pid, fd_shm);
    write(tx_fd, msg, strlen(msg));

    int peer_pid = -1, peer_fd = -1;
    char rx_buf[128];
    while (1) {
        ssize_t bytes = read(rx_fd, rx_buf, sizeof(rx_buf) - 1);
        if (bytes > 0) {
            rx_buf[bytes] = '\0';
            int p, f;
            if (sscanf(rx_buf, "%d %d", &p, &f) == 2 && p != my_pid) {
                peer_pid = p;
                peer_fd = f;
                break;
            }
        }
        usleep(50000);
    }

    printf("[%c] Mi FD: %d | FD recibido de PID %d: %d\n", symbol, fd_shm, peer_pid, peer_fd);

    shared_data_t *shm_ptr = mmap(NULL, MEM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd_shm, 0);
    if (is_creator) {
        shm_ptr->offset = 0;
        memset(shm_ptr->buffer, 0, sizeof(shm_ptr->buffer));
    }

    usleep(100000);

    int anon_pipe[2];
    pipe(anon_pipe);

    if (fork() == 0) {
        close(anon_pipe[1]);
        char incoming;
        while (read(anon_pipe[0], &incoming, 1) > 0) {
            size_t idx = __sync_fetch_and_add(&shm_ptr->offset, 1);
            if (idx < sizeof(shm_ptr->buffer)) {
                shm_ptr->buffer[idx] = incoming;
            }
        }
        close(anon_pipe[0]);
        exit(0);
    } else {
        close(anon_pipe[0]);
        int max_iters = sizeof(shm_ptr->buffer);
        for (int i = 0; i < max_iters; i++) {
            if (i % interval == 0) {
                write(anon_pipe[1], &symbol, 1);
            }
        }
        close(anon_pipe[1]);
        wait(NULL);

        usleep(200000);

        printf("[%c] Contenido final: ", symbol);
        size_t limit = shm_ptr->offset;
        if (limit > sizeof(shm_ptr->buffer)) limit = sizeof(shm_ptr->buffer);
        for (size_t i = 0; i < limit; i++) {
            putchar(shm_ptr->buffer[i] ? shm_ptr->buffer[i] : '_');
        }
        putchar('\n');

        munmap(shm_ptr, MEM_SIZE);
        close(fd_shm);
    }
    return 0;
}
