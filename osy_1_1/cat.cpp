#include <stdio.h>

int main(int argc, char* argv[]) {
    FILE* fiel = fopen(argv[argc - 1], "rt");
    char c;
    while ((c = getc(fiel)) != EOF) {
        putchar(c);
    }
    putchar('\n');
    fclose(fiel);
    return 0;
}

