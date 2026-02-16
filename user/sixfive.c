/*
 * For each input file, sixfive must print all the numbers in the file that are
 * multiples of 5 or 6. Number are a sequence of decimal digits separated by
 * characters in the string " -\r\t\n./,". Thus, for the six in "xv6" sixfive
 * shouldn't print 6 but, for example, "/6," it should.
 */

#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "user/user.h"

#define sixfivecheck(n)                                                        \
  if(n % 5 == 0 || n % 6 == 0) {                                               \
    fprintf(1, "%d\n", n);                                                     \
  }

void
sixfive(int fd) {
  char buf[512];
  int rb = 0;
  int num = 0;
  while((rb = read(fd, buf, 512)) > 0) {
    // find "number" in the buffer
    for(int i = 0; i < rb; i++) {
      if(buf[i] - '0' >= 0 && buf[i] - '0' <= 9) { // if digit
        num = (num * 10) + (buf[i] - '0');
      } else if(strchr(" -\r\t\n./,", buf[i])) {
        sixfivecheck(num);
        num = 0;
      }
    }
    sixfivecheck(num);
  }
  return;
}

int
main(int argc, char *argv[]) {
  if(argc <= 1) {
    fprintf(2, "sixfive[error]: file name required\n");
    exit(1);
  } else if(argc > 2) {
    fprintf(2, "sixfive[warning]: ignoring all args filename\n");
  }

  int fd;
  if((fd = open(argv[1], O_RDONLY)) < 0) {
    fprintf(2, "cat: cannot open %s\n", argv[1]);
    exit(1);
  }
  sixfive(fd);

  exit(0);
}
