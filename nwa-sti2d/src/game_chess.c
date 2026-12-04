#include "game_chess.h"
#include "chess.h"
#include "ui.h"

#define BX 12
#define BY 16
#define SQ 26

static bool own(const ChessState *s, int sq) {
  return s->side ? s->board[sq] < 0 : s->board[sq] > 0;
}

static void draw(const ChessState *s, int cur, int sel, ChessStatus st) {
  Move legal[256];
  int n = chess_legal_moves(s, legal);
  ui_clear(COL_BG);
  for (int rank = 7; rank >= 0; rank--)
    for (int file = 0; file < 8; file++) {
      int sq = rank * 8 + file;
      int x = BX + file * SQ, y = BY + (7 - rank) * SQ;
      uint16_t bg = ((rank + file) % 2 == 0) ? COL_DARKSQ : COL_EMPTY;
      if (sq == sel) bg = COL_TINT;
      ui_rect(x, y, SQ, SQ, bg);
      int8_t p = s->board[sq];
      if (p) {
        bool white = p > 0;
        uint16_t pbg = white ? COL_CARD : COL_TEXT, pfg = white ? COL_TEXT : COL_CARD;
        ui_card(x + 3, y + 3, SQ - 6, SQ - 6, pbg);
        char c[2] = {" PNBRQK"[p < 0 ? -p : p], 0};
        ui_text(c, x + 8, y + 4, pfg, pbg, true);
      }
      if (sel >= 0)
        for (int i = 0; i < n; i++)
          if (legal[i].from == sel && legal[i].to == sq) ui_card(x + 9, y + 9, 8, 8, COL_ACCENT);
    }
  int cx = BX + (cur % 8) * SQ, cy = BY + (7 - cur / 8) * SQ;
  ui_border(cx, cy, SQ, SQ, 3, COL_ACCENT);
  ui_card(228, 16, 84, 90, COL_CARD);
  ui_text("Au tour", 238, 24, COL_GRAY, COL_CARD, false);
  ui_text(s->side ? "des Noirs" : "des Blancs", 238, 42, COL_TEXT, COL_CARD, false);
  if (st == CH_CHECK) ui_text("Echec !", 238, 66, COL_ACCENT, COL_CARD, false);
  if (st == CH_MATE) ui_text("Echec et mat", 232, 66, COL_ACCENT, COL_CARD, false);
  if (st == CH_STALEMATE) ui_text("Pat : nulle", 236, 66, COL_ACCENT, COL_CARD, false);
}

void game_chess_run(void) {
  ChessState s;
  chess_init(&s);
  int cur = 12, sel = -1;
  ChessStatus st = CH_PLAY;
  for (;;) {
    draw(&s, cur, sel, st);
    bool over = (st == CH_MATE || st == CH_STALEMATE);
    UiKey k = ui_wait_key();
    if (over) {
      if (k == UI_BACK) return;
      if (k == UI_OK) { chess_init(&s); sel = -1; st = CH_PLAY; cur = 12; }
      continue;
    }
    if (k == UI_LEFT && cur % 8 > 0) cur--;
    else if (k == UI_RIGHT && cur % 8 < 7) cur++;
    else if (k == UI_UP && cur < 56) cur += 8;
    else if (k == UI_DOWN && cur >= 8) cur -= 8;
    else if (k == UI_BACK) { if (sel >= 0) sel = -1; else return; }
    else if (k == UI_OK) {
      if (sel >= 0) {
        Move m = {(uint8_t)sel, (uint8_t)cur, 0}; /* promotion: queen */
        if (chess_apply(&s, m)) { sel = -1; st = chess_status(&s); }
        else sel = own(&s, cur) ? cur : -1;
      } else if (own(&s, cur)) sel = cur;
    }
  }
}
