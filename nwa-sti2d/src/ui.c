#include "ui.h"
#include <string.h>
#include "eadk.h"

void ui_rect(int x, int y, int w, int h, uint16_t color) {
  if (w <= 0 || h <= 0) return;
  eadk_rect_t r = {(uint16_t)x, (uint16_t)y, (uint16_t)w, (uint16_t)h};
  eadk_display_push_rect_uniform(r, color);
}
void ui_clear(uint16_t color) { ui_rect(0, 0, 320, 240, color); }
void ui_card(int x, int y, int w, int h, uint16_t color) {
  ui_rect(x + 2, y, w - 4, h, color);
  ui_rect(x, y + 2, w, h - 4, color);
  ui_rect(x + 1, y + 1, w - 2, h - 2, color);
}
void ui_border(int x, int y, int w, int h, int t, uint16_t color) {
  ui_rect(x, y, w, t, color);
  ui_rect(x, y + h - t, w, t, color);
  ui_rect(x, y, t, h, color);
  ui_rect(x + w - t, y, t, h, color);
}
void ui_text(const char *s, int x, int y, uint16_t fg, uint16_t bg, bool large) {
  eadk_point_t p = {(uint16_t)x, (uint16_t)y};
  eadk_display_draw_string(s, p, large, fg, bg);
}
void ui_text_center(const char *s, int cx, int y, uint16_t fg, uint16_t bg, bool large) {
  int w = (int)strlen(s) * (large ? 10 : 7);
  ui_text(s, cx - w / 2, y, fg, bg, large);
}

UiKey ui_wait_key(void) {
  static eadk_keyboard_state_t prev;
  static bool started = false;
  static int held = 0;
  if (!started) { prev = eadk_keyboard_scan(); started = true; }
  for (;;) {
    eadk_keyboard_state_t s = eadk_keyboard_scan();
    eadk_keyboard_state_t pressed = s & ~prev;
    bool arrow_held = eadk_keyboard_key_down(s, eadk_key_up) || eadk_keyboard_key_down(s, eadk_key_down) ||
                      eadk_keyboard_key_down(s, eadk_key_left) || eadk_keyboard_key_down(s, eadk_key_right);
    held = (arrow_held && s == prev) ? held + 1 : 0;
    if (held > 10 && held % 3 == 0) pressed = s; /* key repeat on arrows */
    prev = s;
    if (eadk_keyboard_key_down(pressed, eadk_key_up)) return UI_UP;
    if (eadk_keyboard_key_down(pressed, eadk_key_down)) return UI_DOWN;
    if (eadk_keyboard_key_down(pressed, eadk_key_left)) return UI_LEFT;
    if (eadk_keyboard_key_down(pressed, eadk_key_right)) return UI_RIGHT;
    if (eadk_keyboard_key_down(pressed, eadk_key_ok)) return UI_OK;
    if (eadk_keyboard_key_down(pressed, eadk_key_back)) return UI_BACK;
    eadk_timing_msleep(20);
  }
}
