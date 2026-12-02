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
    printf("fifo en modo lectura, esperando al escritor ...\n");
    fd = open("p", O_RDONLY);
    printf("lector: sali del open!\n");
    int n = read(fd, buf, 4);
    if (n >= 0) {
      buf[n] = '\0';
      printf("hijo lei: %s\n", buf);
    }
    close(fd);
    exit(0);
  } else {
    pause(100); // fuerza que el hijo llegue primero y bloquee en open()
    printf("fifo en modo escritura, escribiendo ...\n");
    fd = open("p", O_WRONLY);
    write(fd, "hola", 4);
    close(fd);
    wait(0);
  }
    
  unlink("p");
  exit(0);
}