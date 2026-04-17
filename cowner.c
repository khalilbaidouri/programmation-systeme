#include <stdio.h>
#include <sys/stat.h>
#include <pwd.h>
#include <unistd.h>

int main(int argc, char **argv) {
    struct stat st;
    struct passwd *pw;

    if (argc!=3 || stat(argv[1],&st)) { perror("err");
         return 1; }
    if (!(pw=getpwnam(argv[2]))) 
    { fprintf(stderr,"user '%s' introuvable\n",argv[2]);
         return 1; }
    if (chown(argv[1], pw->pw_uid, st.st_gid))
    { perror("chown"); 
        return 1; }

    printf("%s -> owner %s (uid=%d)\n", argv[1], argv[2], pw->pw_uid);
}