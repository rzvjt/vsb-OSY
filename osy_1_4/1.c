#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>



int main(int argc, char const *argv[]) {
    int pipe1[2];
    int pipe2[2];
    
    pipe(pipe1);
    pipe(pipe2);
    
    pid_t pid1;
    pid_t pid2;

    if (!(pid1 = fork())) {
        close(pipe2[0]);
        close(pipe2[1]);
        close(pipe1[0]);
        srand(clock() + time(NULL));
        sleep(5 + rand() % 6);
        pid_t pid = getpid();
        write(pipe1[1], &pid, sizeof(pid));
        close(pipe1[1]);
        exit(0);
    }

    if (!(pid2 = fork())) {
        close(pipe1[0]);
        close(pipe1[1]);
        close(pipe2[0]);
        srand(clock() + time(NULL));
        sleep(5 + rand() % 6);
        pid_t pid = getpid();
        write(pipe2[1], &pid, sizeof(pid));
        close(pipe2[1]);
        exit(0);
    }

    close(pipe1[1]);
    close(pipe2[1]);

    read(pipe1[0], &pid1, sizeof(pid1));
    close(pipe1[0]);

    read(pipe2[0], &pid2, sizeof(pid2));
    close(pipe2[0]);

    printf("Pids: %d, %d\n", pid1, pid2);

    wait(NULL);    
    wait(NULL);

    return 0;
}
