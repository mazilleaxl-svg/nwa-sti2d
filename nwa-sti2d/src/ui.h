#ifndef UI_H
#define UI_H
#include <stdbool.h>
#include <stdint.h>
/* Theme: light background, white cards, one blue accent (RGB565). */
#define COL_BG      0xF79E
#define COL_CARD    0xFFFF
#define COL_TEXT    0x18E3
#define COL_GRAY    0x8C72
#define COL_ACCENT  0x03DF
#define COL_TINT    0xE79F
#define COL_EMPTY   0xEF7D
#define COL_BAD     0xFBAE
#define COL_DARKSQ  0x9CD3
typedef enum { UI_NONE, UI_UP, UI_DOWN, UI_LEFT, UI_RIGHT, UI_OK, UI_BACK } UiKey;
void ui_clear(uint16_t color);
void ui_rect(int x, int y, int w, int h, uint16_t color);
void ui_card(int x, int y, int w, int h, uint16_t color); /* rounded corners */
void ui_text(const char *s, int x, int y, uint16_t fg, uint16_t bg, bool large);
void ui_text_center(const char *s, int cx, int y, uint16_t fg, uint16_t bg, bool large);
void ui_border(int x, int y, int w, int h, int t, uint16_t color);
UiKey ui_wait_key(void); /* blocks until a key is pressed (with repeat on arrows) */
#endif
