#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <string.h>

#define MIN(A, B) ((A < B) ? A : B)


int main(int argc, char const *argv[]) {
    int pid;
    int pip[2];
    pipe(pip);
    int nums[10000];
    srand(clock() + time(NULL)); 

    for (int i = 0; i < 10000; i++) {
        nums[i] = (rand() % 100) + 10;
    }

    nums[3077] = 4; // Set min

    for (int i = 0; i < 20; i++) {    
        if (!(pid = fork())) {
            close(pip[0]);
            int min = nums[500*i];
            for (int j = (500*i) + 1; j < (500*(i + 1)); j++) {
                min = MIN(min, nums[j]);
            }
            char str[10];
            sprintf(str, "%d ", min);
            write(pip[1], &str, strlen(str)*sizeof(char));
            close(pip[1]);
            exit(0);
        }
    }

    char buff[200];

    close(pip[1]);

    int min, loc_min;

    for (int _ = 0; _ < 20; _++) {
        wait(NULL);    
    }

    int rd = read(pip[0], &buff, sizeof(buff));
    close(pip[0]);
    buff[rd - 1] = 0;
    
    int offset = 0;
    sscanf(buff, "%d%n", &min, &offset);

    while (sscanf(buff + offset, "%d%n", &loc_min, &rd)) {
        min = MIN(min, loc_min);
        offset += rd;
        if (buff[offset] == '\0') {
            break;
        }
    }
    
    printf("Min of array = %d\n", min);

    return 0;
}
