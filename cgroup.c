#include <stdio.h>
#include <sys/stat.h>
#include <grp.h>
#include <unistd.h>

int main(int argc, char **argv) {
    struct stat st;
    struct group *gr;

    if (argc!=3 || stat(argv[1],&st)) 
    { perror("err"); return 1; }
    if (!(gr=getgrnam(argv[2]))) 
    { fprintf(stderr,"groupe '%s' introuvable\n",argv[2]); 
        return 1; }
    if (chown(argv[1], st.st_uid, gr->gr_gid))
     { perror("chown"); return 1; }

    printf("%s -> groupe %s (gid=%d)\n", argv[1], argv[2], gr->gr_gid);
}