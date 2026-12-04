// needs: src/wrap.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wrap.h"
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); exit(1); } } while (0)
static char L[16][WRAP_MAX + 1];
static void wraps_on_words(void) {
  CHECK(wrap_text("abc def", 4, L, 16) == 2);
  CHECK(!strcmp(L[0], "abc") && !strcmp(L[1], "def"));
}
static void cuts_overlong_word(void) {
  CHECK(wrap_text("abcdefghij", 4, L, 16) == 3);
  CHECK(!strcmp(L[0], "abcd") && !strcmp(L[1], "efgh") && !strcmp(L[2], "ij"));
}
static void keeps_newlines_and_blank_lines(void) {
  CHECK(wrap_text("ab\n\ncd", 10, L, 16) == 3);
  CHECK(!strcmp(L[0], "ab") && !strcmp(L[1], "") && !strcmp(L[2], "cd"));
}
static void empty_text_has_no_lines(void) { CHECK(wrap_text("", 10, L, 16) == 0); }
static void respects_max_lines(void) { CHECK(wrap_text("a b c d e", 1, L, 3) == 3); }
int main(void) {
  wraps_on_words(); cuts_overlong_word(); keeps_newlines_and_blank_lines();
  empty_text_has_no_lines(); respects_max_lines();
  printf("test_wrap OK\n"); return 0;
}
