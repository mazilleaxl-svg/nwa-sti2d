#ifndef FMT_H
#define FMT_H
/* buf = prefix + decimal v, truncated to cap-1 chars, always NUL-terminated. No libc needed. */
void fmt_label(char *buf, int cap, const char *prefix, int v);
#endif
