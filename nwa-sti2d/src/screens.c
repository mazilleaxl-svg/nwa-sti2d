#include "screens.h"
#include <string.h>
#include "content.h"
#include "game_blockblast.h"
#include "game_chess.h"
#include "search.h"
#include "ui.h"
#include "wrap.h"

#define MAX_ITEMS 520

static void title(const char *t) {
  ui_text(t, 20, 14, COL_TEXT, COL_BG, strlen(t) <= 28);
}

/* Vertical list. Returns the chosen index, or -1 on Back. */
static int menu(const char *head, const char *const *labels, int n, int start) {
  const int rows = 5, rh = 34;
  int sel = start, top = 0;
  for (;;) {
    if (sel < top) top = sel;
    if (sel >= top + rows) top = sel - rows + 1;
    ui_clear(COL_BG);
    title(head);
    for (int i = 0; i < rows && top + i < n; i++) {
      int y = 50 + i * rh;
      bool on = (top + i == sel);
      uint16_t bg = on ? COL_ACCENT : COL_CARD, fg = on ? COL_CARD : COL_TEXT;
      ui_card(16, y, 288, rh - 4, bg);
      ui_text(labels[top + i], 28, y + 7, fg, bg, strlen(labels[top + i]) <= 26);
    }
    if (top > 0) ui_text("^", 304, 36, COL_GRAY, COL_BG, false);
    if (top + rows < n) ui_text("v", 304, 224, COL_GRAY, COL_BG, false);
    UiKey k = ui_wait_key();
    if (k == UI_UP && sel > 0) sel--;
    else if (k == UI_DOWN && sel < n - 1) sel++;
    else if (k == UI_OK) return sel;
    else if (k == UI_BACK) return -1;
  }
}

void screen_fiche(int idx) {
  static char lines[100][WRAP_MAX + 1];
  const Fiche *f = &FICHES[idx];
  int n = wrap_text(f->body, 40, lines, 100);
  const int visible = 10;
  int top = 0;
  for (;;) {
    ui_clear(COL_BG);
    ui_text(f->title, 16, 8, COL_ACCENT, COL_BG, strlen(f->title) <= 28);
    ui_text(f->category, 16, 32, COL_GRAY, COL_BG, false);
    ui_card(10, 52, 300, 180, COL_CARD);
    for (int i = 0; i < visible && top + i < n; i++)
      ui_text(lines[top + i], 20, 58 + i * 17, COL_TEXT, COL_CARD, false);
    if (top > 0) ui_text("^", 298, 56, COL_GRAY, COL_CARD, false);
    if (top + visible < n) ui_text("v", 298, 212, COL_GRAY, COL_CARD, false);
    UiKey k = ui_wait_key();
    if (k == UI_UP && top > 0) top--;
    else if (k == UI_DOWN && top + visible < n) top++;
    else if (k == UI_BACK) return;
  }
}

static void screen_list(const char *cat) {
  static const char *labels[MAX_ITEMS];
  static int ids[MAX_ITEMS];
  int n = 0;
  for (int i = 0; i < FICHES_COUNT && n < MAX_ITEMS; i++)
    if (!strcmp(FICHES[i].category, cat)) { labels[n] = FICHES[i].title; ids[n++] = i; }
  int sel = 0;
  for (;;) {
    sel = menu(cat, labels, n, sel);
    if (sel < 0) return;
    screen_fiche(ids[sel]);
  }
}

static const char GRID[4][11] = {"abcdefghij", "klmnopqrst", "uvwxyz_<>", "0123456789"};
static const int GRID_LEN[4] = {10, 10, 9, 10};

void screen_search(void) {
  char q[25] = "";
  int ql = 0, gr = 0, gc = 0, rsel = 0, rtop = 0;
  bool in_results = false;
  int res[32];
  for (;;) {
    int nres = search_query(q, res, 32);
    if (rsel >= nres) rsel = nres ? nres - 1 : 0;
    if (rsel < rtop) rtop = rsel;
    if (rsel >= rtop + 4) rtop = rsel - 3;
    ui_clear(COL_BG);
    ui_card(10, 6, 300, 28, COL_CARD);
    ui_border(10, 6, 300, 28, 2, in_results ? COL_GRAY : COL_ACCENT);
    if (ql) ui_text(q, 20, 12, COL_TEXT, COL_CARD, true);
    else ui_text("Rechercher...", 20, 14, COL_GRAY, COL_CARD, false);
    for (int i = 0; i < 4 && rtop + i < nres; i++) {
      int y = 40 + i * 19;
      bool on = in_results && (rtop + i == rsel);
      uint16_t bg = on ? COL_ACCENT : COL_CARD, fg = on ? COL_CARD : COL_TEXT;
      ui_card(10, y, 300, 17, bg);
      ui_text(FICHES[res[rtop + i]].title, 18, y + 1, fg, bg, false);
    }
    if (ql && nres == 0) ui_text("Aucun resultat", 18, 60, COL_GRAY, COL_BG, false);
    for (int r = 0; r < 4; r++)
      for (int c = 0; c < GRID_LEN[r]; c++) {
        int x = 20 + c * 28, y = 124 + r * 27;
        bool on = !in_results && r == gr && c == gc;
        uint16_t bg = on ? COL_ACCENT : COL_CARD, fg = on ? COL_CARD : COL_TEXT;
        ui_card(x, y, 25, 24, bg);
        char s[2] = {GRID[r][c], 0};
        ui_text(s, x + 9, y + 3, fg, bg, true);
      }
    UiKey k = ui_wait_key();
    if (in_results) {
      if (k == UI_UP && rsel > 0) rsel--;
      else if (k == UI_DOWN && rsel < nres - 1) rsel++;
      else if (k == UI_OK && nres > 0) screen_fiche(res[rsel]);
      else if (k == UI_BACK) in_results = false;
    } else {
      if (k == UI_LEFT && gc > 0) gc--;
      else if (k == UI_RIGHT && gc < GRID_LEN[gr] - 1) gc++;
      else if (k == UI_UP && gr > 0) { gr--; }
      else if (k == UI_DOWN && gr < 3) { gr++; }
      else if (k == UI_BACK) return;
      else if (k == UI_OK) {
        char c = GRID[gr][gc];
        if (c == '<') { if (ql > 0) q[--ql] = 0; }
        else if (c == '>') { if (nres > 0) { in_results = true; rsel = 0; rtop = 0; } }
        else if (ql < 24) { q[ql++] = (c == '_') ? ' ' : c; q[ql] = 0; }
      }
      if (gc >= GRID_LEN[gr]) gc = GRID_LEN[gr] - 1;
    }
  }
}

void screen_games(void) {
  static const char *const labels[] = {"Block Blast", "Echecs"};
  int sel = 0;
  for (;;) {
    sel = menu("Jeux", labels, 2, sel);
    if (sel < 0) return;
    if (sel == 0) game_blockblast_run();
    else game_chess_run();
  }
}

void screen_home(void) {
  static const char *labels[20];
  const char *cats[16];
  int ncat = 0;
  for (int i = 0; i < FICHES_COUNT && ncat < 16; i++) {
    bool seen = false;
    for (int j = 0; j < ncat; j++) if (!strcmp(cats[j], FICHES[i].category)) seen = true;
    if (!seen) cats[ncat++] = FICHES[i].category;
  }
  int n = 0;
  labels[n++] = "Rechercher";
  for (int j = 0; j < ncat; j++) labels[n++] = cats[j];
  labels[n++] = "Jeux";
  int sel = 0;
  for (;;) {
    sel = menu("Fiches", labels, n, sel);
    if (sel < 0) return;
    if (sel == 0) screen_search();
    else if (sel == n - 1) screen_games();
    else screen_list(cats[sel - 1]);
  }
}
