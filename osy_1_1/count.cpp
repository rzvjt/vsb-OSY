#include <stdio.h>
#include <getopt.h>

int main(int argc, char* argv[]) {
    int opt = getopt(argc, argv, "lwc");
    size_t count = 0;
    char c;
    bool toggle = true;
    switch(opt) {
        case 'l':
            while ((c = getchar()) != EOF) {
                if (c == '\n')
                    count++;
            }
            count++;
            break;
        case 'w':
            while ((c = getchar()) != EOF) {
                if (c == ' ' or c == '\n') {
                    toggle = true;
                }
                else if (c <= '~' and c > ' ' and toggle) {
                    count++;
                    toggle = false;
                }
            }
            break;
        case 'c':
            while ((c = getchar()) != EOF) {
                if (c <= '~' and c >= ' ')
                    count++;
            }
            break;
    }
    printf("%lu\n", count);
    return 0;
}

