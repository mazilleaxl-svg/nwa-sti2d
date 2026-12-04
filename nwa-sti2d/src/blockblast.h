#ifndef BLOCKBLAST_H
#define BLOCKBLAST_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint8_t cells[8][8]; int score; uint32_t rng; } BBState;
typedef struct { int n; int8_t cell[9][2]; } BBPiece; /* cell = {row, col} offsets */
/* piece 0 = single cell, piece 1 = horizontal 1x5 bar */
void bb_init(BBState *s, uint32_t seed);
int bb_piece_count(void);
const BBPiece *bb_piece(int piece);
int bb_random_piece(BBState *s);
/* Returns rows+columns cleared (>=0), or -1 if the placement is refused. */
int bb_place(BBState *s, int piece, int row, int col);
bool bb_game_over(const BBState *s, const int pieces[3]);
#endif
