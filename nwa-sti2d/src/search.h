#ifndef SEARCH_H
#define SEARCH_H
/* Writes up to max_out fiche indices, best match first. Returns how many. */
int search_query(const char *query, int *out_idx, int max_out);
#endif
