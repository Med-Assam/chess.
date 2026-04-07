#include "chess.h"

/* Initial back-rank piece order */
static const PType BACK_RANK[8] = {
    ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK
};

/* ------------------------------------------------------------------ */

void game_init(Game *g)
{
    int f;
    memset(g->b, 0, sizeof(g->b));

    for (f = 0; f < 8; f++) {
        g->b[0][f] = (Piece){BACK_RANK[f], WHITE};
        g->b[1][f] = (Piece){PAWN,         WHITE};
        g->b[6][f] = (Piece){PAWN,         BLACK};
        g->b[7][f] = (Piece){BACK_RANK[f], BLACK};
    }

    g->turn = WHITE;
    g->wk = g->wq = g->bk = g->bq = true;
    g->ep   = NO_SQ;
    g->half = 0;
    g->full = 1;
}

/* ------------------------------------------------------------------ */

static char piece_char(Piece p)
{
    static const char glyphs[] = ".pnbrqk";
    char c;
    if (p.type == NONE) return '.';
    c = glyphs[(int)p.type];
    return (p.color == WHITE) ? (char)toupper((unsigned char)c) : c;
}

void game_print(const Game *g)
{
    int r, f;
    printf("\n    a b c d e f g h\n");
    printf("  +-----------------+\n");
    for (r = 7; r >= 0; r--) {
        printf("%d | ", r + 1);
        for (f = 0; f < 8; f++)
            printf("%c ", piece_char(g->b[r][f]));
        printf("| %d\n", r + 1);
    }
    printf("  +-----------------+\n");
    printf("    a b c d e f g h\n\n");
    printf("  %s to move\n", g->turn == WHITE ? "White" : "Black");
    if (SQ_OK(g->ep))
        printf("  En passant: %c%d\n", 'a' + g->ep.f, g->ep.r + 1);
    printf("\n");
}
