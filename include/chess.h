#ifndef CHESS_H
#define CHESS_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ------------------------------------------------------------------ */
/*  Basic types                                                         */
/* ------------------------------------------------------------------ */

typedef enum {
    NONE = 0,
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
} PType;

typedef enum {
    NO_COLOR = 0,
    WHITE,
    BLACK
} Color;

typedef struct {
    PType type;
    Color color;
} Piece;

/* A board square: rank 0-7 (0 = rank 1 / white's back rank),
 *                 file 0-7 (0 = file a)                        */
typedef struct {
    int r, f;
} Sq;

/* A chess move */
typedef struct {
    Sq    from;
    Sq    to;
    PType promo; /* NONE unless this is a pawn promotion */
} Move;

/* ------------------------------------------------------------------ */
/*  Convenience macros                                                  */
/* ------------------------------------------------------------------ */

#define EMPTY_P        ((Piece){NONE, NO_COLOR})
#define SQ(r, f)       ((Sq){(r), (f)})
#define NO_SQ          ((Sq){-1, -1})
#define SQ_OK(s)       ((s).r >= 0 && (s).r < 8 && (s).f >= 0 && (s).f < 8)
#define SQ_EQ(a, b)    ((a).r == (b).r && (a).f == (b).f)

/* ------------------------------------------------------------------ */
/*  Game state                                                          */
/* ------------------------------------------------------------------ */

typedef struct {
    Piece b[8][8]; /* b[rank][file]                          */
    Color turn;    /* whose turn it is                       */
    bool  wk, wq;  /* white castling rights (k-side, q-side) */
    bool  bk, bq;  /* black castling rights                  */
    Sq    ep;      /* en-passant target square (NO_SQ if none) */
    int   half;    /* half-move clock (50-move rule)          */
    int   full;    /* full-move number                        */
} Game;

/* ------------------------------------------------------------------ */
/*  Function declarations                                               */
/* ------------------------------------------------------------------ */

/* board.c */
void game_init(Game *g);
void game_print(const Game *g);

/* moves.c */
bool sq_attacked(const Game *g, Sq s, Color by);
bool in_check(const Game *g, Color c);
bool is_legal(const Game *g, Move m);
void do_move(Game *g, Move m);
bool has_moves(const Game *g, Color c);

/* game.c */
bool parse_move(const char *s, Move *m);
void run_game(void);

#endif /* CHESS_H */
