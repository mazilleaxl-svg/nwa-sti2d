#include "game_blockblast.h"
#include "fmt.h"
#include "blockblast.h"
#include "eadk.h"
#include "ui.h"

#define GX 12
#define GY 22
#define CELL 24

static void refill(BBState *s, int pieces[3]) {
  for (int k = 0; k < 3; k++) pieces[k] = bb_random_piece(s);
}
static bool all_used(const int pieces[3]) { return pieces[0] < 0 && pieces[1] < 0 && pieces[2] < 0; }
static int next_available(const int pieces[3], int from, int dir) {
  for (int i = 1; i <= 3; i++) {
    int k = ((from + dir * i) % 3 + 3) % 3;
    if (pieces[k] >= 0) return k;
  }
  return from;
}

static void draw(const BBState *s, const int pieces[3], int cr, int cc, int cur, bool in_tray) {
  ui_clear(COL_BG);
  char buf[24];
  fmt_label(buf, (int)sizeof buf, "Score ", s->score);
  ui_text(buf, 12, 2, COL_TEXT, COL_BG, false);
  ui_card(GX - 4, GY - 4, 8 * CELL + 8, 8 * CELL + 8, COL_CARD);
  for (int r = 0; r < 8; r++)
    for (int c = 0; c < 8; c++)
      ui_card(GX + c * CELL + 1, GY + r * CELL + 1, CELL - 2, CELL - 2, s->cells[r][c] ? COL_ACCENT : COL_EMPTY);
  if (!in_tray && pieces[cur] >= 0) {
    BBState t = *s;
    uint16_t col = bb_place(&t, pieces[cur], cr, cc) >= 0 ? COL_TINT : COL_BAD;
    const BBPiece *p = bb_piece(pieces[cur]);
    for (int i = 0; i < p->n; i++) {
      int r = cr + p->cell[i][0], c = cc + p->cell[i][1];
      if (r < 0 || r > 7 || c < 0 || c > 7) continue;
      ui_border(GX + c * CELL + 1, GY + r * CELL + 1, CELL - 2, CELL - 2, 3, col == COL_TINT ? COL_ACCENT : COL_BAD);
    }
  }
  for (int k = 0; k < 3; k++) {
    int y = GY - 4 + k * 66;
    ui_card(226, y, 86, 62, COL_CARD);
    if (k == cur) ui_border(226, y, 86, 62, 2, in_tray ? COL_ACCENT : COL_GRAY);
    if (pieces[k] < 0) continue;
    const BBPiece *p = bb_piece(pieces[k]);
    for (int i = 0; i < p->n; i++)
      ui_card(234 + p->cell[i][1] * 14, y + 8 + p->cell[i][0] * 14, 12, 12, COL_ACCENT);
  }
}

void game_blockblast_run(void) {
  BBState s;
  int pieces[3];
  bb_init(&s, eadk_random());
  refill(&s, pieces);
  int cr = 3, cc = 3, cur = 0;
  bool in_tray = false;
  for (;;) {
    draw(&s, pieces, cr, cc, cur, in_tray);
    bool over = bb_game_over(&s, pieces);
    if (over) {
      ui_card(40, 80, 240, 80, COL_CARD);
      ui_border(40, 80, 240, 80, 2, COL_ACCENT);
      ui_text_center("Partie finie", 160, 92, COL_TEXT, COL_CARD, true);
      char buf[24];
      fmt_label(buf, (int)sizeof buf, "Score ", s.score);
      ui_text_center(buf, 160, 118, COL_ACCENT, COL_CARD, false);
      ui_text_center("OK: rejouer   Retour: quitter", 160, 138, COL_GRAY, COL_CARD, false);
      UiKey k = ui_wait_key();
      if (k == UI_BACK) return;
      if (k == UI_OK) { bb_init(&s, eadk_random()); refill(&s, pieces); cur = 0; in_tray = false; }
      continue;
    }
    UiKey k = ui_wait_key();
    if (in_tray) {
      if (k == UI_UP) cur = next_available(pieces, cur, -1);
      else if (k == UI_DOWN) cur = next_available(pieces, cur, 1);
      else if (k == UI_LEFT || k == UI_OK || k == UI_BACK) in_tray = false;
    } else {
      if (k == UI_LEFT && cc > 0) cc--;
      else if (k == UI_RIGHT) { if (cc < 7) cc++; else in_tray = true; }
      else if (k == UI_UP && cr > 0) cr--;
      else if (k == UI_DOWN && cr < 7) cr++;
      else if (k == UI_BACK) return;
      else if (k == UI_OK && pieces[cur] >= 0) {
        if (bb_place(&s, pieces[cur], cr, cc) >= 0) {
          pieces[cur] = -1;
          if (all_used(pieces)) refill(&s, pieces);
          if (pieces[cur] < 0) cur = next_available(pieces, cur, 1);
        }
      }
    }
  }
}
