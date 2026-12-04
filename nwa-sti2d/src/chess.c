#include "chess.h"
#include <string.h>

static const int DIRS[8][2] = {{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}}; /* dr, df */
static const int KNIGHT[8][2] = {{1,2},{2,1},{2,-1},{1,-2},{-1,-2},{-2,-1},{-2,1},{-1,2}};

static int sgn(int side) { return side ? -1 : 1; }
static bool mine(int8_t p, int side) { return side ? p < 0 : p > 0; }
static bool theirs(int8_t p, int side) { return side ? p > 0 : p < 0; }
static int absp(int8_t p) { return p < 0 ? -p : p; }

void chess_init(ChessState *s) {
  chess_from_fen(s, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
}

bool chess_from_fen(ChessState *s, const char *fen) {
  memset(s, 0, sizeof *s);
  s->ep = -1;
  int rank = 7, file = 0;
  const char *p = fen;
  for (; *p && *p != ' '; p++) {
    char c = *p;
    if (c == '/') { rank--; file = 0; }
    else if (c >= '1' && c <= '8') file += c - '0';
    else {
      static const char *LET = "pnbrqk";
      char lc = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
      const char *q = strchr(LET, lc);
      if (!q || rank < 0 || file > 7) return false;
      int t = (int)(q - LET) + 1;
      s->board[rank * 8 + file++] = (int8_t)((c >= 'A' && c <= 'Z') ? t : -t);
    }
  }
  if (*p++ != ' ') return false;
  s->side = (*p == 'b');
  p++;
  if (*p == ' ') p++;
  for (; *p && *p != ' '; p++) {
    if (*p == 'K') s->flags |= 1;
    else if (*p == 'Q') s->flags |= 2;
    else if (*p == 'k') s->flags |= 4;
    else if (*p == 'q') s->flags |= 8;
  }
  if (*p == ' ') p++;
  if (p[0] >= 'a' && p[0] <= 'h' && p[1] >= '1' && p[1] <= '8') s->ep = (int8_t)((p[1] - '1') * 8 + (p[0] - 'a'));
  return true;
}

/* Is square sq attacked by pieces of side `by`? */
static bool attacked(const ChessState *s, int sq, int by) {
  int r = sq / 8, f = sq % 8;
  int pd = by ? 1 : -1; /* attacking pawn sits one rank behind its direction of travel */
  for (int df = -1; df <= 1; df += 2) {
    int rr = r + pd, ff = f + df;
    if (rr >= 0 && rr < 8 && ff >= 0 && ff < 8) {
      int8_t p = s->board[rr * 8 + ff];
      if (mine(p, by) && absp(p) == 1) return true;
    }
  }
  for (int i = 0; i < 8; i++) {
    int rr = r + KNIGHT[i][0], ff = f + KNIGHT[i][1];
    if (rr >= 0 && rr < 8 && ff >= 0 && ff < 8) {
      int8_t p = s->board[rr * 8 + ff];
      if (mine(p, by) && absp(p) == 2) return true;
    }
    rr = r + DIRS[i][0]; ff = f + DIRS[i][1];
    if (rr >= 0 && rr < 8 && ff >= 0 && ff < 8) {
      int8_t p = s->board[rr * 8 + ff];
      if (mine(p, by) && absp(p) == 6) return true;
    }
  }
  for (int i = 0; i < 8; i++) {
    bool diag = (i & 1);
    int rr = r + DIRS[i][0], ff = f + DIRS[i][1];
    while (rr >= 0 && rr < 8 && ff >= 0 && ff < 8) {
      int8_t p = s->board[rr * 8 + ff];
      if (p) {
        int t = absp(p);
        if (mine(p, by) && (t == 5 || (diag ? t == 3 : t == 4))) return true;
        break;
      }
      rr += DIRS[i][0]; ff += DIRS[i][1];
    }
  }
  return false;
}

static int find_king(const ChessState *s, int side) {
  for (int i = 0; i < 64; i++) if (s->board[i] == sgn(side) * 6) return i;
  return -1;
}

static bool in_check(const ChessState *s, int side) {
  int k = find_king(s, side);
  return k >= 0 && attacked(s, k, !side);
}

static int add(Move *out, int n, int from, int to, int promo) {
  out[n].from = (uint8_t)from; out[n].to = (uint8_t)to; out[n].promo = (uint8_t)promo;
  return n + 1;
}

static int pseudo(const ChessState *s, Move *out) {
  int n = 0, side = s->side;
  for (int sq = 0; sq < 64; sq++) {
    int8_t p = s->board[sq];
    if (!mine(p, side)) continue;
    int t = absp(p), r = sq / 8, f = sq % 8;
    if (t == 1) {
      int d = sgn(side), r1 = r + d;
      if (r1 < 0 || r1 > 7) continue;
      bool promo = (r1 == 0 || r1 == 7);
      if (!s->board[r1 * 8 + f]) {
        if (promo) for (int pr = 2; pr <= 5; pr++) n = add(out, n, sq, r1 * 8 + f, pr);
        else {
          n = add(out, n, sq, r1 * 8 + f, 0);
          int start = side ? 6 : 1;
          if (r == start && !s->board[(r + 2 * d) * 8 + f]) n = add(out, n, sq, (r + 2 * d) * 8 + f, 0);
        }
      }
      for (int df = -1; df <= 1; df += 2) {
        int ff = f + df;
        if (ff < 0 || ff > 7) continue;
        int to = r1 * 8 + ff;
        if (theirs(s->board[to], side) || (s->ep == to && !s->board[to])) {
          if (promo) for (int pr = 2; pr <= 5; pr++) n = add(out, n, sq, to, pr);
          else n = add(out, n, sq, to, 0);
        }
      }
    } else if (t == 2 || t == 6) {
      for (int i = 0; i < 8; i++) {
        int rr = r + (t == 2 ? KNIGHT[i][0] : DIRS[i][0]);
        int ff = f + (t == 2 ? KNIGHT[i][1] : DIRS[i][1]);
        if (rr < 0 || rr > 7 || ff < 0 || ff > 7) continue;
        int to = rr * 8 + ff;
        if (!mine(s->board[to], side)) n = add(out, n, sq, to, 0);
      }
      if (t == 6) {
        int home = side ? 60 : 4;
        int kf = side ? 4 : 1, qf = side ? 8 : 2;
        if (sq == home && !attacked(s, home, !side)) {
          if ((s->flags & kf) && s->board[home + 3] == sgn(side) * 4 && !s->board[home + 1] && !s->board[home + 2]
              && !attacked(s, home + 1, !side) && !attacked(s, home + 2, !side))
            n = add(out, n, sq, home + 2, 0);
          if ((s->flags & qf) && s->board[home - 4] == sgn(side) * 4 && !s->board[home - 1] && !s->board[home - 2]
              && !s->board[home - 3] && !attacked(s, home - 1, !side) && !attacked(s, home - 2, !side))
            n = add(out, n, sq, home - 2, 0);
        }
      }
    } else {
      for (int i = 0; i < 8; i++) {
        bool diag = (i & 1);
        if (t == 3 && !diag) continue;
        if (t == 4 && diag) continue;
        int rr = r + DIRS[i][0], ff = f + DIRS[i][1];
        while (rr >= 0 && rr < 8 && ff >= 0 && ff < 8) {
          int to = rr * 8 + ff;
          if (mine(s->board[to], side)) break;
          n = add(out, n, sq, to, 0);
          if (s->board[to]) break;
          rr += DIRS[i][0]; ff += DIRS[i][1];
        }
      }
    }
  }
  return n;
}

static void apply_raw(ChessState *s, Move m) {
  int side = s->side, from = m.from, to = m.to;
  int8_t p = s->board[from];
  int t = absp(p);
  int8_t captured = s->board[to];
  s->board[to] = p;
  s->board[from] = 0;
  if (t == 1 && to == s->ep && !captured && (from % 8) != (to % 8)) s->board[to - sgn(side) * 8] = 0;
  if (m.promo) s->board[to] = (int8_t)(sgn(side) * m.promo);
  if (t == 6 && (to - from == 2 || from - to == 2)) {
    if (to > from) { s->board[from + 1] = s->board[from + 3]; s->board[from + 3] = 0; }
    else { s->board[from - 1] = s->board[from - 4]; s->board[from - 4] = 0; }
  }
  if (t == 6) s->flags &= (uint8_t)(side ? ~(4 | 8) : ~(1 | 2));
  if (from == 0 || to == 0) s->flags &= (uint8_t)~2;
  if (from == 7 || to == 7) s->flags &= (uint8_t)~1;
  if (from == 56 || to == 56) s->flags &= (uint8_t)~8;
  if (from == 63 || to == 63) s->flags &= (uint8_t)~4;
  s->ep = -1;
  if (t == 1 && (to - from == 16 || from - to == 16)) s->ep = (int8_t)((from + to) / 2);
  s->side = (uint8_t)!side;
}

int chess_legal_moves(const ChessState *s, Move *out) {
  Move tmp[256];
  int n = pseudo(s, tmp), k = 0;
  for (int i = 0; i < n; i++) {
    ChessState c = *s;
    apply_raw(&c, tmp[i]);
    if (!in_check(&c, s->side)) out[k++] = tmp[i];
  }
  return k;
}

bool chess_apply(ChessState *s, Move m) {
  Move legal[256];
  int n = chess_legal_moves(s, legal);
  for (int i = 0; i < n; i++) {
    bool promo_ok = legal[i].promo == m.promo || (legal[i].promo == 5 && m.promo == 0);
    if (legal[i].from == m.from && legal[i].to == m.to && promo_ok) {
      apply_raw(s, legal[i]);
      return true;
    }
  }
  return false;
}

ChessStatus chess_status(const ChessState *s) {
  Move m[256];
  int n = chess_legal_moves(s, m);
  bool chk = in_check(s, s->side);
  if (n == 0) return chk ? CH_MATE : CH_STALEMATE;
  return chk ? CH_CHECK : CH_PLAY;
}

long chess_perft(const ChessState *s, int depth) {
  if (depth == 0) return 1;
  Move m[256];
  int n = chess_legal_moves(s, m);
  if (depth == 1) return n;
  long total = 0;
  for (int i = 0; i < n; i++) {
    ChessState c = *s;
    apply_raw(&c, m[i]);
    total += chess_perft(&c, depth - 1);
  }
  return total;
}
