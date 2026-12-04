// needs: src/blockblast.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "blockblast.h"
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); exit(1); } } while (0)

/* piece 0 is always the single cell, piece 1 the horizontal 1x5 bar (see blockblast.h) */
static void place_outside_grid_rejected(void) {
  BBState s; bb_init(&s, 1);
  CHECK(bb_place(&s, 1, 0, 4) == -1);   /* 1x5 bar at col 4 overflows */
  CHECK(bb_place(&s, 0, 8, 0) == -1);
  CHECK(bb_place(&s, 0, -1, 0) == -1);
}
static void place_on_occupied_rejected(void) {
  BBState s; bb_init(&s, 1);
  CHECK(bb_place(&s, 0, 3, 3) == 0);
  CHECK(bb_place(&s, 0, 3, 3) == -1);
}
static void full_row_is_cleared_and_scores(void) {
  BBState s; bb_init(&s, 1);
  for (int c = 0; c < 7; c++) CHECK(bb_place(&s, 0, 2, c) == 0);
  CHECK(bb_place(&s, 0, 2, 7) == 1);
  for (int c = 0; c < 8; c++) CHECK(s.cells[2][c] == 0);
  CHECK(s.score > 0);
}
static void full_column_is_cleared(void) {
  BBState s; bb_init(&s, 1);
  for (int r = 0; r < 7; r++) CHECK(bb_place(&s, 0, r, 5) == 0);
  CHECK(bb_place(&s, 0, 7, 5) == 1);
  for (int r = 0; r < 8; r++) CHECK(s.cells[r][5] == 0);
}
static void game_over_when_no_piece_fits(void) {
  BBState s; bb_init(&s, 1);
  CHECK(!bb_game_over(&s, (int[]){0, 0, 0}));
  memset(s.cells, 1, sizeof s.cells);
  s.cells[0][0] = 0;                       /* one hole: single cell fits */
  CHECK(!bb_game_over(&s, (int[]){0, 1, 1}));
  CHECK(bb_game_over(&s, (int[]){1, 1, 1}));  /* only bars: nothing fits */
}
int main(void) {
  place_outside_grid_rejected();
  place_on_occupied_rejected();
  full_row_is_cleared_and_scores();
  full_column_is_cleared();
  game_over_when_no_piece_fits();
  printf("test_blockblast OK\n");
  return 0;
}
