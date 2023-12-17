#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>


void print_stats(struct stat* stat, const char* name) {
    static char flagbuff[11];
    flagbuff[10] = '\0';
    if (S_ISDIR(stat->st_mode)) 
        flagbuff[0] = 'd';
    else if (S_ISREG(stat->st_mode)) 
        flagbuff[0] = '-';
    else if (S_ISLNK(stat->st_mode)) 
        flagbuff[0] = 'l';
    else if (S_ISBLK(stat->st_mode)) 
        flagbuff[0] = 'b';
    else if (S_ISCHR(stat->st_mode)) 
        flagbuff[0] = 'c';
    else if (S_ISFIFO(stat->st_mode))
        flagbuff[0] = 'p';
    else if (S_ISSOCK(stat->st_mode)) 
        flagbuff[0] = 's';
    else 
        flagbuff[0] = '?';
    flagbuff[1] = (stat->st_mode & S_IRUSR) ? 'r' : '-';
    flagbuff[2] = (stat->st_mode & S_IWUSR) ? 'w' : '-';
    flagbuff[3] = (stat->st_mode & S_IXUSR) ? 'x' : '-';
    flagbuff[4] = (stat->st_mode & S_IRGRP) ? 'r' : '-';
    flagbuff[5] = (stat->st_mode & S_IWGRP) ? 'w' : '-';
    flagbuff[6] = (stat->st_mode & S_IXGRP) ? 'x' : '-';
    flagbuff[7] = (stat->st_mode & S_IROTH) ? 'r' : '-';
    flagbuff[8] = (stat->st_mode & S_IWOTH) ? 'w' : '-';
    flagbuff[9] = (stat->st_mode & S_IXOTH) ? 'x' : '-';
    static char timebuff[40];
    struct tm *tm_info;
    tm_info = localtime(&stat->st_mtime);
    strftime(timebuff, sizeof(timebuff), " %b %d %H:%M", tm_info);
    printf("%lu %s %lu %d %d %5ld %s %s\n", 
        stat->st_ino, 
        flagbuff, 
        stat->st_nlink, 
        stat->st_uid, stat->st_gid,
        stat->st_size,
        timebuff,
        name
    );
}