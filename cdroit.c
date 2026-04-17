#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char **argv) {
    struct stat st;
    if (argc != 4 || stat(argv[1], &st)) { perror("err"); return 1; }

    int val = strcmp(argv[3],"E")==0 ? 0 : atoi(argv[3]);
    mode_t m = st.st_mode & 0777;

    switch (argv[2][0]|32) {
        case 'u': m = (m&~S_IRWXU)|(val<<6); break;
        case 'g': m = (m&~S_IRWXG)|(val<<3); break;
        case 'o': case 'l': m = (m&~S_IRWXO)|val; break;
    }

    chmod(argv[1], m);
    printf("%s -> %o\n", argv[1], m);
}