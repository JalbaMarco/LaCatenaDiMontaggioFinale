#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {
    int fd[2], fd1[2];
    pid_t pid, pid2;

    pipe(fd);   // A -> B
    pipe(fd1);  // B -> Padre

    pid = fork();

    // ===== PROCESSO A =====
    if (pid == 0) {
        close(fd[0]);      // A non legge
        close(fd1[0]);
        close(fd1[1]);     // A non usa fd1

        srand(time(NULL));

        for (int i = 0; i < 10; i++) {
            int peso = rand() % 100 + 1;
            write(fd[1], &peso, sizeof(int));
            printf("Processo A invia peso: %d\n", peso);
        }

        close(fd[1]);
        exit(0);
    }

    // ===== PROCESSO B =====
    pid2 = fork();

    if (pid2 == 0) {
        close(fd[1]);   // B non scrive su fd
        close(fd1[0]);  // B non legge da fd1

        for (int i = 0; i < 10; i++) {
            int peso;
            read(fd[0], &peso, sizeof(int));
            write(fd1[1], &peso, sizeof(int));
            printf("Processo B riceve e rimanda peso: %d\n", peso);
        }

        close(fd[0]);
        close(fd1[1]);
        exit(0);
    }

    // ===== PADRE =====
    close(fd[0]);
    close(fd[1]);   // Padre non usa fd
    close(fd1[1]);  // Padre non scrive

    for (int i = 0; i < 10; i++) {
        int peso;
        read(fd1[0], &peso, sizeof(int));
        printf("Padre riceve peso: %d\n", peso);
    }

    close(fd1[0]);

    wait(NULL);
    wait(NULL);

    return 0;
}