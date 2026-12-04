#include "search.h"
#include "content.h"

#define SEARCH_MAX_FICHES 512

static char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

static int contains(const char *hay, const char *tok, int len) {
  if (len == 0) return 1;
  for (; *hay; hay++) {
    int i = 0;
    while (i < len && hay[i] && lower(hay[i]) == tok[i]) i++;
    if (i == len) return 1;
  }
  return 0;
}

/* Score of one fiche for the whole query, or 0 if some token is missing. */
static int score_fiche(const Fiche *f, const char *q) {
  int total = 0, ntok = 0;
  while (*q) {
    while (*q == ' ') q++;
    if (!*q) break;
    char tok[40];
    int len = 0;
    while (q[len] && q[len] != ' ') len++;
    if (len > 39) len = 39;
    for (int i = 0; i < len; i++) tok[i] = lower(q[i]);
    tok[len] = 0;
    int s = 0;
    if (contains(f->title, tok, len)) s = 3;
    else if (contains(f->keywords, tok, len)) s = 2;
    else if (contains(f->body, tok, len)) s = 1;
    if (!s) return 0;
    total += s;
    ntok++;
    while (*q && *q != ' ') q++;
  }
  return ntok ? total : 0;
}

int search_query(const char *query, int *out_idx, int max_out) {
  static int scores[SEARCH_MAX_FICHES];
  if (!query || max_out <= 0) return 0;
  int n = FICHES_COUNT < SEARCH_MAX_FICHES ? FICHES_COUNT : SEARCH_MAX_FICHES;
  int found = 0;
  for (int i = 0; i < n; i++) {
    int s = score_fiche(&FICHES[i], query);
    if (!s) continue;
    /* insertion into the result list, stable: later fiches go after equal scores */
    int pos = found < max_out ? found : max_out;
    while (pos > 0 && scores[out_idx[pos - 1]] < s) {
      if (pos < max_out) out_idx[pos] = out_idx[pos - 1];
      pos--;
    }
    if (pos >= max_out) continue;
    scores[i] = s;
    out_idx[pos] = i;
    if (found < max_out) found++;
  }
  return found;
}
