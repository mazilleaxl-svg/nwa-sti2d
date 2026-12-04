// needs: src/search.c
#include <stdio.h>
#include <stdlib.h>
#include "content.h"
#include "search.h"

const Fiche FICHES[] = {
  {"Maths", "Derivee usuelle", "derivee, derivation", "(x^2)' = 2x"},
  {"Physique", "Loi d'Ohm", "ohm, resistance", "U = R x I"},
  {"SIN", "Binaire", "base 2, numeration", "Un octet = 8 bits, derive de base 2"},
};
const int FICHES_COUNT = 3;

#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); exit(1); } } while (0)

static void empty_query_returns_zero(void) {
  int out[8];
  CHECK(search_query("", out, 8) == 0);
  CHECK(search_query("   ", out, 8) == 0);
  CHECK(search_query(NULL, out, 8) == 0);
}
static void case_insensitive(void) {
  int out[8];
  CHECK(search_query("OHM", out, 8) == 1 && out[0] == 1);
}
static void partial_word_and_title_ranks_first(void) {
  int out[8];
  CHECK(search_query("deriv", out, 8) == 2);
  CHECK(out[0] == 0 && out[1] == 2);
}
static void multiple_tokens_all_required(void) {
  int out[8];
  CHECK(search_query("ohm resistance", out, 8) == 1 && out[0] == 1);
  CHECK(search_query("ohm binaire", out, 8) == 0);
}
static void respects_max_out(void) {
  int out[8];
  CHECK(search_query("deriv", out, 1) == 1 && out[0] == 0);
  CHECK(search_query("deriv", out, 0) == 0);
}
int main(void) {
  empty_query_returns_zero();
  case_insensitive();
  partial_word_and_title_ranks_first();
  multiple_tokens_all_required();
  respects_max_out();
  printf("test_search OK\n");
  return 0;
}
