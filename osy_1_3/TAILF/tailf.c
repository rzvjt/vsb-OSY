#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#define TRUE 1

typedef struct FPOS {
    FILE* file;
    long pos;
    char* name;
} FPOS;


int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "No files provided.\n");
        return 1;
    }
    FPOS* files = malloc(sizeof(FPOS)* (argc - 1));
    for (int i = 1; i < argc; i++) {
        files[i - 1].name = argv[i];
        files[i - 1].file = fopen(argv[i], "r");  
        if (!files[i - 1].file) {
            fprintf(stderr, "Failed to open file.\n");
            return 1;
        }
        fseek(files[i - 1].file, 0, SEEK_END);
        files[i - 1].pos = ftell(files[i - 1].file); 
    }
    long new_pos;
    while (TRUE) {
        for (int i = 1; i < argc; i++) {
            fseek(files[i - 1].file, 0, SEEK_END);
            new_pos = ftell(files[i - 1].file);
            if (new_pos > files[i - 1].pos) {
                fseek(files[i - 1].file, files[i - 1].pos, SEEK_SET);
                char buff[1024];
                while (fgets(buff, sizeof(buff), files[i - 1].file))
                    printf("%s:\n%s", files[i - 1].name, buff);
                files[i - 1].pos = ftell(files[i - 1].file);
            }
            else {
                files[i - 1].pos = new_pos;
            }
        }
        sleep(1);
    }
    for (int i = 1; i < argc; i++)
        fclose(files[i - 1].file);
    return 0;
}
