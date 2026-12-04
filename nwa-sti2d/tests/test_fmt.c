// needs: src/fmt.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fmt.h"
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); exit(1); } } while (0)
int main(void) {
  char b[16];
  fmt_label(b, sizeof b, "Score ", 42);   CHECK(!strcmp(b, "Score 42"));
  fmt_label(b, sizeof b, "Score ", 0);    CHECK(!strcmp(b, "Score 0"));
  fmt_label(b, sizeof b, "", -5);         CHECK(!strcmp(b, "-5"));
  fmt_label(b, sizeof b, "S ", 1234567);  CHECK(!strcmp(b, "S 1234567"));
  fmt_label(b, 6, "Score ", 99);          CHECK(!strcmp(b, "Score"));   /* truncated, still terminated */
  printf("test_fmt OK\n");
  return 0;
}
