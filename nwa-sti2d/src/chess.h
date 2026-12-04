#ifndef CHESS_H
#define CHESS_H
#include <stdbool.h>
#include <stdint.h>
/* Squares: index = rank*8 + file, a1 = 0, h8 = 63.
 * Pieces: 1 P, 2 N, 3 B, 4 R, 5 Q, 6 K; white positive, black negative, 0 empty.
 * flags: castling rights, 1 = white K, 2 = white Q, 4 = black k, 8 = black q.
 * ep: en-passant target square or -1. side: 0 white to move, 1 black. */
typedef struct { int8_t board[64]; uint8_t flags; int8_t ep; uint8_t side; } ChessState;
typedef struct { uint8_t from, to, promo; } Move; /* promo = 2..5 (N,B,R,Q) or 0 */
typedef enum { CH_PLAY, CH_CHECK, CH_MATE, CH_STALEMATE } ChessStatus;
void chess_init(ChessState *s);
bool chess_from_fen(ChessState *s, const char *fen);
int chess_legal_moves(const ChessState *s, Move *out); /* out must hold 256 */
bool chess_apply(ChessState *s, Move m);               /* false if illegal */
ChessStatus chess_status(const ChessState *s);
long chess_perft(const ChessState *s, int depth);
#endif
