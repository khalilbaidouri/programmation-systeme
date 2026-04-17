#include <stdio.h>
#include <sys/stat.h>
#include <pwd.h>
#include <time.h>

static char* fmt(time_t t) {
    static char b[20];
    strftime(b, sizeof(b), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return b;
}

int main(int argc, char **argv) {
    struct stat s;
    if (argc!=2 || stat(argv[1],&s)) { perror("err"); return 1; }

    mode_t m = s.st_mode;
    struct passwd *pw = getpwuid(s.st_uid);

    printf("=== %s ===\n", argv[1]);
    printf("Type  : %s\n", S_ISREG(m)?"regulier":S_ISDIR(m)?"repertoire":
                           S_ISLNK(m)?"lien":S_ISCHR(m)?"chr":
                           S_ISBLK(m)?"blk":S_ISFIFO(m)?"fifo":"?");
    printf("Droits: %c%c%c%c%c%c%c%c%c (%o)\n",
        m&S_IRUSR?'r':'-', m&S_IWUSR?'w':'-', m&S_IXUSR?'x':'-',
        m&S_IRGRP?'r':'-', m&S_IWGRP?'w':'-', m&S_IXGRP?'x':'-',
        m&S_IROTH?'r':'-', m&S_IWOTH?'w':'-', m&S_IXOTH?'x':'-', m&0777);
    printf("Taille: %ld\nLiens : %ld\n", (long)s.st_size, (long)s.st_nlink);
    printf("Owner : %s (uid=%d)\n", pw?pw->pw_name:"?", s.st_uid);
    printf("Modif : %s\n", fmt(s.st_mtime));
    printf("Change: %s\n", fmt(s.st_ctime));
}