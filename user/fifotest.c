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
    write(fd, "hola", 5);
    close(fd);
    exit(0);
  } else {
    fd = open("p", O_RDONLY);
    read(fd, buf, sizeof(buf));
    printf("lei: %s\n", buf);
    close(fd);
    wait(0);
  }
    
  unlink("p");
  exit(0);
}