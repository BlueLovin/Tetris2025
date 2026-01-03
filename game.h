#define NUM_ROWS 10
#define NUM_COLS 7

struct Game
{
    int board[NUM_ROWS][NUM_COLS];
    const int TICK_RATE;
};

void DrawGame(struct Game *game);