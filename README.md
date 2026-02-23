# Laboratorio #2 - Sistemas Operativos

**Nombre:** [June Herrera Watanabe]
**Carné:** [231038]

---

## Ejercicio 1

### Ejecución
![Ejecución Ejercicio 1](img/ej1_ejecucion.png)

### Preguntas

**¿Cuántos procesos se crean en cada uno de los programas?**
- En el programa con 4 `fork()` consecutivos (`Ejercicio1_1.c`) se crean **16 procesos** en total (1 padre original + 15 hijos).
- En el programa con el ciclo de 4 iteraciones (`Ejercicio1_2.c`) también se crean **16 procesos** en total.

**¿Por qué hay tantos procesos en ambos programas cuando uno tiene cuatro llamadas fork() y el otro sólo tiene una?**
Porque la llamada al sistema `fork()` duplica el proceso actual. En el caso del ciclo, en la primera iteración el padre crea un hijo (son 2 procesos). En la segunda iteración, tanto el padre como el hijo ejecutan `fork()` (son 4 procesos). En la tercera, los 4 ejecutan `fork()` (son 8), y en la cuarta los 8 ejecutan `fork()` (son 16). El crecimiento es exponencial ($2^n$, donde $n$ es el número de llamadas a `fork()`).

---

## Ejercicio 2

### Ejecución
![Ejecución Ejercicio 2](img/ej2_ejecucion.png)

### Preguntas

**¿Cuál, en general, toma tiempos más largos?**
El programa secuencial (`Ejercicio2_1.c`) tomó tiempos más largos (4131.00 ticks) en comparación con el programa concurrente (`Ejercicio2_2.c`), que registró 433 ticks de CPU.

**¿Qué causa la diferencia de tiempo, o por qué se tarda más el que se tarda más?**
En este caso específico, el programa secuencial tardó más porque ejecutó los tres ciclos de un millón de iteraciones uno tras otro en un solo núcleo del procesador. Por otro lado, el programa concurrente creó procesos hijos (hijo, nieto, bisnieto) que el sistema operativo pudo distribuir entre los múltiples núcleos de la máquina virtual (como se configuró en el Ejercicio 1). Al ejecutarse en paralelo en distintos núcleos, el tiempo total de reloj (wall-clock time) medido por el proceso padre se redujo significativamente, a pesar del overhead inicial de crear los procesos con `fork()`.

---

## Ejercicio 3

### Ejecución (pidstat)
![Ejecución Ejercicio 3 - pidstat](img/ej3_pidstat.png)

### Preguntas

**¿Qué tipo de cambios de contexto incrementa notablemente al interactuar con la interfaz gráfica (Xorg), y por qué?**
Incrementan los cambios de contexto **voluntarios** (`cswch/s`). Esto ocurre porque los procesos de la interfaz gráfica ceden la CPU voluntariamente mientras esperan eventos de entrada del usuario (como clics del mouse o teclas presionadas). Al no tener nada que procesar, se bloquean y el SO cambia de contexto a otro proceso.

**¿Qué diferencia hay en el número y tipo de cambios de contexto de entre programas?**
El programa secuencial (`Ejercicio3_1.c`) presenta casi exclusivamente cambios de contexto involuntarios. Por otro lado, el programa concurrente (`Ejercicio3_2.c`) presenta una mayor cantidad de cambios de contexto en total, repartidos entre los múltiples procesos creados, y muestra una mezcla de cambios voluntarios e involuntarios.

**¿A qué puede atribuir los cambios de contexto voluntarios realizados por sus programas?**
A las llamadas al sistema bloqueantes, como `printf` (operaciones de I/O) o `wait(NULL)`. Cuando un proceso imprime en pantalla o espera a que un hijo termine, se bloquea voluntariamente cediendo la CPU hasta que la operación termine.

**¿A qué puede atribuir los cambios de contexto involuntarios realizados por sus programas?**
A que el planificador (scheduler) del sistema operativo interrumpe al proceso porque se le acabó su "quantum" (tiempo asignado de CPU) para darle turno a otro proceso que está listo para ejecutarse.

**¿Por qué el reporte de cambios de contexto para su programa con fork()s muestra cuatro procesos, uno de los cuales reporta cero cambios de contexto?**
El reporte muestra cuatro procesos correspondientes a la jerarquía creada (padre, hijo, nieto, bisnieto). El proceso que reporta cero (o muy pocos) cambios de contexto suele ser el proceso padre o alguno intermedio que simplemente ejecutó `wait()` inmediatamente después de crear a su hijo y se quedó dormido (bloqueado), sin consumir CPU activamente durante el periodo de medición.

**¿Qué efecto percibe sobre el número de cambios de contexto de cada tipo al intervenir en la ejecución jugando con la interfaz gráfica?**
Se percibe un aumento en los cambios de contexto involuntarios de nuestros programas en C, ya que el sistema operativo debe interrumpirlos más frecuentemente para darle tiempo de CPU a los procesos de la interfaz gráfica que están respondiendo a nuestras interacciones.

---

## Ejercicio 4

### Ejecución (ps -ael y kill)
![Ejecución Ejercicio 4 - ps y kill](img/ej4_ps_kill.png)

### Preguntas

**¿Qué significa la Z y a qué se debe?**
La `Z` en la columna de estado significa **Zombie** (o `<defunct>`). Se debe a que el proceso hijo ya terminó su ejecución, pero su proceso padre aún no ha llamado a `wait()` para leer su estado de salida. Por lo tanto, el sistema operativo mantiene una entrada mínima del hijo en la tabla de procesos.

**¿Qué sucede en la ventana donde ejecutó su programa al matar al padre?**
El programa se detiene abruptamente y el prompt de la terminal regresa. Esto sucede porque el proceso padre, que estaba atrapado en un bucle infinito, fue destruido por la señal `SIGKILL` (`-9`).

**¿Quién es el padre del proceso que quedó huérfano?**
Cuando el padre muere antes que el hijo, el hijo queda huérfano. En Linux, los procesos huérfanos son adoptados inmediatamente por el proceso `init` (o `systemd` en sistemas modernos), cuyo PID es `1`.

---

## Ejercicio 5 (IPC)

### Ejecución
![Ejecución Ejercicio 5 - IPC](img/ej5_ipc.png)

### Preguntas

**¿Qué diferencia hay entre realizar comunicación usando memoria compartida en lugar de usando un archivo de texto común y corriente?**
La memoria compartida es significativamente más rápida porque la comunicación ocurre directamente en la memoria RAM. Usar un archivo de texto requiere costosas operaciones de I/O (lectura y escritura) en el disco de almacenamiento, lo cual es mucho más lento y requiere la intervención constante del sistema operativo.

**¿Por qué no se debe usar el file descriptor de la memoria compartida producido por otra instancia para realizar el mmap?**
Porque los file descriptors (FD) son locales a cada proceso. El FD `3` en el Proceso A puede apuntar a la memoria compartida, pero el FD `3` en el Proceso B podría apuntar a la entrada estándar o a un archivo de texto cualquiera. Cada proceso debe obtener su propio FD válido llamando a `shm_open`.

**¿Es posible enviar el output de un programa ejecutado con exec a otro proceso por medio de un pipe? Investigue y explique cómo funciona este mecanismo en la terminal (e.g., la ejecución de ls | less).**
Sí, es posible. Cuando la terminal ejecuta `ls | less`, crea un pipe anónimo y hace `fork` dos veces. Al primer proceso hijo le redirige su salida estándar (`STDOUT`) al extremo de escritura del pipe y luego ejecuta `exec("ls")`. Al segundo proceso hijo le redirige su entrada estándar (`STDIN`) al extremo de lectura del pipe y ejecuta `exec("less")`. Así, la salida de `ls` viaja por el pipe y se convierte en la entrada de `less`.

**¿Cómo puede asegurarse de que ya se ha abierto un espacio de memoria compartida con un nombre determinado? Investigue y explique errno.**
Se puede asegurar usando la función `shm_open` con las banderas `O_CREAT | O_EXCL`. Si la memoria compartida con ese nombre ya existe, la llamada fallará, retornará `-1` y la variable global `errno` se establecerá en `EEXIST`. Al verificar `errno == EEXIST`, el programa sabe que la memoria ya fue creada por otra instancia y debe abrirla sin la bandera `O_CREAT`.

**¿Qué pasa si se ejecuta shm_unlink cuando hay procesos que todavía están usando la memoria compartida?**
El nombre de la memoria compartida se elimina inmediatamente del sistema de archivos (ya no podrá ser abierta por nuevos procesos mediante `shm_open`), pero la memoria física subyacente no se destruye hasta que todos los procesos que la tienen mapeada llamen a `munmap` o terminen su ejecución.

**¿Cómo puede referirse al contenido de un espacio en memoria al que apunta un puntero?**
Se puede referir usando aritmética de punteros (ej. `*(puntero + indice)`) o tratando el puntero como un arreglo (ej. `puntero[indice]`). Para saber hasta dónde ha escrito la otra instancia, se suele guardar un cursor o índice (como un `size_t offset`) al principio de la misma memoria compartida utilizando un `struct`.

**Imagine que una ejecución de su programa sufre un error que termina la ejecución prematuramente... ¿Cómo puede liberar el espacio de memoria compartida “manualmente”?**
En Linux, la memoria compartida POSIX se monta como archivos en el directorio `/dev/shm/`. Se puede liberar borrando el archivo correspondiente con el comando `rm /dev/shm/nombre_de_la_memoria` (en nuestro caso, `rm /dev/shm/shm_lab2_custom`).

**¿Aproximadamente cuánto tiempo toma la realización de un fork()? Investigue y aplique usleep.**
La realización de un `fork()` toma fracciones de milisegundo (usualmente menos de 1 ms en sistemas modernos). Sin embargo, es tiempo suficiente para que ocurran condiciones de carrera (race conditions) si un proceso asume que el otro ya terminó de inicializarse. Por eso se aplica `usleep(microsegundos)` para pausar un proceso brevemente y sincronizar artificialmente la ejecución, asegurando que ambas instancias tengan tiempo de abrir y mapear la memoria antes de empezar a escribir.
# Lab2-Sistos
