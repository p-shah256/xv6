#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "kernel/stat.h"
#include "kernel/types.h"
#include "user/user.h"

#ifndef ASSERTS_H
#define ASSERTS_H

inline void
assert_str(char *actual, char *expected, char *label) {
  if(strcmp(actual, expected) != 0)
    fprintf(2, "FAIL [%s]: got '%s', expected '%s'\n", label, actual, expected);
  else
    fprintf(2, "PASS [%s]\n", label);
}

#endif
