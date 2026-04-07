#include "chess.h"

/* ------------------------------------------------------------------ */
/*  sq_attacked – true if square `s` is attacked by any piece of       */
/*  colour `by` in the given game state.                                */
/* ------------------------------------------------------------------ */

bool sq_attacked(const Game *g, Sq s, Color by)
{
    int i;

    /* Knight */
    static const int KN[8][2] = {
        {-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}
    };
    for (i = 0; i < 8; i++) {
        Sq t = SQ(s.r + KN[i][0], s.f + KN[i][1]);
        if (SQ_OK(t) && g->b[t.r][t.f].type == KNIGHT
                     && g->b[t.r][t.f].color == by)
            return true;
    }

    /* King */
    static const int KG[8][2] = {
        {-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}
    };
    for (i = 0; i < 8; i++) {
        Sq t = SQ(s.r + KG[i][0], s.f + KG[i][1]);
        if (SQ_OK(t) && g->b[t.r][t.f].type == KING
                     && g->b[t.r][t.f].color == by)
            return true;
    }

    /* Pawn: white pawns attack forward (+rank), black attack backward (-rank) */
    {
        int pdir = (by == WHITE) ? 1 : -1;   /* direction pawns of `by` move */
        int pr   = s.r - pdir;               /* rank where attacker would sit */
        int df;
        for (df = -1; df <= 1; df += 2) {
            Sq t = SQ(pr, s.f + df);
            if (SQ_OK(t) && g->b[t.r][t.f].type == PAWN
                         && g->b[t.r][t.f].color == by)
                return true;
        }
    }

    /* Rook / Queen – horizontal and vertical rays */
    {
        static const int RQ[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
        for (i = 0; i < 4; i++) {
            Sq t = SQ(s.r + RQ[i][0], s.f + RQ[i][1]);
            while (SQ_OK(t)) {
                Piece p = g->b[t.r][t.f];
                if (p.type != NONE) {
                    if (p.color == by
                            && (p.type == ROOK || p.type == QUEEN))
                        return true;
                    break;
                }
                t = SQ(t.r + RQ[i][0], t.f + RQ[i][1]);
            }
        }
    }

    /* Bishop / Queen – diagonal rays */
    {
        static const int BQ[4][2] = {{1,1},{1,-1},{-1,1},{-1,-1}};
        for (i = 0; i < 4; i++) {
            Sq t = SQ(s.r + BQ[i][0], s.f + BQ[i][1]);
            while (SQ_OK(t)) {
                Piece p = g->b[t.r][t.f];
                if (p.type != NONE) {
                    if (p.color == by
                            && (p.type == BISHOP || p.type == QUEEN))
                        return true;
                    break;
                }
                t = SQ(t.r + BQ[i][0], t.f + BQ[i][1]);
            }
        }
    }

    return false;
}

/* ------------------------------------------------------------------ */
/*  in_check – true if the king of colour `c` is in check.             */
/* ------------------------------------------------------------------ */

bool in_check(const Game *g, Color c)
{
    Sq king = NO_SQ;
    int r, f;
    for (r = 0; r < 8; r++) {
        for (f = 0; f < 8; f++) {
            if (g->b[r][f].type == KING && g->b[r][f].color == c) {
                king = SQ(r, f);
                break;
            }
        }
        if (SQ_OK(king)) break;
    }
    if (!SQ_OK(king)) return false; /* shouldn't happen in a legal game */

    Color opp = (c == WHITE) ? BLACK : WHITE;
    return sq_attacked(g, king, opp);
}

/* ------------------------------------------------------------------ */
/*  pseudo_legal – basic movement rules, ignoring whether the move      */
/*  leaves the moving side in check.                                    */
/* ------------------------------------------------------------------ */

static bool pseudo_legal(const Game *g, Move m)
{
    Sq from = m.from, to = m.to;

    if (!SQ_OK(from) || !SQ_OK(to) || SQ_EQ(from, to))
        return false;

    Piece p = g->b[from.r][from.f];
    if (p.type == NONE || p.color != g->turn)
        return false;

    Piece cap = g->b[to.r][to.f];
    if (cap.color == g->turn)   /* cannot capture own piece */
        return false;

    int dr = to.r - from.r;
    int df = to.f - from.f;

    switch (p.type) {

    /* ---- Pawn ---- */
    case PAWN: {
        int dir        = (p.color == WHITE) ?  1 : -1;
        int start_rank = (p.color == WHITE) ?  1 :  6;
        int promo_rank = (p.color == WHITE) ?  7 :  0;

        /* Forward one square */
        if (df == 0 && dr == dir) {
            if (cap.type != NONE) return false;
            if (to.r == promo_rank && m.promo == NONE)  return false;
            if (to.r != promo_rank && m.promo != NONE)  return false;
            return true;
        }

        /* Forward two squares from starting rank */
        if (df == 0 && dr == 2 * dir && from.r == start_rank) {
            if (cap.type != NONE) return false;
            Sq mid = SQ(from.r + dir, from.f);
            if (g->b[mid.r][mid.f].type != NONE) return false;
            if (m.promo != NONE) return false;
            return true;
        }

        /* Diagonal capture (normal or en passant) */
        if (abs(df) == 1 && dr == dir) {
            if (cap.type != NONE) {
                /* Normal capture */
                if (to.r == promo_rank && m.promo == NONE) return false;
                if (to.r != promo_rank && m.promo != NONE) return false;
                return true;
            }
            /* En passant */
            if (SQ_OK(g->ep) && SQ_EQ(to, g->ep)) {
                if (m.promo != NONE) return false;
                return true;
            }
            return false;
        }
        return false;
    }

    /* ---- Knight ---- */
    case KNIGHT: {
        int adr = abs(dr), adf = abs(df);
        return (adr == 2 && adf == 1) || (adr == 1 && adf == 2);
    }

    /* ---- Bishop ---- */
    case BISHOP: {
        if (abs(dr) != abs(df) || dr == 0) return false;
        int sr = (dr > 0) ? 1 : -1, sf = (df > 0) ? 1 : -1;
        Sq t = SQ(from.r + sr, from.f + sf);
        while (!SQ_EQ(t, to)) {
            if (g->b[t.r][t.f].type != NONE) return false;
            t = SQ(t.r + sr, t.f + sf);
        }
        return true;
    }

    /* ---- Rook ---- */
    case ROOK: {
        if (dr != 0 && df != 0) return false;
        int sr = (dr > 0) ? 1 : (dr < 0) ? -1 : 0;
        int sf = (df > 0) ? 1 : (df < 0) ? -1 : 0;
        Sq t = SQ(from.r + sr, from.f + sf);
        while (!SQ_EQ(t, to)) {
            if (g->b[t.r][t.f].type != NONE) return false;
            t = SQ(t.r + sr, t.f + sf);
        }
        return true;
    }

    /* ---- Queen ---- */
    case QUEEN: {
        int sr, sf;
        if (dr == 0 || df == 0) {
            /* Rook-like */
            sr = (dr > 0) ? 1 : (dr < 0) ? -1 : 0;
            sf = (df > 0) ? 1 : (df < 0) ? -1 : 0;
        } else if (abs(dr) == abs(df)) {
            /* Bishop-like */
            sr = (dr > 0) ? 1 : -1;
            sf = (df > 0) ? 1 : -1;
        } else {
            return false;
        }
        Sq t = SQ(from.r + sr, from.f + sf);
        while (!SQ_EQ(t, to)) {
            if (g->b[t.r][t.f].type != NONE) return false;
            t = SQ(t.r + sr, t.f + sf);
        }
        return true;
    }

    /* ---- King ---- */
    case KING: {
        /* Normal king move */
        if (abs(dr) <= 1 && abs(df) <= 1)
            return true;

        /* Castling */
        if (dr != 0) return false;

        Color opp  = (g->turn == WHITE) ? BLACK : WHITE;
        int   rank = from.r;

        if (df == 2) {
            /* King-side */
            bool rights = (g->turn == WHITE) ? g->wk : g->bk;
            if (!rights) return false;
            if (g->b[rank][5].type != NONE) return false;
            if (g->b[rank][6].type != NONE) return false;
            if (sq_attacked(g, from,          opp)) return false;
            if (sq_attacked(g, SQ(rank, 5),   opp)) return false;
            return true;
        }

        if (df == -2) {
            /* Queen-side */
            bool rights = (g->turn == WHITE) ? g->wq : g->bq;
            if (!rights) return false;
            if (g->b[rank][1].type != NONE) return false;
            if (g->b[rank][2].type != NONE) return false;
            if (g->b[rank][3].type != NONE) return false;
            if (sq_attacked(g, from,          opp)) return false;
            if (sq_attacked(g, SQ(rank, 3),   opp)) return false;
            return true;
        }
        return false;
    }

    default:
        return false;
    }
}

/* ------------------------------------------------------------------ */
/*  is_legal – pseudo-legal + does NOT leave own king in check.         */
/* ------------------------------------------------------------------ */

bool is_legal(const Game *g, Move m)
{
    if (!pseudo_legal(g, m)) return false;

    Color mover = g->turn;
    Game  tmp   = *g;          /* work on a copy */
    do_move(&tmp, m);

    return !in_check(&tmp, mover);
}

/* ------------------------------------------------------------------ */
/*  do_move – apply a fully-legal move (mutates game state).            */
/* ------------------------------------------------------------------ */

void do_move(Game *g, Move m)
{
    Piece p   = g->b[m.from.r][m.from.f];
    Piece cap = g->b[m.to.r][m.to.f];
    Sq old_ep = g->ep;
    g->ep = NO_SQ;   /* clear en-passant; may be re-set below */

    switch (p.type) {

    case PAWN: {
        int dir = (p.color == WHITE) ? 1 : -1;
        int df  = m.to.f - m.from.f;

        /* En passant capture: remove the captured pawn */
        if (df != 0 && cap.type == NONE && SQ_OK(old_ep)
                && SQ_EQ(m.to, old_ep)) {
            Sq cap_sq = SQ(m.to.r - dir, m.to.f);
            g->b[cap_sq.r][cap_sq.f] = EMPTY_P;
        }

        /* Double-push: set new en-passant target */
        if (m.to.r - m.from.r == 2 * dir)
            g->ep = SQ(m.from.r + dir, m.from.f);

        break;
    }

    case KING: {
        int df   = m.to.f - m.from.f;
        int rank = m.from.r;

        if (df == 2) {
            /* King-side castle: move rook h->f */
            g->b[rank][5] = g->b[rank][7];
            g->b[rank][7] = EMPTY_P;
        } else if (df == -2) {
            /* Queen-side castle: move rook a->d */
            g->b[rank][3] = g->b[rank][0];
            g->b[rank][0] = EMPTY_P;
        }

        /* Revoke all castling rights for this colour */
        if (p.color == WHITE) { g->wk = g->wq = false; }
        else                  { g->bk = g->bq = false; }
        break;
    }

    case ROOK:
        /* Revoke the relevant castling right */
        if (p.color == WHITE) {
            if (m.from.r == 0 && m.from.f == 0) g->wq = false;
            if (m.from.r == 0 && m.from.f == 7) g->wk = false;
        } else {
            if (m.from.r == 7 && m.from.f == 0) g->bq = false;
            if (m.from.r == 7 && m.from.f == 7) g->bk = false;
        }
        break;

    default:
        break;
    }

    /* Revoking rights when a rook is captured */
    if (cap.type == ROOK) {
        if (cap.color == WHITE) {
            if (m.to.r == 0 && m.to.f == 0) g->wq = false;
            if (m.to.r == 0 && m.to.f == 7) g->wk = false;
        } else {
            if (m.to.r == 7 && m.to.f == 0) g->bq = false;
            if (m.to.r == 7 && m.to.f == 7) g->bk = false;
        }
    }

    /* Move the piece */
    g->b[m.to.r][m.to.f]     = p;
    g->b[m.from.r][m.from.f] = EMPTY_P;

    /* Promotion */
    if (p.type == PAWN && m.promo != NONE)
        g->b[m.to.r][m.to.f].type = m.promo;

    /* Half-move clock */
    g->half = (p.type == PAWN || cap.type != NONE) ? 0 : g->half + 1;

    /* Full-move number increments after Black moves */
    if (g->turn == BLACK) g->full++;

    g->turn = (g->turn == WHITE) ? BLACK : WHITE;
}

/* ------------------------------------------------------------------ */
/*  has_moves – true if colour `c` has at least one legal move.         */
/* ------------------------------------------------------------------ */

bool has_moves(const Game *g, Color c)
{
    int r, f, tr, tf;
    for (r = 0; r < 8; r++) {
        for (f = 0; f < 8; f++) {
            if (g->b[r][f].color != c) continue;
            Sq from = SQ(r, f);
            for (tr = 0; tr < 8; tr++) {
                for (tf = 0; tf < 8; tf++) {
                    Sq   to = SQ(tr, tf);
                    Move m  = {from, to, NONE};

                    if (is_legal(g, m)) return true;

                    /* Pawn promotion: try all four promotion pieces */
                    if (g->b[r][f].type == PAWN) {
                        static const PType promos[] = {
                            QUEEN, ROOK, BISHOP, KNIGHT
                        };
                        size_t pi;
                        for (pi = 0; pi < 4; pi++) {
                            m.promo = promos[pi];
                            if (is_legal(g, m)) return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}
