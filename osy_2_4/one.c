#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>
#include <pthread.h>
#include <signal.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>


void err(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}


typedef struct Cell {
    char text[25];
    sem_t sem;
} Cell;

typedef struct Data {
    Cell cells[10];
    sem_t sem;
    int counter;
} Data;


const int MAX_COUNT = 2;
const char* denyMsg = "Server full idk.\n"; 



int main(int argc, char const *argv[]) {

    int shm_fd;
    Data *data;

    shm_fd = shm_open("/shared_mem", O_CREAT | O_RDWR, 0600);
    if (shm_fd == -1) {
        err("shm_open");
    }
    if (ftruncate(shm_fd, sizeof(Data)) == -1) {
        err("ftruncate");
    }
    data = mmap(0, sizeof(Data), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (data == MAP_FAILED) {
        err("mmap");
    }

    data->counter = 0;
    for (int i = 0; i < 10; i++) {
        data->cells[i].text[0] = 0;
    }

    sem_init(&data->sem, 1, 1);
    for (int i = 0; i < 10; i++) {
        sem_init(&data->cells[i].sem, 1, 1);
    }

    int ssockfd = socket(AF_INET, SOCK_STREAM, 0);    
    if (ssockfd < 0) {
        err("SERVER SOCK ERROR");
    }
    struct sockaddr_in serv_addr;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(argc >= 2 ? atoi(argv[1]) : 7777);
    if (bind(ssockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        err("BIND ERROR");
    }
    if (listen(ssockfd, 1000) < 0) {
        err("LISTEN ERROR");
    } 

    while (1) {      
        
        struct sockaddr_in cli_addr;
        socklen_t clilen = sizeof(cli_addr);
        int sockfd = accept(ssockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (sockfd < 0) {
            err("SOCK ERROR");
        }

        int ctr;
        sem_wait(&data->sem); //lock
        ctr = data->counter;
        sem_post(&data->sem); //unlock
        if (ctr >= MAX_COUNT) {
            write(sockfd, denyMsg, sizeof(char) * 17);
        }
        else {
            sem_wait(&data->sem); //lock
            data->counter++;
            sem_post(&data->sem); //unlock
            if (!fork()) {
                close(ssockfd);
                char buffer[100];
                for (int rd = read(sockfd, buffer, 100); rd > 0; rd = read(sockfd, buffer, 100)) {
                    if (buffer[0] == 'W') {
                        if (rd < 3 || buffer[2] != ':') {
                            continue;
                        }
                        int idx = buffer[1] - '0';
                        if (idx < 0 || idx > 9) {
                            continue;
                        }
                        sem_wait(&data->cells[idx].sem); //lock
                        int end = (rd - 3) < 25 ? (rd - 3) : 25; 
                        for (int i = 0; i < end; i++) {
                            data->cells[idx].text[i] = buffer[3 + i];
                        }
                        if ((rd - 3) < 25) {
                            data->cells[idx].text[(rd - 3)] = 0;
                        }
                        sem_post(&data->cells[idx].sem); //unlock
                    }
                    else if (buffer[0] == 'R') {
                        if (rd < 3 || buffer[2] != ':') {
                            continue;
                        }
                        if (buffer[1] == '*') {
                            for (size_t i = 0; i < 10; i++) {              
                                sem_wait(&data->cells[i].sem); //lock
                                if (data->cells[i].text[0] == 0) {
                                    sem_post(&data->cells[i].sem); //unlock
                                    continue;
                                }
                                write(sockfd, data->cells[i].text, sizeof(char) * 25);
                                sem_post(&data->cells[i].sem); //unlock
                                write(sockfd, "\n", sizeof(char));
                            }
                        }
                        else {
                            int idx = buffer[1] - '0';
                            if (idx < 0 || idx > 9) {
                                continue;
                            }
                            sem_wait(&data->cells[idx].sem); //lock
                            write(sockfd, data->cells[idx].text, sizeof(char) * 25);
                            sem_post(&data->cells[idx].sem); //unlock
                            write(sockfd, "\n", sizeof(char));
                        }
                    }
                }
                sem_wait(&data->sem); //lock
                data->counter--;
                sem_post(&data->sem); //unlock
                close(sockfd);
                exit(0);
            }
        }

        close(sockfd);
    }
    // unreachable cleanup
    sem_destroy(&data->sem);
    for (int i = 0; i < 10; i++) {
        sem_destroy(&data->cells[i].sem);
    }
    munmap(data, sizeof(Data));
    close(shm_fd);
    shm_unlink("/shared_mem");

    return 0;
}
