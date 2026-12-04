#include "blockblast.h"
#include <string.h>

static const BBPiece PIECES[] = {
  {1, {{0,0}}},                                        /* 0 single */
  {5, {{0,0},{0,1},{0,2},{0,3},{0,4}}},                /* 1 bar 1x5 */
  {3, {{0,0},{1,0},{2,0}}},                            /* 2 vertical 3 */
  {4, {{0,0},{0,1},{1,0},{1,1}}},                      /* 3 square 2x2 */
  {9, {{0,0},{0,1},{0,2},{1,0},{1,1},{1,2},{2,0},{2,1},{2,2}}}, /* 4 square 3x3 */
  {3, {{0,0},{1,0},{1,1}}},                            /* 5 small L */
  {2, {{0,0},{0,1}}},                                  /* 6 horizontal 2 */
  {2, {{0,0},{1,0}}},                                  /* 7 vertical 2 */
  {3, {{0,0},{0,1},{0,2}}},                            /* 8 horizontal 3 */
  {5, {{0,0},{1,0},{2,0},{2,1},{2,2}}},                /* 9 big L */
};
#define NPIECES ((int)(sizeof PIECES / sizeof PIECES[0]))

void bb_init(BBState *s, uint32_t seed) {
  memset(s, 0, sizeof *s);
  s->rng = seed ? seed : 1u;
}
int bb_piece_count(void) { return NPIECES; }
const BBPiece *bb_piece(int piece) { return &PIECES[piece]; }

int bb_random_piece(BBState *s) {
  s->rng = s->rng * 1664525u + 1013904223u;
  return (int)((s->rng >> 16) % (uint32_t)NPIECES);
}

static bool fits(const BBState *s, int piece, int row, int col) {
  if (piece < 0 || piece >= NPIECES) return false;
  const BBPiece *p = &PIECES[piece];
  for (int i = 0; i < p->n; i++) {
    int r = row + p->cell[i][0], c = col + p->cell[i][1];
    if (r < 0 || r > 7 || c < 0 || c > 7 || s->cells[r][c]) return false;
  }
  return true;
}

int bb_place(BBState *s, int piece, int row, int col) {
  if (!fits(s, piece, row, col)) return -1;
  const BBPiece *p = &PIECES[piece];
  for (int i = 0; i < p->n; i++) s->cells[row + p->cell[i][0]][col + p->cell[i][1]] = 1;
  bool rowfull[8], colfull[8];
  int cleared = 0;
  for (int i = 0; i < 8; i++) {
    rowfull[i] = colfull[i] = true;
    for (int j = 0; j < 8; j++) {
      if (!s->cells[i][j]) rowfull[i] = false;
      if (!s->cells[j][i]) colfull[i] = false;
    }
    cleared += rowfull[i] + colfull[i];
  }
  for (int i = 0; i < 8; i++)
    for (int j = 0; j < 8; j++)
      if (rowfull[i] || colfull[j]) s->cells[i][j] = 0;
  s->score += p->n + cleared * cleared * 10;
  return cleared;
}

bool bb_game_over(const BBState *s, const int pieces[3]) {
  for (int k = 0; k < 3; k++)
    for (int r = 0; r < 8; r++)
      for (int c = 0; c < 8; c++)
        if (fits(s, pieces[k], r, c)) return false;
  return true;
}
