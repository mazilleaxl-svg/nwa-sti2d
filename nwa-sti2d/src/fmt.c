#include "fmt.h"

void fmt_label(char *buf, int cap, const char *prefix, int v) {
  int n = 0;
  if (cap <= 0) return;
  for (; *prefix && n < cap - 1; prefix++) buf[n++] = *prefix;
  char tmp[12];
  int t = 0;
  unsigned u = v < 0 ? 0u - (unsigned)v : (unsigned)v;
  do { tmp[t++] = (char)('0' + u % 10); u /= 10; } while (u);
  if (v < 0 && n < cap - 1) buf[n++] = '-';
  while (t && n < cap - 1) buf[n++] = tmp[--t];
  buf[n] = 0;
}
