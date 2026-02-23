CC=gcc
CFLAGS=-Wall -Wextra -O2
LDFLAGS=-lrt

all: Ejercicio1_1 Ejercicio1_2 Ejercicio2_1 Ejercicio2_2 Ejercicio3_1 Ejercicio3_2 Ejercicio4 ipc ipcRunner

Ejercicio1_1: Ejercicio1_1.c
	gcc -Wall -Wextra -O2 -o Ejercicio1_1 Ejercicio1_1.c

Ejercicio1_2: Ejercicio1_2.c
	gcc -Wall -Wextra -O2 -o Ejercicio1_2 Ejercicio1_2.c

Ejercicio2_1: Ejercicio2_1.c
	gcc -Wall -Wextra -O2 -o Ejercicio2_1 Ejercicio2_1.c

Ejercicio2_2: Ejercicio2_2.c
	gcc -Wall -Wextra -O2 -o Ejercicio2_2 Ejercicio2_2.c

Ejercicio3_1: Ejercicio3_1.c
	gcc -Wall -Wextra -O2 -o Ejercicio3_1 Ejercicio3_1.c

Ejercicio3_2: Ejercicio3_2.c
	gcc -Wall -Wextra -O2 -o Ejercicio3_2 Ejercicio3_2.c

Ejercicio4: Ejercicio4.c
	gcc -Wall -Wextra -O2 -o Ejercicio4 Ejercicio4.c

ipc: ipc.c
	gcc -Wall -Wextra -O2 -o ipc ipc.c -lrt

ipcRunner: ipcRunner.c
	gcc -Wall -Wextra -O2 -o ipcRunner ipcRunner.c

clean:
	rm -f Ejercicio1_1 Ejercicio1_2 Ejercicio2_1 Ejercicio2_2 Ejercicio3_1 Ejercicio3_2 Ejercicio4 ipc ipcRunner
