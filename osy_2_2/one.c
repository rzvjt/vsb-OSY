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



void err(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}


typedef struct TF_DATA {
    int* totalCount;
    int* clientArr;
    int selfSockfd;
} TF_DATA;


void strcppppyyyy(char* matcher, char* buffer, int rd) {
    for (int i = 0; i < rd && i < 9; ++i) {
        matcher[i] = buffer[i];
    }
    matcher[rd > 9 ? 0 : rd] = 0;
}


void* TF(void* arg) {
    puts("BP0");
    TF_DATA* data = (TF_DATA*)arg;
    puts("BP1");
    int selfPos;
    char buffer[1024];
    puts("BP1READ");
    int rd = read(data->selfSockfd, buffer, 1023);
    if (sscanf(buffer, "#%d#", &selfPos) != 1) {
        const char* errmsg = "ERR: Wrong header\n";
        write(data->selfSockfd, errmsg, 19);            
        goto CLNP;
    }
    puts("BP2");
    if (selfPos < 0 || selfPos > 99 || data->clientArr[selfPos] != -1) {
        const char* errmsg = "ERR: Position occupied\n";
        write(data->selfSockfd, errmsg, 24);            
        goto CLNP;
    }
    puts("BP3");
    data->clientArr[selfPos] = data->selfSockfd;
    int cts = -1;
    char numStr[5];
    char matcher[10];
    puts("BP4");
    for (rd = read(data->selfSockfd, buffer, 1023); rd; rd = read(data->selfSockfd, buffer, 1023)) {
        puts("READDD");
        buffer[rd] = 0;
        strcppppyyyy(matcher, buffer, rd);
        matcher[4] = 0;
        printf("*%s*\n", matcher);
        if (sscanf(matcher, "#%d:", &cts) == 1) {
            puts("client chnage");
            continue;
        }
        strcppppyyyy(matcher, buffer, rd);
        matcher[6] = 0;
        printf("*%s*\n", matcher);
        if (!strcmp(matcher, "#exit#")) {
            puts("exit");
            goto CLNP;
        }
        strcppppyyyy(matcher, buffer, rd);
        matcher[4] = 0;
        printf("*%s*\n", matcher);
        if (!strcmp(matcher, "#ls#")) {
            puts("LS");
            for (int i = 0; i < 100; ++i) {
                if (data->clientArr[i] >= 0) {
                    if (i != selfPos) {
                        write(data->selfSockfd, "you: ", 6);    
                    }
                    sprintf(numStr, "%d, ", selfPos);
                    write(data->selfSockfd, numStr, selfPos > 9 ? 4 : 3);
                }
            }
            write(data->selfSockfd, "\n", 1);
        }
        else if (cts == -1) {
            puts("BP9");
            for (int i = 0; i < 100; ++i) {
                if (data->clientArr[i] >= 0 && i != selfPos) {
                    sprintf(numStr, "%d:\n", selfPos);
                    write(data->clientArr[i], numStr, selfPos > 9 ? 4 : 3);
                    write(data->clientArr[i], buffer, rd);
                    write(data->clientArr[i], "\n", 1);
                }
            }
        }
        else {
            puts("BP8");
            if (data->clientArr[cts] >= 0) {
                sprintf(numStr, "%d:\n", selfPos);
                write(data->clientArr[cts], numStr, selfPos > 9 ? 4 : 3);
                write(data->clientArr[cts], buffer, rd);
                write(data->clientArr[cts], "\n", 1);
            }
        }
    }
    puts("BP5");
    data->clientArr[selfPos] = -1;
    CLNP:
    puts("CLNP");
    close(data->selfSockfd);
    printf("cc: %d\n", *data->totalCount);
    *(data->totalCount) -= 1;
    printf("cc: %d\n", *data->totalCount);
    free(data);
    return NULL;
}


void* TF_TMR(void* arg) {
    int sockfd = (int)arg;
    const char* errmsg = "ERR: Too many clients\n";
    write(sockfd, errmsg, 23);
    close(sockfd);
    return NULL;
}


int main(int argc, char const *argv[]) {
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
    if (listen(ssockfd, 100) < 0) {
        err("LISTEN ERROR");
    } 
    int arr[100];
    int clientCount = 0;
    for (int i = 0; i < 100; ++i) {
        arr[i] = -1;
    }
    while (1) {
        puts("BP20");
        fflush(stdout);
        struct sockaddr_in cli_addr;
        socklen_t clilen = sizeof(cli_addr);
        int sockfd = accept(ssockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (sockfd < 0) {
            err("SOCK ERROR");
        }
        puts("BP21");
        pthread_t _;
        if (clientCount < 3) {
            puts("BP22");
            printf("cc: %d\n", clientCount);
            clientCount++;
            TF_DATA* data = malloc(sizeof(TF_DATA));
            data->totalCount = &clientCount;
            data->clientArr = arr;
            data->selfSockfd = sockfd;
            puts("BP23");
            if(pthread_create(&_, NULL, TF, (void*)data) != 0) {
                err("Error creating thread\n");
            }
        }
        else {
            puts("BP26");
            printf("cc: %d\n", clientCount);
            if(pthread_create(&_, NULL, TF_TMR, (void*)sockfd) != 0) {
                err("Error creating thread\n");
            } 
        }
    }
    // unreachable
    close(ssockfd);
    return 0;
}
