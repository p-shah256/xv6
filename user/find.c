#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/asserts.h"

char*
fmtname(char *path) {
  int i;
  for (i = strlen(path)-1; i != 0; i--) {
    if(path[i] == '/') {
      break;
    }
  }
  if (i == 0) return path; // case when there was no '/'
  else return(path + i + 1);
}

int
find(char *path, char *f) {
  int fd;
  struct stat st;
  // struct dirent de;

  if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return 1;
  }
  if(fstat(fd, &st) < 0){
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return 1;
  }

  switch(st.type) {
    // case T_FILE:
  }

  return 0;
}

void
test_fmtname() {
  assert_str(fmtname("hello/world/file"), "file", "fmtname with slashes");
  assert_str(fmtname("hello"), "hello", "fmtname without slash");
}

int
main(int argc, char *argv[]) {
  if (argc == 2 && strcmp(argv[1], "test") == 0) {
    test_fmtname();
    exit(0);
  }
  else if (argc < 3) {
    fprintf(2, "usage: find <path> <f_name>\n");
    exit(1);
  }
  exit(find(argv[1], argv[2]));
}
