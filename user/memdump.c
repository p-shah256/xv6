#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data);

int
main(int argc, char *argv[])
{
  if(argc == 1){
    printf("Example 1:\n");
    int a[2] = { 61810, 2025 };
    memdump("ii", (char*) a);

    printf("Example 2:\n");
    memdump("S", "a string");

    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *) &s);

    struct sss {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;

    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");

    printf("Example 4:\n");
    memdump("pihcS", (char*) &example);

    printf("Example 5:\n");
    memdump("sccccc", (char*) &example);
  } else if(argc == 2){
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while(n < sizeof(data)){
      int nn = read(0, data + n, sizeof(data) - n);
      if(nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data);
  } else {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}

/*
 * printf formats whatever value it receives. The amount of data read from
 * memory is determined by the type of the pointer you dereference — except for
 * %s, which reads from the pointer until it hits a null terminator. Cast the
 * pointer to read more bytes.
 */
void
memdump(char *fmt, char *data)
{
  for (int i = 0; fmt[i] != '\0';i++) {

    if (fmt[i] == 'i') { // i: print the next 4 bytes of the data as a 32-bit integer, in decimal
      printf("%d", *(uint32*)data);
      data += 4;
    }

    else if (fmt[i] == 'p') { // p: print the next 8 bytes of the data as a 64-bit integer, in hex.
      printf("%lx", *(uint64*)data);
      data += 8;
    }

    else if (fmt[i] == 'h') { // h: print the next 2 bytes of the data as a 16-bit integer, in decimal.
      printf("%d", *(uint16*)data);
      data += 2;
    }

    else if (fmt[i] == 'c') { // c: print the next 1 byte of the data as an 8-bit ASCII character.
      printf("%c", *(uint8*)data);
      data += 1;
    }

    else if (fmt[i] == 's') { // s: the next 8 bytes of the data contain a 64-bit pointer to a C string; print the string
      printf("%s", *(char**)data);
      data+=8;
    }

    else if (fmt[i] == 'S') { // S: the rest of the data contains the bytes of a null-terminated C string; print the string.
      printf("%s\n", data);
      break;
    } // else if
    printf("\n");
  } // for
}
