#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"


void
sleep(int ticks)
{
  pause(ticks);
}

int
main(int argc, char *argv[])
{
  if(argc <= 1){
    fprintf(2, "sleep: number of ticks required\n");
    exit(1);
  } else if (argc > 2) {
    fprintf(2, "sleep[warning]: ignoring all args after ticks\n");
  }
  sleep(atoi(argv[1]));
  exit(0);
}
