#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int fd;
  char buf[16];

  if (mkfifo("p", O_RDONLY) < 0) {
    printf("error en mkfifo\n");
    exit(1);
  }


  if (fork() == 0) {
    fd = open("p", O_WRONLY);
    write(fd, "hola", 4);
    close(fd);
    exit(0);
  } else {
    fd = open("p", O_RDONLY);
    int n = read(fd, buf, 4);
    buf[n] = '\0';
    printf("lei: %s\n", buf);
    close(fd);
    wait(0);
  }
    
  unlink("p");
  exit(0);
}