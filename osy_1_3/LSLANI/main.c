#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

void print_stats(struct stat* stat, const char* name);


int main(int argc, char const *argv[]) {
    const char* orgpath = (argc < 2) ? "." : argv[1];
    struct stat st;
    if (stat(orgpath, &st) == -1)
        fprintf(stderr, "%s does not exist.\n", orgpath);
    if (S_ISDIR(st.st_mode)) {
        DIR* dir = dir = opendir(orgpath);
        if (dir == NULL) {
            fprintf(stderr, "Failed to open directory %s.\n", orgpath);
            return 1;
        }
        struct dirent *ent;
        size_t dirname_len = strlen(orgpath + 1);
        char fullpath[1024];
        char* extrabuff = NULL;
        size_t buffsize;
        while ((ent = readdir(dir)) != NULL) {
            buffsize = dirname_len + strlen(ent->d_name) + 1;
            if (buffsize <= sizeof(fullpath)) {
                snprintf(fullpath, sizeof(fullpath), "%s/%s", orgpath, ent->d_name);
                if (stat(fullpath, &st) == -1) {
                    fprintf(stderr, "Something went wrong\n");
                    closedir(dir);
                    return 1;
                } 
                print_stats(&st, ent->d_name);
            } else {
                extrabuff = (char*) malloc(sizeof(char)*buffsize);
                snprintf(extrabuff, sizeof(extrabuff), "%s/%s", orgpath, ent->d_name);
                if (stat(fullpath, &st) == -1) {
                    fprintf(stderr, "Something went wrong\n");
                    closedir(dir);
                    return 1;
                }
                print_stats(&st, ent->d_name);
                free(extrabuff);
            }
        }
        closedir(dir);
    } else {
        print_stats(&st, orgpath);
    }
    return 0;
}
