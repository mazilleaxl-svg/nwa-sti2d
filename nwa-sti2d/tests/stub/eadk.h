/* Host stub of the NumWorks EADK API, ONLY for `make check-ui` (type/syntax check).
 * The real eadk.h comes from nwlink at device build time. */
#ifndef EADK_STUB_H
#define EADK_STUB_H
#include <stdbool.h>
#include <stdint.h>
typedef uint16_t eadk_color_t;
typedef struct { uint16_t x, y; } eadk_point_t;
typedef struct { uint16_t x, y, width, height; } eadk_rect_t;
typedef uint64_t eadk_keyboard_state_t;
typedef enum { eadk_key_left = 0, eadk_key_up, eadk_key_down, eadk_key_right, eadk_key_ok, eadk_key_back } eadk_key_t;
eadk_keyboard_state_t eadk_keyboard_scan(void);
static inline bool eadk_keyboard_key_down(eadk_keyboard_state_t s, eadk_key_t k) { return (s >> k) & 1; }
void eadk_display_push_rect_uniform(eadk_rect_t rect, eadk_color_t color);
void eadk_display_draw_string(const char *text, eadk_point_t point, bool large_font, eadk_color_t fg, eadk_color_t bg);
void eadk_timing_msleep(uint32_t ms);
uint32_t eadk_random(void);
#endif
