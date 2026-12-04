// needs: src/chess.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chess.h"
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); exit(1); } } while (0)

static long perft_fen(const char *fen, int depth) {
  ChessState s; CHECK(chess_from_fen(&s, fen));
  return chess_perft(&s, depth);
}
#define START "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
#define KIWI  "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"
#define POS3  "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1"
#define POS4  "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1"

static void perft_start(void) {
  CHECK(perft_fen(START, 1) == 20);
  CHECK(perft_fen(START, 2) == 400);
  CHECK(perft_fen(START, 3) == 8902);
  CHECK(perft_fen(START, 4) == 197281);
}
static void perft_kiwipete_castling_and_pins(void) {
  CHECK(perft_fen(KIWI, 1) == 48);
  CHECK(perft_fen(KIWI, 2) == 2039);
  CHECK(perft_fen(KIWI, 3) == 97862);
}
static void perft_en_passant_position(void) {
  CHECK(perft_fen(POS3, 1) == 14);
  CHECK(perft_fen(POS3, 2) == 191);
  CHECK(perft_fen(POS3, 3) == 2812);
}
static void perft_promotions_position(void) {
  CHECK(perft_fen(POS4, 1) == 6);
  CHECK(perft_fen(POS4, 2) == 264);
  CHECK(perft_fen(POS4, 3) == 9467);
}
static void status_mate_and_stalemate(void) {
  ChessState s;
  CHECK(chess_from_fen(&s, "r1bqkb1r/pppp1Qpp/2n2n2/4p3/2B1P3/8/PPPP1PPP/RNB1K1NR b KQkq - 0 4"));
  CHECK(chess_status(&s) == CH_MATE);
  CHECK(chess_from_fen(&s, "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));
  CHECK(chess_status(&s) == CH_STALEMATE);
  CHECK(chess_from_fen(&s, "4k3/8/8/8/8/8/4q3/4K3 w - - 0 1"));
  CHECK(chess_status(&s) == CH_CHECK);
  chess_init(&s);
  CHECK(chess_status(&s) == CH_PLAY);
}
static void apply_rejects_illegal_accepts_legal(void) {
  ChessState s; chess_init(&s);
  Move bad = {12, 36, 0};   /* e2 -> e5 */
  CHECK(!chess_apply(&s, bad));
  Move ok = {12, 28, 0};    /* e2 -> e4 */
  CHECK(chess_apply(&s, ok));
  CHECK(s.side == 1);
}
static void castling_through_attacked_square_forbidden(void) {
  ChessState s;
  /* black rook on f8 attacks f1: white may not castle kingside */
  CHECK(chess_from_fen(&s, "5r1k/8/8/8/8/8/8/4K2R w K - 0 1"));
  Move m[256]; int n = chess_legal_moves(&s, m);
  for (int i = 0; i < n; i++) CHECK(!(m[i].from == 4 && m[i].to == 6));
}
int main(void) {
  perft_start();
  perft_kiwipete_castling_and_pins();
  perft_en_passant_position();
  perft_promotions_position();
  status_mate_and_stalemate();
  apply_rejects_illegal_accepts_legal();
  castling_through_attacked_square_forbidden();
  printf("test_chess OK\n");
  return 0;
}
