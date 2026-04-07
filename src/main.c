#include "chess.h"

int main(void)
{
    printf("========================================\n");
    printf("  Chess Game – Mohamed Assam & Abdelmoujib Bricha\n");
    printf("========================================\n");
    printf("  Enter moves as: e2e4    (from-square to-square)\n");
    printf("  Promotion:      e7e8q   (append q / r / b / n)\n");
    printf("  Commands:       resign  quit\n");
    printf("========================================\n");

    run_game();
    return 0;
}
