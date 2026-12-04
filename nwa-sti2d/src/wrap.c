#include "wrap.h"

static int push(char out[][WRAP_MAX + 1], int n, int max, const char *s, int len) {
  if (n >= max) return n;
  for (int i = 0; i < len; i++) out[n][i] = s[i];
  out[n][len] = 0;
  return n + 1;
}

int wrap_text(const char *text, int width, char out[][WRAP_MAX + 1], int max_lines) {
  int n = 0;
  if (width < 1) width = 1;
  if (width > WRAP_MAX) width = WRAP_MAX;
  if (!*text) return 0;
  const char *p = text;
  for (;;) {
    const char *end = p;
    while (*end && *end != '\n') end++;
    /* one paragraph [p, end) */
    char cur[WRAP_MAX + 1]; int cl = 0;
    const char *w = p;
    int any = 0;
    while (w < end) {
      while (w < end && *w == ' ') w++;
      if (w >= end) break;
      const char *we = w;
      while (we < end && *we != ' ') we++;
      int wl = (int)(we - w);
      while (wl > width) {            /* cut an overlong word */
        if (cl) { n = push(out, n, max_lines, cur, cl); cl = 0; }
        n = push(out, n, max_lines, w, width);
        w += width; wl -= width; any = 1;
      }
      if (cl && cl + 1 + wl > width) { n = push(out, n, max_lines, cur, cl); cl = 0; }
      if (cl) cur[cl++] = ' ';
      for (int i = 0; i < wl; i++) cur[cl++] = w[i];
      w = we; any = 1;
    }
    if (cl) n = push(out, n, max_lines, cur, cl);
    else if (!any) n = push(out, n, max_lines, "", 0);
    if (!*end) break;
    p = end + 1;
  }
  return n;
}
