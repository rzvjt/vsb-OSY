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


char head1[] = "HTTP/1.1 200 OK\r\nContent-Length: ";
char head2[] = "\r\nContent-Type: text/html; charset=utf-8\r\n\r\n";

char html_head[] = "<!DOCTYPE html><html><body>\r\n";
char html_body[] = "AHOJ\r\n";
char html_heel[] = "</body></html>\r\n";


void err(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}


int main(int argc, char *argv[]) {
    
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
    
    while (1) {      
        struct sockaddr_in cli_addr;
        socklen_t clilen = sizeof(cli_addr);
        int sockfd = accept(ssockfd, (struct sockaddr *) &cli_addr, &clilen);

        if (sockfd < 0) {
            err("SOCK ERROR");
        }

        if (!fork()) {
            close(ssockfd);

            char buffer[256];
            int rd = read(sockfd, buffer, 255);
        
            char method[10];
            char url[100];
            sscanf(buffer, "%9s /%99s", method, url);

            // int child_to_kill = fork(); 
            // if (!child_to_kill) {
            //     close(sockfd);
            //     for (; rd; rd = read(sockfd, buffer, 255)) {
            //         buffer[rd] = 0;
            //         printf("%s", buffer);
            //     }
            // }

            int pip[2];
            pipe(pip);

            if (!fork()) {
                close(sockfd);

                close(pip[0]);
                dup2(pip[1], STDOUT_FILENO);
                close(pip[1]);
                
                execlp(url, url, NULL);

                exit(0);
            }
            close(pip[1]);

            char content_buffer[3000];
            rd = read(pip[0], &content_buffer, sizeof(content_buffer) - 1);
            content_buffer[rd] = 0;
            
            close(pip[0]);
            wait(NULL);
            
            int content_len = sizeof(html_head) + sizeof(html_heel) + rd;
            char clStr[5];
            snprintf(clStr, sizeof(clStr), "%d", content_len);

            write(sockfd, head1, sizeof(head1) -1);
            fwrite(head1, 1, sizeof(head1), stdout);
            
            write(sockfd, clStr, strlen(clStr));
            fwrite(clStr, 1, strlen(clStr), stdout);
            
            write(sockfd, head2, sizeof(head2) -1);
            fwrite(head2, 1, sizeof(head2), stdout);
            
            write(sockfd, html_head, sizeof(html_head) -1);
            fwrite(html_head, 1, sizeof(html_head), stdout);
            
            write(sockfd, content_buffer, rd);
            fwrite(content_buffer, 1, rd, stdout);
            
            write(sockfd, "\r\n", 2);
            fwrite("\r\n", 1, 2, stdout);
            
            write(sockfd, html_heel, sizeof(html_heel) -1);
            write(sockfd, "\0", 1);

            fwrite(html_heel, 1, sizeof(html_heel), stdout);
            fwrite("\0", 1, 1, stdout);
            
            close(sockfd);
            
            // if (kill(child_to_kill, SIGTERM) == -1) {
            //     err("FAILED TO KILL A CHILD");
            // }

            exit(0);
        }

        close(sockfd);

    }
    // unreachable    
    return 0;
}
