#include <stdio.h>
#include <unistd.h>

#include "game.h"

void GameLoop(struct Game *game)
{
    while (1)
    {
        DrawGame(game);
        sleep(game->TICK_RATE);
    }
}

void DrawGame(struct Game *game)
{
    printf("\033[H"); // move cursor to top left of terminal
    printf("\033[J"); // Clear term from cursor down
    for (int rowIdx = 0; rowIdx < NUM_ROWS; rowIdx++)
    {
        for (int colIdx = 0; colIdx < NUM_COLS; colIdx++)
        {
            int boardPieceToRender = game->board[rowIdx][colIdx];
            printf("%d", boardPieceToRender);
        }
        printf("\n");
    }
}

int main()
{
    struct Game g = {.board = {{0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0}},
                     .TICK_RATE = 1};

    GameLoop(&g);
    printf("hello world!\n");
    return 0;
}