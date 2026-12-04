#ifndef WRAP_H
#define WRAP_H
#define WRAP_MAX 47
/* Splits text into lines of at most `width` (<= WRAP_MAX) chars. Returns line count. */
int wrap_text(const char *text, int width, char out[][WRAP_MAX + 1], int max_lines);
#endif
