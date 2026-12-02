#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int fd;
  char buf[8];

  // 1) Creacion inicial
  if (mkfifo("p", O_RDONLY) < 0) {
    printf("FAIL: primer mkfifo fallo\n");
    exit(1);
  }

  // 2) mkfifo duplicado (debe devolver -1)
  if (mkfifo("p", O_RDONLY) >= 0) {
    printf("FAIL: mkfifo duplicado no fue rechazado\n");
    unlink("p");
    exit(1);
  }
  printf("OK: mkfifo duplicado rechazado\n");

  // 3) open con O_RDWR (debe devolver -1)
  fd = open("p", O_RDWR);
  if (fd >= 0) {
    printf("FAIL: open(O_RDWR) no fue rechazado\n");
    close(fd);
    unlink("p");
    exit(1);
  }
  printf("OK: open(O_RDWR) rechazado\n");

  // 4) Escritor abre y cierra vacio (lector debe destrabarse con EOF = 0)
  if (fork() == 0) {
    fd = open("p", O_RDONLY);
    int n = read(fd, buf, sizeof(buf));
    if (n != 0) {
      printf("FAIL: esperado EOF (0), recibido %d\n", n);
      close(fd);
      exit(1);
    }
    printf("OK: escritor vacio -> lector recibio EOF (0)\n");
    close(fd);
    exit(0);
  } else {
    pause(50);
    fd = open("p", O_WRONLY);
    close(fd);
    wait(0);
  }

  unlink("p");
  exit(0);
}