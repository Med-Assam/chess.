#include "chess.h"

/* ------------------------------------------------------------------ */
/*  parse_move – parse a move string such as "e2e4" or "e7e8q".        */
/*  Accepts an optional space between the from- and to-squares.        */
/*  Returns true on success, false if the string is not recognised.    */
/* ------------------------------------------------------------------ */

bool parse_move(const char *s, Move *m)
{
    while (*s == ' ' || *s == '\t') s++;   /* skip leading whitespace */

    /* from-square: letter a-h then digit 1-8 */
    if (s[0] < 'a' || s[0] > 'h') return false;
    if (s[1] < '1' || s[1] > '8') return false;
    m->from.f = s[0] - 'a';
    m->from.r = s[1] - '1';

    /* optional single space */
    int i = 2;
    if (s[i] == ' ') i++;

    /* to-square */
    if (s[i] < 'a' || s[i] > 'h') return false;
    if (s[i + 1] < '1' || s[i + 1] > '8') return false;
    m->to.f = s[i]     - 'a';
    m->to.r = s[i + 1] - '1';
    i += 2;

    /* optional promotion piece */
    m->promo = NONE;
    if (s[i] != '\0' && s[i] != '\n' && s[i] != '\r' && s[i] != ' ') {
        switch (tolower((unsigned char)s[i])) {
        case 'q': m->promo = QUEEN;  break;
        case 'r': m->promo = ROOK;   break;
        case 'b': m->promo = BISHOP; break;
        case 'n': m->promo = KNIGHT; break;
        default:  return false;
        }
    }

    return true;
}

/* ------------------------------------------------------------------ */
/*  run_game – interactive game loop.                                   */
/* ------------------------------------------------------------------ */

void run_game(void)
{
    Game   g;
    char   input[64];
    Move   m;
    Color  c;

    game_init(&g);

    for (;;) {
        game_print(&g);

        c = g.turn;

        bool check    = in_check(&g, c);
        bool can_move = has_moves(&g, c);

        if (!can_move) {
            if (check) {
                printf("  Checkmate! %s wins!\n\n",
                       c == WHITE ? "Black" : "White");
            } else {
                printf("  Stalemate – draw!\n\n");
            }
            break;
        }

        if (check)
            printf("  %s is in CHECK!\n", c == WHITE ? "White" : "Black");

        if (g.half >= 100) {
            printf("  50-move rule – draw!\n\n");
            break;
        }

        printf("  Move (%s): ", c == WHITE ? "White" : "Black");
        fflush(stdout);

        if (!fgets(input, (int)sizeof(input), stdin)) {
            printf("\n  Input ended. Game over.\n");
            break;
        }
        input[strcspn(input, "\r\n")] = '\0';  /* strip newline */

        /* Special commands */
        if (strcmp(input, "quit")   == 0 ||
            strcmp(input, "exit")   == 0 ||
            strcmp(input, "q")      == 0) {
            printf("  Game ended.\n");
            break;
        }
        if (strcmp(input, "resign") == 0) {
            printf("  %s resigns. %s wins!\n\n",
                   c == WHITE ? "White" : "Black",
                   c == WHITE ? "Black" : "White");
            break;
        }

        if (!parse_move(input, &m)) {
            printf("  Invalid input. Use format 'e2e4' or 'e7e8q' for promotion.\n");
            continue;
        }

        /* When a pawn reaches the promotion rank, require a promotion piece */
        if (g.b[m.from.r][m.from.f].type == PAWN && m.promo == NONE) {
            int promo_rank = (g.turn == WHITE) ? 7 : 0;
            if (m.to.r == promo_rank) {
                char promo_input[8];
                printf("  Promote to (q=queen, r=rook, b=bishop, n=knight): ");
                fflush(stdout);
                if (!fgets(promo_input, (int)sizeof(promo_input), stdin)) {
                    printf("\n  Input ended. Game over.\n");
                    break;
                }
                switch (tolower((unsigned char)promo_input[0])) {
                case 'r': m.promo = ROOK;   break;
                case 'b': m.promo = BISHOP; break;
                case 'n': m.promo = KNIGHT; break;
                default:  m.promo = QUEEN;  break;
                }
            }
        }

        if (!is_legal(&g, m)) {
            printf("  Illegal move. Try again.\n");
            continue;
        }

        do_move(&g, m);
    }
}
